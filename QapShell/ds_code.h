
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