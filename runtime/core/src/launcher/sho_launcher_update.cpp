// port 8801: the launcher's updater, the system side (kept apart from sho_launcher.cpp, as sho_launcher_os.cpp is,
// because windows.h clashes with the window layer's names).
//
//   shoUpdateFetchLatest  asks GitHub for the repository's newest release (api.github.com .../releases/latest; a
//                         pre-release or a draft is never "latest") and finds its game zip by name
//   shoUpdateDownload     downloads that zip to updates\ beside the game (as NAME.part, renamed when complete)
//   shoUpdateCheckFile    the size GitHub gave, and its sha256 (GitHub's "digest") when it gave one
//   shoUpdateInstall      unpacks the zip to updates\new\ (every file's CRC checked), then swaps the files in: each
//                         file the zip has is moved aside to updates\old-<version>-<time>\ and the new one moved in.
//                         Nothing is deleted. The running launcher.exe is moved aside too (Windows lets a running
//                         program be renamed) and the new launcher is started. Never written, even when the zip has
//                         them: settings (*.ini, start_choice.txt), saves (*.sav, saves\), logs\, the PSP files
//                         (gamedata\psp\, gamedata\movies\, model_cache\, *.pak, *.stamp, psp_*.txt / .bin), imported icons
//                         (gamedata\icons\), the disc (*.iso), updates\ itself
//   shoUpdateOpenPage     the release's page in the web browser
//
// Windows: WinHTTP (part of Windows, no DLL beside the game). Linux: curl started with its arguments (no shell).
// Port 8809: each platform takes only its own release file (shoUpdateAssetName). Linux from a game folder: the
// SHO_Native_Port_Linux.tar.xz is unpacked by tar (started with its arguments, no shell) into updates/new-<time>/ and
// its files swapped in as the zip's are. Linux from the AppImage: the new AppImage is downloaded beside the running
// one, the old one renamed NAME.old-<version> (kept), the new one put at its name, and started (its AppRun copies the
// new game files into the game's folder, ~/.local/share/silent-hill-origins).
// Nothing starts cmd.exe or PowerShell, and no .exe is edited in place: files are only moved and written whole.
#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib> // port 10400
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "zlib.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>
#include <winhttp.h>
#else
#include <cerrno>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif

#include "sho_launcher_update.h"
#include "../lib/ps2x_version_8800.h" // port 8804: the newest of the releases by their numbers
#include "sho_update_check_10400.h" // port 10400: the check in a windowless copy of launcher.exe (plain C)

namespace fs = std::filesystem;

static fs::path g_testSource8803; // port 8803: update.ini test_source= ("" = GitHub)
void shoUpdateSetTestSource(const fs::path &folder) { g_testSource8803 = folder; }


namespace
{
    std::string u8(const fs::path &p)
    {
        const std::u8string s = p.u8string();
        return std::string(s.begin(), s.end());
    }
    fs::path fromU8(const std::string &s) { return fs::path(std::u8string(s.begin(), s.end())); }
    std::string lower(std::string s)
    {
        for (char &c : s)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    // ---------------------------------------------------------------- a small JSON reader (GitHub's answer)
    struct Json
    {
        enum Type { kNull, kBool, kNum, kStr, kArr, kObj } type = kNull;
        double num = 0.0;
        bool b = false;
        std::string str;
        std::vector<Json> arr;
        std::vector<std::pair<std::string, Json>> obj;
        const Json *get(const char *key) const
        {
            for (const auto &kv : obj)
                if (kv.first == key)
                    return &kv.second;
            return nullptr;
        }
        std::string s(const char *key) const
        {
            const Json *j = get(key);
            return j && j->type == kStr ? j->str : std::string();
        }
    };
    struct JsonReader
    {
        const std::string &t;
        size_t i = 0;
        int depth = 0;
        void ws()
        {
            while (i < t.size() && std::isspace(static_cast<unsigned char>(t[i])))
                ++i;
        }
        bool str(std::string &out)
        {
            out.clear();
            if (i >= t.size() || t[i] != '"')
                return false;
            ++i;
            while (i < t.size() && t[i] != '"')
            {
                char c = t[i++];
                if (c != '\\')
                {
                    out += c;
                    continue;
                }
                if (i >= t.size())
                    return false;
                c = t[i++];
                switch (c)
                {
                case 'n': out += '\n'; break;
                case 't': out += '\t'; break;
                case 'r': out += '\r'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'u':
                {
                    if (i + 4 > t.size())
                        return false;
                    uint32_t cp = static_cast<uint32_t>(std::strtoul(t.substr(i, 4).c_str(), nullptr, 16));
                    i += 4;
                    if (cp >= 0xD800 && cp < 0xDC00 && i + 6 <= t.size() && t[i] == '\\' && t[i + 1] == 'u')
                    {
                        const uint32_t lo = static_cast<uint32_t>(std::strtoul(t.substr(i + 2, 4).c_str(), nullptr, 16));
                        i += 6;
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                    }
                    if (cp < 0x80)
                        out += static_cast<char>(cp);
                    else if (cp < 0x800)
                        out += static_cast<char>(0xC0 | cp >> 6), out += static_cast<char>(0x80 | (cp & 63));
                    else if (cp < 0x10000)
                        out += static_cast<char>(0xE0 | cp >> 12), out += static_cast<char>(0x80 | (cp >> 6 & 63)),
                            out += static_cast<char>(0x80 | (cp & 63));
                    else
                        out += static_cast<char>(0xF0 | cp >> 18), out += static_cast<char>(0x80 | (cp >> 12 & 63)),
                            out += static_cast<char>(0x80 | (cp >> 6 & 63)), out += static_cast<char>(0x80 | (cp & 63));
                    break;
                }
                default: out += c; break; // \" \\ \/
                }
            }
            if (i >= t.size())
                return false;
            ++i;
            return true;
        }
        bool value(Json &v)
        {
            ws();
            if (i >= t.size() || ++depth > 64)
                return false;
            bool ok = true;
            const char c = t[i];
            if (c == '{')
            {
                v.type = Json::kObj;
                ++i;
                ws();
                if (i < t.size() && t[i] == '}')
                    ++i;
                else
                    for (;;)
                    {
                        ws();
                        std::string k;
                        Json item;
                        if (!str(k))
                            return false;
                        ws();
                        if (i >= t.size() || t[i++] != ':' || !value(item))
                            return false;
                        v.obj.emplace_back(std::move(k), std::move(item));
                        ws();
                        if (i < t.size() && t[i] == ',')
                        {
                            ++i;
                            continue;
                        }
                        if (i < t.size() && t[i] == '}')
                        {
                            ++i;
                            break;
                        }
                        return false;
                    }
            }
            else if (c == '[')
            {
                v.type = Json::kArr;
                ++i;
                ws();
                if (i < t.size() && t[i] == ']')
                    ++i;
                else
                    for (;;)
                    {
                        Json item;
                        if (!value(item))
                            return false;
                        v.arr.push_back(std::move(item));
                        ws();
                        if (i < t.size() && t[i] == ',')
                        {
                            ++i;
                            continue;
                        }
                        if (i < t.size() && t[i] == ']')
                        {
                            ++i;
                            break;
                        }
                        return false;
                    }
            }
            else if (c == '"')
            {
                v.type = Json::kStr;
                ok = str(v.str);
            }
            else if (t.compare(i, 4, "true") == 0)
                v.type = Json::kBool, v.b = true, i += 4;
            else if (t.compare(i, 5, "false") == 0)
                v.type = Json::kBool, i += 5;
            else if (t.compare(i, 4, "null") == 0)
                i += 4;
            else
            {
                char *end = nullptr;
                v.type = Json::kNum;
                v.num = std::strtod(t.c_str() + i, &end);
                if (end == t.c_str() + i)
                    return false;
                i = static_cast<size_t>(end - t.c_str());
            }
            --depth;
            return ok;
        }
    };

    // ---------------------------------------------------------------- SHA-256 (to check GitHub's digest)
    struct Sha256
    {
        uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
        unsigned char buf[64];
        size_t used = 0;
        uint64_t total = 0;
        static uint32_t ror(uint32_t x, int n) { return x >> n | x << (32 - n); }
        void block(const unsigned char *p)
        {
            static const uint32_t k[64] = {
                0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be,
                0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa,
                0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85,
                0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
                0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f,
                0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
            uint32_t w[64];
            for (int j = 0; j < 16; ++j)
                w[j] = uint32_t(p[j * 4]) << 24 | uint32_t(p[j * 4 + 1]) << 16 | uint32_t(p[j * 4 + 2]) << 8 | p[j * 4 + 3];
            for (int j = 16; j < 64; ++j)
            {
                const uint32_t s0 = ror(w[j - 15], 7) ^ ror(w[j - 15], 18) ^ (w[j - 15] >> 3);
                const uint32_t s1 = ror(w[j - 2], 17) ^ ror(w[j - 2], 19) ^ (w[j - 2] >> 10);
                w[j] = w[j - 16] + s0 + w[j - 7] + s1;
            }
            uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
            for (int j = 0; j < 64; ++j)
            {
                const uint32_t t1 = hh + (ror(e, 6) ^ ror(e, 11) ^ ror(e, 25)) + ((e & f) ^ (~e & g)) + k[j] + w[j];
                const uint32_t t2 = (ror(a, 2) ^ ror(a, 13) ^ ror(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
                hh = g, g = f, f = e, e = d + t1, d = c, c = b, b = a, a = t1 + t2;
            }
            h[0] += a, h[1] += b, h[2] += c, h[3] += d, h[4] += e, h[5] += f, h[6] += g, h[7] += hh;
        }
        void add(const unsigned char *p, size_t n)
        {
            total += n;
            while (n)
            {
                const size_t take = std::min(n, size_t(64) - used);
                std::memcpy(buf + used, p, take);
                used += take, p += take, n -= take;
                if (used == 64)
                    block(buf), used = 0;
            }
        }
        std::string hex()
        {
            const uint64_t bits = total * 8;
            const unsigned char one = 0x80, zero = 0;
            add(&one, 1);
            while (used != 56)
                add(&zero, 1);
            unsigned char len[8];
            for (int j = 0; j < 8; ++j)
                len[j] = static_cast<unsigned char>(bits >> (56 - 8 * j));
            add(len, 8);
            char out[65];
            for (int j = 0; j < 8; ++j)
                std::snprintf(out + j * 8, 9, "%08x", h[j]);
            return std::string(out, 64);
        }
    };

    // ---------------------------------------------------------------- HTTPS
    // GET url; each piece of the answer goes to sink (false from sink = stop). total: the size when the server said it
    using Sink = std::function<bool(const char *, size_t)>;
#if defined(_WIN32)
    std::wstring widen(const std::string &s)
    {
        if (s.empty())
            return std::wstring();
        const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
        std::wstring w(static_cast<size_t>(n), L'\0');
        MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), w.data(), n);
        return w;
    }
    bool httpGet(const std::string &url, const char *accept, int timeoutMs, const Sink &sink, long long *total, std::string &why)
    {
        const std::wstring wurl = widen(url);
        URL_COMPONENTS uc{};
        uc.dwStructSize = sizeof uc;
        wchar_t host[256] = {}, path[2048] = {};
        uc.lpszHostName = host;
        uc.dwHostNameLength = 255;
        uc.lpszUrlPath = path;
        uc.dwUrlPathLength = 2047;
        wchar_t extra[2048] = {};
        uc.lpszExtraInfo = extra;
        uc.dwExtraInfoLength = 2047;
        if (!WinHttpCrackUrl(wurl.c_str(), 0, 0, &uc) || uc.nScheme != INTERNET_SCHEME_HTTPS)
        {
            why = "not an https address";
            return false;
        }
        struct H
        {
            HINTERNET h = nullptr;
            ~H()
            {
                if (h)
                    WinHttpCloseHandle(h);
            }
        } session, connect, request;
        session.h = WinHttpOpen(L"sho-origins-native-launcher", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
        if (!session.h) // (Windows before 8.1: no automatic proxy)
            session.h = WinHttpOpen(L"sho-origins-native-launcher", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
        if (!session.h)
        {
            why = "no internet (WinHTTP " + std::to_string(GetLastError()) + ")";
            return false;
        }
        WinHttpSetTimeouts(session.h, timeoutMs, timeoutMs, timeoutMs, timeoutMs);
        connect.h = WinHttpConnect(session.h, host, uc.nPort, 0);
        const std::wstring object = std::wstring(path) + extra;
        if (connect.h)
            request.h = WinHttpOpenRequest(connect.h, L"GET", object.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (!request.h)
        {
            why = "couldn't reach " + url.substr(0, url.find('/', 8));
            return false;
        }
        const std::wstring headers = L"Accept: " + widen(accept) + L"\r\nX-GitHub-Api-Version: 2022-11-28\r\n";
        if (!WinHttpSendRequest(request.h, headers.c_str(), static_cast<DWORD>(-1), WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
            !WinHttpReceiveResponse(request.h, nullptr))
        {
            why = "no answer from " + url.substr(0, url.find('/', 8)) + " (offline? error " + std::to_string(GetLastError()) + ")";
            return false;
        }
        DWORD status = 0, size = sizeof status;
        WinHttpQueryHeaders(request.h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX);
        if (status != 200)
        {
            why = "the server answered " + std::to_string(status);
            return false;
        }
        if (total)
        {
            wchar_t len[32] = {};
            DWORD lsz = sizeof len;
            *total = WinHttpQueryHeaders(request.h, WINHTTP_QUERY_CONTENT_LENGTH, WINHTTP_HEADER_NAME_BY_INDEX, len, &lsz, WINHTTP_NO_HEADER_INDEX)
                         ? _wtoi64(len) : 0;
        }
        std::vector<char> buf(1 << 16);
        for (;;)
        {
            DWORD got = 0;
            if (!WinHttpReadData(request.h, buf.data(), static_cast<DWORD>(buf.size()), &got))
            {
                why = "the download stopped (error " + std::to_string(GetLastError()) + ")";
                return false;
            }
            if (got == 0)
                return true;
            if (!sink(buf.data(), got))
            {
                why = "stopped";
                return false;
            }
        }
    }
#else
    // Linux: curl, started with its arguments (no shell), into a file beside the game; then read back
    bool httpGet(const std::string &url, const char *accept, int timeoutMs, const Sink &sink, long long *total, std::string &why)
    {
        if (total)
            *total = 0;
        char tmpl[] = "/tmp/sho_update_XXXXXX";
        const int fd = mkstemp(tmpl);
        if (fd < 0)
        {
            why = "no temporary file";
            return false;
        }
        close(fd);
        const std::string hdr = std::string("Accept: ") + accept, secs = std::to_string(std::max(timeoutMs / 1000, 1));
        std::vector<std::string> args = {"curl", "-fsSL", "--connect-timeout", secs, "-H", hdr, "-A", "sho-origins-native-launcher", "-o", tmpl, url};
        std::vector<char *> argv;
        for (std::string &s : args)
            argv.push_back(s.data());
        argv.push_back(nullptr);
        pid_t pid = 0;
        int st = 0;
        const bool ran = posix_spawnp(&pid, "curl", nullptr, nullptr, argv.data(), environ) == 0 && waitpid(pid, &st, 0) == pid &&
                         WIFEXITED(st) && WEXITSTATUS(st) == 0;
        bool ok = ran;
        if (!ran)
            why = "curl couldn't get " + url.substr(0, url.find('/', 8));
        std::ifstream in(tmpl, std::ios::binary);
        std::vector<char> buf(1 << 16);
        while (ok && in)
        {
            in.read(buf.data(), static_cast<std::streamsize>(buf.size()));
            const std::streamsize n = in.gcount();
            if (n > 0 && !sink(buf.data(), static_cast<size_t>(n)))
            {
                why = "stopped";
                ok = false;
            }
        }
        in.close();
        std::remove(tmpl); // (our own temporary file)
        return ok;
    }
#endif

    // ---------------------------------------------------------------- files
    // a path inside the zip that must never be written (the player's own files)
    bool protectedPath(const std::string &rel)
    {
        const std::string l = lower(rel);
        const std::string name = l.substr(l.find_last_of('/') + 1);
        const std::string top = l.substr(0, l.find('/'));
        auto ends = [&](const char *e) { const size_t n = std::strlen(e); return name.size() >= n && name.compare(name.size() - n, n, e) == 0; };
        if (ends(".ini") || ends(".sav") || ends(".log") || ends(".stamp") || ends(".pak") || ends(".iso") || ends(".part"))
            return true;
        if (name == "start_choice.txt" || name == "update_note.txt" || name.rfind("sho_capture", 0) == 0 ||
            (name.rfind("psp_", 0) == 0 && (ends(".txt") || ends(".bin")))) // (psp_lighting.txt, psp_room_light.bin)
            return true;
        if (top == "updates" || top == "logs" || top == "saves" || top == "model_cache" || top == "replays")
            return true;
        if (l.rfind("gamedata/psp/", 0) == 0 || l.rfind("gamedata/saves", 0) == 0 || l.rfind("gamedata/movies/", 0) == 0 ||
            l.rfind("gamedata/icons/", 0) == 0)
            return true;
        return false;
    }
    bool safeRel(const std::string &rel)
    {
        if (rel.empty() || rel[0] == '/' || rel.find(':') != std::string::npos)
            return false;
        size_t i = 0;
        while (i <= rel.size())
        {
            const size_t j = std::min(rel.find('/', i), rel.size());
            const std::string part = rel.substr(i, j - i);
            if (part == ".." || part == ".")
                return false;
            i = j + 1;
        }
        return true;
    }

    // a file nobody else has open (sho.exe running: open with no sharing fails). False when it is in use
    bool notInUse(const fs::path &p)
    {
        std::error_code ec;
        if (!fs::exists(p, ec))
            return true;
#if defined(_WIN32)
        HANDLE h = CreateFileW(p.wstring().c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE)
            return GetLastError() != ERROR_SHARING_VIOLATION;
        CloseHandle(h);
#endif
        return true;
    }

    bool moveFile(const fs::path &from, const fs::path &to)
    {
        std::error_code ec;
        fs::create_directories(to.parent_path(), ec);
#if defined(_WIN32)
        return MoveFileExW(from.wstring().c_str(), to.wstring().c_str(), MOVEFILE_COPY_ALLOWED | MOVEFILE_WRITE_THROUGH) != 0;
#else
        fs::rename(from, to, ec);
        return !ec;
#endif
    }

    // ---------------------------------------------------------------- the zip
    struct ZipEntry
    {
        std::string name;
        uint16_t method = 0, flags = 0;
        uint32_t crc = 0;
        uint64_t csize = 0, usize = 0, local = 0;
    };
    uint16_t rd16(const unsigned char *p) { return static_cast<uint16_t>(p[0] | p[1] << 8); }
    uint32_t rd32(const unsigned char *p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }

    bool zipList(std::ifstream &f, std::vector<ZipEntry> &out, std::string &why)
    {
        f.seekg(0, std::ios::end);
        const uint64_t size = static_cast<uint64_t>(f.tellg());
        const uint64_t tail = std::min<uint64_t>(size, 65557);
        std::vector<unsigned char> t(tail);
        f.seekg(static_cast<std::streamoff>(size - tail));
        f.read(reinterpret_cast<char *>(t.data()), static_cast<std::streamsize>(tail));
        long eocd = -1;
        for (long k = static_cast<long>(tail) - 22; k >= 0; --k)
            if (rd32(&t[static_cast<size_t>(k)]) == 0x06054b50u)
            {
                eocd = k;
                break;
            }
        if (eocd < 0)
        {
            why = "not a zip file";
            return false;
        }
        const unsigned char *e = &t[static_cast<size_t>(eocd)];
        uint64_t count = rd16(e + 10), cdSize = rd32(e + 12), cdOff = rd32(e + 16);
        if (count == 0xFFFF || cdOff == 0xFFFFFFFFu) // zip64: its own end record
        {
            if (eocd < 20 || rd32(&t[static_cast<size_t>(eocd - 20)]) != 0x07064b50u)
            {
                why = "zip64 file without its end record";
                return false;
            }
            const unsigned char *loc = &t[static_cast<size_t>(eocd - 20)];
            const uint64_t z64 = uint64_t(rd32(loc + 8)) | uint64_t(rd32(loc + 12)) << 32;
            unsigned char r[56];
            f.seekg(static_cast<std::streamoff>(z64));
            f.read(reinterpret_cast<char *>(r), 56);
            if (!f || rd32(r) != 0x06064b50u)
            {
                why = "zip64 end record unreadable";
                return false;
            }
            count = uint64_t(rd32(r + 32)) | uint64_t(rd32(r + 36)) << 32;
            cdSize = uint64_t(rd32(r + 40)) | uint64_t(rd32(r + 44)) << 32;
            cdOff = uint64_t(rd32(r + 48)) | uint64_t(rd32(r + 52)) << 32;
        }
        if (cdOff + cdSize > size || count > 100000)
        {
            why = "the zip's file list is damaged";
            return false;
        }
        std::vector<unsigned char> cd(static_cast<size_t>(cdSize));
        f.clear();
        f.seekg(static_cast<std::streamoff>(cdOff));
        f.read(reinterpret_cast<char *>(cd.data()), static_cast<std::streamsize>(cdSize));
        size_t p = 0;
        for (uint64_t n = 0; n < count; ++n)
        {
            if (p + 46 > cd.size() || rd32(&cd[p]) != 0x02014b50u)
            {
                why = "the zip's file list is damaged";
                return false;
            }
            ZipEntry z;
            z.flags = rd16(&cd[p + 8]);
            z.method = rd16(&cd[p + 10]);
            z.crc = rd32(&cd[p + 16]);
            z.csize = rd32(&cd[p + 20]);
            z.usize = rd32(&cd[p + 24]);
            const size_t nlen = rd16(&cd[p + 28]), xlen = rd16(&cd[p + 30]), clen = rd16(&cd[p + 32]);
            z.local = rd32(&cd[p + 42]);
            if (p + 46 + nlen + xlen + clen > cd.size())
            {
                why = "the zip's file list is damaged";
                return false;
            }
            z.name.assign(reinterpret_cast<const char *>(&cd[p + 46]), nlen);
            // zip64 sizes / offset in the extra field
            size_t x = p + 46 + nlen;
            const size_t xend = x + xlen;
            while (x + 4 <= xend)
            {
                const uint16_t id = rd16(&cd[x]), len = rd16(&cd[x + 2]);
                if (id == 1)
                {
                    size_t q = x + 4;
                    auto take = [&](uint64_t &v)
                    {
                        if (v == 0xFFFFFFFFu && q + 8 <= x + 4 + len)
                        {
                            v = uint64_t(rd32(&cd[q])) | uint64_t(rd32(&cd[q + 4])) << 32;
                            q += 8;
                        }
                    };
                    take(z.usize);
                    take(z.csize);
                    take(z.local);
                }
                x += 4 + len;
            }
            std::replace(z.name.begin(), z.name.end(), '\\', '/');
            while (z.name.rfind("./", 0) == 0) // port 8803: zips made with tar -C dir . name their files ./x
                z.name.erase(0, 2);
            out.push_back(std::move(z));
            p += 46 + nlen + xlen + clen;
        }
        return true;
    }

    // one file out of the zip to `to`, its CRC checked
    bool zipExtract(std::ifstream &f, const ZipEntry &z, const fs::path &to, std::string &why)
    {
        unsigned char lh[30];
        f.clear();
        f.seekg(static_cast<std::streamoff>(z.local));
        f.read(reinterpret_cast<char *>(lh), 30);
        if (!f || rd32(lh) != 0x04034b50u)
        {
            why = z.name + ": damaged in the zip";
            return false;
        }
        f.seekg(static_cast<std::streamoff>(z.local + 30 + rd16(lh + 26) + rd16(lh + 28)));
        if (z.flags & 1)
        {
            why = z.name + ": the zip has a password";
            return false;
        }
        if (z.method != 0 && z.method != 8)
        {
            why = z.name + ": packed a way this launcher can't unpack (use plain zip / Deflate)";
            return false;
        }
        std::error_code ec;
        fs::create_directories(to.parent_path(), ec);
        std::ofstream out(to, std::ios::binary | std::ios::trunc);
        if (!out)
        {
            why = "couldn't write " + u8(to);
            return false;
        }
        uLong crc = crc32(0L, Z_NULL, 0);
        uint64_t left = z.csize, made = 0;
        std::vector<char> in(1 << 16), buf(1 << 16);
        z_stream s{};
        if (z.method == 8 && inflateInit2(&s, -MAX_WBITS) != Z_OK)
        {
            why = "zlib";
            return false;
        }
        bool ok = true, done = false;
        while (ok && !done)
        {
            const size_t want = static_cast<size_t>(std::min<uint64_t>(left, in.size()));
            if (want == 0 && z.method == 0)
                break;
            f.read(in.data(), static_cast<std::streamsize>(want));
            if (static_cast<size_t>(f.gcount()) != want)
            {
                ok = false;
                break;
            }
            left -= want;
            if (z.method == 0)
            {
                crc = crc32(crc, reinterpret_cast<const Bytef *>(in.data()), static_cast<uInt>(want));
                out.write(in.data(), static_cast<std::streamsize>(want));
                made += want;
                continue;
            }
            s.next_in = reinterpret_cast<Bytef *>(in.data());
            s.avail_in = static_cast<uInt>(want);
            do
            {
                s.next_out = reinterpret_cast<Bytef *>(buf.data());
                s.avail_out = static_cast<uInt>(buf.size());
                const int r = inflate(&s, Z_NO_FLUSH);
                if (r != Z_OK && r != Z_STREAM_END && !(r == Z_BUF_ERROR && want == 0))
                {
                    ok = false;
                    break;
                }
                const size_t n = buf.size() - s.avail_out;
                crc = crc32(crc, reinterpret_cast<const Bytef *>(buf.data()), static_cast<uInt>(n));
                out.write(buf.data(), static_cast<std::streamsize>(n));
                made += n;
                if (r == Z_STREAM_END)
                {
                    done = true;
                    break;
                }
            } while (s.avail_out == 0);
            if (want == 0 && !done)
                ok = false;
        }
        if (z.method == 8)
            inflateEnd(&s);
        out.close();
        if (!ok || !out || made != z.usize || crc != z.crc)
        {
            why = z.name + ": didn't unpack right (damaged download?)";
            return false;
        }
        return true;
    }
}

// ---------------------------------------------------------------- what sho_launcher.cpp calls

// port 10400 (12-18: "the launcher still can lag when it's checking for updates"): on Windows the check runs in
// a second, windowless copy of launcher.exe (sho_update_check_10400.c says why); this asks that copy and reads its
// answer. -1: not used (PS2X_10400_OFF=1, this IS the copy, or the copy couldn't start): check here as before
namespace
{
    bool g_child10400 = false; // this program is the check-only copy
    std::string oneLine10400(std::string v)
    {
        for (char &c : v)
            if (c == '\r' || c == '\n')
                c = ' ';
        return v;
    }
    int fetchInCopy10400(const std::string &repo, const std::string &assetName, ShoUpdateRelease &r, std::string &why)
    {
        if (g_child10400 || sho10400Off())
            return -1;
        std::vector<char> out(64 * 1024), w(512);
        const std::string test = g_testSource8803.empty() ? std::string() : u8(g_testSource8803);
        const auto t0 = std::chrono::steady_clock::now();
        if (!sho10400Run(repo.c_str(), assetName.c_str(), test.c_str(), 60000, out.data(), out.size(), w.data(), w.size()))
        {
            std::fprintf(stderr, "launcher: port 10400: no check copy (%s), checking inside the launcher\n", w.data());
            return -1;
        }
        const long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
        std::fprintf(stderr, "launcher: port 10400: checked in a windowless copy of the launcher (%lld ms)\n", ms);
        auto get = [&](const char *key)
        {
            std::vector<char> v(16 * 1024);
            return sho10400Get(out.data(), key, v.data(), v.size()) ? std::string(v.data()) : std::string();
        };
        if (get("done") != "1")
        {
            why = w[0] ? std::string(w.data()) : std::string("the update check stopped early");
            return 0;
        }
        if (get("ok") != "1")
        {
            why = get("why");
            if (why.empty())
                why = "the update check found nothing";
            return 0;
        }
        r = ShoUpdateRelease{};
        r.tag = get("tag");
        r.title = get("title");
        r.page = get("page");
        r.assetUrl = get("url");
        r.assetDigest = get("digest");
        r.assetSize = std::strtoll(get("size").c_str(), nullptr, 10);
        return 1;
    }
}

// GitHub's newest release of repo ("owner/name") and its asset named assetName (case ignored).
// port 8804 (12-12: his releases are all marked pre-release, and GitHub's releases/latest skips those, so the
// launcher found nothing): the repository's last 30 releases are read and the one with the highest number in its tag
// (else its title) is taken, pre-release or not; drafts never count
bool shoUpdateFetchLatest(const std::string &repo, const std::string &assetName, ShoUpdateRelease &r, std::string &why)
{
    const int copy10400 = fetchInCopy10400(repo, assetName, r, why); // port 10400: in a windowless copy (Windows)
    if (copy10400 >= 0)
        return copy10400 == 1;
    std::string body;
    const std::string url = "https://api.github.com/repos/" + repo + "/releases?per_page=30";
    if (!g_testSource8803.empty()) // port 8803: the test folder's latest.json instead of GitHub
    {
        std::ifstream in(g_testSource8803 / "latest.json", std::ios::binary);
        if (!in)
        {
            why = "no latest.json in the test folder " + u8(g_testSource8803);
            return false;
        }
        body.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    }
    else if (!httpGet(url, "application/vnd.github+json", 6000, [&](const char *p, size_t n) { body.append(p, n); return body.size() < (8u << 20); }, nullptr, why))
        return false;
    Json all;
    JsonReader rd{body};
    if (!rd.value(all) || (all.type != Json::kObj && all.type != Json::kArr))
    {
        why = "GitHub's answer couldn't be read";
        return false;
    }
    // port 8804: a list of releases (or one, as the test folder's latest.json may be): the highest number wins
    const Json *best = nullptr;
    std::string bestVer;
    auto consider = [&](const Json &rel)
    {
        const Json *draft = rel.get("draft");
        if (rel.type != Json::kObj || (draft && draft->type == Json::kBool && draft->b))
            return;
        std::string v = rel.s("tag_name");
        if (sho8800::versionParts(v).empty())
            v = rel.s("name");
        if (sho8800::versionParts(v).empty())
            return;
        if (!best || sho8800::versionCompare(v, bestVer) == 1)
            best = &rel, bestVer = v;
    };
    if (all.type == Json::kArr)
        for (const Json &rel : all.arr)
            consider(rel);
    else
        consider(all);
    if (!best)
    {
        why = "GitHub has no release with a version number";
        return false;
    }
    const Json &j = *best;
    r = ShoUpdateRelease{};
    r.tag = j.s("tag_name");
    r.title = j.s("name");
    r.page = j.s("html_url");
    if (r.tag.empty())
    {
        why = "GitHub gave no release";
        return false;
    }
    // port 8806: the exact name wins; else a zip whose name starts with the same name (SHO_Native_Port_Windows_Beta_0.87.zip)
    // port 8809: the same for each platform's own ending (.zip, .tar.xz, .AppImage): another platform's file never counts
    const std::string want = lower(assetName);
    std::string stem = want, ext;
    for (const char *e : {".tar.xz", ".tar.gz", ".appimage", ".zip"})
    {
        const size_t n = std::strlen(e);
        if (stem.size() > n && stem.compare(stem.size() - n, n, e) == 0)
        {
            ext = e;
            stem.resize(stem.size() - n);
            break;
        }
    }
    const Json *pick = nullptr;
    if (const Json *assets = j.get("assets"))
    {
        for (const Json &a : assets->arr)
            if (lower(a.s("name")) == want)
            {
                pick = &a;
                break;
            }
        if (!pick)
            for (const Json &a : assets->arr)
            {
                const std::string n = lower(a.s("name"));
                if (!ext.empty() && n.size() >= stem.size() + ext.size() && n.compare(0, stem.size(), stem) == 0 &&
                    n.compare(n.size() - ext.size(), ext.size(), ext) == 0)
                {
                    pick = &a;
                    break;
                }
            }
    }
    if (pick)
            {
                const Json &a = *pick;
                r.assetUrl = a.s("browser_download_url");
                r.assetDigest = a.s("digest");
                const Json *sz = a.get("size");
                r.assetSize = sz && sz->type == Json::kNum ? static_cast<long long>(sz->num) : 0;
            }
    return true;
}

// the zip to `to` (written as to.part, renamed when whole). got: bytes so far; cancel: set to stop
bool shoUpdateDownload(const std::string &url, const fs::path &to, std::atomic<long long> &got, std::atomic<long long> &total,
                       std::atomic<bool> &cancel, std::string &why)
{
    std::error_code ec;
    fs::create_directories(to.parent_path(), ec);
    fs::path part = to;
    part += ".part";
    std::ofstream out(part, std::ios::binary | std::ios::trunc);
    if (!out)
    {
        why = "couldn't write " + u8(part);
        return false;
    }
    got = 0;
    long long t = 0;
    // port 8803: with a test folder, an address that isn't https:// is a file in it, copied in the same pieces
    auto copyLocal = [&](const Sink &sink, long long *total, std::string &err)
    {
        const fs::path from = g_testSource8803 / fromU8(url);
        std::ifstream in(from, std::ios::binary);
        if (!in)
        {
            err = "no " + u8(from);
            return false;
        }
        std::error_code sec;
        *total = static_cast<long long>(fs::file_size(from, sec));
        std::vector<char> buf(1 << 16);
        while (in)
        {
            in.read(buf.data(), static_cast<std::streamsize>(buf.size()));
            if (in.gcount() > 0 && !sink(buf.data(), static_cast<size_t>(in.gcount())))
            {
                err = "stopped";
                return false;
            }
        }
        return true;
    };
    const bool local = !g_testSource8803.empty() && url.rfind("https://", 0) != 0;
    const bool ok = local ? copyLocal([&](const char *p, size_t n)
                                      {
                                          out.write(p, static_cast<std::streamsize>(n));
                                          got += static_cast<long long>(n);
                                          return !cancel.load() && static_cast<bool>(out);
                                      },
                                      &t, why)
                          : httpGet(url, "application/octet-stream", 30000,
                            [&](const char *p, size_t n)
                            {
                                out.write(p, static_cast<std::streamsize>(n));
                                got += static_cast<long long>(n);
                                return !cancel.load() && static_cast<bool>(out);
                            },
                            &t, why);
    out.close();
    if (t > 0)
        total = t;
    if (!ok || !out)
    {
        if (cancel.load())
            why = "Download stopped.";
        return false;
    }
    fs::rename(part, to, ec); // (over an older download of the same name)
    if (ec)
    {
        why = "couldn't rename " + u8(part);
        return false;
    }
    return true;
}

// the downloaded zip: the size GitHub gave and its sha256 ("sha256:<hex>") when GitHub gave one
bool shoUpdateCheckFile(const fs::path &file, long long size, const std::string &digest, std::string &why)
{
    std::error_code ec;
    const long long have = static_cast<long long>(fs::file_size(file, ec));
    if (ec || (size > 0 && have != size))
    {
        why = "The download is the wrong size (" + std::to_string(have) + " of " + std::to_string(size) + " bytes).";
        return false;
    }
    if (digest.rfind("sha256:", 0) != 0)
        return true; // (no digest from GitHub: the size and every file's CRC in the zip are the check)
    std::ifstream in(file, std::ios::binary);
    Sha256 h;
    std::vector<char> buf(1 << 16);
    while (in)
    {
        in.read(buf.data(), static_cast<std::streamsize>(buf.size()));
        h.add(reinterpret_cast<const unsigned char *>(buf.data()), static_cast<size_t>(in.gcount()));
    }
    if (lower(digest.substr(7)) != h.hex())
    {
        why = "The download doesn't match GitHub's checksum.";
        return false;
    }
    return true;
}

static bool swapInFiles8809(const std::vector<std::string> &rels, const fs::path &stage, const fs::path &gameDir, const std::string &oldVersion,
                            int &done, std::string &why);
static bool installTar8809(const fs::path &file, const fs::path &gameDir, const std::string &oldVersion, int &done, std::string &why);
static bool installAppImage8809(const fs::path &file, const std::string &oldVersion, int &done, std::string &why);

// "Beta 0.90" -> "Beta_0.90" (a file or folder name)
static std::string nameSafe8809(const std::string &text)
{
    std::string out;
    for (char c : text)
        out += std::isalnum(static_cast<unsigned char>(c)) || c == '.' ? c : '_';
    return out;
}

// unpacks zip into gameDir (see the top). done: the files put in
bool shoUpdateInstall(const fs::path &zip, const fs::path &gameDir, const std::string &oldVersion, int &done, std::string &why)
{
    done = 0;
    { // port 8809: the Linux release files
        const std::string n = lower(u8(zip.filename()));
        auto ends = [&](const char *e) { const size_t k = std::strlen(e); return n.size() >= k && n.compare(n.size() - k, k, e) == 0; };
        if (ends(".appimage") || ends(".appimage.new"))
            return installAppImage8809(zip, oldVersion, done, why);
        if (ends(".tar.xz") || ends(".tar.gz"))
            return installTar8809(zip, gameDir, oldVersion, done, why);
    }
    std::ifstream f(zip, std::ios::binary);
    std::vector<ZipEntry> all;
    if (!f || !zipList(f, all, why))
        return false;
    // a zip of the folder (one top folder holding sho.exe) works as well as a zip of its files
    std::string prefix;
    {
        bool rootGame = false;
        std::string gameAt;
        for (const ZipEntry &z : all)
        {
            const std::string l = lower(z.name);
            if (l == "sho.exe" || l == "sho")
                rootGame = true;
            else if (l.size() > 8 && (l.compare(l.size() - 8, 8, "/sho.exe") == 0) && l.find('/') == l.size() - 8)
                gameAt = z.name.substr(0, z.name.size() - 7);
        }
        if (!rootGame && gameAt.empty())
        {
            why = "The zip has no sho.exe in it: it isn't the game.";
            return false;
        }
        if (!rootGame)
            prefix = gameAt;
    }
    std::vector<std::pair<ZipEntry, std::string>> files; // entry, path in the game folder
    int skipped = 0;
    for (const ZipEntry &z : all)
    {
        if (z.name.empty() || z.name.back() == '/' || z.name.compare(0, prefix.size(), prefix) != 0)
            continue;
        const std::string rel = z.name.substr(prefix.size());
        if (!safeRel(rel))
        {
            why = "The zip has a file outside the game folder (" + z.name + ").";
            return false;
        }
        if (protectedPath(rel))
        {
            ++skipped;
            continue;
        }
        files.emplace_back(z, rel);
    }
    // 1: everything unpacked beside the game first (updates\new\); nothing in the game folder changed yet
    const fs::path stage = gameDir / "updates" / "new";
    std::error_code ec;
    for (const auto &fe : files)
        if (!zipExtract(f, fe.first, stage / fromU8(fe.second), why))
            return false;
    f.close();
    std::vector<std::string> rels;
    for (const auto &fe : files)
        rels.push_back(fe.second);
    (void)skipped;
    return swapInFiles8809(rels, stage, gameDir, oldVersion, done, why);
}

// port 8809 (was the end of shoUpdateInstall): the unpacked files (fresh/<rel>) swapped into the game folder
static bool swapInFiles8809(const std::vector<std::string> &rels, const fs::path &stage, const fs::path &gameDir, const std::string &oldVersion,
                            int &done, std::string &why)
{
    std::error_code ec;
    // 2: the game and its tools closed
    for (const std::string &rel : rels)
    {
        const std::string l = lower(rel);
        if (l.size() > 4 && l.compare(l.size() - 4, 4, ".exe") == 0 && l != "launcher.exe" && !notInUse(gameDir / fromU8(rel)))
        {
            why = rel + " is running: close the game and try again.";
            return false;
        }
    }
    // 3: each old file moved aside to updates\old-<version>-<time>\, the new one moved in; any failure puts back
    // everything moved so far
    const std::string tagDir = "old-" + nameSafe8809(oldVersion) + "-" + std::to_string(static_cast<long long>(std::time(nullptr)));
    const fs::path backup = gameDir / "updates" / fromU8(tagDir);
    std::vector<std::pair<fs::path, fs::path>> movedAside, movedIn; // (where it is now, where it was)
    auto rollBack = [&]
    {
        for (auto it = movedIn.rbegin(); it != movedIn.rend(); ++it)
            moveFile(it->first, it->second);
        for (auto it = movedAside.rbegin(); it != movedAside.rend(); ++it)
            moveFile(it->first, it->second);
    };
    for (const std::string &rel : rels)
    {
        const fs::path target = gameDir / fromU8(rel), fresh = stage / fromU8(rel), old = backup / fromU8(rel);
        if (fs::exists(target, ec))
        {
            if (!moveFile(target, old))
            {
                why = "couldn't move " + rel + " aside (in use?). Nothing was changed.";
                rollBack();
                return false;
            }
            movedAside.emplace_back(old, target);
        }
        if (!moveFile(fresh, target))
        {
            why = "couldn't put in the new " + rel + ". Nothing was changed.";
            rollBack();
            return false;
        }
        movedIn.emplace_back(target, fresh);
        ++done;
    }
    return true;
}

// port 8809: which release file this copy of the game updates from (see sho_launcher_update.h)
std::string shoUpdateAssetName()
{
#if defined(_WIN32)
    return SHO_UPDATE_ASSET;
#else
    return shoUpdateAppImage().empty() ? "SHO_Native_Port_Linux.tar.xz" : "SHO_Native_Port_Linux.AppImage";
#endif
}

fs::path shoUpdateAppImage()
{
#if defined(_WIN32)
    return fs::path();
#else
    const char *app = std::getenv("APPIMAGE"); // (set by the AppImage's runtime for everything it starts)
    std::error_code ec;
    if (!app || !*app || !fs::is_regular_file(fs::path(app), ec))
        return fs::path();
    return fs::path(app);
#endif
}

fs::path shoUpdateDownloadPath(const fs::path &gameDir, const std::string &assetName)
{
    const fs::path app = shoUpdateAppImage();
    const std::string l = lower(assetName);
    if (!app.empty() && l.size() > 9 && l.compare(l.size() - 9, 9, ".appimage") == 0)
        return app.parent_path() / fromU8(u8(app.filename()) + ".new"); // (same folder: renamed into place)
    return gameDir / "updates" / fromU8(assetName);
}

#if defined(_WIN32)
static bool installTar8809(const fs::path &, const fs::path &, const std::string &, int &, std::string &why)
{
    why = "That is the Linux release file.";
    return false;
}
static bool installAppImage8809(const fs::path &, const std::string &, int &, std::string &why)
{
    why = "That is the Linux release file.";
    return false;
}
#else
// port 8809: the Linux game folder's release: tar unpacks it into updates/new-<time>/ (its own new folder, so nothing
// left from an earlier try mixes in), then the files are swapped in as the zip's are. tar keeps the programs runnable
static bool installTar8809(const fs::path &file, const fs::path &gameDir, const std::string &oldVersion, int &done, std::string &why)
{
    std::error_code ec;
    const fs::path unpack = gameDir / "updates" / ("new-" + std::to_string(static_cast<long long>(std::time(nullptr))));
    fs::create_directories(unpack, ec);
    if (ec)
    {
        why = "couldn't make " + u8(unpack);
        return false;
    }
    const std::string n = lower(u8(file.filename()));
    std::vector<std::string> args = {"tar", n.size() > 3 && n.compare(n.size() - 3, 3, ".gz") == 0 ? "-xzf" : "-xJf", file.string(), "-C",
                                     unpack.string(), "--no-same-owner"};
    std::vector<char *> argv;
    for (std::string &a : args)
        argv.push_back(a.data());
    argv.push_back(nullptr);
    pid_t pid = 0;
    int st = 0;
    if (posix_spawnp(&pid, "tar", nullptr, nullptr, argv.data(), environ) != 0 || waitpid(pid, &st, 0) != pid || !WIFEXITED(st) ||
        WEXITSTATUS(st) != 0)
    {
        why = "tar couldn't unpack " + u8(file.filename()) + " (is xz installed?)";
        return false;
    }
    // the game at the top, or in one folder (sho-linux/sho)
    fs::path root;
    if (fs::is_regular_file(unpack / "sho", ec))
        root = unpack;
    else
        for (const fs::directory_entry &d : fs::directory_iterator(unpack, ec))
            if (d.is_directory(ec) && !d.is_symlink(ec) && fs::is_regular_file(d.path() / "sho", ec))
            {
                root = d.path();
                break;
            }
    if (root.empty())
    {
        why = "The file has no sho in it: it isn't the Linux game.";
        return false;
    }
    std::vector<std::string> rels;
    for (fs::recursive_directory_iterator it(root, ec), end; it != end; it.increment(ec))
    {
        if (ec)
            break;
        if (it->is_symlink(ec) || !it->is_regular_file(ec)) // (links are never put in: they could point anywhere)
            continue;
        const std::string rel = fs::relative(it->path(), root, ec).generic_string();
        if (ec || !safeRel(rel))
        {
            why = "The file has something outside the game folder (" + rel + ").";
            return false;
        }
        if (!protectedPath(rel))
            rels.push_back(rel);
    }
    if (ec)
    {
        why = "couldn't read the unpacked files (" + ec.message() + ")";
        return false;
    }
    return swapInFiles8809(rels, root, gameDir, oldVersion, done, why);
}

// port 8809: the AppImage's release: the downloaded file (NAME.new beside the running AppImage) becomes the AppImage.
// The old one is renamed NAME.old-<version> and kept; the game folder is filled by the new AppImage's AppRun at start
static bool installAppImage8809(const fs::path &file, const std::string &oldVersion, int &done, std::string &why)
{
    const fs::path app = shoUpdateAppImage();
    if (app.empty())
    {
        why = "This launcher wasn't started from the AppImage.";
        return false;
    }
    {
        std::ifstream in(file, std::ios::binary);
        char magic[4] = {};
        in.read(magic, 4);
        if (!in || std::memcmp(magic, "\x7f" "ELF", 4) != 0)
        {
            why = "The download isn't an AppImage.";
            return false;
        }
    }
    std::error_code ec;
    fs::permissions(file, fs::perms::owner_all | fs::perms::group_read | fs::perms::group_exec | fs::perms::others_read | fs::perms::others_exec,
                    fs::perm_options::replace, ec);
    if (ec)
    {
        why = "couldn't make the new AppImage runnable (" + ec.message() + ")";
        return false;
    }
    fs::path old = app;
    old += ".old-" + nameSafe8809(oldVersion);
    if (fs::exists(old, ec))
        old += "-" + std::to_string(static_cast<long long>(std::time(nullptr)));
    if (!moveFile(app, old))
    {
        why = "couldn't rename the old AppImage (can its folder be written to?). Nothing was changed.";
        return false;
    }
    if (!moveFile(file, app))
    {
        moveFile(old, app);
        why = "couldn't put the new AppImage in place. Nothing was changed.";
        return false;
    }
    done = 1;
    return true;
}
#endif

// starts the launcher (the new one, after an update) and doesn't wait
bool shoUpdateStartLauncher(const fs::path &exe, std::string &why)
{
#if defined(_WIN32)
    std::wstring cmd = L"\"" + exe.wstring() + L"\" --launcher";
    const std::wstring dir = exe.parent_path().wstring();
    STARTUPINFOW si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe.wstring().c_str(), cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, dir.c_str(), &si, &pi))
    {
        why = "Windows couldn't start the new launcher (error " + std::to_string(GetLastError()) + ")";
        return false;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
#else
    const std::string path = exe.string();
    char launcherArg[] = "--launcher";
    char *argv[] = {const_cast<char *>(path.c_str()), launcherArg, nullptr};
    pid_t pid = 0;
    const int r = posix_spawn(&pid, path.c_str(), nullptr, nullptr, argv, environ);
    if (r != 0)
        why = std::strerror(r);
    return r == 0;
#endif
}

// the release's page in the web browser (only https addresses)
void shoUpdateOpenPage(const std::string &url)
{
    if (url.rfind("https://", 0) != 0)
        return;
#if defined(_WIN32)
    ShellExecuteW(nullptr, L"open", widen(url).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
    std::string u = url;
    char opener[] = "xdg-open";
    char *argv[] = {opener, u.data(), nullptr};
    pid_t pid = 0;
    posix_spawnp(&pid, "xdg-open", nullptr, nullptr, argv, environ);
#endif
}

#if defined(_WIN32)
// port 10400: the check-only copy. This runs while launcher.exe starts, before main (no window, no SDL, no settings or
// fonts): when started with SHO10400_SWITCH it checks, prints the answer for the launcher that started it and quits.
// It sits at the end of this file so everything above (the test folder setting too) is set up first
namespace
{
    int childMain10400()
    {
        static char repo[512], asset[512], test[4096];
        if (!sho10400IsChild(repo, sizeof repo, asset, sizeof asset, test, sizeof test))
            return 0;
        g_child10400 = true;
        if (test[0])
            g_testSource8803 = fromU8(test);
        ShoUpdateRelease r;
        std::string why;
        const bool ok = shoUpdateFetchLatest(repo, asset, r, why);
        const std::string out = "ok=" + std::string(ok ? "1" : "0") + "\ntag=" + oneLine10400(r.tag) + "\ntitle=" + oneLine10400(r.title) +
                                "\npage=" + oneLine10400(r.page) + "\nurl=" + oneLine10400(r.assetUrl) + "\ndigest=" + oneLine10400(r.assetDigest) +
                                "\nsize=" + std::to_string(r.assetSize) + "\nwhy=" + oneLine10400(why) + "\ndone=1\n";
        sho10400Write(out.data(), out.size());
        ExitProcess(ok ? 0 : 1);
        return 1;
    }
    [[maybe_unused]] const int g_childRan10400 = childMain10400();
}
#endif
