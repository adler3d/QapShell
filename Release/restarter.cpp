// restarter.cpp
// Сборка: cl /std:c++17 /EHsc restarter.cpp
// Использование: restarter.exe <hwnd> <pid> <new_exe_path> [timeout_ms]

#include <windows.h>
#include <string>
#include <cstdio>
#include <cstdlib>
#pragma comment(lib, "User32.lib")

static void log(const wchar_t* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    std::vwprintf(fmt, ap);
    va_end(ap);
    std::wprintf(L"\n");
    std::fflush(stdout);
}

int wmain(int argc, wchar_t** argv) {
    if (argc < 4) {
        std::fwprintf(stderr,
            L"usage: restarter.exe <hwnd> <pid> <new_exe_path> [timeout_ms]\n");
        return 1;
    }

    // Парсим аргументы
    HWND hwnd = reinterpret_cast<HWND>(std::wcstoull(argv[1], nullptr, 0));
    DWORD pid = std::wcstoul(argv[2], nullptr, 10);
    std::wstring new_exe = argv[3];
    DWORD timeout_ms = (argc >= 5) ? std::wcstoul(argv[4], nullptr, 10) : 60000;

    log(L"[restarter] hwnd=0x%p pid=%lu new_exe=%s timeout=%lu",
        hwnd, pid, new_exe.c_str(), timeout_ms);

    // 1. Открываем процесс старого QapShell (для ожидания)
    HANDLE hOld = OpenProcess(SYNCHRONIZE, FALSE, pid);
    if (!hOld) {
        log(L"[restarter] OpenProcess(%lu) failed: %lu", pid, GetLastError());
        // Не критично: можем продолжить без ожидания
    }

    // 2. Шлём WM_CLOSE окну
    if (hwnd && IsWindow(hwnd)) {
        log(L"[restarter] PostMessage(WM_CLOSE) -> hwnd=0x%p", hwnd);
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    } else {
        log(L"[restarter] hwnd=0x%p не валиден, пропускаю WM_CLOSE", hwnd);
    }

    // 3. Ждём завершения процесса
    if (hOld) {
        log(L"[restarter] жду завершения pid=%lu (timeout=%lu ms)", pid, timeout_ms);
        DWORD r = WaitForSingleObject(hOld, timeout_ms);
        if (r == WAIT_OBJECT_0) {
            log(L"[restarter] старый QapShell завершился");
        } else if (r == WAIT_TIMEOUT) {
            log(L"[restarter] таймаут ожидания, продолжаю");
        } else {
            log(L"[restarter] WaitForSingleObject failed: %lu", GetLastError());
        }
        CloseHandle(hOld);
    }

    // 4. Запускаем новый QapShell
    log(L"[restarter] запускаю %s", new_exe.c_str());
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};

    std::wstring cmdline = new_exe;
    BOOL ok = CreateProcessW(
        nullptr,
        &cmdline[0],
        nullptr, nullptr, FALSE,
        CREATE_NEW_PROCESS_GROUP,  // отвязываем от restarter
        nullptr, nullptr,
        &si, &pi);

    if (!ok) {
        log(L"[restarter] CreateProcess failed: %lu", GetLastError());
        return 1;
    }

    log(L"[restarter] новый QapShell запущен, pid=%lu", pi.dwProcessId);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}