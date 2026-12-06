// port 5549d (TEST TOOL, not part of the game): start a program under a debugger and, if Windows kills it with a
// fail-fast (CoreMessaging.dll 0xE0464645 inside the window start-up, 12-03) or any crash nobody handles, write a full
// crash dump and a text file with every thread's call stack (module + offset). No admin rights, no downloads: WER's
// LocalDumps needs HKLM, and a fail-fast skips the game's own crash reporter, but it does reach an attached debugger.
//   crashcatch.exe <dump folder> <program.exe> [arguments...]
// Exit code: the program's own. Files: <dump folder>\crash_<time>_<pid>.dmp and .txt (only when it crashed).
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>
#include <psapi.h>
#include <cstdio>
#include <cwchar>
#include <map>
#include <string>
#include <vector>

static std::wstring quote(const wchar_t *s)
{
    std::wstring r = L"\"";
    for (const wchar_t *p = s; *p; ++p)
    {
        if (*p == L'"')
            r += L'\\';
        r += *p;
    }
    return r + L"\"";
}

static std::wstring moduleAt(HANDLE proc, DWORD64 addr, DWORD64 *base)
{
    HMODULE mods[1024];
    DWORD need = 0;
    if (EnumProcessModulesEx(proc, mods, sizeof mods, &need, LIST_MODULES_ALL))
        for (DWORD i = 0; i < need / sizeof(HMODULE) && i < 1024; ++i)
        {
            MODULEINFO mi{};
            if (!GetModuleInformation(proc, mods[i], &mi, sizeof mi))
                continue;
            const DWORD64 b = reinterpret_cast<DWORD64>(mi.lpBaseOfDll);
            if (addr >= b && addr < b + mi.SizeOfImage)
            {
                wchar_t name[MAX_PATH] = L"?";
                GetModuleBaseNameW(proc, mods[i], name, MAX_PATH);
                *base = b;
                return name;
            }
        }
    *base = 0;
    return L"?";
}

static void walk(FILE *out, HANDLE proc, HANDLE thread, DWORD tid, const CONTEXT *given)
{
    CONTEXT ctx{};
    ctx.ContextFlags = CONTEXT_FULL;
    if (given)
        ctx = *given;
    else if (!GetThreadContext(thread, &ctx))
    {
        std::fprintf(out, "thread %lu: no context (%lu)\n", tid, GetLastError());
        return;
    }
    STACKFRAME64 f{};
    f.AddrPC.Offset = ctx.Rip;
    f.AddrPC.Mode = AddrModeFlat;
    f.AddrFrame.Offset = ctx.Rbp;
    f.AddrFrame.Mode = AddrModeFlat;
    f.AddrStack.Offset = ctx.Rsp;
    f.AddrStack.Mode = AddrModeFlat;
    std::fprintf(out, "thread %lu%s\n", tid, given ? "  <== the one that crashed" : "");
    for (int n = 0; n < 64; ++n)
    {
        if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, proc, thread, &f, &ctx, nullptr, SymFunctionTableAccess64, SymGetModuleBase64, nullptr))
            break;
        if (!f.AddrPC.Offset)
            break;
        DWORD64 base = 0;
        const std::wstring mod = moduleAt(proc, f.AddrPC.Offset, &base);
        char symBuf[sizeof(SYMBOL_INFO) + 256] = {};
        auto *sym = reinterpret_cast<SYMBOL_INFO *>(symBuf);
        sym->SizeOfStruct = sizeof(SYMBOL_INFO);
        sym->MaxNameLen = 255;
        DWORD64 disp = 0;
        const bool named = SymFromAddr(proc, f.AddrPC.Offset, &disp, sym) != FALSE;
        std::fprintf(out, "  #%02d %ls+0x%llx", n, mod.c_str(), static_cast<unsigned long long>(f.AddrPC.Offset - base));
        if (named)
            std::fprintf(out, "  (%s+0x%llx)", sym->Name, static_cast<unsigned long long>(disp));
        std::fprintf(out, "\n");
    }
}

int wmain(int argc, wchar_t **argv)
{
    if (argc < 3)
    {
        std::fwprintf(stderr, L"usage: crashcatch.exe <dump folder> <program.exe> [arguments...]\n");
        return 2;
    }
    const std::wstring dir = argv[1];
    CreateDirectoryW(dir.c_str(), nullptr);
    std::wstring cmd = quote(argv[2]);
    for (int i = 3; i < argc; ++i)
        cmd += L" " + quote(argv[i]);
    SetEnvironmentVariableW(L"_NO_DEBUG_HEAP", L"1"); // the program's heap as without a debugger (same timing)
    STARTUPINFOW si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    std::vector<wchar_t> buf(cmd.begin(), cmd.end());
    buf.push_back(0);
    if (!CreateProcessW(nullptr, buf.data(), nullptr, nullptr, TRUE, DEBUG_ONLY_THIS_PROCESS, nullptr, nullptr, &si, &pi))
    {
        std::fwprintf(stderr, L"[crashcatch] could not start %ls (%lu)\n", argv[2], GetLastError());
        return 2;
    }
    std::map<DWORD, HANDLE> threads;
    threads[pi.dwThreadId] = pi.hThread;
    bool symbols = false;
    DWORD exitCode = 0;
    for (;;)
    {
        DEBUG_EVENT ev{};
        if (!WaitForDebugEvent(&ev, INFINITE))
            break;
        DWORD cont = DBG_CONTINUE;
        switch (ev.dwDebugEventCode)
        {
        case CREATE_PROCESS_DEBUG_EVENT:
            if (ev.u.CreateProcessInfo.hFile)
                CloseHandle(ev.u.CreateProcessInfo.hFile);
            break;
        case CREATE_THREAD_DEBUG_EVENT:
            threads[ev.dwThreadId] = ev.u.CreateThread.hThread;
            break;
        case EXIT_THREAD_DEBUG_EVENT:
            threads.erase(ev.dwThreadId);
            break;
        case LOAD_DLL_DEBUG_EVENT:
            if (ev.u.LoadDll.hFile)
                CloseHandle(ev.u.LoadDll.hFile);
            break;
        case EXCEPTION_DEBUG_EVENT:
        {
            const EXCEPTION_RECORD &er = ev.u.Exception.ExceptionRecord;
            const DWORD code = er.ExceptionCode;
            const bool fatal = !ev.u.Exception.dwFirstChance || code == 0xE0464645u || code == 0xC0000409u ||
                               code == 0xC0000602u || code == 0xC0000374u;
            if (code == EXCEPTION_BREAKPOINT || code == 0x4000001Fu) // the loader's breakpoint
            {
                cont = DBG_CONTINUE;
                break;
            }
            cont = DBG_EXCEPTION_NOT_HANDLED;
            if (!fatal)
                break;
            SYSTEMTIME t;
            GetLocalTime(&t);
            wchar_t stem[MAX_PATH];
            std::swprintf(stem, MAX_PATH, L"%ls\\crash_%04d%02d%02d_%02d%02d%02d_%lu", dir.c_str(), t.wYear, t.wMonth, t.wDay,
                          t.wHour, t.wMinute, t.wSecond, ev.dwProcessId);
            HANDLE th = threads.count(ev.dwThreadId) ? threads[ev.dwThreadId] : nullptr;
            CONTEXT ctx{};
            ctx.ContextFlags = CONTEXT_FULL;
            if (th)
                GetThreadContext(th, &ctx);
            EXCEPTION_RECORD rec = er;
            EXCEPTION_POINTERS ep{&rec, &ctx};
            MINIDUMP_EXCEPTION_INFORMATION mei{ev.dwThreadId, &ep, FALSE};
            const std::wstring dmp = std::wstring(stem) + L".dmp";
            HANDLE f = CreateFileW(dmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            BOOL dumped = FALSE;
            if (f != INVALID_HANDLE_VALUE)
            {
                dumped = MiniDumpWriteDump(pi.hProcess, ev.dwProcessId, f,
                                           static_cast<MINIDUMP_TYPE>(MiniDumpWithFullMemory | MiniDumpWithHandleData |
                                                                      MiniDumpWithThreadInfo | MiniDumpWithUnloadedModules),
                                           &mei, nullptr, nullptr);
                CloseHandle(f);
            }
            if (!symbols)
                symbols = SymInitialize(pi.hProcess, nullptr, TRUE) != FALSE;
            const std::wstring txt = std::wstring(stem) + L".txt";
            if (FILE *out = _wfopen(txt.c_str(), L"w"))
            {
                DWORD64 base = 0;
                const std::wstring mod = moduleAt(pi.hProcess, reinterpret_cast<DWORD64>(er.ExceptionAddress), &base);
                std::fprintf(out, "[crashcatch] port 5549d: exception 0x%08lx (%s chance) at %ls+0x%llx, thread %lu; dump %s\n",
                             code, ev.u.Exception.dwFirstChance ? "first" : "second", mod.c_str(),
                             static_cast<unsigned long long>(reinterpret_cast<DWORD64>(er.ExceptionAddress) - base), ev.dwThreadId,
                             dumped ? "written" : "NOT written");
                for (DWORD i = 0; i < er.NumberParameters && i < EXCEPTION_MAXIMUM_PARAMETERS; ++i)
                    std::fprintf(out, "  parameter %lu: 0x%llx\n", i, static_cast<unsigned long long>(er.ExceptionInformation[i]));
                if (th)
                    walk(out, pi.hProcess, th, ev.dwThreadId, &ctx);
                for (const auto &kv : threads)
                    if (kv.first != ev.dwThreadId)
                        walk(out, pi.hProcess, kv.second, kv.first, nullptr);
                std::fprintf(out, "modules:\n");
                HMODULE mods[1024];
                DWORD need = 0;
                if (EnumProcessModulesEx(pi.hProcess, mods, sizeof mods, &need, LIST_MODULES_ALL))
                    for (DWORD i = 0; i < need / sizeof(HMODULE) && i < 1024; ++i)
                    {
                        MODULEINFO mi{};
                        wchar_t path[MAX_PATH] = L"?";
                        GetModuleInformation(pi.hProcess, mods[i], &mi, sizeof mi);
                        GetModuleFileNameExW(pi.hProcess, mods[i], path, MAX_PATH);
                        std::fprintf(out, "  %016llx %8lx %ls\n", static_cast<unsigned long long>(reinterpret_cast<DWORD64>(mi.lpBaseOfDll)),
                                     mi.SizeOfImage, path);
                    }
                std::fclose(out);
            }
            std::fwprintf(stderr, L"[crashcatch] port 5549d: the program crashed (0x%08lx): %ls.dmp / .txt\n", code, stem);
            break;
        }
        case EXIT_PROCESS_DEBUG_EVENT:
            exitCode = ev.u.ExitProcess.dwExitCode;
            ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, DBG_CONTINUE);
            CloseHandle(pi.hProcess);
            return static_cast<int>(exitCode);
        default:
            break;
        }
        ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, cont);
    }
    return static_cast<int>(exitCode);
}
