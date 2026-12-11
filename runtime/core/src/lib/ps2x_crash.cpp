// sho patch 0119: a crash names where it happened. The log (sho_run.log) gets the exception, the faulting
// address as module+offset, the thread, and the call stack as module+offset lines, so a crash on the player's PC
// can be traced to a source line with the build's .pdb (llvm-symbolizer --obj=sho.exe 0x<offset>). Nothing else
// changes: Windows' own crash handling (the "stopped working" report) still follows.
// Kept in its own file: windows.h clashes with raylib's names elsewhere.
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

// sho patch 0128: also where the game (EE) code was, with the function's name when sho_names_us.csv has it
extern std::atomic<const uint32_t *> g_ps2xSamplePc;           // &pc of the running guest thread (ps2_vif1_interpreter.cpp)
const char *ps2xGuestNameFor(uint32_t addr, uint32_t *offset); // (ps2x_names.cpp; doesn't allocate)

[[maybe_unused]] static int describeGuestPc(char *out, size_t size)
{
    const uint32_t *p = g_ps2xSamplePc.load(std::memory_order_relaxed);
    if (!p)
        return 0;
    const uint32_t pc = *p;
    uint32_t off = 0;
    const char *name = ps2xGuestNameFor(pc, &off);
    return name ? std::snprintf(out, size, "[crash] game code last at pc=0x%x (%s+0x%x)\n", pc, name, off)
                : std::snprintf(out, size, "[crash] game code last at pc=0x%x\n", pc);
}

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dbghelp.h> // sho-decomp-clean port 3105: minidump types only; dbghelp.dll is loaded at a crash

namespace
{
    void describeAddress(DWORD64 addr, char *out, size_t size)
    {
        HMODULE mod = nullptr;
        char path[MAX_PATH] = "?";
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               reinterpret_cast<LPCSTR>(addr), &mod) &&
            mod)
        {
            GetModuleFileNameA(mod, path, MAX_PATH);
            const char *name = std::strrchr(path, '\\');
            name = name ? name + 1 : path;
            std::snprintf(out, size, "%s+0x%llx", name,
                          static_cast<unsigned long long>(addr - reinterpret_cast<DWORD64>(mod)));
        }
        else
            std::snprintf(out, size, "0x%llx", static_cast<unsigned long long>(addr));
    }

    const char *exceptionName(DWORD code)
    {
        switch (code)
        {
        case EXCEPTION_ACCESS_VIOLATION: return "access violation";
        case EXCEPTION_STACK_OVERFLOW: return "stack overflow";
        case EXCEPTION_ILLEGAL_INSTRUCTION: return "illegal instruction";
        case EXCEPTION_INT_DIVIDE_BY_ZERO: return "integer divide by zero";
        case EXCEPTION_PRIV_INSTRUCTION: return "privileged instruction";
        case EXCEPTION_IN_PAGE_ERROR: return "in-page error";
        case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: return "array bounds exceeded";
        case 0xC0000409u: return "stack buffer overrun / fast fail";
        case 0xC0000374u: return "heap corruption";
        default: return "exception";
        }
    }

#if defined(_M_X64)
    // sho-decomp-clean port 3105: more about a crash, for crashes the call stack alone can't explain (the mirror-room
    // Options crash, 11-24: a write to address 0x20 reported one instruction after a store in the EE timer update,
    // with a call stack that unwinds into junk). Logged: the registers, the code bytes around the crash address,
    // the raw stack words, any exception chained to this one, and how the exe was built. Saved next to sho.exe:
    // crash.dmp (a small Windows minidump; dbghelp.dll is loaded only now, not linked) and crash_sho.exe, a copy of
    // the exe that crashed, so the dump and the module+offset lines can still be read after the next build.
    // Nothing runs unless the game has already crashed.
    bool readable(const void *p, size_t n)
    {
        MEMORY_BASIC_INFORMATION mbi{};
        if (!p || VirtualQuery(p, &mbi, sizeof mbi) == 0 || mbi.State != MEM_COMMIT)
            return false;
        if ((mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0)
            return false;
        const uintptr_t end = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
        return reinterpret_cast<uintptr_t>(p) + n <= end;
    }

    void dumpCrashDetails(EXCEPTION_POINTERS *ep)
    {
        const CONTEXT &c = *ep->ContextRecord;
        std::fprintf(stderr, "[crash] built %s %s (port 3105)\n", __DATE__, __TIME__);
        std::fprintf(stderr, "[crash] rax=%016llx rbx=%016llx rcx=%016llx rdx=%016llx\n", (unsigned long long)c.Rax,
                     (unsigned long long)c.Rbx, (unsigned long long)c.Rcx, (unsigned long long)c.Rdx);
        std::fprintf(stderr, "[crash] rsi=%016llx rdi=%016llx rbp=%016llx rsp=%016llx\n", (unsigned long long)c.Rsi,
                     (unsigned long long)c.Rdi, (unsigned long long)c.Rbp, (unsigned long long)c.Rsp);
        std::fprintf(stderr, "[crash] r8 =%016llx r9 =%016llx r10=%016llx r11=%016llx\n", (unsigned long long)c.R8,
                     (unsigned long long)c.R9, (unsigned long long)c.R10, (unsigned long long)c.R11);
        std::fprintf(stderr, "[crash] r12=%016llx r13=%016llx r14=%016llx r15=%016llx\n", (unsigned long long)c.R12,
                     (unsigned long long)c.R13, (unsigned long long)c.R14, (unsigned long long)c.R15);
        std::fprintf(stderr, "[crash] rip=%016llx eflags=%08lx; context rip %s the exception address\n",
                     (unsigned long long)c.Rip, (unsigned long)c.EFlags,
                     c.Rip == reinterpret_cast<DWORD64>(ep->ExceptionRecord->ExceptionAddress) ? "is" : "is NOT");
        for (const EXCEPTION_RECORD *er = ep->ExceptionRecord->ExceptionRecord; er; er = er->ExceptionRecord)
        {
            char where[512];
            describeAddress(reinterpret_cast<DWORD64>(er->ExceptionAddress), where, sizeof where);
            std::fprintf(stderr, "[crash] chained exception 0x%08lX at %s\n", (unsigned long)er->ExceptionCode, where);
        }
        const unsigned char *code = reinterpret_cast<const unsigned char *>(c.Rip) - 32;
        if (readable(code, 64))
        {
            char line[64 * 3 + 64];
            int n = std::snprintf(line, sizeof line, "[crash] code at rip-32:");
            for (int i = 0; i < 64 && n < (int)sizeof line - 4; ++i)
                n += std::snprintf(line + n, sizeof line - n, i == 32 ? " [%02x" : (i == 33 ? "] %02x" : " %02x"), code[i]);
            std::fprintf(stderr, "%s\n", line);
        }
        const DWORD64 *stack = reinterpret_cast<const DWORD64 *>(c.Rsp);
        for (int i = 0; i < 64; i += 4)
        {
            if (!readable(stack + i, 32))
                break;
            std::fprintf(stderr, "[crash] rsp+%03x: %016llx %016llx %016llx %016llx\n", i * 8,
                         (unsigned long long)stack[i], (unsigned long long)stack[i + 1],
                         (unsigned long long)stack[i + 2], (unsigned long long)stack[i + 3]);
        }
        std::fflush(stderr);

        // crash.dmp and crash_sho.exe next to the exe
        char exe[MAX_PATH] = {};
        const DWORD len = GetModuleFileNameA(nullptr, exe, MAX_PATH);
        if (len == 0 || len >= MAX_PATH)
            return;
        char dir[MAX_PATH];
        std::memcpy(dir, exe, len + 1);
        char *slash = std::strrchr(dir, '\\');
        if (!slash)
            return;
        slash[1] = '\0';
        char path[MAX_PATH + 32];
        std::snprintf(path, sizeof path, "%scrash_sho.exe", dir);
        if (CopyFileA(exe, path, FALSE))
            std::fprintf(stderr, "[crash] copy of the exe that crashed: %s\n", path);
        using WriteDumpFn = BOOL(WINAPI *)(HANDLE, DWORD, HANDLE, MINIDUMP_TYPE, PMINIDUMP_EXCEPTION_INFORMATION,
                                           PMINIDUMP_USER_STREAM_INFORMATION, PMINIDUMP_CALLBACK_INFORMATION);
        HMODULE dbghelp = LoadLibraryA("dbghelp.dll");
        WriteDumpFn writeDump = dbghelp ? reinterpret_cast<WriteDumpFn>(reinterpret_cast<void *>(
                                              GetProcAddress(dbghelp, "MiniDumpWriteDump")))
                                        : nullptr;
        if (!writeDump)
            return;
        std::snprintf(path, sizeof path, "%scrash.dmp", dir);
        HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE)
            return;
        MINIDUMP_EXCEPTION_INFORMATION info{};
        info.ThreadId = GetCurrentThreadId();
        info.ExceptionPointers = ep;
        info.ClientPointers = FALSE;
        const MINIDUMP_TYPE type = static_cast<MINIDUMP_TYPE>(MiniDumpWithIndirectlyReferencedMemory |
                                                              MiniDumpWithThreadInfo | MiniDumpWithUnloadedModules);
        const BOOL ok = writeDump(GetCurrentProcess(), GetCurrentProcessId(), file, type, &info, nullptr, nullptr);
        CloseHandle(file);
        std::fprintf(stderr, ok ? "[crash] minidump: %s\n" : "[crash] minidump could not be written: %s\n", path);
    }
#endif

    LONG WINAPI onCrash(EXCEPTION_POINTERS *ep)
    {
        static volatile LONG s_once = 0;
        if (InterlockedExchange(&s_once, 1) != 0)
            return EXCEPTION_CONTINUE_SEARCH;
        const EXCEPTION_RECORD *er = ep->ExceptionRecord;
        char where[512];
        describeAddress(reinterpret_cast<DWORD64>(er->ExceptionAddress), where, sizeof where);
        std::fprintf(stderr, "\n[crash] %s (0x%08lX) at %s, thread %lu\n", exceptionName(er->ExceptionCode),
                     static_cast<unsigned long>(er->ExceptionCode), where, static_cast<unsigned long>(GetCurrentThreadId()));
        if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2)
            std::fprintf(stderr, "[crash] %s address 0x%llx\n",
                         er->ExceptionInformation[0] == 0 ? "reading" : (er->ExceptionInformation[0] == 8 ? "executing" : "writing"),
                         static_cast<unsigned long long>(er->ExceptionInformation[1]));
        char guest[400];
        if (describeGuestPc(guest, sizeof guest) > 0)
            std::fputs(guest, stderr); // sho patch 0128
#if defined(_M_X64)
        dumpCrashDetails(ep); // sho-decomp-clean port 3105
        // the call stack, unwound with the modules' own unwind data (no dbghelp)
        CONTEXT ctx = *ep->ContextRecord;
        for (int i = 0; i < 48 && ctx.Rip; ++i)
        {
            describeAddress(ctx.Rip, where, sizeof where);
            std::fprintf(stderr, "[crash]   #%02d %s\n", i, where);
            DWORD64 imageBase = 0;
            PRUNTIME_FUNCTION fe = RtlLookupFunctionEntry(ctx.Rip, &imageBase, nullptr);
            if (!fe)
            {
                // a leaf function: the return address is at the stack pointer
                if (!ctx.Rsp || IsBadReadPtr(reinterpret_cast<void *>(ctx.Rsp), 8))
                    break;
                ctx.Rip = *reinterpret_cast<DWORD64 *>(ctx.Rsp);
                ctx.Rsp += 8;
            }
            else
            {
                void *handlerData = nullptr;
                DWORD64 establisher = 0;
                RtlVirtualUnwind(UNW_FLAG_NHANDLER, imageBase, ctx.Rip, fe, &ctx, &handlerData, &establisher, nullptr);
            }
        }
#endif
        std::fflush(stderr);
        std::fflush(stdout);
        return EXCEPTION_CONTINUE_SEARCH;
    }
}

void ps2xInstallCrashReporter()
{
    SetUnhandledExceptionFilter(onCrash);
}

#elif defined(__linux__) && !defined(__ANDROID__)
#include <csignal>
#include <execinfo.h>
#include <unistd.h>

namespace
{
    void onSignal(int sig, siginfo_t *info, void *)
    {
        const char *name = sig == SIGSEGV ? "segmentation fault" : sig == SIGBUS ? "bus error" : sig == SIGILL ? "illegal instruction"
                                                                     : sig == SIGFPE ? "arithmetic error" : "abort";
        char line[160];
        const int n = std::snprintf(line, sizeof line, "\n[crash] %s (signal %d), address %p\n", name, sig, info ? info->si_addr : nullptr);
        if (n > 0)
        {
            ssize_t w = write(2, line, static_cast<size_t>(n));
            (void)w;
        }
        char guest[400];
        const int g = describeGuestPc(guest, sizeof guest); // sho patch 0128
        if (g > 0)
        {
            ssize_t w = write(2, guest, static_cast<size_t>(g < (int)sizeof guest ? g : (int)sizeof guest - 1));
            (void)w;
        }
        void *frames[48];
        const int count = backtrace(frames, 48);
        backtrace_symbols_fd(frames, count, 2);
        signal(sig, SIG_DFL);
        raise(sig);
    }
}

void ps2xInstallCrashReporter()
{
    struct sigaction sa{};
    sa.sa_sigaction = onSignal;
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
    sigemptyset(&sa.sa_mask);
    for (int sig : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT})
        sigaction(sig, &sa, nullptr);
}

#else
void ps2xInstallCrashReporter() {}
#endif
