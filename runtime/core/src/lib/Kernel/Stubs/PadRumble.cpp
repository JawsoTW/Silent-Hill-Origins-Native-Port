// sho patch 0245: controller vibration.
//
// Silent Hill: Origins drives the DualShock 2 motors through libpad: at start-up it calls
// scePadSetActAlign(0, 0, {0, 1, 0xFF..}) (byte 0 = small motor, byte 1 = large motor), and every frame its
// controller object (CPSX2StndController, update at 0x193230) sends scePadSetActDirect with the small motor
// on/off and the large motor 0-255 (the "RumbleBig"/"RumbleSmall" ramps the game's MsgStartBigRumble etc. set).
// The PC stub used to drop those bytes. Pad.cpp now hands them to ps2xRumbleSet() and this file turns them
// into real vibration on a worker thread (device writes can block, the game thread must not):
//   Windows: every connected XInput pad (Xbox pads, and PlayStation pads through Steam Input), plus
//            DualShock 4 / DualSense pads plugged in by USB (HID output reports). Large motor -> left (heavy)
//            motor, small motor -> right (light) motor.
//   Linux:   every /dev/input/event* that can rumble (force feedback FF_RUMBLE).
// Motors stop when the game hasn't sent anything for 0.5 s (loading, a hang) and when the game exits.
// sho_pc.ini: vibration_strength=0..100 (percent, default 100; 0 = never vibrate). The game's own
// OPTIONS > VIBRATION is honoured by Pad.cpp (it is the word the game itself checks before starting a rumble).
// Env: PS2X_RUMBLE_LOG=1 logs every change of motor values.

#include <atomic>
#include "ps2x_debug_tools.h" // port 6404: debug / test switches need debug\sho_debug.dll
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

std::string ps2xUserDir();                                                         // ps2_runtime.cpp (0112)
std::string ps2xIniGet(const std::filesystem::path &ini, const std::string &key); // ps2x_isopick.cpp (0134)
void ps2xPadRumbleSdl11200(unsigned small, unsigned large);                       // ps2x_pad_host.cpp (port 11200)

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <xinput.h>
#include <setupapi.h>
extern "C" // older SDK hidsdi.h has no extern "C" of its own
{
#include <hidsdi.h>
}
#if defined(_MSC_VER)
#pragma comment(lib, "xinput.lib")
#pragma comment(lib, "setupapi.lib")
#pragma comment(lib, "hid.lib")
#endif
#elif defined(__linux__) && !defined(__ANDROID__)
#include <dirent.h>
#include <fcntl.h>
#include <linux/input.h>
#include <sys/ioctl.h>
#include <unistd.h>
#define PS2X_RUMBLE_EVDEV 1
#endif

namespace
{
    using Clock = std::chrono::steady_clock;

    std::atomic<uint32_t> g_wanted{0};          // (small << 8) | large, as the game sent them
    std::atomic<int64_t> g_lastSetMs{-1000000}; // when the game last sent motor values
    std::atomic<bool> g_stop{false};
    std::thread g_thread;
    std::once_flag g_startOnce;
    int g_strength = 100;
    bool g_logAll = false;
    std::atomic<int64_t> g_testUntilMs{0}; // port 2300: the test buzz runs until then

    int64_t nowMs()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now().time_since_epoch()).count();
    }

#if defined(_WIN32)
    struct SonyPad
    {
        HANDLE h = INVALID_HANDLE_VALUE;
        bool dualSense = false;
        std::wstring path;
    };
    std::vector<SonyPad> g_sony;
    bool g_xinputUsed[XUSER_MAX_COUNT]{};

    bool isSonyPad(USHORT vid, USHORT pid, bool &dualSense)
    {
        if (vid != 0x054C)
            return false;
        dualSense = (pid == 0x0CE6 || pid == 0x0DF2);                     // DualSense, DualSense Edge
        return dualSense || pid == 0x05C4 || pid == 0x09CC || pid == 0x0BA0; // DualShock 4 v1, v2, USB dongle
    }

    // DualShock 4 / DualSense plugged in by USB (by Bluetooth their reports need a CRC and other ids: not done;
    // Steam Input covers those through XInput).
    void findSonyPads(bool logIt)
    {
        GUID hidGuid;
        HidD_GetHidGuid(&hidGuid);
        HDEVINFO info = SetupDiGetClassDevsW(&hidGuid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
        if (info == INVALID_HANDLE_VALUE)
            return;
        SP_DEVICE_INTERFACE_DATA ifd{};
        ifd.cbSize = sizeof(ifd);
        for (DWORD i = 0; SetupDiEnumDeviceInterfaces(info, nullptr, &hidGuid, i, &ifd); ++i)
        {
            DWORD need = 0;
            SetupDiGetDeviceInterfaceDetailW(info, &ifd, nullptr, 0, &need, nullptr);
            if (need == 0)
                continue;
            std::vector<uint8_t> buf(need);
            auto *detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W *>(buf.data());
            detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
            if (!SetupDiGetDeviceInterfaceDetailW(info, &ifd, detail, need, nullptr, nullptr))
                continue;
            const std::wstring path = detail->DevicePath;
            bool known = false;
            for (const SonyPad &p : g_sony)
                known = known || p.path == path;
            if (known)
                continue;
            HANDLE h = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                   nullptr, OPEN_EXISTING, 0, nullptr);
            if (h == INVALID_HANDLE_VALUE)
                continue;
            HIDD_ATTRIBUTES attr{};
            attr.Size = sizeof(attr);
            bool dualSense = false;
            if (!HidD_GetAttributes(h, &attr) || !isSonyPad(attr.VendorID, attr.ProductID, dualSense))
            {
                CloseHandle(h);
                continue;
            }
            PHIDP_PREPARSED_DATA pre = nullptr;
            HIDP_CAPS caps{};
            const bool capsOk = HidD_GetPreparsedData(h, &pre) && HidP_GetCaps(pre, &caps) == HIDP_STATUS_SUCCESS;
            if (pre)
                HidD_FreePreparsedData(pre);
            const USHORT usbLen = dualSense ? 48 : 32;
            if (!capsOk || caps.OutputReportByteLength != usbLen)
            {
                if (logIt)
                    std::fprintf(stderr, "[rumble] %s found but not by USB (output report %u bytes): it vibrates only "
                                         "by USB cable, or by Bluetooth through Steam (sho 0245)\n",
                                 dualSense ? "DualSense" : "DualShock 4", capsOk ? caps.OutputReportByteLength : 0u);
                CloseHandle(h);
                SonyPad skip;
                skip.path = path; // remember it, so it isn't reported again
                g_sony.push_back(skip);
                continue;
            }
            SonyPad p;
            p.h = h;
            p.dualSense = dualSense;
            p.path = path;
            g_sony.push_back(p);
            std::fprintf(stderr, "[rumble] %s by USB: vibration on (sho 0245)\n", dualSense ? "DualSense" : "DualShock 4");
        }
        SetupDiDestroyDeviceInfoList(info);
    }

    bool writeSony(SonyPad &p, uint8_t small, uint8_t large)
    {
        uint8_t r[48]{};
        DWORD len;
        if (p.dualSense)
        {
            r[0] = 0x02; // USB output report
            r[1] = 0x03; // valid flags 0: compatible vibration + haptics select
            r[3] = small; // right (light) motor
            r[4] = large; // left (heavy) motor
            len = 48;
        }
        else
        {
            r[0] = 0x05; // USB output report
            r[1] = 0x01; // motors only (light bar left as it is)
            r[4] = small;
            r[5] = large;
            len = 32;
        }
        DWORD wrote = 0;
        return WriteFile(p.h, r, len, &wrote, nullptr) && wrote == len;
    }

    void sendAll(uint8_t small, uint8_t large, bool rescan)
    {
        XINPUT_VIBRATION v{};
        v.wLeftMotorSpeed = static_cast<WORD>(large * 257u);
        v.wRightMotorSpeed = static_cast<WORD>(small * 257u);
        for (DWORD i = 0; i < XUSER_MAX_COUNT; ++i)
        {
            if (rescan)
            {
                XINPUT_STATE s;
                const bool on = XInputGetState(i, &s) == ERROR_SUCCESS;
                if (on && !g_xinputUsed[i])
                    std::fprintf(stderr, "[rumble] XInput pad %lu: vibration on (sho 0245)\n", static_cast<unsigned long>(i));
                g_xinputUsed[i] = on;
            }
            if (g_xinputUsed[i])
            {
                const DWORD err = XInputSetState(i, &v);
                if (err != ERROR_SUCCESS)
                {
                    std::fprintf(stderr, "[rumble] XInput pad %lu refused the motors (error %lu) (port 2300)\n",
                                 static_cast<unsigned long>(i), static_cast<unsigned long>(err));
                    g_xinputUsed[i] = false;
                }
            }
        }
        for (SonyPad &p : g_sony)
        {
            if (p.h != INVALID_HANDLE_VALUE && !writeSony(p, small, large))
            {
                CloseHandle(p.h); // unplugged: forget it so a re-plug is found again
                p.h = INVALID_HANDLE_VALUE;
                p.path.clear();
            }
        }
    }

    void scan(bool logIt) { findSonyPads(logIt); }
    int padCount()
    {
        int n = 0;
        for (bool used : g_xinputUsed)
            n += used ? 1 : 0;
        for (const SonyPad &p : g_sony)
            n += p.h != INVALID_HANDLE_VALUE ? 1 : 0;
        return n;
    }
    void closeAll()
    {
        for (SonyPad &p : g_sony)
            if (p.h != INVALID_HANDLE_VALUE)
                CloseHandle(p.h);
        g_sony.clear();
    }
#elif defined(PS2X_RUMBLE_EVDEV)
    struct EvPad
    {
        int fd = -1;
        int effect = -1;
        std::string path;
    };
    std::vector<EvPad> g_ev;

    bool testBit(const unsigned long *bits, int bit)
    {
        const int w = static_cast<int>(sizeof(unsigned long) * 8);
        return (bits[bit / w] >> (bit % w)) & 1ul;
    }

    void scan(bool logIt)
    {
        DIR *d = opendir("/dev/input");
        if (!d)
            return;
        while (dirent *e = readdir(d))
        {
            if (std::strncmp(e->d_name, "event", 5) != 0)
                continue;
            const std::string path = std::string("/dev/input/") + e->d_name;
            bool known = false;
            for (const EvPad &p : g_ev)
                known = known || p.path == path;
            if (known)
                continue;
            const int fd = open(path.c_str(), O_RDWR | O_CLOEXEC);
            if (fd < 0)
                continue;
            unsigned long ff[(FF_MAX + 1 + sizeof(unsigned long) * 8 - 1) / (sizeof(unsigned long) * 8)]{};
            if (ioctl(fd, EVIOCGBIT(EV_FF, sizeof(ff)), ff) < 0 || !testBit(ff, FF_RUMBLE))
            {
                close(fd);
                continue;
            }
            char name[128] = "?";
            ioctl(fd, EVIOCGNAME(sizeof(name)), name);
            EvPad p;
            p.fd = fd;
            p.path = path;
            g_ev.push_back(p);
            (void)logIt;
            std::fprintf(stderr, "[rumble] %s (%s): vibration on (sho 0245)\n", name, path.c_str());
        }
        closedir(d);
    }

    void sendAll(uint8_t small, uint8_t large, bool /*rescan*/)
    {
        for (EvPad &p : g_ev)
        {
            if (p.fd < 0)
                continue;
            ff_effect fx{};
            fx.type = FF_RUMBLE;
            fx.id = static_cast<int16_t>(p.effect);
            fx.u.rumble.strong_magnitude = static_cast<uint16_t>(large * 257u);
            fx.u.rumble.weak_magnitude = static_cast<uint16_t>(small * 257u);
            fx.replay.length = 2000; // refreshed well before it runs out while the game keeps it on
            bool ok = ioctl(p.fd, EVIOCSFF, &fx) >= 0;
            if (ok)
            {
                p.effect = fx.id;
                input_event ev{};
                ev.type = EV_FF;
                ev.code = static_cast<uint16_t>(p.effect);
                ev.value = (small || large) ? 1 : 0;
                ok = write(p.fd, &ev, sizeof(ev)) == static_cast<ssize_t>(sizeof(ev));
            }
            if (!ok)
            {
                close(p.fd); // unplugged
                p.fd = -1;
                p.path.clear();
            }
        }
    }

    int padCount()
    {
        int n = 0;
        for (const EvPad &p : g_ev)
            n += p.fd >= 0 ? 1 : 0;
        return n;
    }

    void closeAll()
    {
        for (EvPad &p : g_ev)
            if (p.fd >= 0)
                close(p.fd);
        g_ev.clear();
    }
#else
    void scan(bool) {}
    int padCount() { return 0; }
    void sendAll(uint8_t, uint8_t, bool) {}
    void closeAll() {}
#endif

    void worker()
    {
        scan(true);
        uint32_t sent = 0xFFFFFFFFu;
        int64_t lastSend = 0, lastScan = nowMs();
        bool everOn = false;
        while (!g_stop.load(std::memory_order_relaxed))
        {
            const int64_t now = nowMs();
            uint32_t want = g_wanted.load(std::memory_order_relaxed);
            if (now - g_lastSetMs.load(std::memory_order_relaxed) > 500)
                want = 0; // the game stopped sending (loading, paused thread, hang): don't leave a motor running
            if (now < g_testUntilMs.load(std::memory_order_relaxed))
                want = 0xFFFFu; // port 2300: the test buzz, both motors full
            uint32_t small = (want >> 8) & 0xFFu, large = want & 0xFFu;
            small = small * static_cast<uint32_t>(g_strength) / 100u;
            large = large * static_cast<uint32_t>(g_strength) / 100u;
            const uint32_t out = (small << 8) | large;
            const bool rescan = now - lastScan > 3000;
            if (rescan)
            {
                scan(false);
                lastScan = now;
            }
            // send on change; while a motor runs, refresh every 0.5 s (evdev effect length, re-plugged pads)
            if (out != sent || rescan || (out != 0 && now - lastSend > 500))
            {
                const bool firstSend = sent == 0xFFFFFFFFu;
                sendAll(static_cast<uint8_t>(small), static_cast<uint8_t>(large), rescan || firstSend);
                ps2xPadRumbleSdl11200(small, large); // port 11200: a Steam Controller read by SDL3 itself
                if (firstSend && padCount() == 0)
                    std::fprintf(stderr, "[rumble] no controller that can vibrate found yet (XInput pads 0-3, DualShock 4 / "
                                         "DualSense by USB); looking again every 3 s (port 2300)\n");
                if (out != sent && (g_logAll || (!everOn && out != 0)))
                    std::fprintf(stderr, "[rumble] %smotors small %u large %u (sho 0245)\n",
                                 (!everOn && out != 0) ? "first vibration: " : "", small, large);
                everOn = everOn || out != 0;
                sent = out;
                lastSend = now;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(8));
        }
        sendAll(0, 0, false);
        closeAll();
    }

    void stopAtExit()
    {
        g_stop.store(true);
        if (g_thread.joinable())
            g_thread.join();
    }

    void start()
    {
        const std::string s = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "vibration_strength");
        if (!s.empty())
        {
            const int v = std::atoi(s.c_str());
            g_strength = v < 0 ? 0 : (v > 100 ? 100 : v);
        }
        const char *log = ps2xDebugEnv("PS2X_RUMBLE_LOG");
        g_logAll = log && log[0] == '1';
        std::fprintf(stderr, "[rumble] the game turns the pad motors on: vibration strength %d%% (sho 0245)\n", g_strength);
        if (g_strength == 0)
            return;
        g_thread = std::thread(worker);
        std::atexit(stopAtExit);
    }
}

// port 2300: called by scePadSetActAlign (Pad.cpp) when the game sets up pad 0's motors. With PS2X_RUMBLE_TEST=1 (or
// vibration_test=1 in sho_pc.ini) both motors buzz at full for 1 s then, to check the PC side without waiting for
// something in the game to rumble. Otherwise nothing happens here.
void ps2xRumbleTestAtStart()
{
    const char *e = ps2xDebugEnv("PS2X_RUMBLE_TEST");
    const bool envTest = e && e[0] == '1';
    const bool iniTest = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "vibration_test") == "1";
    if (!envTest && !iniTest)
        return;
    std::call_once(g_startOnce, start);
    if (!g_thread.joinable())
        return; // vibration_strength=0
    std::fprintf(stderr, "[rumble] test buzz: both motors full for 1 s (port 2300)\n");
    g_testUntilMs.store(nowMs() + 1000, std::memory_order_relaxed);
}

// Called by scePadSetActDirect (Pad.cpp) with the DualShock 2 motor values: small motor 0/1 (any non-zero = on),
// large motor 0-255.
void ps2xRumbleSet(uint8_t smallOn, uint8_t large)
{
    if (smallOn == 0 && large == 0 && g_wanted.load(std::memory_order_relaxed) == 0 &&
        !g_thread.joinable())
    {
        return; // nothing to do until the game first asks for vibration (no thread for games that never rumble)
    }
    std::call_once(g_startOnce, start);
    g_wanted.store((static_cast<uint32_t>(smallOn ? 0xFFu : 0u) << 8) | large, std::memory_order_relaxed);
    g_lastSetMs.store(nowMs(), std::memory_order_relaxed);
}
