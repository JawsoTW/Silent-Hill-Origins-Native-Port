// port 9500: NATIVE SOUND, the C++ side. 12-16: "Alright native sound next".
//
// The plain-C sound code (native/ps2x_snd_9500.c: RWA, LIBSD and SDRDRV done natively) needs game memory, the sound
// chip, the disc and a way to answer the game. This file gives it those, and hooks it in:
//   - RPC.cpp: the game's SIF command 0 (all of RWA's commands) comes here instead of to the emulated IOP, and
//     LIBSD.IRX, SDRDRV.IRX and RWA.IRX are not loaded into the emulated IOP (as 9400 did for the memory card's modules)
//   - SIF.cpp: the game's sceSifSetDma to a music stream's IOP block comes here (nothing is written to IOP memory)
//   - BindRpc701 0x2F87F0 / McCallRpc 0x2F88B0 (the sound remote, server 0x80000701): answered here
//   - ps2_runtime.cpp: the sound card's thread plays the chip directly (ps2xSndRender9500), no IOP time in between
// Answers go to the game as the IOP's did: SIF command 1, its data written to game memory first, the game's handler
// run as a queued call (ps2_stubs::dispatchSifCommand).
//
// Off: PS2X_9500_OFF=1, or sound=iop in sho_pc.ini: everything as before (the IOP modules load and run the sound).

#include "ps2_runtime.h"
#include "runtime/ps2_memory.h"
#include "native/ps2x_snd_9500.h"
#include "ps2x/iop/iop_audio.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>

std::string ps2xUserDir();                                                         // ps2_runtime.cpp (0112)
std::string ps2xIniGet(const std::filesystem::path &ini, const std::string &key); // ps2x_isopick.cpp (0134)
namespace ps2_stubs
{
    bool dispatchSifCommand(uint8_t *rdram, PS2Runtime *runtime, uint32_t commandId, const void *packet, size_t packetSize) noexcept;
    bool ps2xDiscFileHost5700(const std::string &ps2Path, std::filesystem::path &host, uint64_t &offset, uint64_t &size); // CD.cpp
}

namespace
{
    bool g_native9500 = false;
    std::atomic<uint8_t *> g_rdram9500{nullptr};
    PS2Runtime *g_runtime9500 = nullptr;
    std::atomic<uint64_t> g_played9500{0};

    void log9500(const char *line)
    {
        std::fprintf(stderr, "%s\n", line);
        std::fflush(stderr);
    }

    // ---- host for the C code

    uint8_t *ee9500(uint32_t addr, uint32_t bytes)
    {
        uint8_t *rdram = g_rdram9500.load(std::memory_order_acquire);
        if (!rdram || bytes == 0)
            return nullptr;
        uint8_t *first = getMemPtr(rdram, addr);
        uint8_t *last = getMemPtr(rdram, addr + bytes - 1u);
        if (!first || !last || last < first || static_cast<uint32_t>(last - first) != bytes - 1u)
            return nullptr;
        return first;
    }

    void answer9500(const uint32_t packet[12], uint32_t eeDst, const void *data, uint32_t bytes)
    {
        uint8_t *rdram = g_rdram9500.load(std::memory_order_acquire);
        if (!rdram || !g_runtime9500)
            return;
        if (data && bytes)
        {
            const uint8_t *src = static_cast<const uint8_t *>(data);
            for (uint32_t i = 0; i < bytes; ++i)
                if (uint8_t *p = getMemPtr(rdram, eeDst + i))
                    *p = src[i];
        }
        uint32_t p[12];
        std::memcpy(p, packet, sizeof p);
        p[0] = 0x30u | (bytes << 8); // header as the IOP's sifcmd fills it: size | data size << 8, data address, cid
        p[1] = bytes ? eeDst : 0u;
        p[2] = 1u;
        p[3] = 0u;
        if (!ps2_stubs::dispatchSifCommand(rdram, g_runtime9500, 1u, p, sizeof p))
        {
            static int s_said = 0;
            if (s_said++ < 5)
                std::fprintf(stderr, "[audio] port 9500: the game has no handler for SIF command 1 yet (answer 0x%X dropped)\n", p[4]);
        }
    }

    uint16_t spuRead9500(uint32_t offset) { return ps2x::iop::native9500Read(offset); }
    void spuWrite9500(uint32_t offset, uint16_t value) { ps2x::iop::native9500Write(offset, value); }
    void ramWrite9500(uint32_t addr, const void *src, uint32_t bytes) { ps2x::iop::native9500RamWrite(addr, src, bytes); }
    void ramRead9500(uint32_t addr, void *dst, uint32_t bytes) { ps2x::iop::native9500RamRead(addr, dst, bytes); }
    int voiceSounding9500(int core, int voice) { return ps2x::iop::native9500VoiceSounding(core, voice) ? 1 : 0; }
    void chipLock9500(int on)
    {
        if (on)
            ps2x::iop::native9500Lock();
        else
            ps2x::iop::native9500Unlock();
    }

    // a music file: "dvd:\MUSIC\M\MOTELL1.RWS" -> the disc's (or a loose file's) bytes, read on our own handle
    struct File9500
    {
        std::FILE *f = nullptr;
        uint64_t base = 0, size = 0;
    };

    void *fileOpen9500(const char *gamePath, uint32_t *size)
    {
        std::string path = gamePath ? gamePath : "";
        if (const size_t colon = path.find(':'); colon != std::string::npos)
            path = path.substr(colon + 1u);
        std::filesystem::path host;
        uint64_t base = 0, bytes = 0;
        if (!ps2_stubs::ps2xDiscFileHost5700("cdrom0:" + path, host, base, bytes) &&
            !ps2_stubs::ps2xDiscFileHost5700("cdrom0:" + path + ";1", host, base, bytes))
            return nullptr;
#if defined(_WIN32)
        std::FILE *f = _wfopen(host.c_str(), L"rb");
#else
        std::FILE *f = std::fopen(host.c_str(), "rb");
#endif
        if (!f)
            return nullptr;
        auto *file = new File9500{f, base, bytes};
        if (size)
            *size = static_cast<uint32_t>(std::min<uint64_t>(bytes, 0xFFFFFFFFu));
        return file;
    }

    uint32_t fileRead9500(void *handle, uint32_t offset, void *dst, uint32_t bytes)
    {
        auto *file = static_cast<File9500 *>(handle);
        if (!file || !file->f || offset >= file->size)
            return 0;
        bytes = static_cast<uint32_t>(std::min<uint64_t>(bytes, file->size - offset));
#if defined(_WIN32)
        if (_fseeki64(file->f, static_cast<long long>(file->base + offset), SEEK_SET) != 0)
            return 0;
#else
        if (fseeko(file->f, static_cast<off_t>(file->base + offset), SEEK_SET) != 0)
            return 0;
#endif
        return static_cast<uint32_t>(std::fread(dst, 1, bytes, file->f));
    }

    void fileClose9500(void *handle)
    {
        auto *file = static_cast<File9500 *>(handle);
        if (!file)
            return;
        if (file->f)
            std::fclose(file->f);
        delete file;
    }

    int iopRead9500(uint32_t addr, void *dst, uint32_t bytes)
    {
        return g_runtime9500 && g_runtime9500->readIopMemory(addr, dst, bytes) ? 1 : 0;
    }

    uint64_t played9500() { return g_played9500.load(std::memory_order_relaxed); }

    // port 9501: cutscene sound into the chip's AutoDMA
    int admaPush9501(int core, uint32_t iopAddr, uint32_t bytes) { return ps2x::iop::native9501AdmaPush(core, iopAddr, bytes) ? 1 : 0; }
    uint32_t admaQueued9501(int core) { return ps2x::iop::native9501AdmaQueued(core); }
    const uint8_t *iopPtr9502(uint32_t iopAddr, uint32_t bytes) { return ps2x::iop::native9502IopRam(iopAddr, bytes); } // port 9502
    int admaReached9501(int core, uint32_t *iopAddr)
    {
        uint32_t at = 0;
        if (!iopAddr || !ps2x::iop::native9501AdmaReached(core, at))
            return 0;
        *iopAddr = at;
        return 1;
    }

    // ---- the game's sound remote (server 0x80000701), as 9400's functions: game registers in, v0 out

    uint32_t reg9500(const R5900Context *ctx, int n)
    {
        uint32_t v;
        std::memcpy(&v, &ctx->r[n], 4);
        return v;
    }
    void ret9500(R5900Context *ctx, uint32_t v0)
    {
        const int64_t v = static_cast<int32_t>(v0);
        std::memcpy(&ctx->r[2], &v, 8);
        ctx->pc = reg9500(ctx, 31);
    }
    uint32_t ld9500(uint8_t *rdram, uint32_t addr)
    {
        uint32_t v = 0;
        if (const uint8_t *p = getMemPtr(rdram, addr))
            std::memcpy(&v, p, 4);
        return v;
    }
    void st9500(uint8_t *rdram, uint32_t addr, uint32_t v)
    {
        if (uint8_t *p = getMemPtr(rdram, addr))
            std::memcpy(p, &v, 4);
    }

    // BindRpc701 0x2F87F0: the client 0x727C40 is "bound" (its server word set), 0x686668 / 0x68666C cleared, 0
    void bindRpc701Native9500(uint8_t *rdram, R5900Context *ctx, PS2Runtime *)
    {
        g_rdram9500.store(rdram, std::memory_order_release);
        st9500(rdram, 0x727C40u + 0x24u, 0x727C40u);
        st9500(rdram, 0x686668u, 0);
        st9500(rdram, 0x68666Cu, 0);
        ret9500(ctx, 0);
    }

    // McCallRpc 0x2F88B0 (nowait, cmd, six words): the request block 0x727C00 = {itself, the six words}, as the game's;
    // 0x8160 / 0x8170 swap the game's callbacks (kept in its words as before, nothing on the IOP calls them now);
    // everything else is a libsd call done natively. The answer word goes in the block's first word and is returned.
    void mcCallRpcNative9500(uint8_t *rdram, R5900Context *ctx, PS2Runtime *)
    {
        g_rdram9500.store(rdram, std::memory_order_release);
        const uint32_t block = 0x727C00u;
        const uint32_t cmd = reg9500(ctx, 5);
        uint32_t args[6];
        for (int i = 0; i < 6; ++i)
            args[i] = reg9500(ctx, 6 + i);
        st9500(rdram, block, block);
        for (int i = 0; i < 6; ++i)
            st9500(rdram, block + 4u + 4u * i, args[i]);
        const uint32_t gp = reg9500(ctx, 28);
        if (cmd == 0x8160u)
        {
            const uint32_t at = args[0] == 0 ? 0u : 4u;
            const uint32_t old = ld9500(rdram, 0x686680u + at);
            st9500(rdram, 0x686680u + at, args[1]);
            st9500(rdram, 0x68668Cu + at, args[2]);
            st9500(rdram, 0x686698u + at, gp);
            return ret9500(ctx, old);
        }
        if (cmd == 0x8170u)
        {
            const uint32_t old = ld9500(rdram, 0x686688u);
            st9500(rdram, 0x686688u, args[0]);
            st9500(rdram, 0x686694u, args[1]);
            st9500(rdram, 0x6866A0u, gp);
            return ret9500(ctx, old);
        }
        if (!ps2x::iop::native9500Taken())
            ps2x::iop::native9500Take();
        const uint32_t result = snd9500Remote(cmd, args);
        st9500(rdram, block, result);
        ret9500(ctx, result);
    }

    bool soundOff9500()
    {
        if (const char *e = std::getenv("PS2X_9500_OFF"); e && e[0] == '1')
            return true;
        std::string v;
        if (const char *e = std::getenv("PS2X_SOUND"); e && *e)
            v = e;
        else
            v = ps2xIniGet(std::filesystem::path(ps2xUserDir()) / "sho_pc.ini", "sound");
        std::transform(v.begin(), v.end(), v.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return v == "iop";
    }

    void take9500()
    {
        static std::atomic<bool> s_said{false};
        if (ps2x::iop::native9500Taken())
            return;
        if (ps2x::iop::native9500Take() && !s_said.exchange(true))
            std::fprintf(stderr, "[audio] port 9500: the sound chip is driven natively now (IOP time no longer runs it)\n");
    }
}

// called once at start (ps2_runtime.cpp, next to the save files' install)
void ps2xSndInstall9500(PS2Runtime &runtime)
{
    if (soundOff9500())
    {
        std::fprintf(stderr, "[audio] port 9500 off (PS2X_9500_OFF=1 or sound=iop): the game's sound runs on the emulated IOP as before\n");
        return;
    }
    g_runtime9500 = &runtime;
    Snd9500Host host{};
    host.ee = &ee9500;
    host.answer = &answer9500;
    host.spuRead = &spuRead9500;
    host.spuWrite = &spuWrite9500;
    host.ramWrite = &ramWrite9500;
    host.ramRead = &ramRead9500;
    host.voiceSounding = &voiceSounding9500;
    host.chipLock = &chipLock9500;
    host.fileOpen = &fileOpen9500;
    host.fileRead = &fileRead9500;
    host.fileClose = &fileClose9500;
    host.iopRead = &iopRead9500;
    host.played = &played9500;
    host.log = &log9500;
    host.admaPush = &admaPush9501;
    host.admaQueued = &admaQueued9501;
    host.admaReached = &admaReached9501;
    host.iopPtr = &iopPtr9502;
    snd9500Init(&host);
    const int bound = (runtime.replaceFunction(0x2F87F0u, &bindRpc701Native9500) ? 1 : 0) +
                      (runtime.replaceFunction(0x2F88B0u, &mcCallRpcNative9500) ? 1 : 0);
    g_native9500 = bound == 2;
    std::fprintf(stderr, g_native9500 ? "[audio] port 9500: sound native: RWA, LIBSD and SDRDRV answered by the PC (sound=iop in sho_pc.ini or PS2X_9500_OFF=1: as before)\n"
                                      : "[audio] port 9500: the sound remote could not be replaced (%d of 2): the sound stays on the IOP\n",
                 bound);
}

// RPC.cpp: the IOP's sound modules aren't loaded and their commands come here
bool ps2xSndNative9500() { return g_native9500; }

// RPC.cpp sceSifSendCmd, cid 0 (RWA): the 0x30-byte record and its extra data (in game memory)
bool ps2xSndCommand9500(uint8_t *rdram, uint32_t packetAddr, uint32_t srcExtra, uint32_t sizeExtra)
{
    if (!g_native9500 || !rdram)
        return false;
    g_rdram9500.store(rdram, std::memory_order_release);
    take9500();
    uint32_t rec[12] = {};
    for (uint32_t i = 0; i < 12u; ++i)
        rec[i] = ld9500(rdram, packetAddr + 4u * i);
    return snd9500Command(rec, srcExtra, srcExtra ? sizeExtra : 0u) != 0;
}

// SIF.cpp sceSifSetDma: true when it went to a native music stream (not to IOP memory)
bool ps2xSndSetDma9500(uint8_t *rdram, uint32_t eeSrc, uint32_t iopDst, uint32_t bytes)
{
    if (!g_native9500 || !rdram)
        return false;
    g_rdram9500.store(rdram, std::memory_order_release);
    return snd9500SetDma(eeSrc, iopDst, bytes) != 0;
}

// ps2_runtime.cpp, the sound card's thread: the chip's next `frames` samples, played straight from it
void ps2xSndRender9500(int16_t *out, unsigned int frames)
{
    take9500();
    snd9500BeforeRender(frames);
    ps2x::iop::native9500Render(out, frames);
    g_played9500.fetch_add(frames, std::memory_order_relaxed);
}
