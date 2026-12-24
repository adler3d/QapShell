#include <tlhelp32.h>
#include <psapi.h>

struct LogEntry {
  string timestamp; // "2026.12.20 12:44:50.331"
  string comment;  // однострочный комментарий (без ведущего пробела)
  string body;   // тело сообщения
};

// Проверка: в позиции pos находится "YYYY.MM.DD HH:MM:SS.mmm" (23 символа)
static bool is_timestamp_at(const string& s, size_t pos) {
  if (pos + 23 > s.size()) return false;
  auto dig = [&](size_t o) {
    char c = s[pos + o];
    return c >= '0' && c <= '9';
  };
  auto ch = [&](size_t o, char c) {
    return pos + o < s.size() && s[pos + o] == c;
  };
  for (int i = 0; i < 4; ++i) if (!dig(i)) return false;
  if (!ch(4, '.')) return false;
  for (int i = 5; i < 7; ++i) if (!dig(i)) return false;
  if (!ch(7, '.')) return false;
  for (int i = 8; i < 10; ++i) if (!dig(i)) return false;
  if (!ch(10, ' ')) return false;
  for (int i = 11; i < 13; ++i) if (!dig(i)) return false;
  if (!ch(13, ':')) return false;
  for (int i = 14; i < 16; ++i) if (!dig(i)) return false;
  if (!ch(16, ':')) return false;
  for (int i = 17; i < 19; ++i) if (!dig(i)) return false;
  if (!ch(19, '.')) return false;
  for (int i = 20; i < 23; ++i) if (!dig(i)) return false;
  return true;
}

// Ищет маркер "---\n<timestamp>" начиная с позиции from в обратную сторону.
// Возвращает позицию начала "---" или npos.
static size_t rfind_marker(const string& s, size_t from) {
  // Ищем "---\n" справа налево. string::rfind умеет искать с позиции.
  size_t search_end = from;
  while (true) {
    size_t dash = s.rfind("---\n", search_end);
    if (dash == string::npos) return string::npos;

    bool at_line_start = (dash == 0) || (s[dash - 1] == '\n');
    if (at_line_start) {
      size_t ts = dash + 4;
      if (is_timestamp_at(s, ts)) {
        size_t after = ts + 23;
        // после таймстемпа допустимо: конец строки, '\r', '\n', или пробел (комментарий)
        if (after >= s.size() ||
          s[after] == '\n' || s[after] == '\r' || s[after] == ' ')
          return dash;
      }
    }
    if (dash == 0) return string::npos;
    search_end = dash - 1;
  }
}

LogEntry get_last_message(const string& log) {
  LogEntry r;

  size_t marker = rfind_marker(log, log.size());
  if (marker == string::npos) return r;

  size_t ts_start = marker + 4;
  r.timestamp = log.substr(ts_start, 23);

  // Разбор после таймстемпа: возможен ' ' + комментарий до конца строки
  size_t i = ts_start + 23;
  if (i < log.size() && log[i] == ' ') {
    ++i;
    size_t line_end = log.find('\n', i);
    if (line_end == string::npos) line_end = log.size();
    size_t ce = line_end;
    if (ce > i && log[ce - 1] == '\r') --ce;
    r.comment = log.substr(i, ce - i);
    i = line_end;
    if (i < log.size() && log[i] == '\n') ++i;
  } else {
    if (i < log.size() && log[i] == '\r') ++i;
    if (i < log.size() && log[i] == '\n') ++i;
  }

  // Тело — до конца лога (это последнее сообщение), с отрезанием хвостовых \r\n
  size_t end = log.size();
  if (end > i && log[end - 1] == '\n') --end;
  if (end > i && log[end - 1] == '\r') --end;

  r.body = log.substr(i, end - i);
  return r;
}

#include <windows.h>
#include <string>
#include <vector>

// Запускает команду через cmd.exe /c и возвращает stdout (+ опционально stderr).
// Никакого окна. Никаких временных файлов.
// command — строка как для system(), напр.: "dir C:\\Windows" или "echo hi & whoami"
static std::string run_cmd_capture(const std::string& command, bool merge_stderr = true) {
  std::string result;
  if(command.substr(0,4)=="fgc "){return file_get_contents(command.substr(4));}
  // Собираем командную строку: cmd.exe /c "<command>"
  // ВАЖНО: CreateProcessA принимает lpCommandLine, который может модифицировать буфер — копируем.
  std::string cmdline = "cmd.exe /c " + command;
  std::vector<char> cmdbuf(cmdline.begin(), cmdline.end());
  cmdbuf.push_back('\0');

  SECURITY_ATTRIBUTES sa{};
  sa.nLength = sizeof(sa);
  sa.bInheritHandle = TRUE;

  HANDLE hRead = nullptr, hWrite = nullptr;
  if (!CreatePipe(&hRead, &hWrite, &sa, 0)) return result;

  // Важно: читающий конец не должен наследоваться дочерним процессом
  SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

  STARTUPINFOA si{};
  si.cb = sizeof(si);
  si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
  si.wShowWindow = command=="cmd"?SW_SHOW:SW_HIDE;
  si.hStdOutput = hWrite;
  si.hStdError = merge_stderr ? hWrite : hWrite; // для простоты оба в один пайп
  si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);

  PROCESS_INFORMATION pi{};
  DWORD flags = command=="cmd"?0:CREATE_NO_WINDOW;

  BOOL ok = CreateProcessA(
    nullptr,
    cmdbuf.data(),
    nullptr, nullptr,
    TRUE,       // наследовать hStdOutput/hStdError
    flags,
    nullptr, nullptr,
    &si, &pi);

  // Закрываем записывающий конец в родителе — иначе ReadFile будет ждать вечно
  CloseHandle(hWrite);

  if (ok) {
    // Читаем, пока дочерний процесс жив и пишет в пайп
    char buf[4096];
    DWORD n = 0;
    while (ReadFile(hRead, buf, sizeof(buf), &n, nullptr) && n > 0) {
      result.append(buf, n);
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
  }

  CloseHandle(hRead);
  return result;
}

// Перекодировать строку из одной кодовой страницы в другую.
// from_cp / to_cp — например CP_OEMCP (866) и CP_ACP (1251).
static std::string convert_cp(const std::string& in, UINT from_cp, UINT to_cp) {
  if (in.empty()) return in;

  // 1) многобайтовая -> wide
  int wlen = MultiByteToWideChar(from_cp, 0, in.data(), (int)in.size(), nullptr, 0);
  if (wlen <= 0) return in;
  std::wstring w(wlen, L'\0');
  MultiByteToWideChar(from_cp, 0, in.data(), (int)in.size(), w.data(), wlen);

  // 2) wide -> многобайтовая
  int mlen = WideCharToMultiByte(to_cp, 0, w.data(), wlen, nullptr, 0, nullptr, nullptr);
  if (mlen <= 0) return in;
  std::string out(mlen, '\0');
  WideCharToMultiByte(to_cp, 0, w.data(), wlen, out.data(), mlen, nullptr, nullptr);
  return out;
}

// Перекодировать UTF-8 строку в Windows-1251 (CP_ACP на русской Windows).
// Непереводимые символы (эмодзи, редкая типографика и т.п.) заменяются на '?'.
static std::string utf8_to_cp1251(const std::string& in) {
  if (in.empty()) return in;

  // 1) UTF-8 -> wide
  int wlen = MultiByteToWideChar(CP_UTF8, 0, in.data(), (int)in.size(), nullptr, 0);
  if (wlen <= 0) return in;
  std::wstring w(wlen, L'\0');
  MultiByteToWideChar(CP_UTF8, 0, in.data(), (int)in.size(), w.data(), wlen);

  // 2) wide -> CP_ACP (1251 на русской Windows)
  int mlen = WideCharToMultiByte(CP_ACP, 0, w.data(), wlen, nullptr, 0, nullptr, nullptr);
  if (mlen <= 0) return in;
  std::string out(mlen, '\0');
  WideCharToMultiByte(CP_ACP, 0, w.data(), wlen, out.data(), mlen, nullptr, nullptr);
  return out;
}

// Разбить командную строку на "программа" и "всё остальное".
// Учитывает кавычки: "C:\Program Files\foo.exe" arg1 "arg 2"
static void split_program(const std::string& cmd, std::string& prog, std::string& args) {
  size_t i = 0, n = cmd.size();
  while (i < n && (cmd[i] == ' ' || cmd[i] == '\t')) ++i;
  if (i >= n) { prog.clear(); args.clear(); return; }

  if (cmd[i] == '"') {
    ++i;
    size_t start = i;
    while (i < n && cmd[i] != '"') ++i;
    prog = cmd.substr(start, i - start);
    if (i < n) ++i; // пропустить закрывающую кавычку
  } else {
    size_t start = i;
    while (i < n && cmd[i] != ' ' && cmd[i] != '\t') ++i;
    prog = cmd.substr(start, i - start);
  }
  while (i < n && (cmd[i] == ' ' || cmd[i] == '\t')) ++i;
  args = cmd.substr(i);
}

// Запустить программу напрямую (без cmd.exe), захватить stdout+stderr.
// Рабочая директория — текущая (включая UNC). Окна нет.
static std::string run_prog_capture(const std::string& command) {
  std::string prog, args;
  split_program(command, prog, args);
  if (prog.empty()) return {};

  // lpCommandLine: "prog" args — CreateProcess хочет, чтобы argv[0] был в строке
  std::string cmdline = "\"" + prog + "\"";
  if (!args.empty()) cmdline += " " + args;
  std::vector<char> cmdbuf(cmdline.begin(), cmdline.end());
  cmdbuf.push_back('\0');

  SECURITY_ATTRIBUTES sa{};
  sa.nLength = sizeof(sa);
  sa.bInheritHandle = TRUE;

  HANDLE hRead = nullptr, hWrite = nullptr;
  if (!CreatePipe(&hRead, &hWrite, &sa, 0)) return {};
  SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

  STARTUPINFOA si{};
  si.cb = sizeof(si);
  si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
  si.wShowWindow = SW_HIDE;
  si.hStdOutput = hWrite;
  si.hStdError = hWrite;
  si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);

  PROCESS_INFORMATION pi{};
  BOOL ok = CreateProcessA(
    nullptr, cmdbuf.data(),
    nullptr, nullptr,
    TRUE,
    CREATE_NO_WINDOW,
    nullptr,
    nullptr,     // lpCurrentDirectory = nullptr => наследуем текущую (в т.ч. UNC)
    &si, &pi);

  CloseHandle(hWrite);

  std::string result;
  if (ok) {
    char buf[4096];
    DWORD n = 0;
    while (ReadFile(hRead, buf, sizeof(buf), &n, nullptr) && n > 0)
      result.append(buf, n);
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
  }
  CloseHandle(hRead);
  return result;
}

std::wstring get_exe() {
  wchar_t buf[MAX_PATH];
  DWORD n = GetModuleFileNameW(nullptr, buf, MAX_PATH);
  if (n == 0 || n == MAX_PATH) return L"";
  return std::wstring(buf,n);
}

std::wstring get_exe_dir() {
  wchar_t buf[MAX_PATH];
  DWORD n = GetModuleFileNameW(nullptr, buf, MAX_PATH);
  if (n == 0 || n == MAX_PATH) return L"";
  std::wstring s(buf, n);
  auto pos = s.find_last_of(L"\\/");
  return (pos == std::wstring::npos) ? L"" : s.substr(0, pos);
}

// В QapShell, когда сборка завершена успешно:
void restart_self(HWND hwnd, const std::wstring& new_exe_path) {
  // Сохраняем состояние
  //save_state();
  auto exe_dir=get_exe_dir();
  // Формируем командную строку
  wchar_t cmd[1024];
  swprintf_s(cmd, L"\"%s\\restarter.exe\" 0x%p %lu \"%s\"",
    exe_dir.c_str(), hwnd, GetCurrentProcessId(), new_exe_path.c_str());

  STARTUPINFOW si{};
  si.cb = sizeof(si);
  PROCESS_INFORMATION pi{};
  std::wstring cmdline = cmd;

  // Запускаем restarter.exe отвязанным
  BOOL ok = CreateProcessW(
    nullptr,
    &cmdline[0],
    nullptr, nullptr, FALSE,
    CREATE_BREAKAWAY_FROM_JOB | CREATE_NEW_PROCESS_GROUP,
    nullptr, nullptr,
    &si, &pi);

  if (!ok) {
    // fallback: без BREAKAWAY (если job не разрешает)
    ok = CreateProcessW(
      nullptr,
      &cmdline[0],
      nullptr, nullptr, FALSE,
      CREATE_NEW_PROCESS_GROUP,
      nullptr, nullptr,
      &si, &pi);
  }

  if (ok) {
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
  }

  // Завершаем QapShell
  PostQuitMessage(0);
}

std::wstring inc_exe_version(const std::wstring& exe_path) {
  // Отделяем директорию и имя файла
  auto slash = exe_path.find_last_of(L"\\/");
  std::wstring dir = (slash == std::wstring::npos) ? L"" : exe_path.substr(0, slash + 1);
  std::wstring name = (slash == std::wstring::npos) ? exe_path : exe_path.substr(slash + 1);

  // Отделяем расширение (.exe)
  auto dot = name.find_last_of(L'.');
  std::wstring stem = (dot == std::wstring::npos) ? name : name.substr(0, dot);
  std::wstring ext = (dot == std::wstring::npos) ? L"" : name.substr(dot);

  // Ищем "V<число>" в stem. Ищем последнее вхождение 'V' или 'v',
  // за которым идут только цифры до конца stem.
  // Пример: "QapShellV25" -> префикс "QapShellV", число "25".
  // Если "V" нет или после него не только цифры — возвращаем как есть.
  size_t vpos = std::wstring::npos;
  for (size_t i = stem.size(); i-- > 0; ) {
    wchar_t c = stem[i];
    if (c == L'V' || c == L'v') { vpos = i; break; }
    if (c < L'0' || c > L'9') break; // не цифра и не V — стоп
  }
  if (vpos == std::wstring::npos || vpos + 1 >= stem.size()) {
    return exe_path; // не нашли версию — возвращаем как есть
  }
  std::wstring num_str = stem.substr(vpos + 1);
  if (num_str.empty()) return exe_path;
  // Проверяем, что все символы — цифры
  for (wchar_t c : num_str) {
    if (c < L'0' || c > L'9') return exe_path;
  }
  // Парсим число и увеличиваем
  unsigned long long num = 0;
  for (wchar_t c : num_str) num = num * 10 + (c - L'0');
  num += 1;
  std::wstring new_num = std::to_wstring(num);
  // Собираем новый stem: префикс до V + 'V' + новое число
  std::wstring new_stem = stem.substr(0, vpos) + L'V' + new_num;
  return dir + new_stem + ext;
}
// UTF-8 <-> UTF-16
std::string wstring2string(const std::wstring& w) {
  if (w.empty()) return {};
  int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
  if (n <= 0) return {};
  std::string s(n, '\0');
  WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), &s[0], n, nullptr, nullptr);
  return s;
}

std::wstring string2wstring(const std::string& s) {
  if (s.empty()) return {};
  int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
  if (n <= 0) return {};
  std::wstring w(n, L'\0');
  MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n);
  return w;
}

// ANSI <-> UTF-16 (для путей, если нужно)
std::string wstring2string_ansi(const std::wstring& w) {
  if (w.empty()) return {};
  int n = WideCharToMultiByte(CP_ACP, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
  if (n <= 0) return {};
  std::string s(n, '\0');
  WideCharToMultiByte(CP_ACP, 0, w.data(), (int)w.size(), &s[0], n, nullptr, nullptr);
  return s;
}

std::wstring string2wstring_ansi(const std::string& s) {
  if (s.empty()) return {};
  int n = MultiByteToWideChar(CP_ACP, 0, s.data(), (int)s.size(), nullptr, 0);
  if (n <= 0) return {};
  std::wstring w(n, L'\0');
  MultiByteToWideChar(CP_ACP, 0, s.data(), (int)s.size(), &w[0], n);
  return w;
}
/*
constexpr auto WM_BUILD_DONE=WM_USER+31456;
std::atomic<bool> g_build_thread_runned=false;
std::atomic<bool> g_build_thread_need_kill=false;
std::atomic<DWORD> g_build_thread_exit_code=DWORD(0);
std::mutex g_build_thread_mtx;
string g_build_thread_buff;

bool try_start_build() {
  bool expected=false;
  return g_build_thread_runned.compare_exchange_strong(expected,true);
}

struct BuildGuard {
  ~BuildGuard() { g_build_thread_runned = false; }
};

// Поток сборки
void build_thread(std::string build_cmd, HWND main_hwnd) {
  // 1. Запускаем msbuild с pipe
  QapAssert(g_build_thread_runned);
  BuildGuard build_guard;
  if(g_build_thread_need_kill){
    g_build_thread_runned=false;
    g_build_thread_exit_code=-31456-32;
    return;
  }
  SECURITY_ATTRIBUTES sa{ sizeof(sa), nullptr, TRUE };
  HANDLE hRead, hWrite;
  CreatePipe(&hRead, &hWrite, &sa, 0);
  SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

  STARTUPINFOA si{}; si.cb = sizeof(si);
  si.dwFlags = STARTF_USESTDHANDLES;
  si.hStdOutput = hWrite;
  si.hStdError = hWrite;
  PROCESS_INFORMATION pi{};

  std::string cmdline = build_cmd;
  BOOL ok = CreateProcessA(nullptr, &cmdline[0], nullptr, nullptr,
    TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
  CloseHandle(hWrite);

  if (!ok) {
    // ошибка
    g_build_thread_runned=false;
    g_build_thread_exit_code=-31456;
    {
      std::lock_guard<std::mutex> lock{g_build_thread_mtx};
      g_build_thread_buff+="\n can't create process for build_thread: "+string(build_cmd.c_str())+"\n";
    }
    return;
  }
  тут надо запустить тред2 который будет собирать метрики cl.exe и link.exe типа потребления памяти и проца.
    затем тред2 должен зажимать свой мьютекс и складывать эти метрики в вектор метрик.

  // 2. Читаем вывод и пишем в лог
  char buf[4096];
  DWORD n;
  while (ReadFile(hRead, buf, sizeof(buf) - 1, &n, nullptr) && n > 0) {
    buf[n] = 0;
    if(g_build_thread_need_kill){
      тут надо завершить дерево процессов как-то... может через TerminateProcess?
      g_build_thread_runned=false;
      g_build_thread_exit_code=-31456-16;
      return;
    }
    {
      std::lock_guard<std::mutex> lock{g_build_thread_mtx};
      g_build_thread_buff+=buf;
    }
    // append to log, notify UI
  }

  WaitForSingleObject(pi.hProcess, INFINITE);
  DWORD exit_code = 0;
  GetExitCodeProcess(pi.hProcess, &exit_code);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  CloseHandle(hRead);

  g_build_thread_runned=false;
  g_build_thread_exit_code=exit_code;
  // 3. Сообщить UI о завершении
  PostMessageA(main_hwnd, WM_BUILD_DONE, exit_code, 0);
}*/


// ---- Глобалы ----
constexpr auto WM_BUILD_DONE = WM_USER + 31456;
std::atomic<bool> g_build_thread_done{false};
std::atomic<bool> g_build_thread_runned{false};
std::atomic<bool> g_build_thread_need_kill{false};
std::atomic<DWORD> g_build_thread_exit_code{0};
std::mutex g_build_thread_mtx;
std::string g_build_thread_buff;

struct BuildMetric {
  DWORD pid=0;
  std::wstring name;
  SIZE_T workingSet=0;
  SIZE_T privateBytes=0;
  ULONGLONG cpuTime; // 100ns units
};
std::mutex g_metrics_mtx;
std::vector<BuildMetric> g_metrics;
std::atomic<bool> g_monitor_stop{false};

// ---- Утилиты ----

bool try_start_build() {
  bool expected = false;
  return g_build_thread_runned.compare_exchange_strong(expected, true);
}

struct BuildGuard {
  ~BuildGuard() { g_build_thread_runned = false; }
};

// ---- Мониторинг cl.exe/link.exe ----
void monitor_thread() {
  while (!g_monitor_stop.load()) {
    std::vector<BuildMetric> local;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap != INVALID_HANDLE_VALUE) {
      PROCESSENTRY32W pe{}; pe.dwSize = sizeof(pe);
      if (Process32FirstW(snap, &pe)) {
        do {
          std::wstring name = pe.szExeFile;
          if (_wcsicmp(name.c_str(), L"cl.exe") != 0 &&
            _wcsicmp(name.c_str(), L"link.exe") != 0) continue;
          HANDLE hProc = OpenProcess(
            PROCESS_QUERY_INFORMATION | PROCESS_VM_READ,
            FALSE, pe.th32ProcessID);
          if (!hProc) continue;
          PROCESS_MEMORY_COUNTERS_EX pmc{}; pmc.cb = sizeof(pmc);
          if (GetProcessMemoryInfo(hProc, (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
            BuildMetric m;
            m.pid = pe.th32ProcessID;
            m.name = name;
            m.workingSet = pmc.WorkingSetSize;
            m.privateBytes = pmc.PrivateUsage;
            FILETIME ct, et, kt, ut;
            if (GetProcessTimes(hProc, &ct, &et, &kt, &ut)) {
              ULARGE_INTEGER k, u;
              k.LowPart = kt.dwLowDateTime; k.HighPart = kt.dwHighDateTime;
              u.LowPart = ut.dwLowDateTime; u.HighPart = ut.dwHighDateTime;
              m.cpuTime = k.QuadPart + u.QuadPart;
            } else {
              m.cpuTime = 0;
            }
            local.push_back(m);
          }
          CloseHandle(hProc);
        } while (Process32NextW(snap, &pe));
      }
      CloseHandle(snap);
    }
    {
      std::lock_guard<std::mutex> lock(g_metrics_mtx);
      g_metrics = std::move(local);
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
  }
}

// ---- Поток сборки ----
void build_thread(std::wstring build_cmd, HWND main_hwnd) {
  BuildGuard guard;
  if (g_build_thread_need_kill) {
    {
      std::lock_guard<std::mutex> lock(g_build_thread_mtx);
      g_build_thread_buff += "\nbuild_thread g_build_thread_need_kill=true so exiting\n";
    }
    g_build_thread_exit_code = 0xFFFFFFFE; // killed
    PostMessageW(main_hwnd, WM_BUILD_DONE, 0xFFFFFFFE, 0);
    return;
  }

  // Job Object для убийства дерева
  HANDLE hJob = CreateJobObjectW(nullptr, nullptr);
  if (hJob) {
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli{};
    jeli.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    SetInformationJobObject(hJob, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli));
  }

  // Pipe
  SECURITY_ATTRIBUTES sa{ sizeof(sa), nullptr, TRUE };
  HANDLE hRead = nullptr, hWrite = nullptr;
  if (!CreatePipe(&hRead, &hWrite, &sa, 0)) {
    {
      std::lock_guard<std::mutex> lock(g_build_thread_mtx);
      g_build_thread_buff += "\ncan't create CreatePipe for process for build_thread\n";
    }
    if (hJob) CloseHandle(hJob);
    g_build_thread_exit_code = 0xFFFFFFFD;
    PostMessageW(main_hwnd, WM_BUILD_DONE, 0xFFFFFFFD, 0);
    return;
  }
  SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

  STARTUPINFOW si{}; si.cb = sizeof(si);
  si.dwFlags = STARTF_USESTDHANDLES;
  si.hStdOutput = hWrite;
  si.hStdError = hWrite;
  PROCESS_INFORMATION pi{};

  std::wstring cmdline = build_cmd;
  BOOL ok = CreateProcessW(
    nullptr, &cmdline[0], nullptr, nullptr,
    TRUE,
    CREATE_NO_WINDOW | CREATE_SUSPENDED, // suspend, чтобы успеть в job
    nullptr, nullptr, &si, &pi);
  CloseHandle(hWrite);

  if (!ok) {
    CloseHandle(hRead);
    if (hJob) CloseHandle(hJob);
    g_build_thread_exit_code = 0xFFFFFFFC;
    {
      std::lock_guard<std::mutex> lock(g_build_thread_mtx);
      g_build_thread_buff += "\ncan't create process for build_thread\n";
    }
    PostMessageW(main_hwnd, WM_BUILD_DONE, 0xFFFFFFFC, 0);
    return;
  }
  g_build_thread_done=false;
  if (hJob) {
    AssignProcessToJobObject(hJob, pi.hProcess); // может fail, не критично
  }
  ResumeThread(pi.hThread);

  // Запускаем монитор
  g_monitor_stop = false;
  std::thread mon(monitor_thread);

  // Читаем вывод
  char buf[4096];
  DWORD n;
  while (ReadFile(hRead, buf, sizeof(buf) - 1, &n, nullptr) && n > 0) {
    buf[n] = 0;
    if (g_build_thread_need_kill) {
      if (hJob) TerminateJobObject(hJob, 1);
      else TerminateProcess(pi.hProcess, 1);
      break;
    }
    {
      std::lock_guard<std::mutex> lock(g_build_thread_mtx);
      g_build_thread_buff += buf;
    }
  }

  WaitForSingleObject(pi.hProcess, INFINITE);
  DWORD exit_code = 0;
  GetExitCodeProcess(pi.hProcess, &exit_code);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  CloseHandle(hRead);
  if (hJob) CloseHandle(hJob);

  // Останавливаем монитор
  g_monitor_stop = true;
  mon.join();
  {
    std::lock_guard<std::mutex> lock(g_metrics_mtx);
    g_metrics.clear();
  }

  g_build_thread_exit_code=exit_code;
  g_build_thread_done=true;
  PostMessageW(main_hwnd, WM_BUILD_DONE, exit_code, 0);
}

/*
// Раз в 200 мс:
{
    std::lock_guard<std::mutex> lock(g_build_thread_mtx);
    // g_build_thread_buff — новый текст, добавить в лог
    // (и очистить буфер, чтобы не рос бесконечно)
}
{
    std::lock_guard<std::mutex> lock(g_metrics_mtx);
    // g_metrics — обновить отображение
}
*/

std::wstring to_hex(uintptr_t v) {
  wchar_t buf[32];
  swprintf_s(buf, L"%llX", (unsigned long long)v);
  return buf;
}/*
void start_restarter(){
  std::wstring exe_dir = get_exe_dir();
  std::wstring restarter = exe_dir + L"\\restarter.exe";
  std::wstring cmd = L"\"" + restarter + L"\" 0x" +
      to_hex((uintptr_t)main_hwnd) + L" " +
      std::to_wstring(GetCurrentProcessId()) + L" \"" +
      new_exe_path + L"\"";
}*/