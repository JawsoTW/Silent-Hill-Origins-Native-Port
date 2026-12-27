// sho patch 0134: choosing the game disc when none is found (main.cpp's standaloneSetup). The image is checked to
// be Silent Hill: Origins (US, SLUS-21731: SYSTEM.CNF's BOOT2 boots SLUS_217.31) before it is taken, and the chosen
// path is kept as iso= in sho_pc.ini. Windows: the system's Open dialog. Linux: zenity or kdialog when there, else a
// small file browser in a window of its own (raylib, closed again before the game opens its window).
// Kept in its own file: windows.h clashes with raylib's names elsewhere.
#include "native/ps2x_drive_13200.h" // port 13200

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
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
#include <commdlg.h>
#if defined(_MSC_VER)
#pragma comment(lib, "comdlg32.lib")
#endif
#else
#include <unistd.h>
#if defined(PS2X_HAS_GLFW)
#include "gfx/ps2x_gfx.h" // port 6610: all drawing goes through the drawing layer
#include "platform/ps2x_app.h" // port 6610: window, input, clock and sound device (raylib is behind these two now)
namespace gfx = ps2x::gfx;
namespace app = ps2x::app;
#endif
#endif

namespace fs = std::filesystem;

namespace
{
    std::string u8(const fs::path &p)
    {
        const std::u8string s = p.u8string();
        return std::string(s.begin(), s.end());
    }
    fs::path fromU8(const std::string &s) { return fs::path(std::u8string(s.begin(), s.end())); }

    std::string trim(std::string s)
    {
        while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back())))
            s.pop_back();
        size_t i = 0;
        while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i])))
            ++i;
        return s.substr(i);
    }
}

// Is this Silent Hill: Origins (SLUS-21731)? Reads the ISO9660 volume (2048-byte sectors) for SYSTEM.CNF's BOOT2.
bool ps2xIsoCheck(const fs::path &path, std::string &why)
{
    // port 13200: a PS2 disc in the PC's DVD drive ("D:", "/dev/sr0", "drive"): its own sector reads
    if (ps2xDrive13200IsDrivePath(path.string().c_str()))
    {
        char r[700] = "";
        Ps2xDisc13200 *d = ps2xDisc13200Open(path.string().c_str(), r, sizeof r);
        if (!d)
        {
            why = std::string("can't be read: ") + r;
            return false;
        }
        const bool ok = ps2xDisc13200IsShoUs(d, r, sizeof r) != 0;
        ps2xDisc13200Close(d);
        if (!ok)
            why = r;
        return ok;
    }
    std::ifstream in(path, std::ios::binary);
    if (!in)
    {
        why = "can't be opened";
        return false;
    }
    auto read = [&](uint64_t off, void *dst, size_t n) -> bool
    {
        in.clear();
        in.seekg(static_cast<std::streamoff>(off));
        in.read(static_cast<char *>(dst), static_cast<std::streamsize>(n));
        return static_cast<size_t>(in.gcount()) == n;
    };
    uint8_t pvd[2048];
    if (!read(16u * 2048u, pvd, sizeof pvd) || pvd[0] != 1u || std::memcmp(pvd + 1, "CD001", 5) != 0)
    {
        uint8_t raw[32];
        if (read(16u * 2352u, raw, sizeof raw) && (std::memcmp(raw + 17, "CD001", 5) == 0 || std::memcmp(raw + 25, "CD001", 5) == 0))
            why = "is a raw CD image (2352-byte sectors); the game needs a plain .iso (2048-byte sectors)";
        else
            why = "isn't a disc image (no ISO9660 volume)";
        return false;
    }
    uint32_t rootLba, rootSize;
    std::memcpy(&rootLba, pvd + 156 + 2, 4);
    std::memcpy(&rootSize, pvd + 156 + 10, 4);
    if (rootSize == 0u || rootSize > (1u << 20))
    {
        why = "has a broken file system";
        return false;
    }
    std::vector<uint8_t> dir(rootSize);
    if (!read(static_cast<uint64_t>(rootLba) * 2048u, dir.data(), dir.size()))
    {
        why = "is cut short";
        return false;
    }
    for (size_t o = 0; o < dir.size();)
    {
        const uint8_t len = dir[o];
        if (len == 0u) // records don't cross sectors: on to the next one
        {
            o = (o / 2048u + 1u) * 2048u;
            continue;
        }
        if (o + len > dir.size() || len < 34u)
            break;
        const uint8_t nameLen = dir[o + 32];
        std::string name(reinterpret_cast<const char *>(&dir[o + 33]), std::min<size_t>(nameLen, len - 33u));
        for (char &c : name)
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        if (name == "SYSTEM.CNF;1" || name == "SYSTEM.CNF")
        {
            uint32_t lba, size;
            std::memcpy(&lba, &dir[o + 2], 4);
            std::memcpy(&size, &dir[o + 10], 4);
            if (size > 4096u)
                break;
            std::string text(size, '\0');
            if (!read(static_cast<uint64_t>(lba) * 2048u, text.data(), text.size()))
                break;
            std::smatch m;
            if (!std::regex_search(text, m, std::regex(R"(BOOT2\s*=\s*cdrom0:\\?([^;\r\n]+))", std::regex::icase)))
            {
                why = "isn't a PS2 game disc (no BOOT2 in SYSTEM.CNF)";
                return false;
            }
            std::string boot = m[1].str();
            for (char &c : boot)
                c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            if (boot != "SLUS_217.31")
            {
                why = "is another game (it boots " + m[1].str() + "; Silent Hill: Origins US boots SLUS_217.31)";
                return false;
            }
            return true;
        }
        o += len;
    }
    why = "isn't a PS2 game disc (no SYSTEM.CNF)";
    return false;
}

// sho_pc.ini: a key's value ("" if not there), and setting one (other lines kept; the key added at the end if new)
std::string ps2xIniGet(const fs::path &ini, const std::string &key)
{
    std::ifstream in(ini);
    std::string line, value;
    while (std::getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const size_t eq = line.find('=');
        if (eq == std::string::npos || line.compare(0, 1, "#") == 0)
            continue;
        if (trim(line.substr(0, eq)) == key)
        {
            std::string v = line.substr(eq + 1);
            // a value is everything up to a "  #" comment (paths can hold a single '#')
            const size_t c = v.find("  #");
            value = trim(c == std::string::npos ? v : v.substr(0, c));
        }
    }
    return value;
}

void ps2xIniSet(const fs::path &ini, const std::string &key, const std::string &value)
{
    std::vector<std::string> lines;
    {
        std::ifstream in(ini);
        std::string line;
        while (std::getline(in, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            lines.push_back(line);
        }
    }
    bool done = false;
    for (std::string &l : lines)
    {
        const size_t eq = l.find('=');
        if (eq != std::string::npos && l.compare(0, 1, "#") != 0 && trim(l.substr(0, eq)) == key)
        {
            l = key + "=" + value;
            done = true;
        }
    }
    if (!done)
        lines.push_back(key + "=" + value);
    std::ofstream out(ini, std::ios::trunc);
    for (const std::string &l : lines)
        out << l << "\n";
}

namespace
{
#if !defined(_WIN32)
    bool onPath(const char *tool)
    {
        const char *p = std::getenv("PATH");
        if (!p)
            return false;
        std::stringstream ss(p);
        for (std::string d; std::getline(ss, d, ':');)
            if (!d.empty() && access((d + "/" + tool).c_str(), X_OK) == 0)
                return true;
        return false;
    }
    bool haveDisplay() { return (std::getenv("DISPLAY") && *std::getenv("DISPLAY")) || (std::getenv("WAYLAND_DISPLAY") && *std::getenv("WAYLAND_DISPLAY")); }

    std::string shellQuote(const std::string &s)
    {
        std::string q = "'";
        for (char c : s)
            q += c == '\'' ? std::string("'\\''") : std::string(1, c);
        return q + "'";
    }

    // runs a dialog tool; its first output line ("" if cancelled)
    std::string runTool(const std::string &cmd)
    {
        std::string out;
        if (std::FILE *p = popen(cmd.c_str(), "r"))
        {
            char buf[4096];
            if (std::fgets(buf, sizeof buf, p))
                out = buf;
            pclose(p);
        }
        while (!out.empty() && (out.back() == '\n' || out.back() == '\r'))
            out.pop_back();
        return out;
    }

#if defined(PS2X_HAS_GLFW)
    // the in-window browser: folders and .iso/.bin files; Enter / double-click opens, Backspace goes up, Esc cancels
    fs::path pickInWindow(fs::path dir, std::string message)
    {
        app::SetTraceLogLevel(app::LOG_WARNING);
        app::InitWindow(960, 600, "Silent Hill Origins - choose the game disc");
        app::SetTargetFPS(60);
        fs::path chosen;
        int sel = 0, top = 0;
        double lastClick = -1.0;
        int lastClickRow = -1;
        std::vector<fs::directory_entry> items;
        auto list = [&]()
        {
            items.clear();
            std::error_code ec;
            std::vector<fs::directory_entry> dirs, files;
            for (const auto &e : fs::directory_iterator(dir, fs::directory_options::skip_permission_denied, ec))
            {
                const std::string n = u8(e.path().filename());
                if (n.empty() || n[0] == '.')
                    continue;
                std::error_code e2;
                if (e.is_directory(e2))
                    dirs.push_back(e);
                else
                {
                    std::string ext = u8(e.path().extension());
                    for (char &c : ext)
                        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                    if (ext == ".iso" || ext == ".bin")
                        files.push_back(e);
                }
            }
            auto byName = [](const fs::directory_entry &a, const fs::directory_entry &b) { return u8(a.path().filename()) < u8(b.path().filename()); };
            std::sort(dirs.begin(), dirs.end(), byName);
            std::sort(files.begin(), files.end(), byName);
            items = dirs;
            items.insert(items.end(), files.begin(), files.end());
            sel = std::min(sel, std::max(0, static_cast<int>(items.size())));
        };
        list();
        const int rowH = 26, listY = 96, rows = (600 - listY - 70) / rowH;
        while (!app::WindowShouldClose() && chosen.empty())
        {
            const int count = static_cast<int>(items.size()) + 1; // row 0: ".." (the folder above)
            auto open = [&](int row)
            {
                if (row == 0)
                {
                    if (dir.has_parent_path() && dir.parent_path() != dir)
                        dir = dir.parent_path(), sel = 0, top = 0, list();
                    return;
                }
                const fs::directory_entry &e = items[static_cast<size_t>(row - 1)];
                std::error_code ec;
                if (e.is_directory(ec))
                {
                    dir = e.path(), sel = 0, top = 0, list();
                    return;
                }
                std::string why;
                if (ps2xIsoCheck(e.path(), why))
                    chosen = e.path();
                else
                    message = u8(e.path().filename()) + " " + why + ".";
            };
            if (app::IsKeyPressed(app::KEY_DOWN) || app::IsKeyPressedRepeat(app::KEY_DOWN)) sel = std::min(sel + 1, count - 1);
            if (app::IsKeyPressed(app::KEY_UP) || app::IsKeyPressedRepeat(app::KEY_UP)) sel = std::max(sel - 1, 0);
            if (app::IsKeyPressed(app::KEY_PAGE_DOWN)) sel = std::min(sel + rows, count - 1);
            if (app::IsKeyPressed(app::KEY_PAGE_UP)) sel = std::max(sel - rows, 0);
            if (app::IsKeyPressed(app::KEY_HOME)) sel = 0;
            if (app::IsKeyPressed(app::KEY_END)) sel = count - 1;
            if (app::IsKeyPressed(app::KEY_BACKSPACE) || app::IsKeyPressed(app::KEY_LEFT)) open(0);
            if (app::IsKeyPressed(app::KEY_ENTER) || app::IsKeyPressed(app::KEY_KP_ENTER) || app::IsKeyPressed(app::KEY_RIGHT)) open(sel);
            const float wheel = app::GetMouseWheelMove();
            if (wheel != 0.0f) top = std::clamp(top - static_cast<int>(wheel) * 3, 0, std::max(0, count - rows));
            if (sel < top) top = sel;
            if (sel >= top + rows) top = sel - rows + 1;
            if (app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT))
            {
                const gfx::Vector2 m = app::GetMousePosition();
                const int row = top + (static_cast<int>(m.y) - listY) / rowH;
                if (m.y >= listY && row < count && row < top + rows)
                {
                    if (row == lastClickRow && app::GetTime() - lastClick < 0.4)
                        open(row);
                    sel = row;
                    lastClickRow = row;
                    lastClick = app::GetTime();
                }
            }
            gfx::BeginDrawing();
            gfx::ClearBackground(gfx::Color{12, 12, 12, 255});
            gfx::DrawText("Choose your Silent Hill Origins disc image (.iso)", 24, 18, 24, gfx::Color{220, 220, 220, 255});
            gfx::DrawText(u8(dir).c_str(), 24, 56, 18, gfx::Color{150, 150, 150, 255});
            for (int r = 0; r < rows && top + r < count; ++r)
            {
                const int i = top + r, y = listY + r * rowH;
                if (i == sel)
                    gfx::DrawRectangle(16, y - 2, 928, rowH, gfx::Color{90, 20, 20, 255});
                std::string label = "..  (the folder above)";
                gfx::Color col{200, 200, 200, 255};
                if (i > 0)
                {
                    const fs::directory_entry &e = items[static_cast<size_t>(i - 1)];
                    std::error_code ec;
                    const bool isDir = e.is_directory(ec);
                    label = u8(e.path().filename()) + (isDir ? "/" : "");
                    col = isDir ? gfx::Color{170, 170, 200, 255} : gfx::Color{240, 240, 240, 255};
                }
                gfx::DrawText(label.c_str(), 28, y, 20, col);
            }
            if (!message.empty())
                gfx::DrawText(message.c_str(), 24, 600 - 62, 18, gfx::Color{230, 80, 70, 255});
            gfx::DrawText("Enter / double-click: open    Backspace: folder above    Esc: cancel", 24, 600 - 32, 18, gfx::Color{130, 130, 130, 255});
            gfx::EndDrawing();
        }
        app::CloseWindow();
        return chosen;
    }
#endif
#endif
}

// Asks for the game disc until a good one is chosen or the dialog is cancelled (then empty). first: why we ask.
fs::path ps2xPickIso(const fs::path &startDir, const std::string &first)
{
    std::string message = first;
#if defined(_WIN32)
    for (;;)
    {
        wchar_t file[32768] = L"";
        OPENFILENAMEW ofn{};
        ofn.lStructSize = sizeof ofn;
        ofn.lpstrFilter = L"PS2 disc images (*.iso, *.bin)\0*.iso;*.bin\0All files (*.*)\0*.*\0";
        ofn.lpstrFile = file;
        ofn.nMaxFile = 32768;
        const std::wstring init = startDir.wstring();
        ofn.lpstrInitialDir = init.c_str();
        const std::wstring title = fs::path(fromU8("Silent Hill Origins: choose the game disc - " + message)).wstring();
        ofn.lpstrTitle = title.c_str();
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
        if (!GetOpenFileNameW(&ofn))
            return {};
        const fs::path p(file);
        std::string why;
        if (ps2xIsoCheck(p, why))
            return p;
        message = u8(p.filename()) + " " + why;
        const std::wstring text = fs::path(fromU8(message + ".\n\nChoose the Silent Hill Origins (US) disc image.")).wstring();
        MessageBoxW(nullptr, text.c_str(), L"Silent Hill Origins", MB_ICONWARNING);
    }
#else
    const bool display = haveDisplay();
    const std::string start = u8(startDir) + "/";
    if (display && (onPath("zenity") || onPath("kdialog")))
    {
        const bool zen = onPath("zenity");
        for (;;)
        {
            const std::string cmd = zen ? "zenity --file-selection --title=" + shellQuote("Silent Hill Origins: choose the game disc - " + message) +
                                              " --filename=" + shellQuote(start) + " --file-filter=" + shellQuote("PS2 disc images | *.iso *.ISO *.bin *.BIN") +
                                              " --file-filter=" + shellQuote("All files | *") + " 2>/dev/null"
                                        : "kdialog --title " + shellQuote("Silent Hill Origins: choose the game disc - " + message) +
                                              " --getopenfilename " + shellQuote(start) + " " + shellQuote("*.iso *.ISO *.bin *.BIN|PS2 disc images") + " 2>/dev/null";
            const std::string got = runTool(cmd);
            if (got.empty())
                return {};
            std::string why;
            if (ps2xIsoCheck(fromU8(got), why))
                return fromU8(got);
            message = u8(fromU8(got).filename()) + " " + why;
            const std::string text = message + ".\n\nChoose the Silent Hill Origins (US) disc image.";
            runTool(zen ? "zenity --warning --title='Silent Hill Origins' --text=" + shellQuote(text) + " 2>/dev/null"
                        : "kdialog --title 'Silent Hill Origins' --sorry " + shellQuote(text) + " 2>/dev/null");
        }
    }
#if defined(PS2X_HAS_GLFW)
    if (display)
        return pickInWindow(startDir, message);
#endif
    std::fprintf(stderr, "[start] no way to show a file dialog here (no display, or no zenity/kdialog)\n");
    return {};
#endif
}
