// port 3000: the launcher's few system calls, kept apart from sho_launcher.cpp because windows.h clashes with
// raylib's names (CloseWindow, ShowCursor, DrawText...).
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h> // port 7920: the PSP copy's Open dialog
#include <shellapi.h>
#include <objbase.h> // port 7404: shortcuts (IShellLinkW)
#include <shlobj.h>
#include <shobjidl.h>
#else
#include <cerrno>
#include <cstring>
#include <spawn.h>
#include <unistd.h>
#include <cstdlib>
#include <fstream>
#include <sys/stat.h>
#include <sys/wait.h> // port 11100
#include <cstdio>
extern char **environ;
#endif

namespace fs = std::filesystem;

#if !defined(_WIN32)
// port 11100: Linux helpers for Import PSP Files (a program on PATH, a word quoted for sh, a program's printed line)
static std::string onPath11100(const char *name)
{
    const char *p = std::getenv("PATH");
    std::string all = p ? p : "/usr/local/bin:/usr/bin:/bin";
    size_t s = 0;
    while (s <= all.size())
    {
        size_t e = all.find(':', s);
        if (e == std::string::npos)
            e = all.size();
        const std::string dir = all.substr(s, e - s);
        if (!dir.empty())
        {
            const std::string f = dir + "/" + name;
            if (access(f.c_str(), X_OK) == 0)
                return f;
        }
        s = e + 1;
    }
    return {};
}
static std::string quote11100(const std::string &s)
{
    std::string q = "'";
    for (char c : s)
        q += c == '\'' ? std::string("'\\''") : std::string(1, c);
    return q + "'";
}
static std::string firstLine11100(const std::string &cmd)
{
    std::string out;
    if (FILE *f = popen(cmd.c_str(), "r"))
    {
        char buf[4096];
        while (std::fgets(buf, sizeof buf, f))
            out += buf;
        pclose(f);
    }
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r'))
        out.pop_back();
    const size_t nl = out.find('\n');
    return nl == std::string::npos ? out : out.substr(0, nl);
}
// the exit code file of the job running in a terminal window (the terminal's own exit code isn't the script's)
static std::string g_rcFile11100;
#endif

// the folder launcher.exe is in (build\pc, beside sho.exe)
fs::path shoLauncherExeDir(const char *argv0)
{
    std::error_code ec;
#if defined(_WIN32)
    wchar_t buffer[32768];
    const DWORD n = GetModuleFileNameW(nullptr, buffer, 32768u);
    if (n > 0u && n < 32768u)
        return fs::path(std::wstring(buffer, n)).parent_path();
#else
    const fs::path self = fs::read_symlink("/proc/self/exe", ec);
    if (!ec && !self.empty())
        return self.parent_path();
#endif
    if (argv0 && *argv0)
        return fs::absolute(argv0, ec).parent_path();
    return fs::current_path(ec);
}

// starts the game (sho.exe) in its own folder and doesn't wait for it; why: what went wrong
bool shoLauncherStartGame(const fs::path &exe, std::string &why)
{
#if defined(_WIN32)
    std::wstring cmd = L"\"" + exe.wstring() + L"\"";
    const std::wstring dir = exe.parent_path().wstring();
    STARTUPINFOW si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe.wstring().c_str(), cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, dir.c_str(), &si, &pi))
    {
        why = "Windows couldn't start it (error " + std::to_string(GetLastError()) + ")";
        return false;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
#else
    std::error_code ec;
    fs::current_path(exe.parent_path(), ec);
    const std::string path = exe.string();
    char *argv[] = {const_cast<char *>(path.c_str()), nullptr};
    pid_t pid = 0;
    const int r = posix_spawn(&pid, path.c_str(), nullptr, nullptr, argv, environ);
    if (r != 0)
    {
        why = std::strerror(r);
        return false;
    }
    return true;
#endif
}

// port 3010: runs a .bat with its arguments in the .bat's own folder, in its own console window.
// Port 3012 (11-23: "Nothing should use a hidden cmd.exe to start. .bat files are the only exception"): the
// .bat is opened with ShellExecuteEx, as a double-click in Explorer opens it, always shown (SW_SHOWNORMAL): the
// launcher never names cmd.exe and never starts anything without a window (3011 used "cmd.exe /d /c" with
// CREATE_NO_WINDOW for a check, which Bitdefender flagged as the exe was linked).
// SHO_LAUNCHER=1 tells import_psp.bat not to wait for a key when it went well.
intptr_t shoLauncherRunBat(const fs::path &bat, const std::vector<std::string> &args, std::string &why)
{
#if defined(_WIN32)
    auto wide = [](const std::string &s)
    {
        std::wstring w(static_cast<size_t>(MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0)), L'\0');
        if (!w.empty())
            MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), w.data(), static_cast<int>(w.size()));
        return w;
    };
    std::wstring params;
    for (const std::string &a : args)
        params += (params.empty() ? L"\"" : L" \"") + wide(a) + L"\"";
    const std::wstring file = bat.wstring(), dir = bat.parent_path().wstring();
    SetEnvironmentVariableW(L"SHO_LAUNCHER", L"1");
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof sei;
    sei.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
    sei.lpVerb = L"open";
    sei.lpFile = file.c_str();
    sei.lpParameters = params.empty() ? nullptr : params.c_str();
    sei.lpDirectory = dir.c_str();
    sei.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&sei) || !sei.hProcess)
    {
        why = "Windows couldn't open it (error " + std::to_string(GetLastError()) + ")";
        return 0;
    }
    return reinterpret_cast<intptr_t>(sei.hProcess);
#else
    // port 11100: Linux runs tools/<name>.sh for a .bat (import_psp.sh, psp_check.sh; a program such as psp_tool as it
    // is) in its own folder, in a terminal window when there is one (konsole, gnome-terminal, xfce4-terminal, xterm),
    // so it is seen as on Windows; without one it runs straight, its lines in the launcher's log. Its exit code comes
    // back through logs/launcher_job_11100.rc when a terminal ran it.
    std::error_code ec;
    fs::path run = bat;
    if (run.extension() == ".bat")
        run.replace_extension(".sh");
    if (!fs::is_regular_file(run, ec))
    {
        why = run.string() + " isn't there (run build.sh)";
        return 0;
    }
    std::vector<std::string> inner;
    if (run.extension() == ".sh")
        inner = {"/bin/sh", run.string()};
    else
        inner = {run.string()};
    inner.insert(inner.end(), args.begin(), args.end());
    setenv("SHO_LAUNCHER", "1", 1);
    const fs::path logs = run.parent_path().parent_path() / "logs";
    fs::create_directories(logs, ec);
    g_rcFile11100 = (logs / "launcher_job_11100.rc").string();
    fs::remove(g_rcFile11100, ec);
    std::string wrapped = "\"$@\"; echo $? > " + quote11100(g_rcFile11100);
    std::vector<std::string> cmd;
    const bool display = (std::getenv("DISPLAY") && *std::getenv("DISPLAY")) || (std::getenv("WAYLAND_DISPLAY") && *std::getenv("WAYLAND_DISPLAY"));
    std::string term;
    if (display && !(term = onPath11100("konsole")).empty())
        cmd = {term, "--nofork", "-e"};
    else if (display && !(term = onPath11100("gnome-terminal")).empty())
        cmd = {term, "--wait", "--"};
    else if (display && !(term = onPath11100("xfce4-terminal")).empty())
        cmd = {term, "--disable-server", "-x"};
    else if (display && !(term = onPath11100("xterm")).empty())
        cmd = {term, "-e"};
    if (!cmd.empty())
    {
        cmd.insert(cmd.end(), {"/bin/sh", "-c", wrapped, "sh"});
        cmd.insert(cmd.end(), inner.begin(), inner.end());
    }
    else
    {
        g_rcFile11100.clear();
        cmd = inner;
    }
    std::vector<char *> argv;
    for (std::string &s : cmd)
        argv.push_back(s.data());
    argv.push_back(nullptr);
    const std::string dir = run.parent_path().string();
    const pid_t pid = fork();
    if (pid < 0)
    {
        why = std::strerror(errno);
        return 0;
    }
    if (pid == 0)
    {
        if (chdir(dir.c_str()) != 0)
            _exit(126);
        execv(argv[0], argv.data());
        _exit(127);
    }
    return static_cast<intptr_t>(pid);
#endif
}

// port 7920: Choose PSP Copy... asks for the PSP .iso with Windows' own Open dialog (as the Disc tab does for the
// PS2 disc), not import_psp.bat's PowerShell window; the .iso goes to tools\import_psp.bat, which checks it
fs::path shoLauncherPickPspIso(const fs::path &startDir)
{
#if defined(_WIN32)
    static wchar_t file[32768];
    file[0] = L'\0';
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof ofn;
    ofn.lpstrFilter = L"PSP disc image (*.iso)\0*.iso\0All files (*.*)\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = 32768;
    const std::wstring init = startDir.wstring();
    ofn.lpstrInitialDir = init.empty() ? nullptr : init.c_str();
    ofn.lpstrTitle = L"Silent Hill Origins (PSP) disc image";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&ofn))
        return {};
    return fs::path(std::wstring(file));
#else
    // port 11100: zenity or kdialog asks for the PSP .iso, as the Disc tab asks for the PS2 disc (ps2x_isopick.cpp)
    const std::string start = startDir.string() + "/";
    std::string got;
    if (!onPath11100("zenity").empty())
        got = firstLine11100("zenity --file-selection --title=" + quote11100("Silent Hill Origins (PSP) disc image") + " --filename=" + quote11100(start) +
                            " --file-filter=" + quote11100("PSP disc image | *.iso *.ISO") + " --file-filter=" + quote11100("All files | *") + " 2>/dev/null");
    else if (!onPath11100("kdialog").empty())
        got = firstLine11100("kdialog --title " + quote11100("Silent Hill Origins (PSP) disc image") + " --getopenfilename " + quote11100(start) + " " +
                            quote11100("*.iso *.ISO|PSP disc image") + " 2>/dev/null");
    else
        std::fprintf(stderr, "[launcher] port 11100: no zenity or kdialog for the PSP copy's Open dialog: run tools/import_psp.sh <psp .iso>\n");
    return got.empty() ? fs::path() : fs::path(got);
#endif
}

int shoLauncherJobDone(intptr_t job, bool wait)
{
#if defined(_WIN32)
    const HANDLE h = reinterpret_cast<HANDLE>(job);
    if (WaitForSingleObject(h, wait ? INFINITE : 0u) != WAIT_OBJECT_0)
        return -1;
    DWORD code = 1;
    GetExitCodeProcess(h, &code);
    CloseHandle(h);
    return static_cast<int>(code);
#else
    // port 11100: the job's process (or its terminal) reaped; the script's own exit code from its .rc file when a
    // terminal ran it
    int st = 0;
    const pid_t r = waitpid(static_cast<pid_t>(job), &st, wait ? 0 : WNOHANG);
    if (r == 0)
        return -1;
    int code = r < 0 ? 1 : (WIFEXITED(st) ? WEXITSTATUS(st) : 1);
    if (!g_rcFile11100.empty())
    {
        std::ifstream f(g_rcFile11100);
        int v = 0;
        code = (f >> v) ? v : 1; // no .rc: the window was closed before the script ended
        f.close();
        std::error_code ec;
        fs::remove(g_rcFile11100, ec);
        g_rcFile11100.clear();
    }
    return code;
#endif
}

// port 7404 (12-05, requested: no exe is ever edited): shortcuts whose icon is the one Import Icons saved in
// <dir>\icons. Windows: "Silent Hill Origins" (sho.exe, icons\sho.ico) and "Silent Hill Origins Launcher"
// (launcher.exe, icons\launcher.ico) on the Desktop and in the Start menu, made through IShellLinkW (no cmd, no
// PowerShell). Linux: .desktop files in ~/.local/share/applications (and ~/Desktop when there is one), the icon as
// the .ico's biggest PNG picture written beside it. Returns how many shortcuts were written.
#if !defined(_WIN32)
static bool icoBiggestPng7404(const fs::path &ico, const fs::path &png)
{
    std::ifstream f(ico, std::ios::binary);
    std::string d((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    auto u = [&](size_t o, int n) { unsigned v = 0; for (int i = n - 1; i >= 0; i--) v = v << 8 | (o + i < d.size() ? (unsigned char)d[o + i] : 0u); return v; };
    if (u(2, 2) != 1)
        return false;
    size_t bestOff = 0, bestSize = 0;
    unsigned bestW = 0;
    for (unsigned i = 0, n = u(4, 2); i < n; i++)
    {
        const size_t e = 6 + 16 * (size_t)i;
        const unsigned w = u(e, 1) ? u(e, 1) : 256, size = u(e + 8, 4), off = u(e + 12, 4);
        if (e + 16 > d.size() || (unsigned long long)off + size > d.size() || d.compare(off, 4, "\x89PNG") != 0)
            continue;
        if (w > bestW)
            bestW = w, bestOff = off, bestSize = size;
    }
    if (!bestW)
        return false;
    std::ofstream o(png, std::ios::binary | std::ios::trunc);
    o.write(d.data() + bestOff, (std::streamsize)bestSize);
    return (bool)o;
}
#endif

int shoLauncherMakeShortcuts(const fs::path &dir, std::string &why)
{
    struct Link
    {
        const char *exe, *icon, *name, *what;
    } links[] = {{"sho", "sho", "Silent Hill Origins", "Play Silent Hill Origins"},
                 {"launcher", "launcher", "Silent Hill Origins Launcher", "Settings and disc for Silent Hill Origins"}};
    int made = 0;
    std::error_code ec;
#if defined(_WIN32)
    const HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const KNOWNFOLDERID *places[] = {&FOLDERID_Desktop, &FOLDERID_Programs};
    for (const Link &l : links)
    {
        const fs::path exe = dir / (std::string(l.exe) + ".exe"), icon = dir / "icons" / (std::string(l.icon) + ".ico");
        if (!fs::is_regular_file(exe, ec) || !fs::is_regular_file(icon, ec))
            continue;
        for (const KNOWNFOLDERID *place : places)
        {
            PWSTR folder = nullptr;
            if (FAILED(SHGetKnownFolderPath(*place, 0, nullptr, &folder)))
                continue;
            const fs::path lnk = fs::path(folder) / (std::string(l.name) + ".lnk");
            CoTaskMemFree(folder);
            IShellLinkW *sl = nullptr;
            if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW, reinterpret_cast<void **>(&sl))))
            {
                why = "Windows couldn't make a shortcut";
                continue;
            }
            sl->SetPath(exe.wstring().c_str());
            sl->SetWorkingDirectory(dir.wstring().c_str());
            sl->SetIconLocation(icon.wstring().c_str(), 0);
            sl->SetDescription(fs::path(l.what).wstring().c_str());
            IPersistFile *pf = nullptr;
            if (SUCCEEDED(sl->QueryInterface(IID_IPersistFile, reinterpret_cast<void **>(&pf))))
            {
                if (SUCCEEDED(pf->Save(lnk.wstring().c_str(), TRUE)))
                    made++;
                else
                    why = "a shortcut couldn't be saved";
                pf->Release();
            }
            sl->Release();
        }
    }
    if (SUCCEEDED(init))
        CoUninitialize();
#else
    const char *home = std::getenv("HOME");
    if (!home || !*home)
    {
        why = "no HOME folder";
        return 0;
    }
    const char *appimage = std::getenv("APPIMAGE"); // the AppImage starts the launcher itself (port 3802)
    const fs::path apps = fs::path(home) / ".local/share/applications", desk = fs::path(home) / "Desktop";
    fs::create_directories(apps, ec);
    for (const Link &l : links)
    {
        fs::path exe = dir / l.exe;
        const fs::path icon = dir / "icons" / (std::string(l.icon) + ".ico"), png = dir / "icons" / (std::string(l.icon) + ".png");
        if (appimage && *appimage)
        {
            if (std::string(l.exe) != "launcher")
                continue;
            exe = appimage;
        }
        if (!fs::is_regular_file(exe, ec) || !fs::is_regular_file(icon, ec) || !icoBiggestPng7404(icon, png))
            continue;
        const std::string file = std::string("sho-origins-") + l.exe + ".desktop";
        const std::string text = std::string("[Desktop Entry]\nType=Application\nName=") + l.name + "\nComment=" + l.what +
                                 "\nExec=\"" + exe.string() + "\"\nPath=" + dir.string() + "\nIcon=" + png.string() +
                                 "\nTerminal=false\nCategories=Game;\n";
        for (const fs::path &place : {apps, desk})
        {
            if (!fs::is_directory(place, ec))
                continue;
            std::ofstream o(place / file, std::ios::binary | std::ios::trunc);
            o << text;
            if (o.good())
            {
                o.close();
                chmod((place / file).c_str(), 0755);
                made++;
            }
        }
    }
#endif
    if (!made && why.empty())
        why = "no imported icons found";
    return made;
}

// port 13304: the mods folder in the system's own file window (Explorer on Windows, xdg-open elsewhere). Explorer is
// asked through ShellExecuteEx with the folder itself (shown, SW_SHOWNORMAL): no console, no cmd.exe, no PowerShell
bool shoLauncherOpenFolder(const fs::path &dir, std::string &why)
{
    std::error_code ec;
    if (!fs::is_directory(dir, ec))
    {
        why = "no such folder";
        return false;
    }
#if defined(_WIN32)
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof sei;
    sei.lpVerb = L"open";
    const std::wstring w = dir.wstring();
    sei.lpFile = w.c_str();
    sei.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&sei))
    {
        why = "Windows said no (" + std::to_string(GetLastError()) + ")";
        return false;
    }
    return true;
#else
    std::string d = dir.string();
    char opener[] = "xdg-open";
    char *argv[] = {opener, d.data(), nullptr};
    pid_t pid = 0;
    const int r = posix_spawnp(&pid, "xdg-open", nullptr, nullptr, argv, environ);
    if (r != 0)
    {
        why = std::string("xdg-open: ") + std::strerror(r);
        return false;
    }
    return true;
#endif
}
