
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