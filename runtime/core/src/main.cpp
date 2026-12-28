#include "ps2_runtime.h"
#include "games_database.h"
#if defined(PS2X_ENABLE_DEBUG_UI) && !defined(PLATFORM_VITA)
#include "ps2_debug_panel.h"
#endif

#ifdef _DEBUG
#include "ps2_log.h"
#endif
#include "ps2x_debug_tools.h" // port 6400: the optional debug tools (debug\sho_debug.dll)

#include "runtime/ps2_iso.h"
#include "lib/native/ps2x_drive_13200.h" // port 13200: a PS2 disc in the DVD drive, 13201 the disc read test

#include <iostream>
#include <string>
#include <filesystem>
#include <vector> // port 7100
#include <fstream>
#include <regex>
#include <cctype>
#include <cstdio>
#if defined(_WIN32)
#include <io.h>
// (not windows.h: it clashes with raylib's names)
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void *module, wchar_t *name, unsigned long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetConsoleProcessList(unsigned long *list, unsigned long count);
extern "C" __declspec(dllimport) int __stdcall FreeConsole();
extern "C" __declspec(dllimport) int __stdcall SetStdHandle(unsigned long which, void *handle); // port 5564b
extern "C" __declspec(dllimport) int __stdcall MessageBoxW(void *window, const wchar_t *text, const wchar_t *caption, unsigned int type);
#endif
#include <exception>
#include <algorithm>
#include <cstdlib>

#if defined(__ANDROID__)
#include <android/log.h>
#include <unistd.h>
#include <thread>
#include <cstdio>
#include <cstring>
#endif

void ps2xInstallCrashReporter(); // sho patch 0119 (lib/ps2x_crash.cpp)
void ps2xLoadGuestNames();       // sho patch 0128 (lib/ps2x_names.cpp)
// sho patch 0134 (lib/ps2x_isopick.cpp): the disc check, the picker, sho_pc.ini keys
bool ps2xIsoCheck(const std::filesystem::path &path, std::string &why);
std::filesystem::path ps2xPickIso(const std::filesystem::path &startDir, const std::string &first);
std::string ps2xIniGet(const std::filesystem::path &ini, const std::string &key);
void ps2xIniSet(const std::filesystem::path &ini, const std::string &key, const std::string &value);

// sho patch 0133: a profile-instrumented build (PS2X_PGO=instrument) writes its counts before the game ends;
// std::_Exit below skips the atexit/unload handlers that would otherwise do it
#if defined(PS2X_PGO_INSTRUMENT) && defined(_MSC_VER) && __has_include(<pgobootrun.h>)
#include <pgobootrun.h>
static void ps2xPgoFlush() { PgoAutoSweep(L"sho"); }
#elif defined(PS2X_PGO_INSTRUMENT) && defined(__GNUC__)
extern "C" void __gcov_dump(void);
static void ps2xPgoFlush() { __gcov_dump(); }
#else
static void ps2xPgoFlush() {}
#endif

namespace
{
#if defined(__ANDROID__)
    int g_logcatPipeFds[2]{-1, -1};
    std::thread g_logcatThread;

    void stopLogcatRedirect()
    {
        std::fflush(stdout);
        std::fflush(stderr);
        close(STDOUT_FILENO);
        close(STDERR_FILENO);
        if (g_logcatPipeFds[1] >= 0)
        {
            close(g_logcatPipeFds[1]);
            g_logcatPipeFds[1] = -1;
        }
        if (g_logcatThread.joinable())
        {
            g_logcatThread.join();
        }
    }

    void redirectStdioToLogcat()
    {
        if (pipe(g_logcatPipeFds) != 0)
        {
            return;
        }

        setvbuf(stdout, nullptr, _IOLBF, 0);
        setvbuf(stderr, nullptr, _IONBF, 0);
        dup2(g_logcatPipeFds[1], STDOUT_FILENO);
        dup2(g_logcatPipeFds[1], STDERR_FILENO);

        g_logcatThread = std::thread([]()
                                     {
                                         FILE *reader = fdopen(g_logcatPipeFds[0], "r");
                                         if (!reader)
                                         {
                                             return;
                                         }
                                         char line[1024];
                                         while (fgets(line, sizeof(line), reader))
                                         {
                                             size_t len = std::strlen(line);
                                             if (len > 0 && line[len - 1] == '\n')
                                             {
                                                 line[len - 1] = '\0';
                                             }
                                             __android_log_write(ANDROID_LOG_INFO, "ps2x", line);
                                         }
                                         fclose(reader);
                                         g_logcatPipeFds[0] = -1;
                                     });
        if (std::atexit(stopLogcatRedirect) != 0)
        {
            close(STDOUT_FILENO);
            close(STDERR_FILENO);
            close(g_logcatPipeFds[1]);
            g_logcatPipeFds[1] = -1;
            if (g_logcatThread.joinable())
            {
                g_logcatThread.join();
            }
        }
    }
#endif

    void setupTerminateLogger() // to help on release build crashs
    {
        std::set_terminate([]()
                           {
                               std::cerr << "[terminate] unhandled exception" << std::endl;
                               const std::exception_ptr ep = std::current_exception();
                               if (ep)
                               {
                                   try
                                   {
                                       std::rethrow_exception(ep);
                                   }
                                   catch (const std::system_error &e)
                                   {
                                       std::cerr << "[terminate] std::system_error code=" << e.code().value()
                                                 << " category=" << e.code().category().name()
                                                 << " message=" << e.what() << std::endl;
                                   }
                                   catch (const std::exception &e)
                                   {
                                       std::cerr << "[terminate] std::exception: " << e.what() << std::endl;
                                   }
                                   catch (...)
                                   {
                                       std::cerr << "[terminate] non-std exception" << std::endl;
                                   }
                               }
                               std::abort(); });
    }

    std::string normalizeGameId(const std::string &folderName)
    {
        std::string result = folderName;

        size_t underscore = result.find('_');
        if (underscore != std::string::npos)
            result[underscore] = '-';

        size_t dot = result.find('.');
        if (dot != std::string::npos)
            result.erase(dot, 1);

        std::ranges::transform(result, result.begin(), [](unsigned char character)
                               { return static_cast<char>(std::toupper(character)); });

        return result;
    }

    // sho patch 0073: sho.exe started on its own (double-clicked, no arguments) finds everything next to it, in
    // the recomp.bat layout:
    //   <exe folder>\gamedata\*.iso         the disc image ("Silent Hill Origins.iso" first): data and the ELF
    //   <exe folder>\gamedata\saves         the memory card (Mcd001.ps2)
    //   <exe folder>\logs                    working folder: sho_run.log (all output), F9 captures, VU1 lists
    // Settings set beforehand (PS2X_ISO, PS2X_MEMCARD, ...) are kept. Returns the ELF to boot, or empty.
    void setEnvDefault(const char *name, const std::filesystem::path &value)
    {
        if (const char *e = std::getenv(name); e && *e)
            return;
#if defined(_WIN32)
        _wputenv_s(std::filesystem::path(name).wstring().c_str(), value.wstring().c_str());
#else
        setenv(name, value.string().c_str(), 1);
#endif
    }

    void showStartError(const std::string &text)
    {
        std::cerr << "[start] " << text << std::endl;
#if defined(_WIN32)
        const std::wstring w = std::filesystem::path(text).wstring();
        MessageBoxW(nullptr, w.c_str(), L"Silent Hill Origins", 0x10u /* MB_ICONERROR */);
#endif
    }

    // port 7400 (12-05): an .iso dropped on sho.exe (or given on its command line) is checked to be the US disc
    // before it is used, and kept as iso= in sho_pc.ini, so the next start finds it without the drop
    std::filesystem::path g_isoArg7400;

    // port 7400: the folder that holds sho_pc.ini and gamedata (the exe's, or PS2X_HOME), as standaloneSetup finds it
    std::filesystem::path gameHome7400(const char *argv0)
    {
        std::filesystem::path exe;
#if defined(_WIN32)
        wchar_t buffer[32768];
        const unsigned long n = GetModuleFileNameW(nullptr, buffer, 32768u);
        if (n > 0u && n < 32768u)
            exe = std::filesystem::path(std::wstring(buffer, n));
#endif
        std::error_code ec;
        if (exe.empty() && argv0)
            exe = std::filesystem::absolute(argv0, ec);
        if (const char *home = std::getenv("PS2X_HOME"); home && *home)
            return std::filesystem::path(home);
        return exe.parent_path();
    }

    void keepDisc7400(const std::filesystem::path &ini, std::filesystem::path iso)
    {
        std::error_code ec;
        if (ps2xDrive13200IsDrivePath(iso.string().c_str())) // port 13200: a drive is kept as it was named ("D:", "drive")
        {
            ps2xIniSet(ini, "iso", iso.string());
            return;
        }
        iso = std::filesystem::absolute(iso, ec);
        const std::u8string chosen = iso.u8string();
        ps2xIniSet(ini, "iso", std::string(chosen.begin(), chosen.end()));
    }

    // port 7400: disc commands for play.bat / build.bat / play.sh / build.sh. They set or find the disc and quit,
    // without opening the game or its log:
    //   --set-disc FILE   check FILE is Silent Hill Origins (US, SLUS_217.31) and keep it as iso= in sho_pc.ini
    //   --pick-disc       ask for the disc (Open dialog; Linux: zenity or kdialog) and keep it
    //   --find-disc       the disc the game would use (iso=, PS2X_ISO_DEFAULT, gamedata), checked; asks only when
    //                     there is none or it is the wrong disc
    // Exit code 0 = a good disc is kept, 1 = none (cancelled or the wrong disc; a message says why).
    // Returns -1 when the command line holds none of these.
    // port 13201: THE DISC READ TEST. sho.exe --disc-read-test [DISC] [--quick]: every file on DISC (a drive "D:" /
    // "/dev/sr0" / "drive", or an image; default: iso= in sho_pc.ini when that is a drive, else "drive") read start to
    // end and timed, then 200 random 64 KB reads in SH.ARC (a room load's pattern). When DISC is a drive and iso= is an
    // image, every file is also checked byte for byte against that image. Report: logs\disc_read_test.txt; the
    // summary is printed. Exit code 0 = all read (and the same), 1 = errors or differences, 2 = no disc. The game
    // isn't started. Run by disc\disc_read_test.bat / disc_read_test.sh (a visible window).
    int discReadTest13201(int argc, char *argv[], const std::filesystem::path &dir)
    {
        const std::filesystem::path ini = dir / "sho_pc.ini", logs = dir / "logs";
        std::error_code ec;
        std::filesystem::create_directories(logs, ec);
        std::string source, compare;
        int quick = 0;
        for (int i = 2; i < argc; ++i)
        {
            if (!argv[i])
                continue;
            const std::string a = argv[i];
            if (a == "--quick")
                quick = 1;
            else if (source.empty())
                source = a;
        }
        const std::string iniIso = ps2xIniGet(ini, "iso");
        if (source.empty())
            source = ps2xDrive13200IsDrivePath(iniIso.c_str()) ? iniIso : std::string("drive");
        if (ps2xDrive13200IsDrivePath(source.c_str()) && !iniIso.empty() && !ps2xDrive13200IsDrivePath(iniIso.c_str()) &&
            std::filesystem::is_regular_file(std::filesystem::path(std::u8string(iniIso.begin(), iniIso.end())), ec))
            compare = iniIso;
        const std::u8string rep = (logs / "disc_read_test.txt").u8string();
        const std::string report(rep.begin(), rep.end());
        const int rc = ps2xDiscTest13201(source.c_str(), compare.empty() ? nullptr : compare.c_str(), report.c_str(), quick,
                                         [](const char *line) { std::cout << line << std::endl; });
        std::cout << "The whole list is in " << report << std::endl;
        return rc;
    }

    int discCommand7400(int argc, char *argv[])
    {
        if (argc < 2 || !argv[1])
            return -1;
        const std::string cmd = argv[1];
        if (cmd == "--disc-read-test") // port 13201
            return discReadTest13201(argc, argv, gameHome7400(argv[0]));
        if (cmd != "--set-disc" && cmd != "--pick-disc" && cmd != "--find-disc")
            return -1;
        const std::filesystem::path dir = gameHome7400(argv[0]);
        const std::filesystem::path ini = dir / "sho_pc.ini", gamedata = dir / "gamedata";
        std::error_code ec;
        std::filesystem::create_directories(gamedata, ec);
        auto say = [](const std::string &text) { std::cout << text << std::endl; };
        auto fromU8 = [](const std::string &t) { return std::filesystem::path(std::u8string(t.begin(), t.end())); };
        auto u8 = [](const std::filesystem::path &q) { const std::u8string t = q.u8string(); return std::string(t.begin(), t.end()); };
        auto pick = [&](const std::string &why) -> int
        {
            std::filesystem::path start = gamedata;
            const std::string old = ps2xIniGet(ini, "iso");
            if (!old.empty() && std::filesystem::is_directory(fromU8(old).parent_path(), ec))
                start = fromU8(old).parent_path();
#if defined(_WIN32)
            else if (const char *u = std::getenv("USERPROFILE"); u && *u)
                start = u;
#else
            else if (const char *h = std::getenv("HOME"); h && *h)
                start = h;
#endif
            const std::filesystem::path iso = ps2xPickIso(start, why);
            if (iso.empty())
            {
                say("No disc chosen: the game keeps the one it had.");
                return 1;
            }
            keepDisc7400(ini, iso);
            say("Disc kept: " + u8(std::filesystem::absolute(iso, ec)));
            return 0;
        };
        if (cmd == "--set-disc")
        {
            if (argc < 3 || !argv[2] || !*argv[2])
            {
                say("--set-disc needs the .iso file");
                return 1;
            }
            // port 13200: or a disc drive ("D:", "/dev/sr0", "drive" = the first one with the game in it), kept as named
            const bool drive13200 = ps2xDrive13200IsDrivePath(argv[2]);
            const std::filesystem::path iso = drive13200 ? std::filesystem::path(argv[2]) : std::filesystem::absolute(argv[2], ec);
            std::string why;
            if (!ps2xIsoCheck(iso, why))
            {
                showStartError((drive13200 ? "The disc drive " + u8(iso) : u8(iso.filename())) + " " + why + // (13200)
                               ".\n\nUse the Silent Hill Origins (US) disc image. The game keeps the disc it had.");
                return 1;
            }
            keepDisc7400(ini, iso);
            say("Disc kept: " + u8(iso));
            return 0;
        }
        if (cmd == "--pick-disc")
            return pick("choose the disc to play");
        // --find-disc: the same order as standaloneSetup (PS2X_ISO from the command line is not looked at here)
        std::filesystem::path iso;
        const std::string iniIso = ps2xIniGet(ini, "iso");
        if (!iniIso.empty() && (std::filesystem::is_regular_file(fromU8(iniIso), ec) || ps2xDrive13200IsDrivePath(iniIso.c_str()))) // (13200: or a drive)
            iso = fromU8(iniIso);
        else if (const char *d = std::getenv("PS2X_ISO_DEFAULT"); d && *d && std::filesystem::is_regular_file(d, ec))
            iso = d;
        else if (std::filesystem::exists(gamedata / "Silent Hill Origins.iso", ec))
            iso = gamedata / "Silent Hill Origins.iso";
        else
            for (const auto &entry : std::filesystem::directory_iterator(gamedata, ec))
            {
                std::string ext = entry.path().extension().string();
                std::ranges::transform(ext, ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                if (entry.is_regular_file() && ext == ".iso")
                {
                    iso = entry.path();
                    break;
                }
            }
        if (iso.empty())
            return pick(iniIso.empty() ? "no disc found" : "the disc that was kept isn't there any more");
        std::string why;
        if (!ps2xIsoCheck(iso, why))
            return pick(u8(iso.filename()) + " " + why);
        say("Disc: " + u8(iso));
        return 0;
    }

    std::filesystem::path standaloneSetup(const char *argv0)
    {
        std::filesystem::path exe;
#if defined(_WIN32)
        wchar_t buffer[32768];
        const unsigned long n = GetModuleFileNameW(nullptr, buffer, 32768u);
        if (n > 0u && n < 32768u)
            exe = std::filesystem::path(std::wstring(buffer, n));
#endif
        std::error_code ec;
        if (exe.empty() && argv0)
            exe = std::filesystem::absolute(argv0, ec);
        // sho patch 0112: PS2X_HOME (set by the Linux AppImage, which is read-only) holds gamedata/ and logs/
        // instead of the exe's folder
        std::filesystem::path dir = exe.parent_path();
        if (const char *home = std::getenv("PS2X_HOME"); home && *home)
            dir = std::filesystem::path(home);
        const std::filesystem::path gamedata = dir / "gamedata", saves = gamedata / "saves", logs = dir / "logs";
        std::filesystem::create_directories(saves, ec);
        std::filesystem::create_directories(logs, ec);

        // all output to logs\sho_run.log (as recomp.bat does), and no console window of its own
        const std::filesystem::path log = logs / "sho_run.log";
        // port 7100 (12-05): the last run's log is kept, not overwritten: before the new log opens, sho_run.log is
        // moved to logs\backup\sho_run_N.log, N one more than the highest number there (1, 2, 3, ...), so the
        // biggest number is the newest. Only the newest 20 are kept (older ones deleted). log_backups=N in
        // sho_pc.ini (or PS2X_LOG_BACKUPS=N) keeps N instead; 0, or PS2X_7100_OFF=1, turns it off (old behaviour).
        std::string backupNote7100;
        {
            int keep = 20;
            const std::string iniKeep = ps2xIniGet(dir / "sho_pc.ini", "log_backups");
            if (!iniKeep.empty())
                keep = std::atoi(iniKeep.c_str());
            if (const char *k = std::getenv("PS2X_LOG_BACKUPS"); k && *k)
                keep = std::atoi(k);
            if (const char *off = std::getenv("PS2X_7100_OFF"); off && *off && *off != '0')
                keep = 0;
            if (keep > 0 && std::filesystem::is_regular_file(log, ec) && std::filesystem::file_size(log, ec) > 0u)
            try // a backup that goes wrong never stops the game starting
            {
                const std::filesystem::path backup = logs / "backup";
                std::filesystem::create_directories(backup, ec);
                std::vector<int> numbers; // the N of every backup\sho_run_N.log
                for (const auto &entry : std::filesystem::directory_iterator(backup, ec))
                {
                    const std::u8string u8 = entry.path().filename().u8string(); // never throws on odd names
                    const std::string name(u8.begin(), u8.end());
                    if (name.size() > 12u && name.rfind("sho_run_", 0) == 0 && name.ends_with(".log"))
                    {
                        const std::string digits = name.substr(8u, name.size() - 12u);
                        if (!digits.empty() && digits.size() < 9u &&
                            std::ranges::all_of(digits, [](unsigned char c) { return std::isdigit(c) != 0; }))
                            numbers.push_back(std::atoi(digits.c_str()));
                    }
                }
                std::ranges::sort(numbers);
                const int next = numbers.empty() ? 1 : numbers.back() + 1;
                const std::filesystem::path target = backup / ("sho_run_" + std::to_string(next) + ".log");
                std::error_code moveEc;
                std::filesystem::rename(log, target, moveEc);
                if (moveEc) // another drive or a locked file: copy instead (the reopen below empties the old one)
                {
                    moveEc.clear();
                    std::filesystem::copy_file(log, target, std::filesystem::copy_options::overwrite_existing, moveEc);
                }
                if (!moveEc)
                {
                    numbers.push_back(next);
                    int removed = 0;
                    for (size_t i = 0; numbers.size() - i > static_cast<size_t>(keep); ++i)
                    {
                        std::error_code rmEc;
                        if (std::filesystem::remove(backup / ("sho_run_" + std::to_string(numbers[i]) + ".log"), rmEc))
                            ++removed;
                    }
                    backupNote7100 = "[port 7100] last run's log kept as logs/backup/sho_run_" + std::to_string(next) +
                                     ".log (newest " + std::to_string(keep) + " kept, " + std::to_string(removed) +
                                     " old one(s) deleted; log_backups=N in sho_pc.ini, 0 = off)";
                }
                else
                    backupNote7100 = "[port 7100] couldn't keep the last run's log: " + moveEc.message();
            }
            catch (const std::exception &e)
            {
                backupNote7100 = std::string("[port 7100] couldn't keep the last run's log: ") + e.what();
            }
        }
#if defined(_WIN32)
        // port 5560 (12-04): the console goes FIRST. FreeConsole closes the console's std handles by their old
        // values; done after the reopen, Windows could already have given one of those values to the log file, so
        // the log's handle was closed under it (start-up crash 0xC0000008 in WriteFile from InitWindow's first log
        // flush, and CoreMessaging fail-fast 0xE0464645 when the value was reused; ~1 in 4 starts, 5557 found it).
        // PS2X_5560_OFF=1: the old order.
        const char *off5560 = std::getenv("PS2X_5560_OFF");
        const bool fix5560 = !(off5560 && *off5560 && *off5560 != '0');
        unsigned long processes[2];
        if (fix5560 && GetConsoleProcessList(processes, 2u) == 1u) // the console is this program's own: close it
            FreeConsole();
        if (std::FILE *f = _wfreopen(log.wstring().c_str(), L"w", stdout))
        {
            // port 5564b (12-04): sho.exe has no console since 5564 (Windows subsystem), so stderr starts with no file
            // behind it (_fileno(stderr) < 0) and the _dup2 into it did nothing: every std::cerr line was lost. Give
            // stderr a stream first (NUL), then point it at the log; put the log on fds 1 and 2 and in the process's
            // std handles too, for code that writes to them directly. Nothing here closes a console handle (none).
            if (_fileno(stderr) < 0)
                _wfreopen(L"NUL", L"w", stderr);
            const int logFd = _fileno(f);
            if (_fileno(stderr) >= 0)
                _dup2(logFd, _fileno(stderr));
            if (logFd != 1)
                _dup2(logFd, 1);
            const intptr_t logHandle = _get_osfhandle(logFd);
            if (logHandle != -1)
            {
                SetStdHandle(static_cast<unsigned long>(-11) /* STD_OUTPUT_HANDLE */, reinterpret_cast<void *>(logHandle));
                if (_fileno(stderr) >= 0 && _get_osfhandle(_fileno(stderr)) != -1)
                    SetStdHandle(static_cast<unsigned long>(-12) /* STD_ERROR_HANDLE */,
                                 reinterpret_cast<void *>(_get_osfhandle(_fileno(stderr))));
            }
            std::setvbuf(stderr, nullptr, _IONBF, 0);
        }
        if (!fix5560 && GetConsoleProcessList(processes, 2u) == 1u)
            FreeConsole();
#else
        if (std::freopen(log.string().c_str(), "w", stdout))
            std::freopen(log.string().c_str(), "a", stderr);
#endif
        if (!backupNote7100.empty())
            std::cerr << backupNote7100 << std::endl;

        // sho patch 0134: the disc, in this order: PS2X_ISO (or an .iso on the command line), iso= in sho_pc.ini when
        // that file is there, PS2X_ISO_DEFAULT (the AppImage: one next to it), gamedata as before, and if there's none
        // of those, a file dialog (the image checked to be SLUS-21731; the choice kept as iso= in sho_pc.ini)
        const std::filesystem::path ini = dir / "sho_pc.ini";
        const std::string iniIso = ps2xIniGet(ini, "iso");
        const std::filesystem::path iniIsoPath(std::u8string(iniIso.begin(), iniIso.end()));
        std::filesystem::path iso;
        // port 7400: a dropped .iso is checked first and kept as iso=; the wrong disc is said, then the usual order
        if (!g_isoArg7400.empty())
        {
            std::string why;
            if (ps2xIsoCheck(g_isoArg7400, why))
            {
                iso = g_isoArg7400;
                keepDisc7400(ini, iso);
                std::cerr << "[start] port 7400: disc from the command line, kept as iso= in " << ini.string() << std::endl;
            }
            else
                showStartError(std::string(reinterpret_cast<const char *>(g_isoArg7400.filename().u8string().c_str())) + " " + why + ".\n\nThe game starts with the disc it had.");
        }
        if (!iso.empty())
        {
        }
        else if (const char *e = std::getenv("PS2X_ISO"); e && *e)
            iso = e;
        else if (!iniIso.empty() && (std::filesystem::is_regular_file(iniIsoPath, ec) || ps2xDrive13200IsDrivePath(iniIso.c_str())))
            iso = iniIsoPath; // (port 13200: or a disc drive, iso=D: / iso=/dev/sr0 / iso=drive)
        else if (const char *d = std::getenv("PS2X_ISO_DEFAULT"); d && *d && std::filesystem::is_regular_file(d, ec))
            iso = d;
        else if (std::filesystem::exists(gamedata / "Silent Hill Origins.iso", ec))
            iso = gamedata / "Silent Hill Origins.iso";
        else
            for (const auto &entry : std::filesystem::directory_iterator(gamedata, ec))
            {
                std::string ext = entry.path().extension().string();
                std::ranges::transform(ext, ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                if (entry.is_regular_file() && ext == ".iso")
                {
                    iso = entry.path();
                    break;
                }
            }
        if (iso.empty())
        {
            std::filesystem::path start = gamedata;
#if defined(_WIN32)
            if (const char *u = std::getenv("USERPROFILE"); u && *u)
                start = u;
#else
            if (const char *h = std::getenv("HOME"); h && *h)
                start = h;
#endif
            if (!iniIso.empty())
                std::cerr << "[start] the disc in sho_pc.ini (" << iniIso << ") isn't there any more" << std::endl;
            std::cerr << "[start] no game disc found: asking for one" << std::endl;
            iso = ps2xPickIso(start, "no disc found");
            if (iso.empty())
            {
                showStartError("No game disc chosen.\n\nChoose your Silent Hill Origins (US) disc image when the game starts,\n"
                               "or put \"Silent Hill Origins.iso\" in\n" + gamedata.string());
                return {};
            }
            iso = std::filesystem::absolute(iso, ec);
            const std::u8string chosen = iso.u8string();
            ps2xIniSet(ini, "iso", std::string(chosen.begin(), chosen.end()));
            std::cerr << "[start] disc chosen: " << iso.string() << " (kept as iso= in " << ini.string() << ")" << std::endl;
        }
        // port 13200: a disc drive is checked here (an image was checked when it was chosen): the right game in it
        if (ps2xDrive13200IsDrivePath(iso.string().c_str()))
        {
            std::string why;
            if (!ps2xIsoCheck(iso, why))
            {
                showStartError("The disc drive " + iso.string() + " " + why + ".\n\nPut the Silent Hill Origins (US) disc in "
                               "the drive, or choose a disc image again (play.bat, or the launcher's Disc page).");
                return {};
            }
        }
        setEnvDefault("PS2X_DISC_SIDE_13200", gamedata); // port 13200: with a drive, the files kept next to the disc are here
        setEnvDefault("PS2X_ISO", iso);
        setEnvDefault("PS2X_MEMCARD", saves / "Mcd001.ps2");
        setEnvDefault("PS2X_MC_ROOT", saves);
        std::filesystem::current_path(logs, ec);
        if (!ps2IsoEnabled())
        {
            showStartError((ps2xDrive13200IsDrivePath(iso.string().c_str()) ? "Can't read the disc in the drive:\n" // port 13200
                                                                             : "Can't read the disc image:\n") + iso.string());
            return {};
        }

        // the ELF the disc boots (SYSTEM.CNF's BOOT2 = cdrom0:\SLUS_217.31;1)
        std::string elfName = "SLUS_217.31";
        Ps2IsoEntry cnf;
        if (ps2IsoFind("SYSTEM.CNF", cnf) && !cnf.directory && cnf.size < 4096u)
        {
            std::string text(static_cast<size_t>(cnf.size), '\0');
            if (ps2IsoRead(static_cast<uint64_t>(cnf.lbn) * 2048u, text.data(), text.size()))
            {
                std::smatch m;
                if (std::regex_search(text, m, std::regex(R"(BOOT2\s*=\s*cdrom0:\\?([^;\r\n]+))", std::regex::icase)))
                    elfName = m[1].str();
            }
        }
        std::cerr << "[start] " << exe.string() << " started on its own: disc " << iso.string() << ", saves in "
                  << saves.string() << ", booting " << elfName << std::endl;
        // not on disk: loadELF reads it from the image; the folder it seems to be in is gamedata
        return gamedata / elfName;
    }

    std::filesystem::path getExecutablePath(int argc, char *argv[])
    {
        if (argc >= 2 && argv[1] && argv[1][0] != '\0')
        {
            std::cout << "Using argv boot path" << std::endl;
            return std::filesystem::path(argv[1]);
        }
#if defined(PS2X_DEFAULT_BOOT_ELF)
        std::cout << "Using default boot file" << std::endl;
        const std::filesystem::path configuredPath = std::filesystem::path(PS2X_DEFAULT_BOOT_ELF);
#if defined(PLATFORM_VITA)
        return configuredPath;
#endif
        if (configuredPath.is_absolute())
        {
            return configuredPath;
        }
        return (std::filesystem::current_path() / configuredPath).lexically_normal();
#else
        throw std::runtime_error("Unable to determine executable path. Pass the guest ELF as argv[1] or define PS2X_DEFAULT_BOOT_ELF.");
#endif
    }
}

namespace vu1fast
{
void ps2xVu1DumpBlocks(const char *path); // ps2_vu1_core.cpp (sho patch 0106)
}
void ps2xMemAtExit5900(); // port 5913 (lib/ps2x_mem_5900.cpp): the "[mem] at exit" lines, before _Exit skips atexit

int main(int argc, char *argv[])
{
#if defined(__ANDROID__)
    redirectStdioToLogcat();
#endif
    ps2xInstallCrashReporter(); // sho patch 0119
    setupTerminateLogger();

    try
    {
        std::filesystem::path pathObj;
#if !defined(PLATFORM_VITA) && !defined(__ANDROID__)
        // sho patch 0134: an .iso (or .bin) on the command line, or dropped on the exe, is the disc
        bool isoArg = false;
        if (argc == 2 && argv[1] && argv[1][0])
        {
            std::string ext = std::filesystem::path(argv[1]).extension().string();
            for (char &c : ext)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            if (ext == ".iso" || ext == ".bin")
            {
                isoArg = true;
                std::error_code ec;
                g_isoArg7400 = std::filesystem::absolute(argv[1], ec); // port 7400: checked and kept in standaloneSetup
            }
        }
        // port 7400: --set-disc / --pick-disc / --find-disc set or find the disc and quit (play.bat, build.bat, .sh)
        if (const int rc = discCommand7400(argc, argv); rc >= 0)
        {
            std::cout.flush();
            std::cerr.flush();
            std::_Exit(rc);
        }
        if (argc < 2 || isoArg) // sho patch 0073: double-clicked
        {
            pathObj = standaloneSetup(argc > 0 ? argv[0] : nullptr);
            if (pathObj.empty())
            {
                std::cout.flush();
                std::cerr.flush();
                std::_Exit(1);
            }
        }
        else
#endif
            pathObj = getExecutablePath(argc, argv);

        std::string filePathStr = pathObj.string();
        std::string elfName = pathObj.filename().string();
        std::string normalizedId = normalizeGameId(elfName);

        // port 14800 (12-27: "the title is wrong, it still shows ps2recomp when it should just say Silent Hill
        // Origins"): the window title was PS2Recomp's own "PS2-Recomp | <game name> | <ELF name>", left from the
        // recompiler's main(). It is now just the game's name. PS2X_14800_OFF=1: the old title.
        std::string windowTitle = "Silent Hill Origins";
        if (const char *off14800 = std::getenv("PS2X_14800_OFF"); off14800 && *off14800 && *off14800 != '0')
        {
        windowTitle = "PS2-Recomp | ";
        const char *gameName = getGameName(normalizedId);

#if !defined(PLATFORM_VITA)
        if (gameName)
        {
            windowTitle += std::string(gameName) + " | " + elfName;
        }
        else
#endif
        {
            windowTitle += elfName;
        }
        }
        std::fprintf(stderr, "[window] port 14800: window title \"%s\"\n", windowTitle.c_str());

        ps2xLoadGuestNames(); // sho patch 0128: game function names for the log (after the log is set up)
        ps2xDebugToolsLoad(); // port 6400: debug\sho_debug.dll when it is there (one [debug] line says which)
        PS2Runtime runtime;
#if defined(PS2X_ENABLE_DEBUG_UI) && !defined(PLATFORM_VITA)
        // This hook is to prevent leak rlimgui deps to recompiler etc
        PS2DebugPanel debugPanel;
        runtime.setDebugUiCallbacks(
            [](PS2Runtime &rt, void *userData)
            {
                (void)rt;
                static_cast<PS2DebugPanel *>(userData)->initialize();
            },
            [](PS2Runtime &rt, void *userData)
            {
                static_cast<PS2DebugPanel *>(userData)->draw(rt);
            },
            [](PS2Runtime &rt, void *userData)
            {
                (void)rt;
                static_cast<PS2DebugPanel *>(userData)->shutdown();
            },
            &debugPanel);
#endif
        if (!runtime.initialize(windowTitle.c_str()))
        {
            std::cerr << "Failed to initialize PS2 runtime" << std::endl;
            return 1;
        }

        if (!runtime.loadELF(filePathStr))
        {
            std::cerr << "Failed to load ELF file: " << filePathStr << std::endl;
            return 1;
        }

        runtime.run();

#ifdef _DEBUG
        ps2_log::print_saved_location();
#endif
        ps2xDebugToolsShutdown();                     // port 6400: the debug tools finish their files
        vu1fast::ps2xVu1DumpBlocks("vu1_blocks.txt"); // sho patch 0106: _Exit skips the atexit that did this
        ps2xMemAtExit5900(); // port 5913
        ps2xPgoFlush();                               // sho patch 0133
        std::cout.flush();
        std::cerr.flush();
        std::_Exit(0);
    }
    catch (const std::exception &e)
    {
        std::cerr << "[main] fatal exception: " << e.what() << std::endl;
    }
    catch (...)
    {
        std::cerr << "[main] fatal exception: unknown" << std::endl;
    }

    ps2xDebugToolsShutdown();                     // port 6400
    vu1fast::ps2xVu1DumpBlocks("vu1_blocks.txt"); // sho patch 0106
    ps2xMemAtExit5900(); // port 5913
    ps2xPgoFlush();                               // sho patch 0133
    std::cout.flush();
    std::cerr.flush();
    std::_Exit(1);
}
