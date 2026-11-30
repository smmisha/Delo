(() => {
  const TEXT = {
    ru: {
      pageTitleHome: 'myDelo — компактный локальный планировщик задач для Windows',
      pageTitlePrivacy: 'myDelo — Политика конфиденциальности',
      skip: 'Перейти к содержимому',
      navFeatures: 'Возможности',
      navLocal: 'Локальность',
      navPrivacy: 'Приватность',
      kicker: 'Windows 10 / 11 · Бесплатно · Без аккаунтов',
      heroTitle: 'Компактный виджет задач прямо на рабочем столе',
      heroLead: 'Вызывайте список глобальной клавишей, запускайте секундомер работы, надиктовывайте задачи голосом офлайн через встроенный Whisper и храните все данные локально на ПК.',
      ctaStore: 'Скачать в Microsoft Store',
      ctaApp: 'Открыть в Store',
      ctaReleases: 'Релизы на GitHub',
      fact1: 'Преломляющее стекло (Win 11)',
      fact2: 'Офлайн-диктовка Whisper',
      fact3: 'RU · УКР · EN',
      demoDate: 'понедельник, 30 ноября',
      grpLate: 'Просрочено',
      grpToday: 'Сегодня',
      grpUpcoming: 'Ближайшие',
      demoLateTitle: 'Передать показания счётчика',
      demoLateDue: '28 нояб. 2026 г.',
      demoWorkTitle: 'Собрать релиз и проверить автообновление',
      demoWorkDue: '30 нояб. 2026 г. · 23:59',
      demoPauseTitle: 'Подготовить экспорт задач',
      demoPauseDue: '30 нояб. 2026 г.',
      demoUpTitle: 'Обновить описание в Microsoft Store',
      demoUpDue: '2 дек. 2026 г.',
      statusRunning: 'Идёт время',
      statusPaused: 'На паузе',
      demoPlaceholder: 'Что нужно сделать?',
      searchPlaceholder: 'Найти задачу…',
      emptySearch: 'Ничего не найдено',
      cycleBackdrop: 'Сменить фон стекла',
      modeQuick: 'Быстрый ввод · Ctrl+Alt+N',
      modeList: 'Полный список виджета',
      dueToday: 'Сегодня',
      dueTomorrow: 'Завтра',
      menuEdit: 'Переименовать',
      menuDate: 'Срок: Сегодня / Завтра',
      menuWork: 'В работу / Пауза',
      menuReset: 'Сбросить время',
      menuArchive: 'В архив',
      menuDelete: 'Удалить',
      appSearch: 'Найти (Ctrl+F)',
      appStats: 'Время за сегодня',
      appTheme: 'Сменить тему',
      appReset: 'Сбросить демо-список',
      micDemoText: 'Позвонить дизайнеру завтра в 15:00',
      toastPinned: 'Виджет закреплён поверх окон',
      toastUnpinned: 'Виджет откреплён на рабочий стол',
      toastStatsPrefix: 'Сегодня накоплено в работе:',
      featTitle: 'Сделано для ежедневного ритма',
      featLead: 'Без облачной синхронизации, тяжёлых канбан-досок и навязчивой телеметрии.',
      f1Title: 'Секундомер и учёт времени',
      f1Body: 'Отслеживайте время работы по каждой задаче, ставьте на паузу глобальной клавишей, смотрите сводку за «Сегодня» и «Неделю» и управляйте простоем.',
      f2Title: 'Голосовой ввод без облака',
      f2Body: 'Встроенная модель Whisper распознаёт речь прямо на вашем процессоре на русском, украинском и английском языках — аудио никуда не отправляется.',
      f3Title: 'Быстрый ввод, сроки и поиск',
      f3Body: 'Окно быстрого ввода по Ctrl+Alt+N, распознавание дат из текста, мгновенный поиск по задачам (Ctrl+F), архив, корзина на 30 дней и репутация.',
      f4Title: 'Скрытие от захвата экрана',
      f4Body: 'По умолчанию виджет не попадает в демонстрацию экрана и скриншоты; при желании режим демонстрации переключается в один клик из системного трея.',
      p1Title: 'Ваши задачи остаются у вас',
      p1Body: 'Все задачи, черновики, резервные копии и настройки хранятся локально (с возможностью экспорта и импорта в JSON). В настройках доступна полная политика конфиденциальности.',
      p1Link: 'Читать политику конфиденциальности →',
      p2Title: 'Требования и обратная связь',
      p2Body: 'Работает на Windows 10 (22H2 x64) и Windows 11 x64. Требуется Microsoft Edge WebView2 Runtime. Вопросы и баги принимаются через GitHub Issues или почту.',
      p2Link: 'Открыть GitHub Issues →',
      footCopy: 'myDelo · Локальный планировщик задач от socialmediamisha',
      privKicker: 'Дата вступления в силу: 11 октября 2026 г.',
      privTitle: 'Политика конфиденциальности myDelo',
      privLead: 'myDelo создан с прицелом на полную локальность: программа хранит все задачи на вашем компьютере и не требует создания учётных записей.',
      privH1: '1. Что хранит приложение (и только локально)',
      privP1: 'Все задачи, сроки, накопленное время, репутация, настройки, черновики быстрого ввода и резервные копии сохраняются в локальные JSON-файлы в каталоге данных приложения на вашем компьютере. Данные из корзины автоматически удаляются через 30 дней.',
      privH2: '2. Локальный голосовой ввод',
      privP2: 'Когда вы нажимаете кнопку микрофона, myDelo записывает голос во временный локальный WAV-файл и расшифровывает его офлайн с помощью встроенной модели Whisper, после чего сразу удаляет временный файл. Аудио не передаётся на внешние серверы.',
      privH3: '3. Сетевые обращения и аналитика',
      privP3: 'myDelo не собирает телеметрию, не отслеживает действия пользователя и не отправляет ваши задачи куда-либо. В сборках с GitHub при явном включении настройки проверки обновлений приложение выполняет периодические запросы к GitHub Releases. Версия из Microsoft Store обновляется средствами самого Microsoft Store и сетевых запросов не делает.',
      privH4: '4. Эффект стекла и захват экрана',
      privP4: 'На поддерживаемых системах эффект преломляющего стекла сэмплирует пиксели рабочего стола за окном исключительно в памяти графического процессора на время отрисовки кадра и ничего не сохраняет на диск и не отправляет в сеть. На Windows 10 и при отключённом захвате виджет переходит на матовое стекло без захвата экрана.',
      privH5: '5. Контакты',
      privP5: 'Если у вас есть вопросы о конфиденциальности или работе приложения, напишите автору (socialmediamisha):',
      backHome: 'На главную'
    },
    uk: {
      pageTitleHome: 'myDelo — компактний локальний планувальник завдань для Windows',
      pageTitlePrivacy: 'myDelo — Політика конфіденційності',
      skip: 'Перейти до вмісту',
      navFeatures: 'Можливості',
      navLocal: 'Локальність',
      navPrivacy: 'Приватність',
      kicker: 'Windows 10 / 11 · Безкоштовно · Без акаунтів',
      heroTitle: 'Компактний віджет завдань просто на робочому столі',
      heroLead: 'Викликайте список глобальною клавішею, запускайте секундомір роботи, надиктовуйте завдання голосом офлайн через вбудований Whisper та зберігайте всі дані локально на ПК.',
      ctaStore: 'Завантажити в Microsoft Store',
      ctaApp: 'Відкрити у Store',
      ctaReleases: 'Релізи на GitHub',
      fact1: 'Заломлююче скло (Win 11)',
      fact2: 'Офлайн-диктування Whisper',
      fact3: 'RU · УКР · EN',
      demoDate: 'понеділок, 30 листопада',
      grpLate: 'Прострочено',
      grpToday: 'Сьогодні',
      grpUpcoming: 'Найближчі',
      demoLateTitle: 'Передати показання лічильника',
      demoLateDue: '28 лист. 2026 р.',
      demoWorkTitle: 'Зібрати реліз і перевірити автооновлення',
      demoWorkDue: '30 лист. 2026 р. · 23:59',
      demoPauseTitle: 'Підготувати експорт завдань',
      demoPauseDue: '30 лист. 2026 р.',
      demoUpTitle: 'Оновити опис у Microsoft Store',
      demoUpDue: '2 груд. 2026 р.',
      statusRunning: 'Йде час',
      statusPaused: 'На паузі',
      demoPlaceholder: 'Що потрібно зробити?',
      searchPlaceholder: 'Знайти завдання…',
      emptySearch: 'Нічого не знайдено',
      cycleBackdrop: 'Змінити фон скла',
      modeQuick: 'Швидке введення · Ctrl+Alt+N',
      modeList: 'Повний список віджета',
      dueToday: 'Сьогодні',
      dueTomorrow: 'Завтра',
      menuEdit: 'Перейменувати',
      menuDate: 'Термін: Сьогодні / Завтра',
      menuWork: 'У роботу / Пауза',
      menuReset: 'Скинути час',
      menuArchive: 'В архів',
      menuDelete: 'Видалити',
      appSearch: 'Знайти (Ctrl+F)',
      appStats: 'Час за сьогодні',
      appTheme: 'Змінити тему',
      appReset: 'Скинути демо-список',
      micDemoText: 'Зателефонувати дизайнеру завтра о 15:00',
      toastPinned: 'Віджет закріплено поверх вікон',
      toastUnpinned: 'Віджет відкріплено на робочий стіл',
      toastStatsPrefix: 'Сьогодні накопичено в роботі:',
      featTitle: 'Створено для щоденного ритму',
      featLead: 'Без хмарної синхронізації, важких канбан-дошок і навʼязливої телеметрії.',
      f1Title: 'Секундомір та облік часу',
      f1Body: 'Відстежуйте час роботи по кожному завданню, ставте на паузу глобальною клавішею, переглядайте підсумки за «Сьогодні» і «Тиждень» та керуйте простоєм.',
      f2Title: 'Голосове введення без хмари',
      f2Body: 'Вбудована модель Whisper розпізнає мовлення прямо на вашому процесорі українською, російською та англійською мовами — аудіо нікуди не надсилається.',
      f3Title: 'Швидке введення, терміни і пошук',
      f3Body: 'Вікно швидкого введення за Ctrl+Alt+N, розпізнавання дат із тексту, миттєвий пошук завдань (Ctrl+F), архів, кошик на 30 днів та репутація.',
      f4Title: 'Приховування від захоплення екрана',
      f4Body: 'За замовчуванням віджет не потрапляє у демонстрацію екрана та скриншоти; за потреби режим демонстрації перемикається в один клік із системного трею.',
      p1Title: 'Ваші завдання залишаються з вами',
      p1Body: 'Усі завдання, чернетки, резервні копії та налаштування зберігаються локально (з можливістю експорту та імпорту в JSON). У налаштуваннях доступна повна політика конфіденційності.',
      p1Link: 'Читати політику конфіденційності →',
      p2Title: 'Вимоги та зворотний звʼязок',
      p2Body: 'Працює на Windows 10 (22H2 x64) та Windows 11 x64. Потрібен Microsoft Edge WebView2 Runtime. Питання і баги приймаються через GitHub Issues або пошту.',
      p2Link: 'Відкрити GitHub Issues →',
      footCopy: 'myDelo · Локальний планувальник завдань від socialmediamisha',
      privKicker: 'Дата набрання чинності: 11 жовтня 2026 р.',
      privTitle: 'Політика конфіденційності myDelo',
      privLead: 'myDelo створено з орієнтацією на повну локальність: програма зберігає всі завдання на вашому компʼютері й не потребує облікових записів.',
      privH1: '1. Що зберігає застосунок (і лише локально)',
      privP1: 'Усі завдання, терміни, накопичений час, репутація, налаштування, чернетки швидкого введення та резервні копії зберігаються у локальних JSON-файлах у каталозі даних застосунку на вашому компʼютері. Дані з кошика автоматично видаляються через 30 днів.',
      privH2: '2. Локальне голосове введення',
      privP2: 'Коли ви натискаєте кнопку мікрофона, myDelo записує голос у тимчасовий локальний WAV-файл і розшифровує його офлайн за допомогою вбудованої моделі Whisper, після чого одразу видаляє тимчасовий файл. Аудіо не передається на зовнішні сервери.',
      privH3: '3. Мережеві запити та аналітика',
      privP3: 'myDelo не збирає телеметрію, не відстежує дії користувача й не надсилає ваші завдання будь-куди. У збірках із GitHub за явного увімкнення перевірки оновлень застосунок періодично звертається до GitHub Releases. Версія з Microsoft Store оновлюється засобами самого Microsoft Store і мережевих запитів не робить.',
      privH4: '4. Ефект скла та захоплення екрана',
      privP4: 'На підтримуваних системах ефект заломлюючого скла семплює пікселі робочого стола за вікном виключно в памʼяті графічного процесора під час рендерингу кадра і нічого не зберігає на диск і не надсилає в мережу. На Windows 10 та при вимкненому захопленні віджет переходить на матове скло без захоплення екрана.',
      privH5: '5. Контакти',
      privP5: 'Якщо у вас є питання щодо конфіденційності або роботи застосунку, напишіть автору (socialmediamisha):',
      backHome: 'На головну'
    },
    en: {
      pageTitleHome: 'myDelo — Compact Local Windows Task Widget',
      pageTitlePrivacy: 'myDelo — Privacy Policy',
      skip: 'Skip to content',
      navFeatures: 'Features',
      navLocal: 'Local-first',
      navPrivacy: 'Privacy',
      kicker: 'Windows 10 / 11 · Free · No Accounts',
      heroTitle: 'A compact task widget right on your desktop',
      heroLead: 'Summon your list with a global hotkey, track focused work time with a stopwatch, dictate tasks offline via bundled Whisper, and keep every task locally on your PC.',
      ctaStore: 'Get on Microsoft Store',
      ctaApp: 'Open in Store app',
      ctaReleases: 'GitHub Releases',
      fact1: 'Liquid refraction glass (Win 11)',
      fact2: 'Offline Whisper dictation',
      fact3: 'RU · УКР · EN',
      demoDate: 'Monday, November 30',
      grpLate: 'Overdue',
      grpToday: 'Today',
      grpUpcoming: 'Upcoming',
      demoLateTitle: 'Submit meter readings',
      demoLateDue: 'Nov 28, 2026',
      demoWorkTitle: 'Build release and verify auto-update',
      demoWorkDue: 'Nov 30, 2026 · 23:59',
      demoPauseTitle: 'Prepare task export before reinstall',
      demoPauseDue: 'Nov 30, 2026',
      demoUpTitle: 'Refresh Microsoft Store listing',
      demoUpDue: 'Dec 2, 2026',
      statusRunning: 'Running',
      statusPaused: 'Paused',
      demoPlaceholder: 'What needs to be done?',
      searchPlaceholder: 'Find a task…',
      emptySearch: 'Nothing matched',
      cycleBackdrop: 'Switch glass backdrop',
      modeQuick: 'Quick capture · Ctrl+Alt+N',
      modeList: 'Full widget list',
      dueToday: 'Today',
      dueTomorrow: 'Tomorrow',
      menuEdit: 'Rename',
      menuDate: 'Due: Today / Tomorrow',
      menuWork: 'Start / Pause work',
      menuReset: 'Reset timer',
      menuArchive: 'Archive',
      menuDelete: 'Delete',
      appSearch: 'Find (Ctrl+F)',
      appStats: 'Time tracked today',
      appTheme: 'Switch theme',
      appReset: 'Reset demo list',
      micDemoText: 'Call designer tomorrow at 15:00',
      toastPinned: 'Pinned on top of other windows',
      toastUnpinned: 'Unpinned to desktop',
      toastStatsPrefix: 'Tracked today:',
      featTitle: 'Designed for everyday focus',
      featLead: 'Zero cloud sync, bloated kanban boards, or background telemetry.',
      f1Title: 'Work Stopwatch & Time Stats',
      f1Body: 'Track elapsed work time per task, pause or resume with a global shortcut, inspect Today & Week summaries, and handle away idle intervals cleanly.',
      f2Title: 'Offline Voice Dictation',
      f2Body: 'Built-in Whisper speech recognition runs locally on your CPU for Russian, Ukrainian, and English — your voice recordings never leave the device.',
      f3Title: 'Quick Entry, Deadlines & Search',
      f3Body: 'Instant Ctrl+Alt+N capture capsule, natural deadline detection, instant task search (Ctrl+F), archive, 30-day trash recovery, and momentum reputation.',
      f4Title: 'Protected from Screen Capture',
      f4Body: 'Hidden from screen sharing and screenshots by default; toggle Demo Mode from the tray whenever you want to present the widget.',
      p1Title: 'Your tasks stay on your machine',
      p1Body: 'All tasks, drafts, backups, and preferences live in local JSON files with full export/import support. The complete Privacy Policy is also accessible right from app Settings.',
      p1Link: 'Read Privacy Policy →',
      p2Title: 'Requirements & Feedback',
      p2Body: 'Runs on Windows 10 (22H2 x64) and Windows 11 x64 with Microsoft Edge WebView2 Runtime. Report bugs or feature ideas via GitHub Issues or email.',
      p2Link: 'Open GitHub Issues →',
      footCopy: 'myDelo · Local desktop task planner by socialmediamisha',
      privKicker: 'Effective Date: October 11, 2026',
      privTitle: 'myDelo Privacy Policy',
      privLead: 'myDelo is built on a local-first foundation: it stores your tasks on your computer and does not create user accounts.',
      privH1: '1. Data Stored Locally Only',
      privP1: 'Tasks, deadlines, elapsed timers, reputation events, preferences, quick-entry drafts, and backups are saved exclusively in local JSON files in the app data directory. Deleted items in Trash are purged after 30 days.',
      privH2: '2. Local Voice Dictation',
      privP2: 'When you press the microphone button, myDelo records audio to a temporary local WAV file, transcribes it offline using the bundled Whisper model, and deletes the temporary file immediately afterward. Audio is never uploaded.',
      privH3: '3. Network Access & Analytics',
      privP3: 'myDelo collects zero telemetry and never transmits your task list. GitHub standalone builds check GitHub Releases only if update checks are explicitly enabled. The Microsoft Store edition is updated solely by Microsoft Store.',
      privH4: '4. Liquid Glass & Screen Capture',
      privP4: 'On supported systems, the refractive glass backdrop samples pixels behind the window strictly in GPU memory during rendering without disk caching or network transmission. On Windows 10 or when capture is off, it switches cleanly to a matte fallback.',
      privH5: '5. Contact',
      privP5: 'Questions about privacy or the app? Reach out to the author (socialmediamisha):',
      backHome: 'Back to home'
    }
  };

  let currentLang = 'ru';
  let currentTheme = 'dark';
  let onThemeChange = null;
  let initialScrollHTML = '';

  function formatHms(totalSec) {
    const s = Math.max(0, Math.floor(totalSec));
    const h = String(Math.floor(s / 3600)).padStart(2, '0');
    const m = String(Math.floor((s % 3600) / 60)).padStart(2, '0');
    const sec = String(s % 60).padStart(2, '0');
    return `${h}:${m}:${sec}`;
  }

  function applyTheme(theme) {
    const t = theme === 'light' ? 'light' : 'dark';
    currentTheme = t;
    document.body.classList.toggle('dark', t === 'dark');
    const meta = document.querySelector('meta[name="theme-color"]');
    if (meta) meta.setAttribute('content', t === 'dark' ? '#182332' : '#f4f8fc');
    document.querySelectorAll('[data-theme-btn]').forEach((btn) => {
      btn.setAttribute('aria-pressed', String(btn.dataset.themeBtn === t));
    });
    if (onThemeChange) onThemeChange(t === 'dark');
    try { localStorage.setItem('delo.site.theme', t); } catch {}
  }

  function applyLang(lang) {
    const key = TEXT[lang] ? lang : 'ru';
    currentLang = key;
    const dict = TEXT[key];
    document.documentElement.lang = key;
    document.title = document.body.dataset.page === 'privacy' ? dict.pageTitlePrivacy : dict.pageTitleHome;
    document.querySelectorAll('[data-i18n]').forEach((el) => {
      const k = el.dataset.i18n;
      if (dict[k] !== undefined) el.textContent = dict[k];
    });
    document.querySelectorAll('[data-placeholder]').forEach((el) => {
      const k = el.dataset.placeholder;
      if (dict[k] !== undefined) el.setAttribute('placeholder', dict[k]);
    });
    const quickBtn = document.getElementById('toggle-quick-mode');
    if (quickBtn) {
      const isQuick = quickBtn.getAttribute('aria-pressed') === 'true';
      quickBtn.textContent = isQuick ? dict.modeList : dict.modeQuick;
    }
    document.querySelectorAll('[data-lang-btn]').forEach((btn) => {
      btn.setAttribute('aria-pressed', String(btn.dataset.langBtn === key));
    });
    try { localStorage.setItem('delo.site.lang', key); } catch {}
  }

  function showToast(message) {
    const toast = document.getElementById('demo-toast');
    if (!toast) return;
    toast.textContent = message;
    toast.hidden = false;
    clearTimeout(toast._timer);
    toast._timer = setTimeout(() => { toast.hidden = true; }, 2200);
  }

  function updateGroupCounts() {
    document.querySelectorAll('.task-group').forEach((group) => {
      const rows = [...group.querySelectorAll('.task[data-demo-task]')];
      const visibleCount = rows.filter((r) => !r.hidden).length;
      const countEl = group.querySelector('.group-count');
      if (countEl) countEl.textContent = String(visibleCount);
      group.hidden = rows.length === 0 || (group.dataset.searching === '1' && visibleCount === 0);
    });
  }

  function updateTaskUI(row) {
    const state = row.dataset.state || 'idle';
    const done = row.classList.contains('done');
    const inWork = !done && (state === 'running' || state === 'paused');
    row.classList.toggle('in-work', inWork);
    row.classList.toggle('on-pause', !done && state === 'paused');

    const timerBtn = row.querySelector('.timer');
    if (timerBtn) {
      timerBtn.setAttribute('aria-pressed', String(state === 'running' && !done));
      const use = timerBtn.querySelector('use');
      if (use) use.setAttribute('href', state === 'running' ? '#i-pause' : '#i-play');
    }

    const strip = row.querySelector('.work-strip');
    if (strip) {
      strip.hidden = !inWork;
      const statusEl = strip.querySelector('.work-status');
      const elapsedEl = strip.querySelector('.elapsed');
      if (statusEl) {
        statusEl.dataset.i18n = state === 'running' ? 'statusRunning' : 'statusPaused';
        statusEl.textContent = TEXT[currentLang][statusEl.dataset.i18n];
      }
      if (elapsedEl) elapsedEl.textContent = formatHms(Number(row.dataset.seconds || 0));
    }
  }

  function ensureStrip(row) {
    let strip = row.querySelector('.work-strip');
    if (strip) return strip;
    strip = document.createElement('div');
    strip.className = 'work-strip';
    strip.innerHTML = `<span class="work-status"></span><span class="elapsed"></span><button type="button" class="stop-work" aria-label="Stop"><svg aria-hidden="true"><use href="#i-stop"/></svg></button>`;
    strip.querySelector('.stop-work').addEventListener('click', () => {
      row.dataset.state = 'idle';
      updateTaskUI(row);
    });
    row.append(strip);
    return strip;
  }

  function setupInteractiveWidget() {
    const widget = document.getElementById('demo-widget');
    const scroll = document.getElementById('demo-task-scroll');
    const taskMenu = document.getElementById('demo-task-menu');
    const appMenu = document.getElementById('demo-app-menu');
    const appMenuBtn = document.getElementById('demo-app-menu-btn');
    const head = document.getElementById('demo-head');
    const searchBox = document.getElementById('demo-search-box');
    const searchInput = document.getElementById('demo-search-input');
    const searchClose = document.getElementById('demo-search-close');
    const emptySearch = document.getElementById('demo-empty-search');
    const quickBtn = document.getElementById('toggle-quick-mode');
    if (!widget || !scroll) return;

    if (!initialScrollHTML) initialScrollHTML = scroll.innerHTML;

    let activeRow = null;
    let activeMoreBtn = null;
    let score = Number(document.getElementById('demo-score')?.textContent || 28);
    let duePreset = 'today';

    function setScore(delta) {
      score += delta;
      const el = document.getElementById('demo-score');
      if (el) el.textContent = String(score);
    }

    function closeAllMenus() {
      if (taskMenu) taskMenu.hidden = true;
      if (appMenu) appMenu.hidden = true;
      if (activeMoreBtn) {
        activeMoreBtn.setAttribute('aria-expanded', 'false');
        activeMoreBtn = null;
      }
      activeRow = null;
      if (appMenuBtn) appMenuBtn.setAttribute('aria-expanded', 'false');
    }

    function positionMenu(menu, trigger) {
      const wRect = widget.getBoundingClientRect();
      const tRect = trigger.getBoundingClientRect();
      menu.hidden = false;
      const mRect = menu.getBoundingClientRect();
      const left = Math.max(10, Math.min(tRect.right - wRect.left - mRect.width, wRect.width - mRect.width - 10));
      let top = tRect.bottom - wRect.top + 4;
      if (top + mRect.height > wRect.height - 10) {
        top = Math.max(10, tRect.top - wRect.top - mRect.height - 4);
      }
      menu.style.left = `${left}px`;
      menu.style.top = `${top}px`;
    }

    function bindRow(row) {
      const checkBtn = row.querySelector('.complete');
      const timerBtn = row.querySelector('.timer');
      const stopBtn = row.querySelector('.stop-work');
      const moreBtn = row.querySelector('.task-more');

      if (checkBtn) {
        checkBtn.addEventListener('click', () => {
          closeAllMenus();
          const done = !row.classList.contains('done');
          row.classList.toggle('done', done);
          checkBtn.setAttribute('aria-pressed', String(done));
          if (done) row.dataset.state = 'idle';
          setScore(done ? 5 : -5);
          updateTaskUI(row);
        });
      }

      if (timerBtn) {
        timerBtn.addEventListener('click', () => {
          closeAllMenus();
          if (row.classList.contains('done')) return;
          const next = row.dataset.state === 'running' ? 'paused' : 'running';
          if (next === 'running') {
            widget.querySelectorAll('[data-demo-task]').forEach((other) => {
              if (other !== row && other.dataset.state === 'running') {
                other.dataset.state = 'paused';
                updateTaskUI(other);
              }
            });
          }
          ensureStrip(row);
          row.dataset.state = next;
          updateTaskUI(row);
        });
      }

      if (stopBtn) {
        stopBtn.addEventListener('click', () => {
          closeAllMenus();
          row.dataset.state = 'idle';
          updateTaskUI(row);
        });
      }

      if (moreBtn && taskMenu) {
        moreBtn.addEventListener('click', (e) => {
          e.stopPropagation();
          const same = !taskMenu.hidden && activeMoreBtn === moreBtn;
          closeAllMenus();
          if (same) return;
          activeRow = row;
          activeMoreBtn = moreBtn;
          moreBtn.setAttribute('aria-expanded', 'true');
          const resetBtn = taskMenu.querySelector('[data-row-action="reset"]');
          if (resetBtn) resetBtn.disabled = !(Number(row.dataset.seconds || 0) > 0);
          positionMenu(taskMenu, moreBtn);
        });
      }
    }

    function bindGroupsAndRows() {
      scroll.querySelectorAll('.group-toggle').forEach((btn) => {
        btn.addEventListener('click', () => {
          const group = btn.closest('.task-group');
          const collapsed = group.classList.toggle('collapsed');
          btn.setAttribute('aria-expanded', String(!collapsed));
        });
      });
      scroll.querySelectorAll('[data-demo-task]').forEach(bindRow);
      updateGroupCounts();
    }

    bindGroupsAndRows();

    // Header buttons
    const pin = document.getElementById('demo-pin');
    if (pin) {
      pin.addEventListener('click', () => {
        const next = pin.getAttribute('aria-pressed') !== 'true';
        pin.setAttribute('aria-pressed', String(next));
        showToast(TEXT[currentLang][next ? 'toastPinned' : 'toastUnpinned']);
      });
    }

    function setQuickMode(on) {
      closeAllMenus();
      widget.classList.toggle('is-quick', on);
      if (quickBtn) {
        quickBtn.setAttribute('aria-pressed', String(on));
        quickBtn.textContent = TEXT[currentLang][on ? 'modeList' : 'modeQuick'];
      }
      if (on) document.getElementById('demo-task-input')?.focus();
    }

    document.getElementById('demo-min')?.addEventListener('click', () => {
      setQuickMode(!widget.classList.contains('is-quick'));
    });
    quickBtn?.addEventListener('click', () => {
      setQuickMode(!widget.classList.contains('is-quick'));
    });

    if (appMenuBtn && appMenu) {
      appMenuBtn.addEventListener('click', (e) => {
        e.stopPropagation();
        const same = !appMenu.hidden;
        closeAllMenus();
        if (same) return;
        appMenuBtn.setAttribute('aria-expanded', 'true');
        positionMenu(appMenu, appMenuBtn);
      });
    }

    // Inline search filtering inside widget header
    function filterSearch(query) {
      const q = query.trim().toLowerCase();
      let shown = 0;
      scroll.querySelectorAll('.task-group').forEach((group) => {
        group.dataset.searching = q ? '1' : '';
        if (q) group.classList.remove('collapsed');
      });
      scroll.querySelectorAll('[data-demo-task]').forEach((row) => {
        const text = (row.querySelector('.task-title')?.textContent || '').toLowerCase();
        const hit = !q || text.includes(q);
        row.hidden = !hit;
        if (hit) shown += 1;
      });
      updateGroupCounts();
      if (emptySearch) emptySearch.hidden = !q || shown > 0;
    }

    searchInput?.addEventListener('input', () => filterSearch(searchInput.value));
    searchClose?.addEventListener('click', () => {
      head?.classList.remove('searching');
      if (searchBox) searchBox.hidden = true;
      if (searchInput) searchInput.value = '';
      filterSearch('');
    });

    appMenu?.addEventListener('click', (e) => {
      const btn = e.target.closest('[data-app-action]');
      if (!btn) return;
      const action = btn.dataset.appAction;
      closeAllMenus();
      if (action === 'search') {
        head?.classList.add('searching');
        if (searchBox) searchBox.hidden = false;
        searchInput?.focus();
      } else if (action === 'stats') {
        const total = [...scroll.querySelectorAll('[data-demo-task]')].reduce(
          (sum, r) => sum + Number(r.dataset.seconds || 0), 0
        );
        showToast(`${TEXT[currentLang].toastStatsPrefix} ${formatHms(total)}`);
      } else if (action === 'theme') {
        applyTheme(currentTheme === 'dark' ? 'light' : 'dark');
      } else if (action === 'reset') {
        scroll.innerHTML = initialScrollHTML;
        score = 28;
        const el = document.getElementById('demo-score');
        if (el) el.textContent = '28';
        bindGroupsAndRows();
        applyLang(currentLang);
      }
    });

    taskMenu?.addEventListener('click', (e) => {
      const btn = e.target.closest('[data-row-action]');
      if (!btn || btn.disabled || !activeRow) return;
      const row = activeRow;
      const action = btn.dataset.rowAction;
      closeAllMenus();

      if (action === 'edit') {
        const titleEl = row.querySelector('.task-title');
        if (!titleEl) return;
        const prev = titleEl.textContent;
        const input = document.createElement('input');
        input.type = 'text';
        input.className = 'inline-rename';
        input.value = prev;
        titleEl.replaceWith(input);
        input.focus();
        input.select();
        const commit = (save) => {
          const span = document.createElement('span');
          span.className = 'task-title';
          span.textContent = save && input.value.trim() ? input.value.trim() : prev;
          input.replaceWith(span);
        };
        input.addEventListener('keydown', (ke) => {
          if (ke.key === 'Enter') { ke.preventDefault(); commit(true); }
          else if (ke.key === 'Escape') { ke.preventDefault(); commit(false); }
        });
        input.addEventListener('blur', () => commit(true), { once: true });
      } else if (action === 'date') {
        let dl = row.querySelector('.deadline');
        if (!dl) {
          dl = document.createElement('span');
          dl.className = 'deadline';
          row.querySelector('.task-copy')?.append(dl);
        }
        const t = TEXT[currentLang];
        const nextDue = dl.textContent === t.dueTomorrow ? t.dueToday : t.dueTomorrow;
        dl.textContent = nextDue;
        dl.removeAttribute('data-i18n');
      } else if (action === 'work') {
        row.querySelector('.timer')?.click();
      } else if (action === 'reset') {
        row.dataset.seconds = '0';
        row.dataset.state = 'idle';
        updateTaskUI(row);
      } else if (action === 'archive' || action === 'delete') {
        row.remove();
        updateGroupCounts();
      }
    });

    document.addEventListener('click', (e) => {
      if (!e.target.closest('.demo-menu') && !e.target.closest('.task-more') && !e.target.closest('#demo-app-menu-btn')) {
        closeAllMenus();
      }
    });
    document.addEventListener('keydown', (e) => {
      if (e.key === 'Escape') closeAllMenus();
    });

    // Live bottom entry capsule (+ add task, date preset badge, mic dictation demo)
    const entryForm = document.getElementById('demo-entry');
    const entryInput = document.getElementById('demo-task-input');
    const addBtn = document.getElementById('demo-add-task');
    const dateBtn = document.getElementById('demo-date-btn');
    const dueBadge = document.getElementById('demo-due-badge');
    const micBtn = document.getElementById('demo-mic-btn');

    function syncSendBtn() {
      if (addBtn && entryInput) addBtn.disabled = !entryInput.value.trim();
    }
    function syncDueBadge() {
      if (!dueBadge) return;
      if (duePreset === 'none') {
        dueBadge.hidden = true;
      } else {
        dueBadge.hidden = false;
        dueBadge.textContent = TEXT[currentLang][duePreset === 'tomorrow' ? 'dueTomorrow' : 'dueToday'];
      }
    }

    syncDueBadge();
    entryInput?.addEventListener('input', syncSendBtn);

    dateBtn?.addEventListener('click', () => {
      duePreset = duePreset === 'today' ? 'tomorrow' : duePreset === 'tomorrow' ? 'none' : 'today';
      syncDueBadge();
      entryInput?.focus();
    });

    micBtn?.addEventListener('click', () => {
      if (!entryInput) return;
      micBtn.classList.add('recording');
      const phrase = TEXT[currentLang].micDemoText;
      entryInput.value = '';
      let i = 0;
      clearInterval(micBtn._typeTimer);
      micBtn._typeTimer = setInterval(() => {
        i += 2;
        entryInput.value = phrase.slice(0, i);
        syncSendBtn();
        if (i >= phrase.length) {
          clearInterval(micBtn._typeTimer);
          micBtn.classList.remove('recording');
          entryInput.focus();
        }
      }, 28);
    });

    entryForm?.addEventListener('submit', (e) => {
      e.preventDefault();
      const raw = entryInput?.value.trim();
      if (!raw) return;
      const targetGroup = duePreset === 'tomorrow'
        ? scroll.querySelector('.task-group[data-group="upcoming"]')
        : scroll.querySelector('.task-group[data-group="today"]');
      const rows = targetGroup?.querySelector('.task-group-rows');
      if (rows) {
        const article = document.createElement('article');
        article.className = 'task';
        article.dataset.demoTask = `user-${Date.now()}`;
        const dueLabel = duePreset === 'tomorrow' ? TEXT[currentLang].dueTomorrow : TEXT[currentLang].dueToday;
        article.innerHTML = `
          <button type="button" class="complete" aria-pressed="false" aria-label="Complete task"><span class="circle"><svg aria-hidden="true"><use href="#i-check"/></svg></span></button>
          <div class="task-copy"><span class="task-title"></span>${duePreset !== 'none' ? `<span class="deadline"></span>` : ''}</div>
          <div class="task-actions"><button type="button" class="timer" aria-pressed="false" aria-label="Start timer"><svg aria-hidden="true"><use href="#i-play"/></svg></button><button type="button" class="task-more" aria-haspopup="menu" aria-expanded="false" aria-label="Task actions"><svg aria-hidden="true"><use href="#i-more"/></svg></button></div>
        `;
        article.querySelector('.task-title').textContent = raw;
        const dl = article.querySelector('.deadline');
        if (dl) dl.textContent = dueLabel;
        targetGroup.classList.remove('collapsed');
        targetGroup.hidden = false;
        rows.prepend(article);
        bindRow(article);
        updateGroupCounts();
      }
      entryInput.value = '';
      syncSendBtn();
      if (widget.classList.contains('is-quick')) setQuickMode(false);
    });

    setInterval(() => {
      widget.querySelectorAll('[data-demo-task][data-state="running"]').forEach((row) => {
        const nextSec = Number(row.dataset.seconds || 0) + 1;
        row.dataset.seconds = String(nextSec);
        const el = row.querySelector('.elapsed');
        if (el) el.textContent = formatHms(nextSec);
      });
    }, 1000);
  }

  function setupCardShimmer() {
    const reduced = matchMedia('(prefers-reduced-motion: reduce)');
    document.querySelectorAll('.glass-card').forEach((card) => {
      card.addEventListener('pointermove', (e) => {
        if (reduced.matches) return;
        const r = card.getBoundingClientRect();
        if (!r.width || !r.height) return;
        const x = ((e.clientX - r.left) / r.width) * 100;
        const y = ((e.clientY - r.top) / r.height) * 100;
        card.style.setProperty('--mx', `${x.toFixed(1)}%`);
        card.style.setProperty('--my', `${y.toFixed(1)}%`);
        card.style.setProperty('--hover-glow', '1');
      });
      card.addEventListener('pointerleave', () => {
        card.style.setProperty('--hover-glow', '0');
      });
    });
  }

  function setupLiquidGlassOptics() {
    const stage = document.getElementById('widget-stage');
    const canvas = document.getElementById('optics');
    const widget = document.getElementById('demo-widget');
    if (!stage || !canvas || !widget) return;

    const motionPref = matchMedia('(prefers-reduced-motion: reduce)');
    let gl = null;
    let program = null;
    let texture = null;
    let loc = null;
    let paletteIndex = 0;
    let pointerActive = false;
    let inView = true;
    let rafId = 0;
    let lamp = [0.24, 0.14];
    let targetLamp = [0.24, 0.14];
    let startTime = performance.now();

    const vertexSrc = `attribute vec2 position; void main(){ gl_Position = vec4(position, 0.0, 1.0); }`;
    const fragmentSrc = `precision highp float;
uniform vec2 resolution;
uniform vec4 panel;
uniform sampler2D scene;
uniform float theme;
uniform vec2 lamp;
uniform float time;
uniform float dpr;
float shape(vec2 p){
  float r = min(36.0 * dpr, min(panel.z, panel.w) * 0.45);
  vec2 q = abs(p - panel.xy) - panel.zw * 0.5 + vec2(r);
  return length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - r;
}
vec3 sampleScene(vec2 p){
  return texture2D(scene, clamp(p / resolution, vec2(0.001), vec2(0.999))).rgb;
}
void main(){
  vec2 p = vec2(gl_FragCoord.x, resolution.y - gl_FragCoord.y);
  float d = shape(p);
  vec3 bg = sampleScene(p);
  float shadow = exp(-max(shape(p - vec2(0.0, 14.0 * dpr)), 0.0) / (18.0 * dpr)) * mix(0.20, 0.34, theme);
  vec3 result = bg * (1.0 - shadow);
  if (d < 1.0 * dpr) {
    float depth = max(-d, 0.0) / dpr;
    float edge = exp(-depth / 12.0);
    float eps = 0.5 * dpr;
    vec2 n = normalize(vec2(
      shape(p + vec2(eps, 0.0)) - shape(p - vec2(eps, 0.0)),
      shape(p + vec2(0.0, eps)) - shape(p - vec2(0.0, eps))
    ) + vec2(0.0001));
    vec2 uv = panel.xy + (p - panel.xy) * 0.978 - n * (edge * 26.0 * dpr);
    float tap = 2.8 * dpr;
    vec3 base = sampleScene(uv) * 0.32;
    base += (
      sampleScene(uv + vec2(tap, 0.0)) +
      sampleScene(uv - vec2(tap, 0.0)) +
      sampleScene(uv + vec2(0.0, tap)) +
      sampleScene(uv - vec2(0.0, tap))
    ) * 0.17;
    vec3 dispersed = vec3(
      sampleScene(uv - n * (2.6 * dpr) * edge).r,
      base.g,
      sampleScene(uv + n * (2.6 * dpr) * edge).b
    );
    base = mix(base, dispersed, edge * 0.62);
    float centerTint = mix(0.62, 0.72, theme) * (1.0 - edge * 0.72);
    vec3 glassTint = mix(vec3(0.956, 0.972, 0.988), vec3(0.094, 0.137, 0.196), theme);
    base = mix(base, glassTint, centerTint);

    vec2 l = normalize(lamp * resolution - p);
    float highlight = pow(max(dot(n, l), 0.0), 2.8);
    float opposite = pow(max(dot(-n, l), 0.0), 4.8) * 0.52;
    float rim = exp(-depth / 1.55);
    float fresnel = exp(-depth / 9.0);

    // Refined cold pearlescent shimmer (ice-blue / silver-lilac / warm white)
    float angle = atan(n.y, n.x) + time * 0.75 + dot(n, l) * 2.0;
    vec3 irid = mix(
      vec3(0.84, 0.93, 1.0),
      vec3(0.75, 0.73, 0.98),
      0.5 + 0.5 * sin(angle)
    );
    vec3 rimColor = mix(vec3(1.0, 0.98, 0.96), irid, mix(0.45, 0.58, theme));
    base += rimColor * (highlight + opposite) * (rim * 0.85 + fresnel * 0.25);
    base += mix(vec3(1.0), irid, 0.42) * rim * mix(0.16, 0.20, theme);

    // Subtle sweeping light sheen across glass surface
    vec2 pn = (p - panel.xy) / max(panel.zw, vec2(1.0));
    float sweep = exp(-pow(dot(pn, normalize(vec2(0.75, 0.65))) - sin(time * 0.55) * 0.42, 2.0) * 8.5);
    base += mix(vec3(1.0), irid, 0.32) * sweep * mix(0.055, 0.04, theme);

    base -= exp(-abs(depth - 3.8) / 1.5) * 0.06;
    result = mix(result, base, 1.0 - smoothstep(-0.7 * dpr, 0.8 * dpr, d));
  }
  gl_FragColor = vec4(result, 1.0);
}`;

    const PALETTES = [
      {
        lightSky: ['#6ca4cd', '#9bc7df', '#447fb4'],
        lightBands: ['#b5d4e2', '#7da8be', '#4b86ac', '#296391', '#1b4a70'],
        darkSky: ['#1a3552', '#264b70', '#122134'],
        darkBands: ['#2a527a', '#1d3c5c', '#18304d', '#13243b', '#0d1929']
      },
      {
        lightSky: ['#d6a9b8', '#b8bed9', '#6f85b8'],
        lightBands: ['#e6d5dc', '#b4b2ce', '#8695bd', '#5e76a6', '#3d5585'],
        darkSky: ['#2b2646', '#1f3656', '#141e33'],
        darkBands: ['#4a3d72', '#2d446e', '#203659', '#192a46', '#111d32']
      },
      {
        lightSky: ['#6fb6b3', '#9ecfd3', '#4982a8'],
        lightBands: ['#bae0dd', '#7db6be', '#4d8ea6', '#2c688a', '#1d4c6b'],
        darkSky: ['#143b46', '#1c4f5c', '#112233'],
        darkBands: ['#1f5c66', '#1b4a5e', '#16384f', '#12293e', '#0d1c2c']
      }
    ];

    function compile(type, src) {
      const s = gl.createShader(type);
      gl.shaderSource(s, src);
      gl.compileShader(s);
      if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(s));
      return s;
    }

    function buildWallpaper(w, h) {
      const c = document.createElement('canvas');
      c.width = Math.max(1, w);
      c.height = Math.max(1, h);
      const ctx = c.getContext('2d');
      const pal = PALETTES[paletteIndex % PALETTES.length];
      const isDark = currentTheme === 'dark';
      const skyColors = isDark ? pal.darkSky : pal.lightSky;
      const bands = isDark ? pal.darkBands : pal.lightBands;

      const sky = ctx.createLinearGradient(0, 0, w, h);
      sky.addColorStop(0, skyColors[0]);
      sky.addColorStop(0.48, skyColors[1]);
      sky.addColorStop(1, skyColors[2]);
      ctx.fillStyle = sky;
      ctx.fillRect(0, 0, w, h);

      bands.forEach((color, i) => {
        const yy = h * (0.20 + i * 0.16);
        const g = ctx.createLinearGradient(0, yy, 0, h);
        g.addColorStop(0, color);
        g.addColorStop(1, bands[Math.min(i + 1, bands.length - 1)]);
        ctx.beginPath();
        ctx.moveTo(-w * 0.12, yy + h * 0.22);
        ctx.bezierCurveTo(w * 0.2, yy - h * 0.34, w * 0.55, yy + h * 0.36, w * 1.12, yy - h * 0.24);
        ctx.lineTo(w * 1.12, h);
        ctx.lineTo(-w * 0.12, h);
        ctx.closePath();
        ctx.fillStyle = g;
        ctx.fill();
        ctx.strokeStyle = isDark ? 'rgba(180, 224, 255, 0.22)' : 'rgba(255, 255, 255, 0.42)';
        ctx.lineWidth = 1.6;
        ctx.stroke();
      });

      const glow = ctx.createRadialGradient(w * 0.78, h * 0.12, 0, w * 0.78, h * 0.12, w * 0.75);
      glow.addColorStop(0, isDark ? 'rgba(152, 202, 255, 0.28)' : 'rgba(255, 255, 255, 0.38)');
      glow.addColorStop(1, 'rgba(255, 255, 255, 0)');
      ctx.fillStyle = glow;
      ctx.fillRect(0, 0, w, h);
      return c;
    }

    function uploadWallpaper() {
      if (!gl || !texture || !canvas.width || !canvas.height) return;
      gl.bindTexture(gl.TEXTURE_2D, texture);
      gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, buildWallpaper(canvas.width, canvas.height));
    }

    function drawFrame(now) {
      rafId = 0;
      if (!gl || gl.isContextLost() || document.hidden) return;
      const elapsed = (now - startTime) * 0.001;
      const animated = !motionPref.matches && inView;

      if (animated && !pointerActive) {
        targetLamp = [
          0.5 + Math.cos(elapsed * 0.55) * 0.38,
          0.32 + Math.sin(elapsed * 0.42) * 0.26
        ];
      }
      lamp[0] += (targetLamp[0] - lamp[0]) * 0.12;
      lamp[1] += (targetLamp[1] - lamp[1]) * 0.12;

      const s = stage.getBoundingClientRect();
      const r = widget.getBoundingClientRect();
      if (s.width > 0 && s.height > 0) {
        const scaleX = canvas.width / s.width;
        const scaleY = canvas.height / s.height;
        gl.uniform2f(loc.resolution, canvas.width, canvas.height);
        gl.uniform4f(
          loc.panel,
          (r.left - s.left + r.width * 0.5) * scaleX,
          (r.top - s.top + r.height * 0.5) * scaleY,
          r.width * scaleX,
          r.height * scaleY
        );
        gl.uniform1f(loc.theme, currentTheme === 'dark' ? 1 : 0);
        gl.uniform2f(loc.lamp, lamp[0], lamp[1]);
        gl.uniform1f(loc.time, motionPref.matches ? 0.6 : elapsed);
        gl.uniform1f(loc.dpr, Math.max(0.5, scaleX));
        gl.drawArrays(gl.TRIANGLES, 0, 6);
      }

      if (animated) rafId = requestAnimationFrame(drawFrame);
    }

    function schedule() {
      if (!rafId && gl && !document.hidden) rafId = requestAnimationFrame(drawFrame);
    }

    function resize() {
      if (!gl || !loc) return;
      const b = stage.getBoundingClientRect();
      if (!b.width || !b.height) return;
      const dpr = Math.min(window.devicePixelRatio || 1, 1.5);
      canvas.width = Math.max(1, Math.round(b.width * dpr));
      canvas.height = Math.max(1, Math.round(b.height * dpr));
      gl.viewport(0, 0, canvas.width, canvas.height);
      uploadWallpaper();
      schedule();
    }

    try {
      gl = canvas.getContext('webgl', { alpha: false, antialias: true, preserveDrawingBuffer: false });
      if (!gl) return;
      program = gl.createProgram();
      gl.attachShader(program, compile(gl.VERTEX_SHADER, vertexSrc));
      gl.attachShader(program, compile(gl.FRAGMENT_SHADER, fragmentSrc));
      gl.linkProgram(program);
      if (!gl.getProgramParameter(program, gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(program));
      gl.useProgram(program);

      const buf = gl.createBuffer();
      gl.bindBuffer(gl.ARRAY_BUFFER, buf);
      gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([-1, -1, 1, -1, -1, 1, -1, 1, 1, -1, 1, 1]), gl.STATIC_DRAW);
      const pos = gl.getAttribLocation(program, 'position');
      gl.enableVertexAttribArray(pos);
      gl.vertexAttribPointer(pos, 2, gl.FLOAT, false, 0, 0);

      texture = gl.createTexture();
      gl.bindTexture(gl.TEXTURE_2D, texture);
      gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
      gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
      gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
      gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);

      loc = Object.fromEntries(
        ['resolution', 'panel', 'theme', 'lamp', 'scene', 'time', 'dpr'].map((n) => [n, gl.getUniformLocation(program, n)])
      );
      gl.uniform1i(loc.scene, 0);
      document.body.classList.add('optics-ready');
      resize();
    } catch {
      document.body.classList.remove('optics-ready');
      return;
    }

    stage.addEventListener('pointermove', (e) => {
      if (motionPref.matches) return;
      const r = stage.getBoundingClientRect();
      if (!r.width || !r.height) return;
      pointerActive = true;
      targetLamp = [(e.clientX - r.left) / r.width, (e.clientY - r.top) / r.height];
      schedule();
    });
    stage.addEventListener('pointerleave', () => {
      pointerActive = false;
      schedule();
    });

    const cycleBtn = document.getElementById('cycle-backdrop');
    if (cycleBtn) {
      cycleBtn.addEventListener('click', () => {
        paletteIndex = (paletteIndex + 1) % PALETTES.length;
        uploadWallpaper();
        schedule();
      });
    }

    onThemeChange = () => {
      uploadWallpaper();
      schedule();
    };

    const ro = new ResizeObserver(resize);
    ro.observe(stage);
    ro.observe(widget);

    if ('IntersectionObserver' in window) {
      new IntersectionObserver((entries) => {
        inView = entries.some((entry) => entry.isIntersecting);
        if (inView) schedule();
      }, { threshold: 0.05 }).observe(stage);
    }

    document.addEventListener('visibilitychange', () => {
      if (!document.hidden) schedule();
    });
    motionPref.addEventListener('change', () => {
      targetLamp = [0.24, 0.14];
      schedule();
    });
    canvas.addEventListener('webglcontextlost', (e) => {
      e.preventDefault();
      document.body.classList.remove('optics-ready');
    });
  }

  let initialLang = 'ru';
  let initialTheme = 'dark';
  try {
    const qLang = new URLSearchParams(location.search).get('lang');
    const savedLang = localStorage.getItem('delo.site.lang');
    if (qLang && TEXT[qLang]) initialLang = qLang;
    else if (savedLang && TEXT[savedLang]) initialLang = savedLang;

    const qTheme = new URLSearchParams(location.search).get('theme');
    const savedTheme = localStorage.getItem('delo.site.theme');
    if (qTheme === 'light' || qTheme === 'dark') initialTheme = qTheme;
    else if (savedTheme === 'light' || savedTheme === 'dark') initialTheme = savedTheme;
  } catch {}

  applyTheme(initialTheme);
  applyLang(initialLang);
  setupInteractiveWidget();
  setupCardShimmer();
  setupLiquidGlassOptics();

  document.querySelectorAll('[data-lang-btn]').forEach((btn) => {
    btn.addEventListener('click', () => applyLang(btn.dataset.langBtn));
  });
  document.querySelectorAll('[data-theme-btn]').forEach((btn) => {
    btn.addEventListener('click', () => applyTheme(btn.dataset.themeBtn));
  });
})();
