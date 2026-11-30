#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlobj.h>
#include <wtsapi32.h>
#include <dwmapi.h>
#include <wrl.h>
#include <WebView2.h>
#include <WebView2EnvironmentOptions.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Data.Json.h>
#include <atomic>
#include <cmath>
#include <deque>
#include <future>
#include <memory>
#include <vector>
#include <sstream>
#include "Store.h"
#include "Trace.h"
#include "Worker.h"
#include "Dpi.h"
#include "Hotkey.h"
#include "GlassRenderer.h"
#include "CaptureSuspension.h"
#include "ScreenshotKeys.h"
#include "Voice.h"
#include "Update.h"
#include "Updater.h"
#include "StoreDistribution.h"
#include "resource.h"

using Microsoft::WRL::Callback;
using namespace winrt;
using namespace winrt::Windows::Data::Json;
namespace fs=std::filesystem;
constexpr UINT TrayMessage=WM_APP+1, ShowMessage=WM_APP+2, StoreDone=WM_APP+3, NativeSaveFailed=WM_APP+4, UpdateDone=WM_APP+5, DownloadProgress=WM_APP+6, DownloadDone=WM_APP+7, InstallerDone=WM_APP+8;
const UINT RequestExitMessage=RegisterWindowMessageW(L"Delo.RequestExit");constexpr LRESULT RequestExitAccepted=0x44454C4F;
constexpr wchar_t ClassName[]=L"Delo.Widget.Host";
constexpr int QuickHeightDip=83;
struct View {
    HWND hwnd{};bool quick{},temporary{},visible{true},captureFrozen{},gesture{},sinkOnDeactivate{};HWND previous{};
    com_ptr<ICoreWebView2Controller> controller;com_ptr<ICoreWebView2> web;
    std::unique_ptr<delo::GlassRenderer> glass;bool lastHealthy{true};
    // dpi: the scale the window is laid out for. dipWidth/dipHeight: the size the user chose, in DIPs;
    // a scale change that has to clamp the window to the screen does not change it.
    UINT dpi{};double dipWidth{},dipHeight{};SIZE gestureSize{};std::uint64_t lastErrors{};
};
HINSTANCE appInstance;HWND control{};View mainView,quickView;HWND desktopOwner{};
std::unique_ptr<delo::LightshotTray> lightshotTray;
std::unique_ptr<delo::ScreenshotKeys> screenshotKeys;
com_ptr<ICoreWebView2Environment> environment;std::unique_ptr<delo::Store> store;
fs::path appRoot,dataRoot;JsonObject nativeSettings;std::string storageError;
std::unique_ptr<delo::Voice> voice;View* voiceView{};hstring voiceSession;
void CancelVoice(View* view=nullptr){if(voice&&(!view||voiceView==view))voice->Cancel();}
bool demoMode{};
delo::CaptureSuspension captureSuspension;
void SyncCaptureSuspension(){for(auto* v:{&mainView,&quickView})if(v->glass)v->glass->Suspend(captureSuspension.RendererBlocked());}
bool storeDistribution{};
// Telegram-style drafts of the entry fields: the main window's (draft.json) and the quick capsule's
// (quick-draft.json). They change with every pause in typing, so they live in their own small files and
// never touch tasks.json, its revision or the transaction path.
std::wstring draftText,quickDraftText;
bool pinned{},exiting{},harness{},mainHiddenForQuick{},ignoreTrayButtonUp{},shortcutRecording{};UINT taskbarCreated{};HPOWERNOTIFY powerNotify{};
std::uint64_t powerSuspends{},powerResumes{},dragRequests{},quickDismissals{},traySingleClicks{},trayDoubleClicks{};
delo::TraceLog trace;
// File writes run here, in order, never on the window thread (N06).
std::unique_ptr<delo::Worker> storeWorker;std::atomic<int> storeDelayMs{0};
// Harness only: makes the first-run capture explanation appear without a packaged build.
std::atomic<bool> fakeCaptureIntro{false};
// F05: the optional timer shortcut, hotkey id 3; empty means off (П11).
std::wstring timerKey;
// N13: the update check runs on its own thread so a slow network never holds up data writes.
std::unique_ptr<delo::Worker> netWorker;
std::wstring updatePhase;int updatePercent{};
auto updateCancel=std::make_shared<std::atomic<bool>>(false);
void Log(std::string const& kind,std::string const& value){if(!trace)return;JsonObject r;SYSTEMTIME now{};GetLocalTime(&now);wchar_t when[32]{};swprintf_s(when,L"%04u-%02u-%02uT%02u:%02u:%02u.%03u",now.wYear,now.wMonth,now.wDay,now.wHour,now.wMinute,now.wSecond,now.wMilliseconds);r.Insert(L"time",JsonValue::CreateStringValue(when));r.Insert(L"event",JsonValue::CreateStringValue(to_hstring(kind)));r.Insert(L"value",JsonValue::CreateStringValue(to_hstring(value)));trace.Write(to_string(r.Stringify()));}
JsonValue Number(double n){return JsonValue::CreateNumberValue(n);}JsonValue Text(std::wstring const& s){return JsonValue::CreateStringValue(s);}
JsonValue Bool(bool b){return JsonValue::CreateBooleanValue(b);}
double MonotonicMs(){ULONGLONG ticks{};QueryUnbiasedInterruptTimePrecise(&ticks);return double(ticks)/10000.0;}
void Send(View& v,JsonObject const& obj){if(v.web)v.web->PostWebMessageAsJson(obj.Stringify().c_str());}
void Event(View& v,wchar_t const* name,JsonObject const& payload={}){JsonObject obj;obj.Insert(L"event",Text(name));obj.Insert(L"payload",payload);Send(v,obj);}
void Broadcast(wchar_t const* name,JsonObject const& payload={}){Event(mainView,name,payload);Event(quickView,name,payload);}
// window.json goes through the same worker as the task data so writes land in the order they
// were made. Position and pin are saved on every move and are not waited for; a failure is
// logged, as before. Settings whose failure is rolled back (autostart, shortcuts) still wait
// for their own write, which is rare and user-initiated.
std::string NativeBytes(){nativeSettings.Insert(L"pinned",Bool(pinned));return to_string(nativeSettings.Stringify());}
void SaveNativeLater(){auto bytes=NativeBytes();auto path=dataRoot/L"window.json";storeWorker->Post([bytes,path]{try{delo::AtomicWrite(path,bytes);}catch(std::exception const& e){auto* message=new std::string(e.what());if(!PostMessageW(control,NativeSaveFailed,0,reinterpret_cast<LPARAM>(message)))delete message;}});}
void SaveNative(){auto bytes=NativeBytes();auto path=dataRoot/L"window.json";if(!storeWorker){delo::AtomicWrite(path,bytes);return;}auto done=std::make_shared<std::promise<void>>();auto result=done->get_future();storeWorker->Post([bytes,path,done]{try{delo::AtomicWrite(path,bytes);done->set_value();}catch(...){done->set_exception(std::current_exception());}});result.get();}
BOOL CALLBACK FindDesktop(HWND h,LPARAM){if(FindWindowExW(h,nullptr,L"SHELLDLL_DefView",nullptr)){desktopOwner=h;return FALSE;}return TRUE;}
HWND Desktop(){desktopOwner=nullptr;EnumWindows(FindDesktop,0);if(!desktopOwner){auto progman=FindWindowW(L"Progman",nullptr);DWORD_PTR out{};if(progman)SendMessageTimeoutW(progman,0x052c,0,0,SMTO_ABORTIFHUNG,1000,&out);EnumWindows(FindDesktop,0);}return desktopOwner;}
// sink=false keeps an unpinned window where it is in the ordinary layer; it is only for the
// widget the user is working in right now, which goes to the desktop layer on deactivation.
void ApplyMode(bool sink=true){if(!mainView.hwnd)return;if(sink)mainView.sinkOnDeactivate=false;auto top=pinned||mainView.temporary;auto owner=top?nullptr:Desktop();SetWindowLongPtrW(mainView.hwnd,GWLP_HWNDPARENT,reinterpret_cast<LONG_PTR>(owner));if(GetWindow(mainView.hwnd,GW_OWNER)!=owner)Log("owner_error",std::to_string(GetLastError()));SetWindowPos(mainView.hwnd,top?HWND_TOPMOST:sink?HWND_BOTTOM:HWND_NOTOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_FRAMECHANGED);}
void ClampWindow(View& v){RECT r{};GetWindowRect(v.hwnd,&r);auto mon=MonitorFromRect(&r,MONITOR_DEFAULTTONEAREST);MONITORINFO mi{sizeof(mi)};GetMonitorInfoW(mon,&mi);int width=std::min(r.right-r.left,mi.rcWork.right-mi.rcWork.left),height=std::min(r.bottom-r.top,mi.rcWork.bottom-mi.rcWork.top);int x=std::clamp(r.left,mi.rcWork.left,mi.rcWork.right-width),y=std::clamp(r.top,mi.rcWork.top,mi.rcWork.bottom-height);SetWindowPos(v.hwnd,nullptr,x,y,width,height,SWP_NOZORDER|SWP_NOACTIVATE);}
void Bounds(View& v){if(v.controller){RECT r{};GetClientRect(v.hwnd,&r);v.controller->put_Bounds(r);v.controller->NotifyParentWindowPositionChanged();}}
void Layout(View& v){Bounds(v);if(v.glass)v.glass->Resize();}
// Window bounds are kept in physical pixels together with the scale they were measured at, so a
// later start at another scale can keep the widget's size in DIPs.
void RememberBounds(View& v){RECT r{};GetWindowRect(v.hwnd,&r);JsonObject bounds;bounds.Insert(L"x",Number(r.left));bounds.Insert(L"y",Number(r.top));bounds.Insert(L"width",Number(r.right-r.left));bounds.Insert(L"height",Number(r.bottom-r.top));bounds.Insert(L"dpi",Number(v.dpi?v.dpi:delo::MonitorDpi(v.hwnd)));if(v.dipWidth>0){bounds.Insert(L"dipWidth",Number(v.dipWidth));bounds.Insert(L"dipHeight",Number(v.dipHeight));}nativeSettings.Insert(v.quick?L"quickPosition":L"bounds",bounds);SaveNativeLater();}
// Windows does not always tell a window that the display scale changed (see Dpi.h), so each window
// compares the scale it was laid out for with its monitor's, on WM_DPICHANGED, on display and
// setting changes and every two seconds, and resizes to the size the user chose, in DIPs. The quick
// capsule keeps its fixed height. Scaling is anchored at the top-left corner and clamped to the
// work area; the chosen size survives the clamp, so returning to the old scale restores it.
void SyncDpi(View& v,char const* reason){
    if(!v.hwnd)return;const auto now=delo::MonitorDpi(v.hwnd);
    if(!v.dpi){v.dpi=now;return;}
    if(now==v.dpi)return;
    RECT r{};GetWindowRect(v.hwnd,&r);
    if(v.dipWidth<=0){v.dipWidth=(r.right-r.left)*96.0/v.dpi;v.dipHeight=(r.bottom-r.top)*96.0/v.dpi;}
    const int width=int(v.dipWidth*now/96.0+0.5),height=v.quick?MulDiv(QuickHeightDip,int(now),96):int(v.dipHeight*now/96.0+0.5);
    Log("dpi_changed",std::string(v.quick?"quick ":"main ")+std::to_string(v.dpi)+"->"+std::to_string(now)+" "+reason);
    v.dpi=now;SetWindowPos(v.hwnd,nullptr,r.left,r.top,width,height,SWP_NOZORDER|SWP_NOACTIVATE);ClampWindow(v);Layout(v);RememberBounds(v);
}
// Layout synchronously resizes and redraws the material as well as WebView2.
void Reposition(View& v){Layout(v);}
void Hide(View& v){CancelVoice(&v);v.visible=false;ShowWindow(v.hwnd,SW_HIDE);if(v.controller)v.controller->put_IsVisible(FALSE);JsonObject p;p.Insert(L"visible",Bool(false));Event(v,L"visibility",p);}
void ShowPassive(View& v){v.visible=true;ShowWindow(v.hwnd,SW_SHOWNOACTIVATE);if(v.controller)v.controller->put_IsVisible(TRUE);Reposition(v);JsonObject p;p.Insert(L"visible",Bool(true));Event(v,L"visibility",p);}
void Focus(View& v){v.visible=true;ShowWindow(v.hwnd,SW_SHOW);if(v.controller)v.controller->put_IsVisible(TRUE);Reposition(v);if(v.controller)v.controller->MoveFocus(COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);SetForegroundWindow(v.hwnd);JsonObject p;p.Insert(L"visible",Bool(true));Event(v,L"visibility",p);}
void ReturnFocus(View& v){if(IsWindow(v.previous))SetForegroundWindow(v.previous);v.previous=nullptr;}
void FinishQuick(bool restoreMain=true,bool returnFocus=true){Hide(quickView);if(restoreMain&&mainHiddenForQuick&&mainView.hwnd)ShowPassive(mainView);mainHiddenForQuick=false;if(returnFocus)ReturnFocus(quickView);else quickView.previous=nullptr;}
void DismissQuick(){if(!quickView.visible)return;++quickDismissals;FinishQuick(false,false);}
void Quick(){if(!quickView.visible){quickView.previous=GetForegroundWindow();if(mainView.hwnd&&mainView.visible){Hide(mainView);mainHiddenForQuick=true;}}Focus(quickView);Event(quickView,L"focusQuick");}
void ShowList(){
    // Opening the list dismisses quick capture: the two are the same job on one screen,
    // and leaving the capture capsule floating over the list looked like a stuck window.
    if(quickView.hwnd&&quickView.visible){Hide(quickView);quickView.previous=nullptr;if(mainHiddenForQuick){ShowPassive(mainView);mainHiddenForQuick=false;}}
    if(mainView.temporary&&IsWindowVisible(mainView.hwnd)){mainView.temporary=false;ApplyMode();ReturnFocus(mainView);}else{mainView.previous=GetForegroundWindow();mainView.temporary=true;ApplyMode();Focus(mainView);}}
HICON AppIcon(bool smallIcon=false){return static_cast<HICON>(LoadImageW(appInstance,MAKEINTRESOURCEW(IDI_DELO),IMAGE_ICON,smallIcon?GetSystemMetrics(SM_CXSMICON):0,smallIcon?GetSystemMetrics(SM_CYSMICON):0,LR_DEFAULTCOLOR|LR_SHARED));}
std::wstring CurrentLanguage(){return store&&store->State()?std::wstring(store->State().GetNamedObject(L"settings",JsonObject{}).GetNamedString(L"language",L"ru")):std::wstring(L"ru");}
// The tray icon is the one place demo mode is announced, so its tooltip names the mode.
std::wstring TrayTip(){return demoMode?L"myDelo · "+std::wstring(TrayLabel(CurrentLanguage(),5)):std::wstring(L"myDelo");}
void Tray(){NOTIFYICONDATAW n{sizeof(n)};n.hWnd=control;n.uID=1;n.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP;n.uCallbackMessage=TrayMessage;n.hIcon=AppIcon(true);wcscpy_s(n.szTip,TrayTip().c_str());Shell_NotifyIconW(NIM_ADD,&n);}
void UpdateTrayTip(){NOTIFYICONDATAW n{sizeof(n)};n.hWnd=control;n.uID=1;n.uFlags=NIF_TIP;wcscpy_s(n.szTip,TrayTip().c_str());Shell_NotifyIconW(NIM_MODIFY,&n);}
void RegisterKeys(std::wstring const& list,std::wstring const& quick){auto a=ParseHotkey(list),b=ParseHotkey(quick);if(a.key==b.key&&a.modifiers==b.modifiers)throw std::runtime_error("Hotkeys must be different");UnregisterHotKey(control,1);UnregisterHotKey(control,2);if(!RegisterHotKey(control,1,a.modifiers,a.key)||!RegisterHotKey(control,2,b.modifiers,b.key)){UnregisterHotKey(control,1);UnregisterHotKey(control,2);throw std::runtime_error("Hotkey is already used by another application; choose another combination");}if(shortcutRecording){UnregisterHotKey(control,1);UnregisterHotKey(control,2);}}
void RegisterTimerKey(std::wstring const& key){UnregisterHotKey(control,3);if(key.empty()||shortcutRecording)return;auto k=ParseHotkey(key);if(!RegisterHotKey(control,3,k.modifiers,k.key))throw std::runtime_error("Hotkey is already used by another application; choose another combination");}
// N13 helpers. The check result is kept in window.json: when it was made, the newest tag and its page.
constexpr double UpdateIntervalMs=24.0*3600*1000;
double WallMs(){FILETIME ft{};GetSystemTimeAsFileTime(&ft);return double(((ULONGLONG(ft.dwHighDateTime)<<32)|ft.dwLowDateTime)-116444736000000000ULL)/10000.0;}
std::wstring NativeText(wchar_t const* key){return std::wstring(nativeSettings.GetNamedString(key,L"").c_str());}
bool UpdateAvailable(){if(storeDistribution)return false;auto latest=NativeText(L"updateLatest");return !latest.empty()&&delo::NewerVersion(latest,delo::OwnVersion());}
JsonObject DownloadState(){JsonObject r;r.Insert(L"phase",Text(updatePhase));r.Insert(L"percent",Number(updatePercent));r.Insert(L"current",Text(delo::OwnVersion()));r.Insert(L"latest",Text(NativeText(L"updateLatest")));r.Insert(L"newer",Bool(UpdateAvailable()));return r;}
void SetDownloadState(wchar_t const* phase,int percent=0){updatePhase=phase;updatePercent=percent;Broadcast(L"updateDownload",DownloadState());}
void ResumeCancelledUpdate(){if(updatePhase==L"checking"||updatePhase==L"downloading")SetDownloadState(L"error");}
JsonObject UpdateResult(bool cached){auto r=DownloadState();r.Insert(L"url",Text(NativeText(L"updateUrl")));r.Insert(L"cached",Bool(cached));r.Insert(L"checkedAt",Number(nativeSettings.GetNamedNumber(L"updateCheckedAt",0)));return r;}
void BeginUpdate();
// Store owns packaged updates; ordinary installations update without opening a website.
void OpenReleasePage(){if(storeDistribution){ShellExecuteW(nullptr,L"open",L"ms-windows-store://pdp/?productid=9MSPF2LJL0V2",nullptr,nullptr,SW_SHOWNORMAL);return;}BeginUpdate();}
std::wstring UpdateMenuLabel(std::wstring const& language){if(!UpdateAvailable())return {};auto version=NativeText(L"updateLatest");if(!version.empty()&&(version[0]==L'v'||version[0]==L'V'))version.erase(0,1);return (language==L"uk"?L"Доступна версія ":language==L"en"?L"Version available: ":L"Доступна версия ")+version;}
// Own global shortcuts must not swallow keys while their recorder has focus.
// Leaving the window restores them even when the renderer has not delivered blur yet.
void RecordShortcuts(bool enabled){
    if(shortcutRecording==enabled)return;
    shortcutRecording=enabled;
    if(enabled){UnregisterHotKey(control,1);UnregisterHotKey(control,2);UnregisterHotKey(control,3);return;}
    try{RegisterTimerKey(timerKey);}catch(std::exception const& e){Log("timer_hotkey_error",e.what());}
    try{auto keys=nativeSettings.GetNamedObject(L"hotkeys");RegisterKeys(keys.GetNamedString(L"list").c_str(),keys.GetNamedString(L"quick").c_str());if(nativeSettings.HasKey(L"hotkeyError"))nativeSettings.Remove(L"hotkeyError");}
    catch(std::exception const& e){nativeSettings.Insert(L"hotkeyError",JsonValue::CreateStringValue(to_hstring(e.what())));}
    Broadcast(L"nativeChanged",nativeSettings);
}
// Shared by the visible tray and the harness: inspecting HMENU is integration evidence,
// not proof that Explorer displayed it.
HMENU BuildTrayMenu(std::wstring const& language){
    auto menu=CreatePopupMenu();auto update=UpdateMenuLabel(language.c_str());if(!update.empty()){AppendMenuW(menu,MF_STRING,6,update.c_str());AppendMenuW(menu,MF_SEPARATOR,0,nullptr);}AppendMenuW(menu,MF_STRING,1,TrayLabel(language.c_str(),1));AppendMenuW(menu,MF_STRING,2,TrayLabel(language.c_str(),2));AppendMenuW(menu,MF_STRING,4,TrayLabel(language.c_str(),4));AppendMenuW(menu,MF_STRING|(demoMode?MF_CHECKED:MF_UNCHECKED),5,TrayLabel(language.c_str(),5));AppendMenuW(menu,MF_SEPARATOR,0,nullptr);AppendMenuW(menu,MF_STRING,3,TrayLabel(language.c_str(),3));return menu;
}
unsigned notificationAccepted{},notificationShown{},notificationClicked{};
JsonObject OsSurfaceDiagnostics(){
    JsonObject r;JsonArray items;auto menu=BuildTrayMenu(CurrentLanguage());
    if(!menu)throw std::runtime_error("Could not create tray menu");
    for(int i=0;i<GetMenuItemCount(menu);++i){
        wchar_t label[256]{};MENUITEMINFOW item{sizeof(item)};
        item.fMask=MIIM_ID|MIIM_FTYPE|MIIM_STRING;item.dwTypeData=label;item.cch=256;
        if(!GetMenuItemInfoW(menu,UINT(i),TRUE,&item)){DestroyMenu(menu);throw std::runtime_error("Could not read tray menu");}
        JsonObject entry;entry.Insert(L"id",Number(item.wID));entry.Insert(L"label",Text(label));entry.Insert(L"separator",Bool((item.fType&MFT_SEPARATOR)!=0));items.Append(entry);
    }
    DestroyMenu(menu);r.Insert(L"menu",items);
    r.Insert(L"profile",Text(dataRoot.wstring()));r.Insert(L"pid",Number(GetCurrentProcessId()));
    r.Insert(L"notificationAccepted",Number(notificationAccepted));
    r.Insert(L"notificationShownCallback",Number(notificationShown));
    r.Insert(L"notificationClickedCallback",Number(notificationClicked));return r;
}
void RefreshPackageStartup(){if(storeDistribution&&!harness){auto status=delo::PackageStartup();nativeSettings.Insert(L"autostart",Bool(status.enabled));nativeSettings.Insert(L"startupBlocked",Bool(status.blocked));}}
void SetAutostart(bool enabled){if(harness){Log("autostart_simulated",enabled?"true":"false");return;}if(storeDistribution){delo::PackageStartup(true,enabled);return;}HKEY raw{};check_hresult(HRESULT_FROM_WIN32(RegCreateKeyExW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",0,nullptr,0,KEY_SET_VALUE,nullptr,&raw,nullptr)));auto exe=appRoot/L"Delo.exe";auto value=L"\""+exe.wstring()+L"\"";LSTATUS error=enabled?RegSetValueExW(raw,L"Delo",0,REG_SZ,reinterpret_cast<BYTE const*>(value.c_str()),DWORD((value.size()+1)*sizeof(wchar_t))):RegDeleteValueW(raw,L"Delo");RegCloseKey(raw);if(error!=ERROR_SUCCESS&&error!=ERROR_FILE_NOT_FOUND)throw std::runtime_error("Could not change autostart");}
void RequestExit(){if(exiting)return;updateCancel->store(true);CancelVoice();exiting=true;Broadcast(L"beforeExit");SetTimer(control,4,20000,nullptr);}
void FinishScreenshot(){
    // Exclude every widget before restarting either monitor session: otherwise the
    // other view could copy the temporarily visible glass into its own background.
    for(auto* item:{&mainView,&quickView})if(item->captureFrozen&&item->hwnd)
        check_hresult(SetWindowDisplayAffinity(item->hwnd,WDA_EXCLUDEFROMCAPTURE)?S_OK:HRESULT_FROM_WIN32(GetLastError()));
    check_hresult(DwmFlush());
    for(auto* item:{&mainView,&quickView})if(item->captureFrozen){
        if(item->glass)item->glass->PauseCapture(false);
        item->captureFrozen=false;
    }
    KillTimer(control,5);
}
void BeginScreenshot(){
    if(demoMode)return; // the widgets are already visible to capture
    check_hresult(SetTimer(control,5,15000,nullptr)?S_OK:HRESULT_FROM_WIN32(GetLastError()));
    try{
        for(auto* item:{&mainView,&quickView})if(item->glass){
            item->glass->PauseCapture(true);item->captureFrozen=true;
        }
        for(auto* item:{&mainView,&quickView})if(item->captureFrozen)
            check_hresult(SetWindowDisplayAffinity(item->hwnd,WDA_NONE)?S_OK:HRESULT_FROM_WIN32(GetLastError()));
        check_hresult(DwmFlush());
    }catch(...){try{FinishScreenshot();}catch(...){Log("screenshot_restore_error","Will retry on timer");}throw;}
}
// Presenting. Viewers see whatever the capture API is given, and the widget hides from it
// by design: its glass is built from a capture of the desktop behind it, so it must not
// appear in that capture itself. Demo mode gives the glass up. The renderer is switched off
// first (no device, no capture session, nothing left to compose stale), then the windows are
// released to capture, and the interface falls back to its matte material. Turning it off
// hides the windows again before the renderer starts capturing, so it never sees itself.
void SetDemoMode(bool on){
    if(demoMode==on)return;
    auto capturable=[](bool visible){for(auto* v:{&mainView,&quickView})if(v->hwnd&&!SetWindowDisplayAffinity(v->hwnd,visible?WDA_NONE:WDA_EXCLUDEFROMCAPTURE))throw hresult_error(HRESULT_FROM_WIN32(GetLastError()));};
    if(on){
        FinishScreenshot();
        // Keep this blocker set before changing affinity: a nested power/session
        // callback must not restart capture before the mode change commits.
        captureSuspension.SetDemo(true);SyncCaptureSuspension();
        try{capturable(true);check_hresult(DwmFlush());}
        catch(...){try{capturable(false);}catch(...){}captureSuspension.SetDemo(demoMode);SyncCaptureSuspension();throw;}
    }else{
        capturable(false);check_hresult(DwmFlush());
        captureSuspension.SetDemo(false);SyncCaptureSuspension();
    }
    demoMode=on;UpdateTrayTip();JsonObject changed;changed.Insert(L"on",Bool(on));Broadcast(L"demo",changed);Log("demo_mode",on?"on":"off");
}
void Reply(View& v,IJsonValue const& id,bool ok,JsonObject const& result,std::string const& error={}){JsonObject response;response.Insert(L"id",id);response.Insert(L"ok",Bool(ok));if(ok)response.Insert(L"result",result);else response.Insert(L"error",JsonValue::CreateStringValue(to_hstring(error)));Send(v,response);}
struct UpdateJob{View* v{};IJsonValue id{nullptr};std::string body,error;DWORD status{};bool ok{},install{};std::shared_ptr<std::atomic<bool>> cancel;};
struct DownloadJob{delo::InstallerAsset asset;fs::path file;std::string error;bool ok{};std::shared_ptr<std::atomic<bool>> cancel;};
void QueueUpdateCheck(UpdateJob* job){
    if(!netWorker)netWorker=std::make_unique<delo::Worker>();auto target=control;
    netWorker->Post([job,target]{try{job->body=delo::HttpsGet(L"api.github.com",L"/repos/smmisha/Delo/releases/latest",job->status);job->ok=true;}catch(std::exception const& e){job->error=e.what();}catch(...){job->error="Update check failed";}if(!PostMessageW(target,UpdateDone,0,reinterpret_cast<LPARAM>(job)))delete job;});
}
void BeginUpdate(){
    if(storeDistribution||exiting||updatePhase==L"checking"||updatePhase==L"downloading"||updatePhase==L"installing")return;
    updateCancel=std::make_shared<std::atomic<bool>>(false);SetDownloadState(L"checking");auto* job=new UpdateJob{};job->install=true;job->cancel=updateCancel;QueueUpdateCheck(job);
}
void StartDownload(delo::InstallerAsset const& asset){
    delo::CleanUpdateCache(dataRoot/L"updates");
    auto directory=dataRoot/L"updates"/(L"download-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64()));
    fs::create_directories(directory.parent_path());if(!fs::create_directory(directory))throw std::runtime_error("Could not prepare update directory");
    auto* job=new DownloadJob{};job->asset=asset;job->file=directory/L"Delo-setup.exe";job->cancel=updateCancel;auto target=control;auto cancel=updateCancel;
    SetDownloadState(L"downloading");
    netWorker->Post([job,target,cancel]{try{delo::DownloadInstaller(job->asset,job->file,*cancel,[target](int percent){PostMessageW(target,DownloadProgress,WPARAM(percent),0);});job->ok=true;}catch(std::exception const& e){job->error=e.what();}catch(...){job->error="Update download failed";}if(!job->ok){std::error_code ignored;fs::remove(job->file.parent_path(),ignored);}if(!PostMessageW(target,DownloadDone,0,reinterpret_cast<LPARAM>(job)))delete job;});
}
void FinishDownload(DownloadJob* raw){
    std::unique_ptr<DownloadJob> job(raw);
    if(exiting||job->cancel!=updateCancel||job->cancel->load())return;
    try{
        if(!job->ok)throw std::runtime_error(job->error);
        Log("update_verified",to_string(job->asset.version));
        // Harness verifies the real network/download/hash path, but never installs over personal data.
        if(harness){Log("update_install_simulated",to_string(job->file.wstring()));SetDownloadState(L"ready",100);return;}
        auto arguments=delo::InstallerArguments(job->file.parent_path()/L"setup.log");
        SHELLEXECUTEINFOW setup{sizeof(setup)};setup.fMask=SEE_MASK_NOCLOSEPROCESS|SEE_MASK_NOASYNC;setup.lpVerb=L"open";setup.lpFile=job->file.c_str();setup.lpParameters=arguments.c_str();setup.nShow=SW_HIDE;
        if(!ShellExecuteExW(&setup)||!setup.hProcess)throw std::runtime_error("Could not start update installer");
        winrt::handle process{setup.hProcess};
        SetDownloadState(L"installing",100);Log("update_install_started",to_string(job->asset.version));
        // The installer can outlive the app; it must not hold the serialized network queue.
        std::thread([process=std::move(process),target=control]{WaitForSingleObject(process.get(),INFINITE);DWORD code=1;GetExitCodeProcess(process.get(),&code);PostMessageW(target,InstallerDone,WPARAM(code),0);}).detach();
    }catch(std::exception const& e){Log("update_install_error",e.what());SetDownloadState(L"error");}
}
void FinishUpdate(UpdateJob* raw){
    std::unique_ptr<UpdateJob> job(raw);
    if(job->install&&(job->cancel!=updateCancel||job->cancel->load()))return;
    // Every attempt counts toward the once-a-day limit, so an offline morning does not turn into retries.
    nativeSettings.Insert(L"updateCheckedAt",Number(WallMs()));
    try{
        if(!job->ok)throw std::runtime_error(job->error.empty()?std::string("Update check failed"):job->error);
        if(job->status!=200)throw std::runtime_error("Update check returned HTTP "+std::to_string(job->status));
        auto release=JsonObject::Parse(to_hstring(job->body));auto tag=release.GetNamedString(L"tag_name",L"");
        if(tag.empty())throw std::runtime_error("Update response has no version");
        nativeSettings.Insert(L"updateLatest",JsonValue::CreateStringValue(tag));nativeSettings.Insert(L"updateUrl",JsonValue::CreateStringValue(release.GetNamedString(L"html_url",L"")));
        SaveNativeLater();Log("update_check",to_string(tag));
        if(job->install){if(exiting)return;if(!UpdateAvailable()){SetDownloadState(L"current");return;}StartDownload(delo::InstallerRelease(release));}
        else{if(updatePhase==L"current"&&UpdateAvailable())updatePhase.clear();Reply(*job->v,job->id,true,UpdateResult(false));}
    }catch(hresult_error const& e){SaveNativeLater();Log("update_check_error",to_string(e.message()));if(job->install)SetDownloadState(L"error");else Reply(*job->v,job->id,false,{},to_string(e.message()));}
    catch(std::exception const& e){SaveNativeLater();Log("update_check_error",e.what());if(job->install)SetDownloadState(L"error");else Reply(*job->v,job->id,false,{},e.what());}
}
// Data operations run one at a time, in the order the pages sent them. A save is checked and
// serialized on the window thread, written on the worker, and adopted and answered only once
// the write is confirmed; a load or backup restore waits for a save in flight, so it always
// sees the newest committed data. The window thread never waits for the disk (N06).
struct StoreJob{View* v{};IJsonValue id{nullptr};std::wstring type;JsonObject payload{nullptr};JsonObject state{nullptr};std::string bytes,error;bool ok{};int phase{};delo::Store::Restore restore;bool keepCopy{};std::wstring copy;};
std::deque<std::unique_ptr<StoreJob>> storeQueue;bool storeWriting{};
void PumpStore();
void FinishStore(StoreJob* raw){
    std::unique_ptr<StoreJob> job(raw);
    try{
        if(!job->ok)throw std::runtime_error(job->error.empty()?std::string("Data write failed"):job->error);
        if(job->type==L"restoreBackup"&&job->phase==0){
            // The backup has been read. It is validated and the restored file built here; keeping the
            // damaged file and writing the restored one go back to the worker. The queue stays busy.
            job->restore=store->PrepareRestore(job->bytes);job->phase=1;job->ok=false;job->error.clear();
            auto* next=job.get();auto path=store->Path();
            storeWorker->Post([next,path]{try{delo::Store::PreserveDamaged(path);delo::AtomicWrite(path,next->restore.bytes,false);next->ok=true;}catch(std::exception const& e){next->error=e.what();}catch(...){next->error="Data write failed";}PostMessageW(control,StoreDone,0,reinterpret_cast<LPARAM>(next));});
            job.release();return;
        }
        JsonObject result;
        if(job->type==L"restoreBackup"){
            store->CommitRestore(job->restore);storageError.clear();
            result.Insert(L"state",store->State());result.Insert(L"revision",Number(double(store->Revision())));
            Broadcast(L"stateChanged",result);Reply(*job->v,job->id,true,result);
        }else{
            auto revision=store->Commit(job->state);result.Insert(L"revision",Number(double(revision)));
            // N12: an import replaces the data; the copy of what was there is named in the reply.
            if(job->keepCopy){result.Insert(L"copy",JsonValue::CreateStringValue(job->copy));Log("import",to_string(job->copy));}
            JsonObject changed;changed.Insert(L"state",store->State());changed.Insert(L"revision",Number(double(revision)));
            Reply(*job->v,job->id,true,result);if(job->v!=&mainView)Event(mainView,L"stateChanged",changed);if(job->v!=&quickView)Event(quickView,L"stateChanged",changed);
        }
    }catch(hresult_error const& e){Log("save_error",to_string(e.message()));Reply(*job->v,job->id,false,{},to_string(e.message()));}
    catch(std::exception const& e){Log("save_error",e.what());Reply(*job->v,job->id,false,{},e.what());}
    storeWriting=false;PumpStore();
}
void StartStore(std::unique_ptr<StoreJob> job){
    try{
        JsonObject result;
        if(job->type==L"load"){if(!storageError.empty())throw std::runtime_error(storageError);result.Insert(L"state",store->State()?store->State().as<IJsonValue>():JsonValue::CreateNullValue());result.Insert(L"revision",Number(double(store->Revision())));result.Insert(L"native",nativeSettings);result.Insert(L"demoMode",Bool(demoMode));result.Insert(L"monotonicMs",Number(MonotonicMs()));Reply(*job->v,job->id,true,result);return;}
        if(job->type==L"restoreBackup"){auto* raw=job.get();auto backup=store->BackupPath();storeWorker->Post([raw,backup]{try{raw->bytes=delo::ReadBytes(backup);raw->ok=true;}catch(std::exception const& e){raw->error=e.what();}catch(...){raw->error="Cannot read the backup";}PostMessageW(control,StoreDone,0,reinterpret_cast<LPARAM>(raw));});job.release();storeWriting=true;return;}
        auto expected=job->payload.GetNamedNumber(L"revision",-1);if(expected<0)throw std::runtime_error("Missing revision");
        job->state=job->payload.GetNamedObject(L"state");job->bytes=store->Prepare(job->state,uint64_t(expected));job->keepCopy=job->payload.GetNamedBoolean(L"keepCopy",false);
        // The worker touches only the bytes and the outcome fields; the WinRT parts of the job stay
        // on this thread and come back with it in FinishStore.
        auto* raw=job.get();auto path=store->Path();const int delay=harness?storeDelayMs.load():0;
        storeWorker->Post([raw,path,delay]{if(delay>0)Sleep(DWORD(delay));try{if(raw->keepCopy)raw->copy=delo::Store::PreserveCopy(path,L"before-import");delo::AtomicWrite(path,raw->bytes);raw->ok=true;}catch(std::exception const& e){raw->error=e.what();}catch(...){raw->error="Data write failed";}PostMessageW(control,StoreDone,0,reinterpret_cast<LPARAM>(raw));});
        job.release();storeWriting=true;
    }catch(hresult_error const& e){Reply(*job->v,job->id,false,{},to_string(e.message()));}catch(std::exception const& e){Reply(*job->v,job->id,false,{},e.what());}
}
void PumpStore(){while(!storeWriting&&!storeQueue.empty()){auto job=std::move(storeQueue.front());storeQueue.pop_front();StartStore(std::move(job));}}
void QueueStore(View& v,IJsonValue const& id,std::wstring const& type,JsonObject const& payload){auto job=std::make_unique<StoreJob>();job->v=&v;job->id=id;job->type=type;job->payload=payload;storeQueue.push_back(std::move(job));PumpStore();}
// The page stops waiting for a reply after 15 s. A request that sat that long before the host
// thread got to it, or took that long to handle, can still take effect afterwards, and the page
// then finds its revision stale. Recording both, with the time, says which of the two happened.
// Page request ids begin with the page's Date.now(), so the wait is measured from the send.
struct RequestTiming{
    std::string type;double sent{-1},arrived{};ULONGLONG start{GetTickCount64()};
    static double NowMs(){FILETIME ft{};GetSystemTimePreciseAsFileTime(&ft);return double(((ULONGLONG(ft.dwHighDateTime)<<32)|ft.dwLowDateTime)-116444736000000000ULL)/10000.0;}
    RequestTiming():arrived(NowMs()){}
    ~RequestTiming(){try{auto handled=GetTickCount64()-start;auto waited=sent>0?arrived-sent:0.0;if(!type.empty()&&(waited>2000||handled>1000))Log("slow_request",type+" waited="+std::to_string(llround(waited))+"ms handled="+std::to_string(handled)+"ms");}catch(...){}}
};
void Handle(View& v,std::wstring const& json){IJsonValue id=JsonValue::CreateNullValue();RequestTiming requestTiming;try{auto request=JsonObject::Parse(json);id=request.GetNamedValue(L"id");auto type=request.GetNamedString(L"type");requestTiming.type=to_string(type);if(id.ValueType()==JsonValueType::String)requestTiming.sent=wcstod(id.GetString().c_str(),nullptr);auto payload=request.GetNamedObject(L"payload",JsonObject{});JsonObject result;
    if(type==L"clock"){result.Insert(L"monotonicMs",Number(MonotonicMs()));}
    else if(type==L"load"||type==L"save"||type==L"restoreBackup"){QueueStore(v,id,std::wstring(type),payload);return;}
    else if(type==L"voice"){
        auto action=payload.GetNamedString(L"action"),session=payload.GetNamedString(L"session",L"");
        if(action==L"start"){
            if(!v.visible||session.empty()||session.size()>64)throw std::runtime_error("voiceFailed");
            // Finish delivering the preceding session before assigning the next owner.
            if(voiceView)throw std::runtime_error("voiceBusy");
            if(!voice)voice=std::make_unique<delo::Voice>(appRoot/L"voice",dataRoot/L"voice-temp");
            fs::path fixture;
            if(harness&&payload.HasKey(L"fixture")){
                auto name=payload.GetNamedString(L"fixture");
                if(name!=L"en.wav"&&name!=L"ru.wav"&&name!=L"uk.wav")throw std::runtime_error("voiceFailed");
                fixture=appRoot/L"test-output"/L"voice-fixtures"/std::wstring(name);
            }
            voice->Start(to_string(payload.GetNamedString(L"language",L"ru")),fixture);
            voiceView=&v;voiceSession=session;SetTimer(control,7,50,nullptr);
        }else if(voice&&voiceView==&v&&session==voiceSession){if(action==L"stop")voice->Stop();else if(action==L"cancel")voice->Cancel();else throw std::runtime_error("voiceFailed");}
    }
    else if(type==L"window"){
        auto action=payload.GetNamedString(L"action");
        if(action==L"pin"){pinned=payload.GetNamedBoolean(L"pinned",!pinned);mainView.temporary=false;/* Unpinning from inside the widget must not bury the window the user just clicked. */const bool keep=!pinned&&GetForegroundWindow()==mainView.hwnd;ApplyMode(!keep);mainView.sinkOnDeactivate=keep;SaveNativeLater();Broadcast(L"nativeChanged",nativeSettings);}
        else if(action==L"hide"){if(v.quick)FinishQuick(false);else{mainView.temporary=false;ApplyMode();Hide(mainView);ReturnFocus(mainView);}}
        else if(action==L"show")ShowList();
        else if(action==L"recordShortcuts"&&!v.quick)RecordShortcuts(payload.GetNamedBoolean(L"enabled",false)&&GetForegroundWindow()==v.hwnd);
        else if(action==L"quick")Quick();
        else if(action==L"quickDone")FinishQuick();
        else if(action==L"drag"){++dragRequests;ReleaseCapture();PostMessageW(v.hwnd,WM_NCLBUTTONDOWN,HTCAPTION,0);}
        else if(action==L"resize"){int edge=int(payload.GetNamedNumber(L"edge",0));if((!v.quick&&edge>=WMSZ_LEFT&&edge<=WMSZ_BOTTOMRIGHT)||(v.quick&&(edge==WMSZ_LEFT||edge==WMSZ_RIGHT))){ReleaseCapture();PostMessageW(v.hwnd,WM_SYSCOMMAND,SC_SIZE+edge,0);}}
        else if(action==L"theme"){if(v.glass)v.glass->SetDark(payload.GetNamedBoolean(L"dark",false));}
        else if(action==L"diagnostics"&&harness){auto c=v.glass->GetCounters();RECT r{},client{},webBounds{};GetWindowRect(v.hwnd,&r);GetClientRect(v.hwnd,&client);if(v.controller)v.controller->get_Bounds(&webBounds);result.Insert(L"healthy",Bool(v.glass->Healthy()));result.Insert(L"copied",Number(double(c.copied)));result.Insert(L"rendered",Number(double(c.rendered)));result.Insert(L"recoveries",Number(double(c.recoveries)));result.Insert(L"errors",Number(double(c.errors)));result.Insert(L"error",JsonValue::CreateStringValue(to_hstring(v.glass->LastError())));result.Insert(L"captureApi",Text(L"Windows Graphics Capture + HLSL"));result.Insert(L"clientWidth",Number(client.right-client.left));result.Insert(L"clientHeight",Number(client.bottom-client.top));result.Insert(L"webWidth",Number(webBounds.right-webBounds.left));result.Insert(L"webHeight",Number(webBounds.bottom-webBounds.top));result.Insert(L"materialWidth",Number(c.width));result.Insert(L"materialHeight",Number(c.height));DWORD affinity{};GetWindowDisplayAffinity(v.hwnd,&affinity);result.Insert(L"captureFrozen",Bool(v.captureFrozen));result.Insert(L"demoMode",Bool(demoMode));result.Insert(L"displayAffinity",Number(affinity));result.Insert(L"powerSuspends",Number(double(powerSuspends)));result.Insert(L"powerResumes",Number(double(powerResumes)));result.Insert(L"dragRequests",Number(double(dragRequests)));result.Insert(L"quickDismissals",Number(double(quickDismissals)));result.Insert(L"traySingleClicks",Number(double(traySingleClicks)));result.Insert(L"trayDoubleClicks",Number(double(trayDoubleClicks)));result.Insert(L"visible",Bool(v.visible));result.Insert(L"windowVisible",Bool(IsWindowVisible(v.hwnd)));result.Insert(L"mainVisible",Bool(mainView.visible));result.Insert(L"mainWindowVisible",Bool(IsWindowVisible(mainView.hwnd)));result.Insert(L"x",Number(r.left));result.Insert(L"y",Number(r.top));result.Insert(L"width",Number(r.right-r.left));result.Insert(L"height",Number(r.bottom-r.top));result.Insert(L"iconic",Bool(IsIconic(v.hwnd)));result.Insert(L"window",Number(double(reinterpret_cast<UINT_PTR>(v.hwnd))));result.Insert(L"controlWindow",Number(double(reinterpret_cast<UINT_PTR>(control))));result.Insert(L"owner",Number(double(reinterpret_cast<UINT_PTR>(GetWindow(v.hwnd,GW_OWNER)))));result.Insert(L"previous",Number(double(reinterpret_cast<UINT_PTR>(v.previous))));result.Insert(L"foreground",Number(double(reinterpret_cast<UINT_PTR>(GetForegroundWindow()))));}
        else if(action==L"pacingDiagnostics"&&harness){
            const auto c=v.glass->GetCounters();RECT r{};GetWindowRect(v.hwnd,&r);
            DWM_TIMING_INFO timing{sizeof(timing)};const auto timingOk=SUCCEEDED(DwmGetCompositionTimingInfo(nullptr,&timing));
            result.Insert(L"rendered",Number(double(c.rendered)));result.Insert(L"copied",Number(double(c.copied)));
            result.Insert(L"cropX",Number(c.cropX));result.Insert(L"cropY",Number(c.cropY));
            result.Insert(L"windowX",Number(r.left));result.Insert(L"windowY",Number(r.top));
            result.Insert(L"lastSubmitMs",Number(c.lastSubmitMs));result.Insert(L"lastRenderWorkMs",Number(c.lastRenderWorkMs));
            result.Insert(L"displayHz",Number(timingOk&&timing.rateRefresh.uiDenominator?double(timing.rateRefresh.uiNumerator)/timing.rateRefresh.uiDenominator:0));
            result.Insert(L"healthy",Bool(v.glass->Healthy()));result.Insert(L"errors",Number(double(c.errors)));
        }
        // Material readback supports a transparent two-layer harness screenshot.
        else if(action==L"screenshotKeys"&&harness){
            auto keys=screenshotKeys?screenshotKeys->GetCounters():delo::ScreenshotKeys::Counters{};
            result.Insert(L"installed",Bool(keys.installed));result.Insert(L"installError",Number(keys.installError));
            result.Insert(L"requested",Number(double(keys.requested)));result.Insert(L"prepared",Number(double(keys.prepared)));
            result.Insert(L"timeouts",Number(double(keys.timeouts)));result.Insert(L"postFailures",Number(double(keys.postFailures)));
            result.Insert(L"lastWaitMs",Number(keys.lastWaitMs));
            result.Insert(L"lastPrepareStartMs",Number(keys.lastPrepareStartMs));result.Insert(L"lastPrepareWorkMs",Number(keys.lastPrepareWorkMs));result.Insert(L"latePrepared",Number(double(keys.latePrepared)));
            result.Insert(L"mouseInstalled",Bool(keys.mouseInstalled));result.Insert(L"mouseInstallError",Number(keys.mouseInstallError));
            result.Insert(L"trayRequested",Number(double(keys.trayRequested)));result.Insert(L"trayPrepared",Number(double(keys.trayPrepared)));result.Insert(L"skipped",Number(double(keys.skipped)));
            const auto lightshotKey=lightshotTray?lightshotTray->ConfiguredHotkey():0;
            result.Insert(L"lightshotKey",Number(lightshotKey&255));result.Insert(L"lightshotModifiers",Number(lightshotKey>>8));
            result.Insert(L"lightshotRunning",Bool(lightshotTray&&lightshotTray->Running()));result.Insert(L"trayAutomationReady",Bool(lightshotTray&&lightshotTray->AutomationReady()));
            result.Insert(L"lastTrayQueryMs",Number(lightshotTray?lightshotTray->LastQueryMs():0));result.Insert(L"lastTrayQueryMatched",Bool(lightshotTray&&lightshotTray->LastQueryMatched()));
        }
        else if(action==L"materialShot"&&harness){auto target=payload.GetNamedString(L"path",L"");if(target.empty())throw std::runtime_error("materialShot requires a path");v.glass->SaveMaterial(std::wstring(target));result.Insert(L"written",Text(target.c_str()));}
        else if(action==L"osSurfaceDiagnostics"&&harness)result=OsSurfaceDiagnostics();
        else if(action==L"storeDelay"&&harness)storeDelayMs=int(payload.GetNamedNumber(L"ms",0));
        // The asking window's draft: `text` stores it (in order, on the write thread), without `text` it is read back.
        else if(action==L"draft"){
            auto& draft=v.quick?quickDraftText:draftText;const auto path=dataRoot/(v.quick?L"quick-draft.json":L"draft.json");
            if(payload.HasKey(L"text")){
                auto value=payload.GetNamedString(L"text");if(value.size()>20000)throw std::runtime_error("Draft is too long");
                draft=value.c_str();JsonObject saved;saved.Insert(L"text",JsonValue::CreateStringValue(value));
                auto bytes=to_string(saved.Stringify());
                if(storeWorker)storeWorker->Post([bytes,path]{try{delo::AtomicWrite(path,bytes);}catch(...){}});else delo::AtomicWrite(path,bytes);
            }else result.Insert(L"text",JsonValue::CreateStringValue(draft));
        }
        else if(action==L"fakeCaptureIntro"&&harness)fakeCaptureIntro=payload.GetNamedBoolean(L"on",false);
        // First-run explanation before Windows' own border prompt. `needed` asks whether to show it; `accept`
        // records that it was read and starts the request; `later` leaves everything as it is for the next start.
        else if(action==L"captureIntro"){
            const bool undecided=delo::borderlessAccess.load()==0&&!nativeSettings.GetNamedBoolean(L"captureIntroSeen",false);
            if(payload.GetNamedBoolean(L"accept",false)){nativeSettings.Insert(L"captureIntroSeen",Bool(true));SaveNativeLater();delo::RequestBorderlessCapture();}
            else if(!payload.GetNamedBoolean(L"later",false))result.Insert(L"needed",Bool(harness?fakeCaptureIntro.load():(storeDistribution&&undecided)));
        }
        else if(action==L"demo"&&harness)SetDemoMode(payload.GetNamedBoolean(L"enabled",!demoMode));
        else if(action==L"freezeForScreenshot"&&harness)BeginScreenshot();
        else if(action==L"finishScreenshot"&&harness)FinishScreenshot();
        else if(action==L"startupState"){RefreshPackageStartup();result=nativeSettings;}
        else if(action==L"autostart"){RefreshPackageStartup();auto old=nativeSettings.GetNamedBoolean(L"autostart",false);auto enabled=payload.GetNamedBoolean(L"enabled");SetAutostart(enabled);nativeSettings.Insert(L"autostart",Bool(enabled));try{SaveNative();}catch(...){nativeSettings.Insert(L"autostart",Bool(old));try{SetAutostart(old);}catch(...){throw std::runtime_error("nativeRollbackError");}throw;}Broadcast(L"nativeChanged",nativeSettings);}
        else if(action==L"hotkeys"){auto old=nativeSettings.GetNamedObject(L"hotkeys");auto keys=payload.HasKey(L"hotkeys")?payload.GetNamedObject(L"hotkeys"):payload;try{RegisterKeys(keys.GetNamedString(L"list").c_str(),keys.GetNamedString(L"quick").c_str());}catch(...){try{RegisterKeys(old.GetNamedString(L"list").c_str(),old.GetNamedString(L"quick").c_str());}catch(...){}throw;}JsonObject saved;saved.Insert(L"list",keys.GetNamedValue(L"list"));saved.Insert(L"quick",keys.GetNamedValue(L"quick"));nativeSettings.Insert(L"hotkeys",saved);if(nativeSettings.HasKey(L"hotkeyError"))nativeSettings.Remove(L"hotkeyError");try{SaveNative();}catch(...){nativeSettings.Insert(L"hotkeys",old);try{RegisterKeys(old.GetNamedString(L"list").c_str(),old.GetNamedString(L"quick").c_str());}catch(...){throw std::runtime_error("nativeRollbackError");}throw;}Broadcast(L"nativeChanged",nativeSettings);}
        // F05: the timer shortcut is set on its own; it may be empty (off) and may not repeat the other two.
        else if(action==L"timerHotkey"){
            std::wstring key(payload.GetNamedString(L"key",L"").c_str());auto old=timerKey;
            if(!key.empty()){auto k=ParseHotkey(key);auto keys=nativeSettings.GetNamedObject(L"hotkeys");for(auto name:{L"list",L"quick"}){auto other=ParseHotkey(keys.GetNamedString(name).c_str());if(other.key==k.key&&other.modifiers==k.modifiers)throw std::runtime_error("Hotkeys must be different");}}
            try{RegisterTimerKey(key);}catch(...){try{RegisterTimerKey(old);}catch(...){}throw;}
            timerKey=key;nativeSettings.Insert(L"timerKey",Text(key));if(nativeSettings.HasKey(L"timerKeyError"))nativeSettings.Remove(L"timerKeyError");
            try{SaveNative();}catch(...){timerKey=old;nativeSettings.Insert(L"timerKey",Text(old));try{RegisterTimerKey(old);}catch(...){}throw;}
            Broadcast(L"nativeChanged",nativeSettings);
        }
        // T07: a Windows notification from the tray icon; a click on it opens the list.
        else if(action==L"notify"){
            NOTIFYICONDATAW n{sizeof(n)};n.hWnd=control;n.uID=1;n.uFlags=NIF_INFO;n.dwInfoFlags=NIIF_INFO|NIIF_RESPECT_QUIET_TIME;
            wcsncpy_s(n.szInfoTitle,payload.GetNamedString(L"title",L"myDelo").c_str(),_TRUNCATE);wcsncpy_s(n.szInfo,payload.GetNamedString(L"body",L"").c_str(),_TRUNCATE);
            Log("notify",to_string(payload.GetNamedString(L"title",L"")));
            if(!Shell_NotifyIconW(NIM_MODIFY,&n))throw std::runtime_error("Notification failed");
            ++notificationAccepted;
        }
        // N13: off by default. On, at most one request a day; otherwise the last answer is returned.
        else if(action==L"openRelease")OpenReleasePage();
        else if(action==L"installUpdate"){OpenReleasePage();result=DownloadState();}
        else if(action==L"updateState")result=DownloadState();
        else if(action==L"privacy"){auto policy=appRoot/L"privacy.html";ShellExecuteW(nullptr,L"open",policy.c_str(),nullptr,nullptr,SW_SHOWNORMAL);}
        else if(action==L"updates"){
            if(storeDistribution){result.Insert(L"storeManaged",Bool(true));}
            else if(!payload.GetNamedBoolean(L"enabled",false)){for(auto key:{L"updateLatest",L"updateUrl"})if(nativeSettings.HasKey(key))nativeSettings.Remove(key);SaveNativeLater();result=DownloadState();}
            else if(WallMs()-nativeSettings.GetNamedNumber(L"updateCheckedAt",0)<UpdateIntervalMs)result=UpdateResult(true);
            else{
                auto* job=new UpdateJob{};job->v=&v;job->id=id;
                QueueUpdateCheck(job);
                return;
            }
        }
        // F03: time since the last keyboard or mouse input anywhere in the session. The page polls it
        // while a timer runs; both counters are 32-bit milliseconds, so the difference wraps correctly.
        else if(action==L"idle"){LASTINPUTINFO input{sizeof(input)};if(!GetLastInputInfo(&input))throw std::runtime_error("GetLastInputInfo failed");result.Insert(L"idleMs",Number(double(DWORD(GetTickCount()-input.dwTime))));}
        else if(action==L"sound"){MessageBeep(payload.GetNamedString(L"kind",L"complete")==L"complete"?MB_OK:MB_ICONEXCLAMATION);}
        else if(action==L"exit")RequestExit();
        else if(action==L"exitReady"){if(exiting)PostQuitMessage(0);}
        else if(action==L"cancelExit"){exiting=false;KillTimer(control,4);ResumeCancelledUpdate();Focus(mainView);}
        else throw std::runtime_error("Unknown window action");
    }else throw std::runtime_error("Unknown bridge command");Reply(v,id,true,result);
}catch(hresult_error const& e){Reply(v,id,false,{},to_string(e.message()));}catch(std::exception const& e){Reply(v,id,false,{},e.what());}}

void CreateWebView(View& v){
    check_hresult(environment->CreateCoreWebView2Controller(v.hwnd,Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>([&v](HRESULT hr,ICoreWebView2Controller* controller)->HRESULT{
        try{check_hresult(hr);v.controller.copy_from(controller);check_hresult(controller->get_CoreWebView2(v.web.put()));
            auto controller2=v.controller.as<ICoreWebView2Controller2>();check_hresult(controller2->put_DefaultBackgroundColor({0,0,0,0}));
            com_ptr<ICoreWebView2Settings> settings;v.web->get_Settings(settings.put());settings->put_AreDefaultContextMenusEnabled(FALSE);settings->put_AreDevToolsEnabled(harness);settings->put_IsStatusBarEnabled(FALSE);settings->put_IsZoomControlEnabled(FALSE);if(auto accelerators=settings.try_as<ICoreWebView2Settings3>())accelerators->put_AreBrowserAcceleratorKeysEnabled(FALSE);/* A06: Ctrl+F reaches the page instead of the built-in find bar. */
            auto web3=v.web.as<ICoreWebView2_3>();check_hresult(web3->SetVirtualHostNameToFolderMapping(L"delo.local",appRoot.c_str(),COREWEBVIEW2_HOST_RESOURCE_ACCESS_KIND_DENY));
            EventRegistrationToken token{};
            v.web->add_NavigationStarting(Callback<ICoreWebView2NavigationStartingEventHandler>([](ICoreWebView2*,ICoreWebView2NavigationStartingEventArgs* args)->HRESULT{LPWSTR uri{};args->get_Uri(&uri);std::wstring url(uri?uri:L"");CoTaskMemFree(uri);if(url.rfind(L"https://delo.local/",0)!=0)args->put_Cancel(TRUE);return S_OK;}).Get(),&token);
            v.web->add_NewWindowRequested(Callback<ICoreWebView2NewWindowRequestedEventHandler>([](ICoreWebView2*,ICoreWebView2NewWindowRequestedEventArgs* args)->HRESULT{args->put_Handled(TRUE);return S_OK;}).Get(),&token);
            v.web->add_PermissionRequested(Callback<ICoreWebView2PermissionRequestedEventHandler>([](ICoreWebView2*,ICoreWebView2PermissionRequestedEventArgs* args)->HRESULT{args->put_State(COREWEBVIEW2_PERMISSION_STATE_DENY);return S_OK;}).Get(),&token);
            v.web->add_WebMessageReceived(Callback<ICoreWebView2WebMessageReceivedEventHandler>([&v](ICoreWebView2*,ICoreWebView2WebMessageReceivedEventArgs* args)->HRESULT{LPWSTR source{},json{};args->get_Source(&source);std::wstring origin(source?source:L"");CoTaskMemFree(source);if(origin.rfind(L"https://delo.local/",0)!=0)return S_OK;args->get_WebMessageAsJson(&json);std::wstring request(json?json:L"{}");CoTaskMemFree(json);Handle(v,request);return S_OK;}).Get(),&token);
            v.web->add_NavigationCompleted(Callback<ICoreWebView2NavigationCompletedEventHandler>([&v](ICoreWebView2*,ICoreWebView2NavigationCompletedEventArgs* args)->HRESULT{BOOL success{};args->get_IsSuccess(&success);Log(v.quick?"quick_loaded":"main_loaded",success?"true":"false");if(v.quick&&!v.visible)v.controller->put_IsVisible(FALSE);return S_OK;}).Get(),&token);
            v.web->add_ProcessFailed(Callback<ICoreWebView2ProcessFailedEventHandler>([&v](ICoreWebView2*,ICoreWebView2ProcessFailedEventArgs*)->HRESULT{Log("web_process_failed",v.quick?"quick":"main");v.web->Reload();return S_OK;}).Get(),&token);
            Layout(v);check_hresult(v.web->Navigate(v.quick?L"https://delo.local/ui/index.html?view=quick":L"https://delo.local/ui/index.html"));
        }catch(hresult_error const& e){Log("webview_error",to_string(e.message()));MessageBoxW(v.hwnd,e.message().c_str(),L"myDelo — WebView2",MB_ICONERROR);}return S_OK;
    }).Get()));
}
LRESULT CALLBACK WindowProc(HWND hwnd,UINT message,WPARAM w,LPARAM l){
    auto* v=reinterpret_cast<View*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(message==WM_NCCREATE){v=static_cast<View*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(v));if(v)v->hwnd=hwnd;}
    if(message==WM_ERASEBKGND)return 1;
    if(message==WM_PAINT){PAINTSTRUCT p{};auto dc=BeginPaint(hwnd,&p);if(v&&(!v->glass||!v->glass->Healthy())){RECT r{};GetClientRect(hwnd,&r);auto brush=CreateSolidBrush(RGB(235,240,245));FillRect(dc,&r,brush);DeleteObject(brush);}EndPaint(hwnd,&p);return 0;}
    if(v){
        // WS_THICKFRAME leaves a 6-7px non-client band the app never draws into, and DWM
        // paints it as a square frame around the rounded glass. Claiming the whole window
        // as client area removes the band; sizing and the bottom-right grip below are
        // unaffected because both work off the client rect.
        if(message==WM_NCCALCSIZE&&w==TRUE)return 0;
        // The outer render loop cannot run inside Windows' modal move/size loop.
        // New WGC frames and geometry changes drive rendering. The slow timer only
        // retries a failed renderer while the normal outer loop is blocked.
        if(message==WM_ENTERSIZEMOVE){v->gesture=true;{RECT start{};GetWindowRect(hwnd,&start);v->gestureSize={start.right-start.left,start.bottom-start.top};}SetTimer(hwnd,1,250,nullptr);return 0;}
        if(message==WM_TIMER&&w==1){if(v->gesture&&v->glass&&!v->captureFrozen&&!v->glass->Healthy())v->glass->Tick();return 0;}
        // WM_MOVE/WM_SIZE already submit the freshest crop while Windows owns the
        // interactive loop. Processing an additional capture callback between two
        // geometry messages can block on the GPU detector and leave the material dead
        // at its old size. Keep capture callbacks for idle rendering only.
        if(message==delo::GlassFrameReadyMessage){if(v->visible&&v->glass&&!v->captureFrozen&&!v->gesture)v->glass->Tick();return 0;}
        // Keep WebView bounds, the Composition visual and HWND clipping region in sync
        // during the gesture, including before the pointer is released.
        if(message==WM_SIZE||message==WM_MOVE){
            if(v->controller)v->controller->NotifyParentWindowPositionChanged();
            if(message==WM_SIZE)Layout(*v);
            else if(v->gesture&&v->glass&&!v->captureFrozen)v->glass->Tick();
            return 0;
        }
        // The suggested rectangle is computed from the window's own DPI, which can be stale; the
        // window is resized from the scale it was actually laid out for instead.
        if(message==WM_DPICHANGED){SyncDpi(*v,"dpichanged");return 0;}
        if(message==WM_ACTIVATE&&LOWORD(w)==WA_INACTIVE){
            if(!v->quick){RecordShortcuts(false);if(!pinned&&(v->temporary||v->sinkOnDeactivate)&&v->visible&&!v->gesture&&!v->captureFrozen){v->temporary=false;ApplyMode();}}
            else if(v->visible&&!v->gesture&&!v->captureFrozen){DismissQuick();return 0;}
        }
        if(message==WM_GETMINMAXINFO){auto info=reinterpret_cast<MINMAXINFO*>(l);auto dpi=delo::MonitorDpi(hwnd);if(v->quick){auto height=MulDiv(QuickHeightDip,dpi,96);info->ptMinTrackSize={MulDiv(296,dpi,96),height};info->ptMaxTrackSize.y=height;}else info->ptMinTrackSize={MulDiv(320,dpi,96),MulDiv(360,dpi,96)};return 0;}
        if(message==WM_EXITSIZEMOVE){KillTimer(hwnd,1);v->gesture=false;ClampWindow(*v);/* Only a resize changes the chosen size; moving a window that a scale change had to clamp keeps it. */{RECT chosen{};GetWindowRect(hwnd,&chosen);if(chosen.right-chosen.left!=v->gestureSize.cx||chosen.bottom-chosen.top!=v->gestureSize.cy){const auto dpi=v->dpi?v->dpi:delo::MonitorDpi(hwnd);v->dipWidth=(chosen.right-chosen.left)*96.0/dpi;v->dipHeight=(chosen.bottom-chosen.top)*96.0/dpi;}}RememberBounds(*v);Reposition(*v);return 0;}
        if(message==WM_CLOSE){if(v->quick)FinishQuick();else Hide(*v);return 0;}
        // With the non-client band gone, map sizing edges inside the client rect. Quick
        // capture has a fixed compact height, so its entire left/right edges resize only
        // horizontally, including the corners.
        if(message==WM_NCHITTEST){auto hit=DefWindowProcW(hwnd,message,w,l);if(hit==HTCLIENT){POINT p{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&p);RECT r{};GetClientRect(hwnd,&r);auto dpi=delo::MonitorDpi(hwnd);int edge=MulDiv(v->quick?4:10,dpi,96),corner=MulDiv(24,dpi,96);bool left=p.x<edge,right=p.x>=r.right-edge;if(v->quick){if(left)return HTLEFT;if(right)return HTRIGHT;return hit;}bool top=p.y<edge,bottom=p.y>=r.bottom-edge,cornerLeft=p.x<corner,cornerRight=p.x>=r.right-corner,cornerTop=p.y<corner,cornerBottom=p.y>=r.bottom-corner;if(cornerLeft&&cornerTop)return HTTOPLEFT;if(cornerRight&&cornerTop)return HTTOPRIGHT;if(cornerLeft&&cornerBottom)return HTBOTTOMLEFT;if(cornerRight&&cornerBottom)return HTBOTTOMRIGHT;if(left)return HTLEFT;if(right)return HTRIGHT;if(top)return HTTOP;if(bottom)return HTBOTTOM;}return hit;}
        if(message==WM_DESTROY){v->glass.reset();if(v->controller)v->controller->Close();v->controller=nullptr;v->web=nullptr;v->hwnd=nullptr;return 0;}
    }
    if(hwnd==control){
        if(message==WM_TIMER&&w==7){
            if(voice){
                // Snapshot completion before draining to avoid losing a terminal update.
                bool finished=!voice->Busy();
                for(auto const& update:voice->Take())if(voiceView){JsonObject p;p.Insert(L"session",Text(voiceSession.c_str()));p.Insert(L"state",Text(to_hstring(update.state).c_str()));p.Insert(L"text",Text(to_hstring(update.text).c_str()));p.Insert(L"error",Text(to_hstring(update.error).c_str()));Event(*voiceView,L"voiceState",p);}
                if(finished){KillTimer(control,7);voiceView=nullptr;voiceSession=L"";}
            }return 0;
        }
        if((message==WM_POWERBROADCAST&&w==PBT_APMSUSPEND)||(message==WM_WTSSESSION_CHANGE&&w==WTS_SESSION_LOCK)||message==WM_QUERYENDSESSION)CancelVoice();
        if(message==delo::ScreenshotKeys::PrepareMessage){
            if(!screenshotKeys)return 0;
            if(!w){Log("screenshot_keys_timeout",std::to_string(screenshotKeys->GetCounters().timeouts));return 0;}
            if(!screenshotKeys->Pending(w))return 0;
            if(l==delo::LightshotTray::QueryPoint){
                if(lightshotTray)lightshotTray->Query(w,screenshotKeys->MousePoint(),screenshotKeys->Deadline());
                else screenshotKeys->Complete(w,false);
                return 0;
            }
            if(l==delo::LightshotTray::PointDoesNotMatch){screenshotKeys->Complete(w,false);return 0;}
            // A UIA result may arrive after the hook's deadline; Pending above
            // rejects that result before it can freeze the renderer or touch affinity.
            try{const auto start=GetTickCount64();screenshotKeys->RecordPrepareStarted();BeginScreenshot();screenshotKeys->RecordPrepareFinished(w,start);screenshotKeys->Complete(w);}
            catch(hresult_error const& e){Log("screenshot_keys_prepare_error",to_string(e.message()));}
            catch(std::exception const& e){Log("screenshot_keys_prepare_error",e.what());}
            return 0;
        }
        if(message==taskbarCreated){Tray();if(mainView.hwnd)ApplyMode();return 0;}
        if(message==ShowMessage){ShowList();return 0;}
        if(message==WM_HOTKEY){if(w==1)ShowList();else if(w==2)Quick();else if(w==3)Event(mainView,L"timerToggle");return 0;}
        if(message==UpdateDone){FinishUpdate(reinterpret_cast<UpdateJob*>(l));return 0;}
        if(message==DownloadProgress){if(updatePhase==L"downloading")SetDownloadState(L"downloading",int(w));return 0;}
        if(message==DownloadDone){FinishDownload(reinterpret_cast<DownloadJob*>(l));return 0;}
        if(message==InstallerDone){if(updatePhase==L"installing"){Log("update_installer_exit",std::to_string(w));SetDownloadState(L"error");}return 0;}
        if(message==WM_SETTINGCHANGE){SyncDpi(mainView,"settingchange");SyncDpi(quickView,"settingchange");}
        if(message==WM_DISPLAYCHANGE){SyncDpi(mainView,"displaychange");SyncDpi(quickView,"displaychange");if(mainView.hwnd)ClampWindow(mainView);if(quickView.hwnd)ClampWindow(quickView);if(mainView.glass)mainView.glass->Rebuild();if(quickView.glass)quickView.glass->Rebuild();return 0;}
        if(message==WM_POWERBROADCAST||message==WM_WTSSESSION_CHANGE){
            const bool suspend=(message==WM_POWERBROADCAST&&w==PBT_APMSUSPEND)||(message==WM_WTSSESSION_CHANGE&&w==WTS_SESSION_LOCK);
            const bool resume=(message==WM_POWERBROADCAST&&w==PBT_APMRESUMEAUTOMATIC)||(message==WM_WTSSESSION_CHANGE&&w==WTS_SESSION_UNLOCK);
            if(suspend||resume){
                const auto cause=message==WM_POWERBROADCAST?delo::CaptureSuspension::Cause::System:delo::CaptureSuspension::Cause::Session;
                const auto transition=captureSuspension.Update(cause,suspend);
                if(suspend){++powerSuspends;Log("power_suspend",message==WM_POWERBROADCAST?"system":"session");}
                else{++powerResumes;Log("power_resume",message==WM_POWERBROADCAST?"system":"session");}
                SyncCaptureSuspension();
                if(transition==delo::CaptureSuspension::Transition::Suspend)Broadcast(L"suspend");
                else if(transition==delo::CaptureSuspension::Transition::Resume)Broadcast(L"resume");
            }
            return TRUE;
        }
        if(message==WM_QUERYENDSESSION){Broadcast(L"suspend");return TRUE;}
        if(message==WM_ENDSESSION&&w){PostQuitMessage(0);return 0;}
        // A new press always starts a new gesture: a double click whose final button-up was
        // released away from the icon must not swallow the next genuine click.
        if(message==TrayMessage){if(l==NIN_BALLOONSHOW)++notificationShown;if(l==NIN_BALLOONUSERCLICK){++notificationClicked;ShowList();return 0;}if(l==WM_LBUTTONDOWN)ignoreTrayButtonUp=false;else if(l==WM_LBUTTONDBLCLK){ignoreTrayButtonUp=true;++trayDoubleClicks;}else if(l==WM_LBUTTONUP){if(ignoreTrayButtonUp)ignoreTrayButtonUp=false;else{++traySingleClicks;Quick();}}if(l==WM_RBUTTONUP||l==WM_CONTEXTMENU){auto language=store&&store->State()?store->State().GetNamedObject(L"settings",JsonObject{}).GetNamedString(L"language",L"ru"):hstring(L"ru");auto menu=BuildTrayMenu(language.c_str());POINT p{};GetCursorPos(&p);SetForegroundWindow(control);auto cmd=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_RIGHTBUTTON,p.x,p.y,0,control,nullptr);DestroyMenu(menu);if(cmd==6)OpenReleasePage();if(cmd==1)ShowList();if(cmd==2)Quick();if(cmd==3)RequestExit();if(cmd==5){try{SetDemoMode(!demoMode);}catch(hresult_error const& e){Log("demo_error",to_string(e.message()));MessageBoxW(mainView.hwnd,e.message().c_str(),L"myDelo",MB_ICONERROR);}}if(cmd==4){try{BeginScreenshot();}catch(hresult_error const& e){Log("screenshot_error",to_string(e.message()));MessageBoxW(mainView.hwnd,e.message().c_str(),L"myDelo",MB_ICONERROR);}}}return 0;}
        if(message==StoreDone){FinishStore(reinterpret_cast<StoreJob*>(l));return 0;}
        // The installer asks a running Delo to leave the ordinary way: the pages pause their timers and
        // save, and the app quits only after that save is acknowledged. The reply tells the installer
        // the request was understood, so it waits for the exit instead of forcing a session end.
        if(RequestExitMessage&&message==RequestExitMessage){RequestExit();return RequestExitAccepted;}
        if(message==NativeSaveFailed){std::unique_ptr<std::string> text(reinterpret_cast<std::string*>(l));Log("window_save_error",*text);return 0;}
        if(message==WM_TIMER&&w==4){KillTimer(control,4);exiting=false;ResumeCancelledUpdate();Focus(mainView);Event(mainView,L"exitFailed");Log("exit_cancelled","No save acknowledgement");return 0;}
        if(message==WM_TIMER&&w==5){try{FinishScreenshot();}catch(hresult_error const& e){Log("screenshot_restore_error",to_string(e.message()));SetTimer(control,5,1000,nullptr);}return 0;}
    }
    return DefWindowProcW(hwnd,message,w,l);
}
void CreateWindowFor(View& v){int x=100,y=120;auto key=v.quick?L"quickPosition":L"bounds";JsonObject saved{nullptr};if(nativeSettings.HasKey(key)){saved=nativeSettings.GetNamedObject(key);x=int(saved.GetNamedNumber(L"x",x));y=int(saved.GetNamedNumber(L"y",y));}
    // Sizes follow the monitor the window opens on. Bounds saved at another scale keep their size in
    // DIPs; bounds saved before the scale was recorded are taken as they are.
    const int dpi=int(delo::PointDpi(POINT{x,y}));int width=MulDiv(v.quick?414:420,dpi,96),height=MulDiv(v.quick?QuickHeightDip:620,dpi,96);if(saved){auto b=saved;const int savedDpi=int(b.GetNamedNumber(L"dpi",dpi));width=std::clamp(MulDiv(int(b.GetNamedNumber(L"width",width)),dpi,savedDpi),MulDiv(v.quick?296:320,dpi,96),2400*dpi/96);if(v.quick){auto savedHeight=int(b.GetNamedNumber(L"height",height));if(savedHeight!=height){y+=(savedHeight-height)/2;b.Insert(L"y",Number(y));b.Insert(L"height",Number(height));nativeSettings.Insert(key,b);try{SaveNative();}catch(std::exception const& e){Log("quick_height_save_error",e.what());}}}else height=std::clamp(MulDiv(int(b.GetNamedNumber(L"height",height)),dpi,savedDpi),MulDiv(360,dpi,96),2400*dpi/96);/* The size the user chose, when known, wins over bounds a scale change had to clamp. */if(b.HasKey(L"dipWidth")){width=std::clamp(int(b.GetNamedNumber(L"dipWidth")*dpi/96+0.5),MulDiv(v.quick?296:320,dpi,96),2400*dpi/96);if(!v.quick)height=std::clamp(int(b.GetNamedNumber(L"dipHeight")*dpi/96+0.5),MulDiv(360,dpi,96),2400*dpi/96);}}
    auto style=DWORD(WS_POPUP|WS_THICKFRAME);auto hwnd=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOREDIRECTIONBITMAP,ClassName,v.quick?L"myDelo Quick":L"myDelo",style,x,y,width,height,nullptr,nullptr,appInstance,&v);if(!hwnd)throw hresult_error(HRESULT_FROM_WIN32(GetLastError()));v.dpi=delo::MonitorDpi(hwnd);if(saved&&saved.HasKey(L"dipWidth")){v.dipWidth=saved.GetNamedNumber(L"dipWidth");v.dipHeight=saved.GetNamedNumber(L"dipHeight");}else{v.dipWidth=width*96.0/v.dpi;v.dipHeight=height*96.0/v.dpi;}
    // Windows 11 still strokes a 1px border outside the client area; DWMWA_COLOR_NONE
    // drops it so nothing squares off the rounded corners.
    {COLORREF borderNone=DWMWA_COLOR_NONE;DwmSetWindowAttribute(hwnd,DWMWA_BORDER_COLOR,&borderNone,sizeof(borderNone));}
    ClampWindow(v);v.glass=std::make_unique<delo::GlassRenderer>(hwnd,appRoot/L"Glass.hlsl");v.glass->Suspend(captureSuspension.RendererBlocked());if(demoMode)SetWindowDisplayAffinity(hwnd,WDA_NONE);if(v.quick){v.visible=false;SetWindowPos(hwnd,HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);}else{ApplyMode();ShowWindow(hwnd,SW_SHOWNOACTIVATE);}if(environment)CreateWebView(v);
}
int WINAPI wWinMain(HINSTANCE module,HINSTANCE,PWSTR args,int){appInstance=module;try{
    init_apartment(apartment_type::single_threaded);SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    wchar_t path[32768]{};GetModuleFileNameW(nullptr,path,32768);appRoot=fs::path(path).parent_path();harness=wcsstr(args,L"--harness")!=nullptr;storeDistribution=delo::HasPackageIdentity();
    PWSTR local{};check_hresult(SHGetKnownFolderPath(FOLDERID_LocalAppData,0,nullptr,&local));dataRoot=fs::path(local)/L"Delo";CoTaskMemFree(local);if(storeDistribution)dataRoot=fs::path(winrt::Windows::Storage::ApplicationData::Current().LocalFolder().Path().c_str());if(harness){dataRoot=storeDistribution?dataRoot/L"test-output":appRoot/L"test-output";auto named=wcsstr(args,L"--harness=");if(named){std::wstring name(named+10);// The rest of the command line is not the name: shells routinely leave a trailing space, and another argument may follow. Take the token and nothing else, otherwise a stray space refuses the launch with only "Invalid harness session name" to show for it.
        if(auto end=name.find_first_of(L" \t\"");end!=std::wstring::npos)name.erase(end);
        if(name.empty()||name.size()>64||name.find_first_not_of(L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_")!=std::wstring::npos)throw std::runtime_error("Invalid harness session name");dataRoot/=L"sessions";dataRoot/=name;}}fs::create_directories(dataRoot);trace.Open(dataRoot/L"native.jsonl");storeWorker=std::make_unique<delo::Worker>();
    auto mutexName=harness?L"Local\\Delo.Widget.Harness":L"Local\\Delo.Widget";winrt::handle mutex{CreateMutexW(nullptr,FALSE,mutexName)};if(GetLastError()==ERROR_ALREADY_EXISTS){auto other=FindWindowW(ClassName,harness?L"Delo.Harness.Control":L"Delo.Control");if(other)PostMessageW(other,ShowMessage,0,0);return 0;}
    if(!harness){std::error_code ignored;fs::remove_all(dataRoot/L"voice-temp",ignored);}
    // The draft of an earlier run comes back in the entry field; a damaged file just means no draft.
    for(auto [name,draft]:{std::pair{L"draft.json",&draftText},std::pair{L"quick-draft.json",&quickDraftText}})if(fs::exists(dataRoot/name)){try{*draft=JsonObject::Parse(to_hstring(delo::ReadBytes(dataRoot/name))).GetNamedString(L"text",L"").c_str();}catch(...){Log("draft_load_error",to_string(name));}}
    if(fs::exists(dataRoot/L"window.json")){try{nativeSettings=JsonObject::Parse(to_hstring(delo::ReadBytes(dataRoot/L"window.json")));}catch(...){Log("settings_error","Using defaults; original preserved");}}
    nativeSettings.Insert(L"storeManagedUpdates",Bool(storeDistribution));RefreshPackageStartup();
    pinned=nativeSettings.GetNamedBoolean(L"pinned",false);nativeSettings.Insert(L"pinned",Bool(pinned));if(!nativeSettings.HasKey(L"autostart"))nativeSettings.Insert(L"autostart",Bool(false));if(!nativeSettings.HasKey(L"hotkeys")){JsonObject keys;keys.Insert(L"list",Text(L"Ctrl+Alt+Space"));keys.Insert(L"quick",Text(L"Ctrl+Alt+N"));nativeSettings.Insert(L"hotkeys",keys);}
    if(!nativeSettings.GetNamedBoolean(L"quickFrameReduced",false)){if(nativeSettings.HasKey(L"quickPosition")){auto b=nativeSettings.GetNamedObject(L"quickPosition");if(b.HasKey(L"width")&&b.HasKey(L"height")){auto oldWidth=int(b.GetNamedNumber(L"width")),oldHeight=int(b.GetNamedNumber(L"height"));auto width=std::max(1,MulDiv(oldWidth,985,1000)),height=std::max(1,MulDiv(oldHeight,985,1000));b.Insert(L"x",Number(b.GetNamedNumber(L"x",100)+(oldWidth-width)/2));b.Insert(L"y",Number(b.GetNamedNumber(L"y",120)+(oldHeight-height)/2));b.Insert(L"width",Number(width));b.Insert(L"height",Number(height));nativeSettings.Insert(L"quickPosition",b);}}nativeSettings.Insert(L"quickFrameReduced",Bool(true));try{SaveNative();}catch(std::exception const& e){Log("quick_frame_save_error",e.what());}}
    store=std::make_unique<delo::Store>(dataRoot/L"tasks.json");try{store->Load();}catch(...){storageError="dataCorrupt: Local data is damaged. Restore the backup; original data will be retained.";Log("storage_error",storageError);}
    WNDCLASSW wc{};wc.lpfnWndProc=WindowProc;wc.hInstance=appInstance;wc.lpszClassName=ClassName;wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.hIcon=AppIcon();RegisterClassW(&wc);control=CreateWindowExW(WS_EX_TOOLWINDOW,ClassName,harness?L"Delo.Harness.Control":L"Delo.Control",WS_POPUP,0,0,0,0,nullptr,nullptr,appInstance,nullptr);if(!control)throw hresult_error(E_FAIL);
    taskbarCreated=RegisterWindowMessageW(L"TaskbarCreated");Tray();powerNotify=RegisterSuspendResumeNotification(control,DEVICE_NOTIFY_WINDOW_HANDLE);WTSRegisterSessionNotification(control,NOTIFY_FOR_THIS_SESSION);
    try{
        auto keys=nativeSettings.GetNamedObject(L"hotkeys");
        RegisterKeys(keys.GetNamedString(L"list").c_str(),keys.GetNamedString(L"quick").c_str());
        // A message from an earlier launch outlives the problem it described: the
        // combination validates now, so the banner must not come back next time.
        if(nativeSettings.HasKey(L"hotkeyError")){nativeSettings.Remove(L"hotkeyError");
            try{SaveNative();}catch(std::exception const& save){Log("hotkey_clear_save_error",save.what());}}
    }
    catch(std::exception const& e){
        // A stored combination that stops validating must not leave the widget with
        // no way back: once it is hidden to the tray the hotkeys are how it returns.
        // Fall back to the defaults, persist them so settings show what is live, and
        // keep the message so the change is explained instead of silent.
        try{
            RegisterKeys(L"Ctrl+Alt+Space",L"Ctrl+Alt+N");
            JsonObject fallback;fallback.Insert(L"list",Text(L"Ctrl+Alt+Space"));fallback.Insert(L"quick",Text(L"Ctrl+Alt+N"));
            nativeSettings.Insert(L"hotkeys",fallback);
            // A message left over from a previous launch would otherwise be written
            // back out with the repaired keys and keep the banner coming forever.
            if(nativeSettings.HasKey(L"hotkeyError"))nativeSettings.Remove(L"hotkeyError");
            try{SaveNative();}catch(std::exception const& save){Log("hotkey_fallback_save_error",save.what());}
            Log("hotkey_fallback","Ctrl+Alt+Space / Ctrl+Alt+N");
        }catch(std::exception const& second){Log("hotkey_fallback_failed",second.what());}
        // The message belongs to this launch only. Persisting it made the banner reappear
        // on every start even though the fallback had already produced working shortcuts,
        // so it is set after the file is written and never saved.
        nativeSettings.Insert(L"hotkeyError",JsonValue::CreateStringValue(to_hstring(e.what())));
    }
    // F05: a timer shortcut that no longer registers is only switched off for this launch; the
    // setting keeps it, and the settings sheet shows why it is not active.
    // Packaged builds ask once for borderless capture (no yellow border; see StoreDistribution.h). Windows may
    // already know the answer. If not, the widget first explains why it reads the screen behind it, then asks.
    if(storeDistribution){std::wstring detail;if(const int known=delo::BorderlessAnswer(detail))delo::borderlessAccess=known;else if(nativeSettings.GetNamedBoolean(L"captureIntroSeen",false))delo::RequestBorderlessCapture();Log("borderless_status",to_string(detail));}
    timerKey=NativeText(L"timerKey");try{RegisterTimerKey(timerKey);}catch(std::exception const& e){Log("timer_hotkey_error",e.what());nativeSettings.Insert(L"timerKeyError",JsonValue::CreateStringValue(to_hstring(e.what())));}
    quickView.quick=true;CreateWindowFor(mainView);CreateWindowFor(quickView);
    try{lightshotTray=std::make_unique<delo::LightshotTray>(control,delo::ScreenshotKeys::PrepareMessage);}
    catch(std::exception const& e){Log("lightshot_tray_init_error",e.what());}
    try{screenshotKeys=std::make_unique<delo::ScreenshotKeys>(control,lightshotTray.get());auto keys=screenshotKeys->GetCounters();if(!keys.installed)Log("screenshot_keys_install_error",std::to_string(keys.installError));if(lightshotTray&&!keys.mouseInstalled)Log("screenshot_mouse_install_error",std::to_string(keys.mouseInstallError));}
    catch(std::exception const& e){Log("screenshot_keys_install_error",e.what());}
    // Harness sessions open DevTools for the tests. The arguments go through the environment options:
    // the WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS variable is ignored on some machines (Windows Sandbox).
    Microsoft::WRL::ComPtr<CoreWebView2EnvironmentOptions> options;
    if(harness){options=Microsoft::WRL::Make<CoreWebView2EnvironmentOptions>();check_hresult(options->put_AdditionalBrowserArguments(L"--remote-debugging-port=9223 --remote-debugging-address=127.0.0.1"));}
    check_hresult(CreateCoreWebView2EnvironmentWithOptions(nullptr,(dataRoot/L"WebView2").c_str(),options.Get(),Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>([](HRESULT hr,ICoreWebView2Environment* env)->HRESULT{
        if(FAILED(hr)){
            const WORD langId=PRIMARYLANGID(GetUserDefaultUILanguage());
            const wchar_t* text=langId==LANG_RUSSIAN
                ? L"Для запуска myDelo требуется Microsoft Edge WebView2 Runtime.\n\nОткрыть страницу загрузки Microsoft?"
                : langId==LANG_UKRAINIAN
                ? L"Для запуску myDelo потрібен Microsoft Edge WebView2 Runtime.\n\nВідкрити сторінку завантаження Microsoft?"
                : L"Microsoft Edge WebView2 Runtime is required to run myDelo.\n\nOpen the Microsoft download page?";
            if(MessageBoxW(mainView.hwnd,text,L"myDelo",MB_YESNO|MB_ICONERROR)==IDYES){
                ShellExecuteW(nullptr,L"open",L"https://go.microsoft.com/fwlink/p/?LinkId=2124703",nullptr,nullptr,SW_SHOWNORMAL);
            }
            PostQuitMessage(1);
            return S_OK;
        }
        environment.copy_from(env);CreateWebView(mainView);CreateWebView(quickView);return S_OK;
    }).Get()));
    auto ownerCheck=GetTickCount64();bool running=true;int exitCode{};
    while(running){MSG msg{};while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){if(msg.message==WM_QUIT){running=false;exitCode=int(msg.wParam);break;}TranslateMessage(&msg);DispatchMessageW(&msg);}if(!running)break;
        for(auto* v:{&mainView,&quickView}){if(v->hwnd&&v->visible&&v->glass&&!v->captureFrozen){v->glass->Tick();auto healthy=v->glass->Healthy();if(const auto errors=v->glass->GetCounters().errors;errors>v->lastErrors){v->lastErrors=errors;Log("glass_error",std::string(v->quick?"quick ":"main ")+v->glass->LastError());}if(healthy!=v->lastHealthy){v->lastHealthy=healthy;JsonObject p;p.Insert(L"available",Bool(healthy));Event(*v,L"material",p);InvalidateRect(v->hwnd,nullptr,TRUE);}}}
        if(GetTickCount64()-ownerCheck>2000){ownerCheck=GetTickCount64();{static int loggedAccess=0;const int access=delo::borderlessAccess.load();if(access!=loggedAccess){loggedAccess=access;Log("borderless_access",access==1?"granted":"refused_or_unavailable");}}SyncDpi(mainView,"poll");SyncDpi(quickView,"poll");if(!mainView.hwnd&&!exiting){CreateWindowFor(mainView);Log("window_recreated","true");}if(mainView.hwnd&&!pinned&&!mainView.temporary){auto owner=GetWindow(mainView.hwnd,GW_OWNER);if(!IsWindow(owner))ApplyMode();}}
        HANDLE handles[2]{};DWORD count{};for(auto* v:{&mainView,&quickView})if(v->visible&&v->glass&&v->glass->EventHandle())handles[count++]=v->glass->EventHandle();MsgWaitForMultipleObjectsEx(count,handles,50,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
    }
    // Let writes already queued land before the process goes away.
    if(storeWorker&&!storeWorker->Close(std::chrono::seconds(10)))Log("store_close_timeout","10000");
    voice.reset();
    screenshotKeys.reset();
    lightshotTray.reset();
    NOTIFYICONDATAW n{sizeof(n)};n.hWnd=control;n.uID=1;Shell_NotifyIconW(NIM_DELETE,&n);UnregisterHotKey(control,1);UnregisterHotKey(control,2);UnregisterHotKey(control,3);if(netWorker)netWorker->Close(std::chrono::milliseconds(0));if(powerNotify)UnregisterSuspendResumeNotification(powerNotify);WTSUnRegisterSessionNotification(control);if(mainView.hwnd)DestroyWindow(mainView.hwnd);if(quickView.hwnd)DestroyWindow(quickView.hwnd);DestroyWindow(control);return exitCode;
}catch(hresult_error const& e){MessageBoxW(nullptr,e.message().c_str(),L"myDelo",MB_ICONERROR);return 1;}catch(std::exception const& e){MessageBoxW(nullptr,to_hstring(e.what()).c_str(),L"myDelo",MB_ICONERROR);return 1;}}
