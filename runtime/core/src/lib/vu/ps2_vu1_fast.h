// VU1 fast path pieces shared by ps2_vu1_core.cpp and the compiled VU1 blocks (ps2_vu1_blocks_NN.cpp,
// sho patch 0048): everything here is inline, so each of them gets the same code.
#pragma once
#include "runtime/ps2_vu1.h"
#include "runtime/gs/ps2_gif_arbiter.h"
#include "runtime/gs/gs_frontend.h"
#include "runtime/ps2_memory.h"
#include "ps2_vu1_detail.h"

#include <algorithm>
#include <array>
#include <initializer_list>
#include <map>
#include <vector>
#include <mutex>
#include <atomic>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <cfenv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <limits>
#include <ps2_log.h>

inline constexpr uint8_t laneForComponent(uint32_t component)
{
    return static_cast<uint8_t>(1u << (3u - component));
}

extern std::atomic<uint64_t> g_ps2xStatVu1Compiled;
extern std::atomic<uint64_t> g_ps2xStatVu1Other;
extern std::atomic<uint64_t> g_ps2xStatVu1BlockPairs;
#if defined(_MSC_VER)
#define VU_INLINE __forceinline
#else
#define VU_INLINE inline __attribute__((always_inline))
#endif
namespace vu1fast
{
    enum Pipe : uint8_t
    {
        PNone,
        PFmac,
        PLsu,
        PFdiv,
        PEfu,
        PIalu,
        PBranch,
        PXgkick
    };

    struct Usage
    {
        struct Rd
        {
            uint8_t reg, lanes;
        };
        Rd vfRead[2]{};
        uint8_t vfReadCount = 0;
        uint8_t vfWriteReg = 0, vfWriteLanes = 0;
        uint16_t viRead = 0, viWrite = 0;
        uint8_t accRead = 0, accWrite = 0;
        uint8_t latency = 0, viLatency = 0;
        Pipe pipe = PNone;
        bool waitQ = false, waitP = false, delaysBranch = false, reserved = false;

        constexpr void read(uint8_t reg, uint8_t lanes)
        {
            if (lanes == 0u)
                return;
            for (uint32_t i = 0; i < vfReadCount; ++i)
                if (vfRead[i].reg == reg)
                {
                    vfRead[i].lanes |= lanes;
                    return;
                }
            if (vfReadCount < 2u)
                vfRead[vfReadCount++] = {reg, lanes};
        }
        constexpr void write(uint8_t reg, uint8_t lanes)
        {
            if (reg == 0u || lanes == 0u)
                return;
            if (vfWriteReg == 0u)
            {
                vfWriteReg = reg;
                vfWriteLanes = lanes;
            }
            else if (vfWriteReg == reg)
                vfWriteLanes |= lanes;
        }
        constexpr uint8_t readLanes(uint8_t reg) const
        {
            for (uint32_t i = 0; i < vfReadCount; ++i)
                if (vfRead[i].reg == reg)
                    return vfRead[i].lanes;
            return 0u;
        }
    };

    struct Ctx;
    // a pair's whole step (sho patch 0026): 0 go on, 1 the program ended, 2 stop
    using StepFn = int (*)(Ctx &, VU1State &, uint32_t, uint64_t);

    // same tables as VU1Interpreter::decodeUpperUsage / decodeLowerUsage (VU1 only)
    constexpr Usage upperUsage(uint32_t upper)
    {
        Usage u;
        u.pipe = PFmac;
        u.latency = 4u;
        const uint8_t op = upper & 0x3Fu, dest = DEST(upper), fs = FS(upper), ft = FT(upper), fd = FD(upper);
        if (op <= 0x2Fu)
        {
            u.read(fs, dest);
            u.write(fd, dest);
            if (op <= 0x1Bu)
                u.read(ft, laneForComponent(op & 3u));
            else if (op >= 0x28u)
                u.read(ft, op == 0x2Eu ? 0xEu : dest);
            if ((op >= 0x08u && op <= 0x0Fu) || op == 0x21u || op == 0x23u || op == 0x25u || op == 0x27u ||
                op == 0x29u || op == 0x2Du || op == 0x2Eu)
                u.accRead = dest;
            return u;
        }
        if (op >= 0x3Cu)
        {
            const uint8_t sp = static_cast<uint8_t>((upper & 3u) | ((upper >> 4) & 0x7Cu));
            const bool writesAcc = sp <= 0x0Fu || (sp >= 0x18u && sp <= 0x1Cu) || sp == 0x1Eu ||
                                   (sp >= 0x20u && sp <= 0x2Au) || (sp >= 0x2Cu && sp <= 0x2Eu);
            if (writesAcc)
            {
                u.read(fs, dest);
                if (sp <= 0x1Bu)
                    u.read(ft, laneForComponent(sp & 3u));
                else if (sp >= 0x28u && sp <= 0x2Eu)
                    u.read(ft, sp == 0x2Eu ? 0xEu : dest);
                u.accWrite = dest;
                if ((sp >= 0x08u && sp <= 0x0Fu) || sp == 0x21u || sp == 0x23u || sp == 0x25u || sp == 0x27u ||
                    sp == 0x29u || sp == 0x2Du)
                    u.accRead = dest;
            }
            else if ((sp >= 0x10u && sp <= 0x17u) || sp == 0x1Du)
            {
                u.read(fs, dest);
                u.write(ft, dest);
            }
            else if (sp == 0x1Fu)
            {
                u.read(fs, 0xEu);
                u.read(ft, 0x1u);
            }
            else if (sp != 0x2Fu && sp != 0x30u)
                u.reserved = true;
            return u;
        }
        u.reserved = true;
        return u;
    }

    constexpr Usage lowerUsage(uint32_t lower)
    {
        Usage u;
        if (lower == 0u || lower == 0x8000033Cu)
            return u;
        const uint8_t opHi = (lower >> 25) & 0x7Fu, vfT = FT(lower), vfS = FS(lower), viT = VIT(lower),
                      viS = VIS(lower), viD = VID(lower), dest = DEST(lower);
        auto rv = [&](uint8_t r)
        { if (r) u.viRead |= static_cast<uint16_t>(1u << r); };
        auto wv = [&](uint8_t r)
        { if (r) u.viWrite |= static_cast<uint16_t>(1u << r); };
        switch (opHi)
        {
        case 0x00: u.pipe = PLsu; u.latency = 4; rv(viS); u.write(vfT, dest); return u;
        case 0x01: u.pipe = PLsu; u.latency = 1; rv(viT); u.read(vfS, dest); return u;
        case 0x04: u.pipe = PLsu; u.latency = 4; rv(viS); wv(viT); return u;
        case 0x05: u.pipe = PLsu; u.latency = 1; rv(viS); rv(viT); return u;
        case 0x08: case 0x09: u.pipe = PIalu; u.latency = 1; u.delaysBranch = true; rv(viS); wv(viT); return u;
        case 0x10: case 0x12: case 0x13: u.pipe = PIalu; u.latency = 1; wv(1); return u;
        case 0x11: u.pipe = PFmac; u.latency = 4; return u;
        case 0x14: case 0x16: case 0x17: u.pipe = PIalu; u.latency = 1; wv(viT); return u;
        case 0x15: u.pipe = PFmac; u.latency = 4; return u;
        case 0x18: case 0x1A: case 0x1B: u.pipe = PIalu; u.latency = 1; rv(viS); wv(viT); return u;
        case 0x1C: u.pipe = PIalu; u.latency = 1; wv(viT); return u;
        case 0x20: u.pipe = PBranch; return u;
        case 0x21: u.pipe = PBranch; u.latency = 1; wv(viT); return u;
        case 0x24: u.pipe = PBranch; rv(viS); return u;
        case 0x25: u.pipe = PBranch; u.latency = 1; rv(viS); wv(viT); return u;
        case 0x28: case 0x29: u.pipe = PBranch; rv(viS); rv(viT); return u;
        case 0x2C: case 0x2D: case 0x2E: case 0x2F: u.pipe = PBranch; rv(viS); return u;
        case 0x40: break;
        default: u.reserved = true; return u;
        }
        const uint8_t direct = lower & 0x3Fu;
        if (direct == 0x30u || direct == 0x31u || direct == 0x34u || direct == 0x35u)
        {
            u.pipe = PIalu; u.latency = 1; u.delaysBranch = true; rv(viS); rv(viT); wv(viD);
            return u;
        }
        if (direct == 0x32u)
        {
            u.pipe = PIalu; u.latency = 1; u.delaysBranch = true; rv(viS); wv(viT);
            return u;
        }
        if (direct < 0x3Cu)
        {
            u.reserved = true;
            return u;
        }
        const uint8_t sp = static_cast<uint8_t>((lower & 3u) | ((lower >> 4) & 0x7Cu));
        const uint8_t fsfLane = laneForComponent((lower >> 21) & 3u), ftfLane = laneForComponent((lower >> 23) & 3u);
        switch (sp)
        {
        case 0x30: case 0x31: u.pipe = PFmac; u.latency = 4; u.read(vfS, sp == 0x31u ? 0xFu : dest); u.write(vfT, dest); break;
        case 0x34: case 0x36: u.pipe = PLsu; u.latency = 4; u.viLatency = 1; u.delaysBranch = true; rv(viS); wv(viS); u.write(vfT, dest); break;
        case 0x35: case 0x37: u.pipe = PLsu; u.latency = 1; u.delaysBranch = true; rv(viT); wv(viT); u.read(vfS, dest); break;
        case 0x38: u.pipe = PFdiv; u.latency = 7; u.read(vfS, fsfLane); u.read(vfT, ftfLane); break;
        case 0x39: u.pipe = PFdiv; u.latency = 7; u.read(vfT, ftfLane); break;
        case 0x3A: u.pipe = PFdiv; u.latency = 13; u.read(vfS, fsfLane); u.read(vfT, ftfLane); break;
        case 0x3B: u.pipe = PFdiv; u.waitQ = true; break;
        case 0x3C: u.pipe = PIalu; u.latency = 1; u.delaysBranch = true; u.read(vfS, fsfLane); wv(viT); break;
        case 0x3D: u.pipe = PFmac; u.latency = 4; rv(viS); u.write(vfT, dest); break;
        case 0x3E: u.pipe = PLsu; u.latency = 4; rv(viS); wv(viT); break;
        case 0x3F: u.pipe = PLsu; u.latency = 1; rv(viS); rv(viT); break;
        case 0x40: case 0x41: u.pipe = PFmac; u.latency = 4; u.write(vfT, dest); break;
        case 0x42: case 0x43: u.pipe = PIalu; u.latency = 1; u.read(vfS, fsfLane); break;
        case 0x64: u.pipe = PFmac; u.latency = 4; u.write(vfT, dest); break;
        case 0x68: case 0x69: u.pipe = PIalu; u.latency = 1; wv(viT); break;
        case 0x6C: u.pipe = PXgkick; u.latency = 2; rv(viS); break;
        case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77:
        case 0x78: case 0x79: case 0x7A: case 0x7C: case 0x7D:
            u.pipe = PEfu;
            switch (sp)
            {
            case 0x70: u.latency = 11; break;
            case 0x71: case 0x72: case 0x77: u.latency = 18; break;
            case 0x73: u.latency = 24; break;
            case 0x74: case 0x75: case 0x7C: u.latency = 54; break;
            case 0x76: case 0x78: case 0x7A: u.latency = 12; break;
            case 0x79: u.latency = 29; break;
            case 0x7D: u.latency = 44; break;
            default: break;
            }
            if (sp <= 0x73u) u.read(vfS, 0xEu);
            else if (sp == 0x74u) u.read(vfS, 0xCu);
            else if (sp == 0x75u) u.read(vfS, 0xAu);
            else if (sp == 0x76u) u.read(vfS, 0xFu);
            else u.read(vfS, fsfLane);
            break;
        case 0x7B: u.pipe = PEfu; u.waitP = true; break;
        default: u.reserved = true; break;
        }
        return u;
    }

    inline unsigned ctz32(uint32_t m)
    {
        unsigned n = 0;
        while (!(m & 1u))
        {
            m >>= 1;
            ++n;
        }
        return n;
    }

    struct Pair
    {
        uint32_t lower = 0, upper = 0;
        Usage up, lo;
        uint8_t shadowReg = 0;       // upper writes a register the lower reads or writes
        bool lowerWriteSuppressed = false;
        bool iBit = false, eBit = false, dBit = false, tBit = false;
        bool upperReadsQ = false;
        bool decoded = false;
        // upper op, decoded: kind 1 = FMAC arithmetic (SIMD), others go through execUpper
        uint8_t uSimd = 0, uForm = 0, uSrc = 0, uBc = 0, uToAcc = 0;
        // stall inputs and result outputs as indices into Ctx::ready (VF lane r*4+k, VI 128+r, ACC 144+k)
        uint8_t nRead = 0, nWrite = 0;
        uint8_t readIdx[12]{};
        uint8_t writeIdx[10]{};
        uint8_t writeLat[10]{};
        StepFn fn = nullptr; // compiled step for this exact pair, if there is one
    };

    // ---- helpers shared with the interpreter's semantics
    inline float nop_(float v)
    {
        uint32_t b;
        std::memcpy(&b, &v, 4);
        const uint32_t e = (b >> 23) & 0xFFu;
        if (e == 0u)
            b &= 0x80000000u;
        else if (e == 0xFFu)
            b = (b & 0x80000000u) | 0x7F7FFFFFu;
        std::memcpy(&v, &b, 4);
        return v;
    }
    inline float normRes(float v)
    {
        uint32_t b;
        std::memcpy(&b, &v, 4);
        const uint32_t e = (b >> 23) & 0xFFu;
        if ((b & 0x7FFFFFFFu) != 0u)
        {
            if (e == 0u)
                b &= 0x80000000u;
            else if (e == 0xFFu)
                b = (b & 0x80000000u) | 0x7F7FFFFFu;
        }
        std::memcpy(&v, &b, 4);
        return v;
    }
    // flags/value from the exact result (VU1Interpreter::normalizeFmacExactResult)
    inline uint8_t exactFix(float &value, long double exact)
    {
        const bool negative = std::signbit(exact);
        const long double mag = std::fabs(exact);
        uint8_t flags = negative ? 0x2u : 0u;
        uint32_t bits = negative ? 0x80000000u : 0u;
        if (mag == 0.0L)
        {
            flags |= 0x1u;
            std::memcpy(&value, &bits, 4);
        }
        else if (mag > static_cast<long double>(std::numeric_limits<float>::max()))
        {
            flags |= 0x8u;
            bits |= 0x7F7FFFFFu;
            std::memcpy(&value, &bits, 4);
        }
        else if (mag < static_cast<long double>(std::numeric_limits<float>::min()))
        {
            flags |= 0x5u;
            std::memcpy(&value, &bits, 4);
        }
        return flags;
    }
    inline bool normalFloat(float v)
    {
        uint32_t b;
        std::memcpy(&b, &v, 4);
        const uint32_t e = (b >> 23) & 0xFFu;
        return e != 0u && e != 0xFFu;
    }
    // a normal float that isn't the largest one (round-toward-zero overflow lands on FLT_MAX)
    inline bool plainFloat(float v)
    {
        uint32_t b;
        std::memcpy(&b, &v, 4);
        const uint32_t e = (b >> 23) & 0xFFu;
        return e != 0u && e != 0xFFu && (b & 0x7FFFFFFFu) != 0x7F7FFFFFu;
    }
    inline bool negBits(float v)
    {
        uint32_t b;
        std::memcpy(&b, &v, 4);
        return (b >> 31) != 0u;
    }
    inline int32_t f2i(float value, float scale)
    {
        const double s = static_cast<double>(value) * static_cast<double>(scale);
        if (s >= static_cast<double>(std::numeric_limits<int32_t>::max()))
            return std::numeric_limits<int32_t>::max();
        if (s <= static_cast<double>(std::numeric_limits<int32_t>::min()))
            return std::numeric_limits<int32_t>::min();
        return static_cast<int32_t>(s);
    }
    inline float eatan_(float value)
    {
        constexpr float c[] = {0.999999344348907f, -0.333298563957214f, 0.199465364217758f, -0.13085337519646f,
                               0.096420042216778f, -0.055909886956215f, 0.021861229091883f, -0.004054057877511f};
        const float sq = value * value;
        float p = c[7];
        for (int k = 6; k >= 0; --k)
            p = c[k] + sq * p;
        return 0.785398185253143f + value * p;
    }
    inline float esin_(float value)
    {
        constexpr float c[] = {1.0f, -0.166666567325592f, 0.008333025500178f, -0.000198074136279f, 0.000002601886990f};
        const float sq = value * value;
        float p = c[4];
        for (int k = 3; k >= 0; --k)
            p = c[k] + sq * p;
        return value * p;
    }
    inline float eexp_(float value)
    {
        constexpr float c[] = {0.249998688697815f, 0.031257584691048f, 0.002591371303424f,
                               0.000171562001924f, 0.000005430199963f, 0.000000690600018f};
        float p = c[5];
        for (int k = 4; k >= 0; --k)
            p = c[k] + value * p;
        p = 1.0f + value * p;
        p *= p;
        p *= p;
        return p != 0.0f ? 1.0f / p : std::numeric_limits<float>::max();
    }

    struct FlagEntry
    {
        uint64_t ready, issue;
        uint32_t mac, status, extraSticky, clip;
        bool writesMac, writesStatus, writesSticky, writesClip;
    };

    struct Ctx
    {
        VU1State *st = nullptr;
        uint8_t *mem = nullptr;
        uint32_t memSize = 0;
        GS *gs = nullptr;
        PS2Memory *memory = nullptr;
        uint64_t cyc = 0;
        uint64_t ready[148]{}; // VF lanes 0..127, VI 128..143, ACC 144..147
        // flags, in issue order (= ready order: everything here has a 4-cycle latency)
        FlagEntry flags[64];
        uint32_t flagHead = 0, flagCount = 0;
        bool fdivPending = false;
        uint64_t fdivReady = 0;
        float fdivValue = 0;
        uint32_t fdivDi = 0;
        bool efuValid[2]{};
        uint64_t efuReady[2]{};
        float efuValue[2]{};
        uint64_t efuResourceReady = 0;
        uint32_t workingClip = 0;
        // PATH1
        bool kickActive = false;
        uint32_t kickSrc = 0, kickCopied = 0, kickTotal = 0, kickTagEnd = 0;
        bool kickTagEop = false;
        uint64_t kickStart = 0;
        uint8_t kickPacket[0x10000];
        // branch reads of a VI the previous instruction wrote see the old value
        bool backupValid = false;
        uint8_t backupReg = 0;
        int32_t backupValue = 0;
        bool stop = false;
        uint64_t compiledPairs = 0, otherPairs = 0; // [perf]
    };

    // ---- lazy pipelines
    inline void applyFlag(Ctx &c, const FlagEntry &e)
    {
        VU1State &s = *c.st;
        if (e.writesMac)
            s.mac = e.mac;
        if (e.writesStatus)
        {
            const uint32_t cur = e.status & 0xFu;
            s.status = (s.status & 0xFF0u) | cur | ((cur | e.extraSticky) << 6);
        }
        if (e.writesSticky)
            s.status = (s.status & 0x03Fu) | (e.status & 0xFC0u);
        if (e.writesClip)
            s.clip = e.clip;
    }
    // commit everything due by cycle t, in the interpreter's order: by cycle; within a cycle flags, Q, then P
    inline void syncSlow(Ctx &c, uint64_t t);
    inline void sync(Ctx &c, uint64_t t)
    {
        if (c.flagCount || c.fdivPending || c.efuValid[0] || c.efuValid[1])
            syncSlow(c, t);
    }
    inline void syncSlow(Ctx &c, uint64_t t)
    {
        if (!c.fdivPending && !c.efuValid[0] && !c.efuValid[1])
        {
            // only flags pending (the usual case): they're already in ready order
            while (c.flagCount && c.flags[c.flagHead].ready <= t)
            {
                applyFlag(c, c.flags[c.flagHead]);
                c.flagHead = (c.flagHead + 1u) & 63u;
                --c.flagCount;
            }
            return;
        }
        for (;;)
        {
            uint64_t best = UINT64_MAX;
            int which = -1;
            if (c.flagCount && c.flags[c.flagHead].ready <= t)
            {
                best = c.flags[c.flagHead].ready;
                which = 0;
            }
            if (c.fdivPending && c.fdivReady <= t && c.fdivReady < best)
            {
                best = c.fdivReady;
                which = 1;
            }
            for (int k = 0; k < 2; ++k)
                if (c.efuValid[k] && c.efuReady[k] <= t && c.efuReady[k] < best)
                {
                    best = c.efuReady[k];
                    which = 2 + k;
                }
            if (which < 0)
                return;
            if (which == 0)
            {
                applyFlag(c, c.flags[c.flagHead]);
                c.flagHead = (c.flagHead + 1u) & 63u;
                --c.flagCount;
            }
            else if (which == 1)
            {
                c.st->q = c.fdivValue;
                const uint32_t di = c.fdivDi & 0x30u;
                c.st->status = (c.st->status & 0xFCFu) | di | (di << 6);
                c.fdivPending = false;
            }
            else
            {
                c.st->p = c.efuValue[which - 2];
                c.efuValid[which - 2] = false;
            }
        }
    }
    inline FlagEntry &pushFlag(Ctx &c)
    {
        if (c.flagCount == 64u)
        {
            applyFlag(c, c.flags[c.flagHead]); // can't happen with 4-cycle latency; keep the order anyway
            c.flagHead = (c.flagHead + 1u) & 63u;
            --c.flagCount;
        }
        FlagEntry &e = c.flags[(c.flagHead + c.flagCount++) & 63u];
        e.issue = c.cyc;
        e.ready = c.cyc + 4u;
        e.mac = e.status = e.extraSticky = e.clip = 0u;
        e.writesMac = e.writesStatus = e.writesSticky = e.writesClip = false;
        return e;
    }
    // compiled blocks (sho patch 0048) take an upper op's flags into a local entry instead of the queue
    VU_INLINE FlagEntry &flagSlot(Ctx &c, FlagEntry *cap)
    {
        if (cap)
        {
            *cap = FlagEntry{};
            return *cap;
        }
        return pushFlag(c);
    }
    // pending entries issued this cycle (the upper instruction of the same pair)
    template <typename F>
    inline void forThisCycle(Ctx &c, F f)
    {
        for (uint32_t k = 0; k < c.flagCount; ++k)
        {
            FlagEntry &e = c.flags[(c.flagHead + k) & 63u];
            if (e.issue == c.cyc)
                f(e);
        }
    }

    // ---- PATH1: quadword k of a kick started at cycle s is copied at cycle s + 1 + 2k
    inline void finishKick(Ctx &c)
    {
        if (c.memory)
            c.memory->submitGifPacket(GifPathId::Path1, c.kickPacket, c.kickTotal);
        else if (c.gs)
            c.gs->processGIFPacket(c.kickPacket, c.kickTotal);
        c.kickActive = false;
    }
    inline void copyKickQword(Ctx &c)
    {
        if (c.kickCopied > sizeof(c.kickPacket) - 16u)
        {
            c.kickActive = false;
            c.stop = true;
            return;
        }
        const uint32_t off = c.kickCopied;
        // sho patch 0110: a whole quadword at once (the source is quadword-aligned, so it never wraps mid-way)
        if ((c.memSize & 15u) == 0u)
            std::memcpy(c.kickPacket + off, c.mem + (c.kickSrc + off) % c.memSize, 16u);
        else
            for (uint32_t i = 0; i < 16u; ++i)
                c.kickPacket[off + i] = c.mem[(c.kickSrc + off + i) % c.memSize];
        c.kickCopied += 16u;
        if (c.kickTagEnd == 0u)
        {
            uint64_t tagLo;
            std::memcpy(&tagLo, c.kickPacket + off, 8);
            const uint32_t nloop = static_cast<uint32_t>(tagLo & 0x7FFFu);
            const uint32_t fmt = static_cast<uint32_t>((tagLo >> 58) & 3u);
            uint32_t nreg = static_cast<uint32_t>((tagLo >> 60) & 0xFu);
            if (nreg == 0u)
                nreg = 16u;
            uint64_t bytes = 16u;
            if (fmt == 0u)
                bytes += static_cast<uint64_t>(nloop) * nreg * 16u;
            else if (fmt == 1u)
                bytes += ((static_cast<uint64_t>(nloop) * nreg + 1u) & ~1ull) * 8u;
            else
                bytes += static_cast<uint64_t>(nloop) * 16u;
            if (bytes > sizeof(c.kickPacket) - off)
            {
                c.kickActive = false;
                c.stop = true;
                return;
            }
            c.kickTagEnd = off + static_cast<uint32_t>(bytes);
            c.kickTagEop = ((tagLo >> 15) & 1u) != 0u;
            if (c.kickTagEop)
                c.kickTotal = c.kickTagEnd;
        }
        if (c.kickCopied >= c.kickTagEnd)
        {
            if (c.kickTagEop)
                finishKick(c);
            else
            {
                c.kickTagEnd = 0u;
                c.kickTagEop = false;
            }
        }
    }
    // copy what the transfer has reached by cycle t (t = UINT64_MAX: all of it)
    inline void kickUpTo(Ctx &c, uint64_t t)
    {
        while (c.kickActive && !c.stop && c.kickStart + 1u + 2u * (c.kickCopied / 16u) <= t)
            copyKickQword(c);
    }
    // the cycle the transfer ends (nothing else runs while an XGKICK waits for it, so memory is final)
    inline uint64_t kickFinishCycle(Ctx &c)
    {
        uint64_t last = c.kickStart;
        while (c.kickActive && !c.stop)
        {
            last = c.kickStart + 1u + 2u * (c.kickCopied / 16u);
            copyKickQword(c);
        }
        return last;
    }

#if defined(_MSC_VER)
    __declspec(noinline)
#else
    __attribute__((noinline))
#endif
    inline void kickUpToSlow(Ctx &c, uint64_t t)
    {
        kickUpTo(c, t);
    }
    VU_INLINE void store(Ctx &c, uint32_t addr, const uint32_t w[4], uint8_t dest)
    {
        // the store is visible from the next cycle; PATH1 copies up to this one see the old data
        if (c.kickActive)
            kickUpToSlow(c, c.cyc);
        uint8_t *p = c.mem + addr;
        if (dest & 8u) std::memcpy(p + 0, &w[0], 4);
        if (dest & 4u) std::memcpy(p + 4, &w[1], 4);
        if (dest & 2u) std::memcpy(p + 8, &w[2], 4);
        if (dest & 1u) std::memcpy(p + 12, &w[3], 4);
    }

    // ---- upper (FMAC) instructions
    struct UpperOut
    {
        float res[4];
        uint8_t dest = 0;   // lanes written
        uint8_t target = 0; // 0 none, 1 VF, 2 ACC
        uint8_t reg = 0;
    };

    // result lanes for the FMAC op, with flags; same arithmetic as VU1Interpreter::execUpper (float ops in the
    // VU rounding mode) and the same exact-result rules
    VU_INLINE void execUpper(Ctx &c, uint32_t instr, UpperOut &out, FlagEntry *cap = nullptr)
    {
        VU1State &s = *c.st;
        const uint8_t dest = DEST(instr), ft = FT(instr), fs = FS(instr), fd = FD(instr);
        const uint8_t op = instr & 0x3Fu;
        uint8_t kind = op; // operation selector; specials map below
        bool toAcc = false;
        if (op >= 0x3Cu)
        {
            const uint8_t sp = static_cast<uint8_t>((instr & 3u) | ((instr >> 4) & 0x7Cu));
            if (sp == 0x2Fu || sp == 0x30u)
                return; // NOP
            if (sp >= 0x10u && sp <= 0x17u)
            {
                // ITOF / FTOI
                for (int k = 0; k < 4; ++k)
                {
                    if (!(dest & laneForComponent(k)))
                        continue;
                    if (sp <= 0x13u)
                    {
                        int32_t iv;
                        std::memcpy(&iv, &s.vf[fs][k], 4);
                        static const float div[4] = {1.0f, 16.0f, 4096.0f, 32768.0f};
                        out.res[k] = sp == 0x10u ? static_cast<float>(iv) : static_cast<float>(iv) / div[sp & 3u];
                    }
                    else
                    {
                        static const float mul[4] = {1.0f, 16.0f, 4096.0f, 32768.0f};
                        const int32_t iv = f2i(nop_(s.vf[fs][k]), mul[sp & 3u]);
                        std::memcpy(&out.res[k], &iv, 4);
                    }
                }
                out.dest = dest;
                out.target = 1;
                out.reg = ft;
                return;
            }
            if (sp == 0x1Du)
            {
                for (int k = 0; k < 4; ++k)
                    if (dest & laneForComponent(k))
                        out.res[k] = std::fabs(nop_(s.vf[fs][k]));
                out.dest = dest;
                out.target = 1;
                out.reg = ft;
                return;
            }
            if (sp == 0x1Fu)
            {
                // CLIP
                uint32_t wBits;
                std::memcpy(&wBits, &s.vf[ft][3], 4);
                const int32_t limit = (wBits & 0x7F800000u) != 0u ? static_cast<int32_t>(wBits & 0x7FFFFFFFu) : 0x007FFFFF;
                auto ex = [limit](float v, uint32_t sign)
                {
                    uint32_t b;
                    std::memcpy(&b, &v, 4);
                    b ^= sign;
                    int32_t o;
                    std::memcpy(&o, &b, 4);
                    return o > limit;
                };
                uint32_t f = 0;
                if (ex(s.vf[fs][0], 0)) f |= 0x01u;
                if (ex(s.vf[fs][0], 0x80000000u)) f |= 0x02u;
                if (ex(s.vf[fs][1], 0)) f |= 0x04u;
                if (ex(s.vf[fs][1], 0x80000000u)) f |= 0x08u;
                if (ex(s.vf[fs][2], 0)) f |= 0x10u;
                if (ex(s.vf[fs][2], 0x80000000u)) f |= 0x20u;
                c.workingClip = ((c.workingClip << 6) | (f & 0x3Fu)) & 0xFFFFFFu;
                FlagEntry &e = flagSlot(c, cap);
                e.clip = c.workingClip;
                e.writesClip = true;
                return;
            }
            // the accumulating forms: same arithmetic as the 0x00..0x2F table, into ACC
            toAcc = true;
            if (sp <= 0x0Fu)
                kind = sp;
            else if (sp >= 0x18u && sp <= 0x1Bu)
                kind = sp;
            else if (sp == 0x1Cu || sp == 0x1Eu || (sp >= 0x20u && sp <= 0x2Au) || sp == 0x2Cu || sp == 0x2Du)
                kind = sp;
            else if (sp == 0x2Eu)
                kind = 0x40u; // OPMULA
            else
            {
                c.stop = true;
                return;
            }
        }
        if (op >= 0x30u && op <= 0x3Bu)
        {
            c.stop = true;
            return;
        }

        // MAX / MINI: no flags
        if ((kind >= 0x10u && kind <= 0x17u && !toAcc) || kind == 0x1Du || kind == 0x1Fu || kind == 0x2Bu || kind == 0x2Fu)
        {
            const float i = nop_(s.i);
            for (int k = 0; k < 4; ++k)
            {
                if (!(dest & laneForComponent(k)))
                    continue;
                const float a = nop_(s.vf[fs][k]);
                float b;
                if (kind <= 0x17u)
                    b = nop_(s.vf[ft][kind & 3u]);
                else if (kind == 0x1Du || kind == 0x1Fu)
                    b = i;
                else
                    b = nop_(s.vf[ft][k]);
                const bool isMax = (kind >= 0x10u && kind <= 0x13u) || kind == 0x1Du || kind == 0x2Bu;
                out.res[k] = isMax ? (a > b ? a : b) : (a < b ? a : b);
            }
            out.dest = dest;
            out.target = 1;
            out.reg = fd;
            return;
        }

        // arithmetic: res = A (+|-) B*C  or  A (+|-) B  or  B*C
        // form: 0 add, 1 sub, 2 madd, 3 msub, 4 mul ; second operand: bc lane, q, i, vector, or op(cross)
        int form = 0;
        int src = 0; // 0 bc, 1 q, 2 i, 3 vec, 4 cross
        const uint8_t bc = kind & 3u;
        if (kind <= 0x0Fu) { form = kind >> 2; src = 0; }
        else if (kind >= 0x18u && kind <= 0x1Bu) { form = 4; src = 0; }
        else switch (kind)
        {
        case 0x1C: form = 4; src = 1; break;
        case 0x1E: form = 4; src = 2; break;
        case 0x20: form = 0; src = 1; break;
        case 0x21: form = 2; src = 1; break;
        case 0x22: form = 0; src = 2; break;
        case 0x23: form = 2; src = 2; break;
        case 0x24: form = 1; src = 1; break;
        case 0x25: form = 3; src = 1; break;
        case 0x26: form = 1; src = 2; break;
        case 0x27: form = 3; src = 2; break;
        case 0x28: form = 0; src = 3; break;
        case 0x29: form = 2; src = 3; break;
        case 0x2A: form = 4; src = 3; break;
        case 0x2C: form = 1; src = 3; break;
        case 0x2D: form = 3; src = 3; break;
        case 0x2E: form = 3; src = 4; break; // OPMSUB
        case 0x40: form = 4; src = 4; break; // OPMULA
        default:
            c.stop = true;
            return;
        }
        if (src == 1)
            sync(c, c.cyc);
        const float q = nop_(s.q), i = nop_(s.i);
        static constexpr uint8_t crossL[4] = {1u, 2u, 0u, 3u};
        static constexpr uint8_t crossR[4] = {2u, 0u, 1u, 3u};
        uint8_t laneFlags[4]{};
        uint32_t extraSticky = 0;
        // madd/msub forms (OPMSUB included, OPMULA not): the product's conditions also go to the sticky flags
        const bool productSum = form == 2 || form == 3;
        for (int k = 0; k < 4; ++k)
        {
            if (!(dest & laneForComponent(k)))
                continue;
            float a, b, r;
            if (src == 4)
            {
                if (k == 3)
                {
                    // OPMSUB / OPMULA w: 0
                    r = 0.0f;
                    const long double ex = 0.0L;
                    laneFlags[k] = exactFix(r, ex);
                    out.res[k] = r;
                    if (productSum)
                    {
                        // OPMSUB: the w product is vs.w * vt.w for sticky purposes (interpreter uses lane 3)
                        const float l = nop_(s.vf[fs][3]), rr = nop_(s.vf[ft][3]);
                        float p = l * rr;
                        if (plainFloat(p))
                            extraSticky |= negBits(p) ? 0x2u : 0u;
                        else
                            extraSticky |= exactFix(p, static_cast<long double>(l) * static_cast<long double>(rr)) & 0xFu;
                    }
                    continue;
                }
                a = nop_(s.vf[fs][crossL[k]]);
                b = nop_(s.vf[ft][crossR[k]]);
            }
            else
            {
                a = nop_(s.vf[fs][k]);
                b = src == 0 ? nop_(s.vf[ft][bc]) : src == 1 ? q : src == 2 ? i : nop_(s.vf[ft][k]);
            }
            const float acc = nop_(s.acc[k]);
            float prod = 0.0f;
            switch (form)
            {
            case 0: r = a + b; break;
            case 1: r = a - b; break;
            case 2: prod = a * b; r = acc + prod; break;
            case 3: prod = a * b; r = acc - prod; break;
            default: r = a * b; break;
            }
            // the exact result decides the flags and the clamping; it can only differ from what the float
            // result says when that is zero, denormal or at FLT_MAX (or the product overflowed)
            if (plainFloat(r) && (form < 2 || form > 3 || (prod != 0.0f ? (prod == prod && std::fabs(prod) != std::numeric_limits<float>::max()) : true)))
                laneFlags[k] = negBits(r) ? 0x2u : 0u;
            else
            {
                long double ex;
                const long double la = a, lb = b, lacc = acc;
                switch (form)
                {
                case 0: ex = la + lb; break;
                case 1: ex = la - lb; break;
                case 2: ex = lacc + la * lb; break;
                case 3: ex = lacc - la * lb; break;
                default: ex = la * lb; break;
                }
                laneFlags[k] = exactFix(r, ex);
            }
            out.res[k] = r;
            if (productSum)
            {
                float p = a * b;
                if (plainFloat(p))
                    extraSticky |= negBits(p) ? 0x2u : 0u;
                else
                    extraSticky |= exactFix(p, static_cast<long double>(a) * static_cast<long double>(b)) & 0xFu;
            }
        }
        if (dest != 0u)
        {
            uint32_t mac = 0, status = 0;
            for (int k = 0; k < 4; ++k)
            {
                const uint8_t lane = laneForComponent(k);
                if (!(dest & lane))
                    continue;
                const uint32_t f = laneFlags[k];
                if (f & 1u) mac |= lane;
                if (f & 2u) mac |= static_cast<uint32_t>(lane) << 4;
                if (f & 4u) mac |= static_cast<uint32_t>(lane) << 8;
                if (f & 8u) mac |= static_cast<uint32_t>(lane) << 12;
                status |= f;
            }
            FlagEntry &e = flagSlot(c, cap);
            e.mac = mac;
            e.status = status;
            e.extraSticky = extraSticky;
            e.writesMac = true;
            e.writesStatus = true;
        }
        out.dest = dest;
        out.target = toAcc ? 2 : 1;
        out.reg = fd;
    }

#if defined(_MSC_VER)
    __declspec(noinline)
#else
    __attribute__((noinline))
#endif
    inline void execUpperSlow(Ctx &c, uint32_t instr, UpperOut &out, FlagEntry *cap)
    {
        execUpper(c, instr, out, cap);
    }

    // ---- the common FMAC arithmetic, four lanes at once. Falls back to execUpper (lane by lane, with the exact
    // result) unless every written lane comes out as a plain float, which is nearly always.
    inline __m128i nopBits(__m128i b)
    {
        const __m128i expMask = _mm_set1_epi32(0x7F800000);
        const __m128i sign = _mm_and_si128(b, _mm_set1_epi32(static_cast<int>(0x80000000u)));
        const __m128i e = _mm_and_si128(b, expMask);
        __m128i r = _mm_blendv_epi8(b, sign, _mm_cmpeq_epi32(e, _mm_setzero_si128()));
        return _mm_blendv_epi8(r, _mm_or_si128(sign, _mm_set1_epi32(0x7F7FFFFF)), _mm_cmpeq_epi32(e, expMask));
    }
    inline __m128 nopv(const float *f) { return _mm_castsi128_ps(nopBits(_mm_loadu_si128(reinterpret_cast<const __m128i *>(f)))); }
    // bit k set: lane k is a normal float other than +-FLT_MAX
    // sho patch 0110: as one range test on the magnitude, |v| in [0x00800000, 0x7F7FFFFE] (checked against the
    // three compares it replaces for all 2^32 values)
    inline int plainLanes(__m128 v)
    {
        const __m128i x = _mm_sub_epi32(_mm_and_si128(_mm_castps_si128(v), _mm_set1_epi32(0x7FFFFFFF)), _mm_set1_epi32(0x00800000));
        const __m128i ok = _mm_andnot_si128(_mm_cmpgt_epi32(x, _mm_set1_epi32(0x7EFFFFFE)), _mm_cmpgt_epi32(x, _mm_set1_epi32(-1)));
        return _mm_movemask_ps(_mm_castsi128_ps(ok));
    }
    // dest field (x = bit 3) <-> SSE lane mask (x = bit 0)
    constexpr uint8_t kRev4[16] = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};

    VU_INLINE void execUpperFast(Ctx &c, const Pair &p, UpperOut &out, FlagEntry *cap = nullptr)
    {
        VU1State &s = *c.st;
        const uint32_t instr = p.upper;
        const uint8_t dest = DEST(instr), fs = FS(instr), ft = FT(instr);
        const int lanes = kRev4[dest];
        const __m128 a = nopv(s.vf[fs]);
        __m128 b;
        switch (p.uSrc)
        {
        case 0: b = _mm_set1_ps(nop_(s.vf[ft][p.uBc])); break;
        case 1: b = _mm_set1_ps(nop_(s.q)); break;
        case 2: b = _mm_set1_ps(nop_(s.i)); break;
        default: b = nopv(s.vf[ft]); break;
        }
        __m128 r, prod = _mm_setzero_ps();
        const bool productSum = p.uForm == 2 || p.uForm == 3;
        switch (p.uForm)
        {
        case 0: r = _mm_add_ps(a, b); break;
        case 1: r = _mm_sub_ps(a, b); break;
        case 2: prod = _mm_mul_ps(a, b); r = _mm_add_ps(nopv(s.acc), prod); break;
        case 3: prod = _mm_mul_ps(a, b); r = _mm_sub_ps(nopv(s.acc), prod); break;
        default: r = _mm_mul_ps(a, b); break;
        }
        // Lanes where the float result settles the exact one (otherwise execUpper does it the slow way):
        //  - a normal result other than FLT_MAX (and, for madd/msub, a normal product): flags are just the sign;
        //  - a zero result that is exactly zero: add/sub always (a float sum is 0 only if the exact one is);
        //    mul and madd/msub when a factor is zero (an underflowed product isn't exact).
        const int rPlain = plainLanes(r);
        const __m128i absMask = _mm_set1_epi32(0x7FFFFFFF);
        const int rZero = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_castps_si128(r), absMask), _mm_setzero_si128())));
        int factorZero = 0;
        if (p.uForm >= 2)
            factorZero = _mm_movemask_ps(_mm_castsi128_ps(_mm_or_si128(
                _mm_cmpeq_epi32(_mm_and_si128(_mm_castps_si128(a), absMask), _mm_setzero_si128()),
                _mm_cmpeq_epi32(_mm_and_si128(_mm_castps_si128(b), absMask), _mm_setzero_si128()))));
        int good;
        if (p.uForm <= 1)
            good = rPlain | rZero;
        else if (p.uForm == 4)
            good = rPlain | (rZero & factorZero);
        else
            good = (rPlain & plainLanes(prod)) | (factorZero & (rPlain | rZero));
        if ((good & lanes) != lanes)
        {
            if (cap)
                execUpperSlow(c, instr, out, cap); // compiled blocks: one out-of-line copy
            else
                execUpper(c, instr, out, cap);
            return;
        }
        _mm_storeu_ps(out.res, r);
        out.dest = dest;
        out.target = p.uToAcc ? 2 : 1;
        out.reg = FD(instr);
        if (dest != 0u)
        {
            const int neg = _mm_movemask_ps(r) & lanes;
            const int zero = rZero & lanes;
            FlagEntry &e = flagSlot(c, cap);
            e.mac = static_cast<uint32_t>(kRev4[zero]) | (static_cast<uint32_t>(kRev4[neg]) << 4);
            e.status = (zero ? 0x1u : 0u) | (neg ? 0x2u : 0u);
            if (productSum)
            {
                // the product's own conditions: sign, and zero when a factor is zero
                const int pneg = _mm_movemask_ps(prod) & lanes;
                e.extraSticky = (pneg ? 0x2u : 0u) | ((factorZero & lanes) ? 0x1u : 0u);
            }
            e.writesMac = true;
            e.writesStatus = true;
        }
    }

    VU_INLINE void execMinMax(Ctx &c, const Pair &p, UpperOut &out)
    {
        VU1State &s = *c.st;
        const uint32_t instr = p.upper;
        const uint8_t dest = DEST(instr);
        const __m128 a = nopv(s.vf[FS(instr)]);
        __m128 b;
        if (p.uSrc == 0)
            b = _mm_set1_ps(nop_(s.vf[FT(instr)][p.uBc]));
        else if (p.uSrc == 2)
            b = _mm_set1_ps(nop_(s.i));
        else
            b = nopv(s.vf[FT(instr)]);
        _mm_storeu_ps(out.res, p.uForm ? _mm_max_ps(a, b) : _mm_min_ps(a, b)); // (a > b) ? a : b, (a < b) ? a : b
        out.dest = dest;
        out.target = 1;
        out.reg = FD(instr);
    }

    // ---- lower instructions. vfOut: the VF result (not yet written) for the pair logic; returns false to stop
    struct LowerOut
    {
        float vf[4];
        uint8_t vfReg = 0, vfDest = 0;
        int viReg = -1;
        int32_t viValue = 0;
    };

    inline uint32_t qaddr(Ctx &c, int32_t qw) { return (static_cast<uint32_t>(qw) * 16u) & (c.memSize - 1u); }
    inline int32_t branchVi(Ctx &c, uint8_t r)
    {
        if (r == 0u)
            return 0;
        if (c.backupValid && c.backupReg == r)
            return c.backupValue;
        return c.st->vi[r];
    }
    inline void setBranch(Ctx &c, uint32_t target)
    {
        c.st->branchPending = true;
        c.st->branchTarget = target;
        c.st->branchDelay = 1;
    }

    VU_INLINE void execLower(Ctx &c, uint32_t instr, LowerOut &o)
    {
        VU1State &s = *c.st;
        if (instr == 0u || instr == 0x8000033Cu)
            return;
        const uint8_t opHi = (instr >> 25) & 0x7Fu;
        const uint32_t pcMask = 0x3FFFu;
        const uint8_t dest = (instr >> 21) & 0xFu;
        auto setVi = [&](int r, int32_t v)
        { if (r != 0) { o.viReg = r; o.viValue = v; } };
        auto bTarget = [&]()
        { return (s.pc + 8u + static_cast<uint32_t>(IMM11(instr) * 8)) & pcMask; };
        switch (opHi)
        {
        case 0x00:
        {
            const uint32_t a = qaddr(c, s.vi[VIS(instr)] + IMM11(instr));
            std::memcpy(o.vf, c.mem + a, 16);
            o.vfReg = FT(instr);
            o.vfDest = dest;
            return;
        }
        case 0x01:
        {
            const uint32_t a = qaddr(c, s.vi[VIT(instr)] + IMM11(instr));
            uint32_t w[4];
            std::memcpy(w, s.vf[FS(instr)], 16);
            store(c, a, w, dest);
            return;
        }
        case 0x04:
        case 0x05:
        {
            const uint32_t a = qaddr(c, s.vi[VIS(instr)] + IMM11(instr));
            if (opHi == 0x04)
            {
                const int comp = (dest & 8) ? 0 : (dest & 4) ? 1 : (dest & 2) ? 2 : 3;
                uint32_t v;
                std::memcpy(&v, c.mem + a + comp * 4, 4);
                setVi(VIT(instr), static_cast<int16_t>(v & 0xFFFFu));
            }
            else
            {
                const uint32_t v = static_cast<uint16_t>(s.vi[VIT(instr)] & 0xFFFF);
                const uint32_t w[4] = {v, v, v, v};
                store(c, a, w, dest);
            }
            return;
        }
        case 0x08:
        case 0x09:
        {
            const int16_t imm = static_cast<int16_t>((instr & 0x7FFu) | ((instr >> 10) & 0x7800u));
            const int32_t base = s.vi[VIS(instr)];
            setVi(VIT(instr), static_cast<int16_t>(opHi == 0x08 ? base + imm : base - imm));
            return;
        }
        case 0x10: sync(c, c.cyc); setVi(1, (s.clip & 0xFFFFFFu) == (instr & 0xFFFFFFu) ? 1 : 0); return;
        case 0x11:
        {
            c.workingClip = instr & 0xFFFFFFu;
            forThisCycle(c, [](FlagEntry &e) { e.writesClip = false; });
            FlagEntry &e = pushFlag(c);
            e.clip = c.workingClip;
            e.writesClip = true;
            return;
        }
        case 0x12: sync(c, c.cyc); setVi(1, (s.clip & (instr & 0xFFFFFFu)) != 0u ? 1 : 0); return;
        case 0x13: sync(c, c.cyc); setVi(1, ((s.clip | (instr & 0xFFFFFFu)) == 0xFFFFFFu) ? 1 : 0); return;
        case 0x14:
        case 0x16:
        case 0x17:
        {
            sync(c, c.cyc);
            const uint16_t imm12 = static_cast<uint16_t>((((instr >> 21) & 1u) << 11) | (instr & 0x7FFu));
            const uint32_t st = s.status & 0xFFFu;
            setVi(VIT(instr), opHi == 0x14 ? (st == imm12 ? 1 : 0) : opHi == 0x16 ? static_cast<int32_t>(st & imm12) : static_cast<int32_t>(st | imm12));
            return;
        }
        case 0x15:
        {
            const uint16_t imm12 = static_cast<uint16_t>((((instr >> 21) & 1u) << 11) | (instr & 0x7FFu));
            forThisCycle(c, [](FlagEntry &e) { e.writesStatus = false; });
            FlagEntry &e = pushFlag(c);
            e.status = imm12 & 0xFC0u;
            e.writesSticky = true;
            return;
        }
        case 0x18:
        case 0x1A:
        case 0x1B:
        {
            sync(c, c.cyc);
            const uint32_t m = s.mac & 0xFFFFu, v = static_cast<uint16_t>(s.vi[VIS(instr)]);
            setVi(VIT(instr), opHi == 0x18 ? (m == v ? 1 : 0) : opHi == 0x1A ? static_cast<int32_t>(s.mac & v) : static_cast<int32_t>(s.mac | v));
            return;
        }
        case 0x1C: sync(c, c.cyc); setVi(VIT(instr), static_cast<int32_t>(s.clip & 0x0FFFu)); return;
        case 0x20: setBranch(c, bTarget()); return;
        case 0x21: setVi(VIT(instr), static_cast<int32_t>((s.pc + 16u) / 8u)); setBranch(c, bTarget()); return;
        case 0x24: setBranch(c, (static_cast<uint32_t>(static_cast<uint16_t>(branchVi(c, VIS(instr)))) * 8u) & pcMask); return;
        case 0x25:
        {
            const uint32_t t = (static_cast<uint32_t>(static_cast<uint16_t>(branchVi(c, VIS(instr)))) * 8u) & pcMask;
            setVi(VIT(instr), static_cast<int32_t>((s.pc + 16u) / 8u));
            setBranch(c, t);
            return;
        }
        case 0x28: if (static_cast<int16_t>(branchVi(c, VIS(instr))) == static_cast<int16_t>(branchVi(c, VIT(instr)))) setBranch(c, bTarget()); return;
        case 0x29: if (static_cast<int16_t>(branchVi(c, VIS(instr))) != static_cast<int16_t>(branchVi(c, VIT(instr)))) setBranch(c, bTarget()); return;
        case 0x2C: if (static_cast<int16_t>(branchVi(c, VIS(instr))) < 0) setBranch(c, bTarget()); return;
        case 0x2D: if (static_cast<int16_t>(branchVi(c, VIS(instr))) > 0) setBranch(c, bTarget()); return;
        case 0x2E: if (static_cast<int16_t>(branchVi(c, VIS(instr))) <= 0) setBranch(c, bTarget()); return;
        case 0x2F: if (static_cast<int16_t>(branchVi(c, VIS(instr))) >= 0) setBranch(c, bTarget()); return;
        case 0x40: break;
        default: c.stop = true; return;
        }

        const uint8_t funct = instr & 0x3Fu, vfT = FT(instr), vfS = FS(instr), viT = VIT(instr), viS = VIS(instr), viD = VID(instr);
        switch (funct)
        {
        case 0x30: setVi(viD, static_cast<int16_t>(s.vi[viS] + s.vi[viT])); return;
        case 0x31: setVi(viD, static_cast<int16_t>(s.vi[viS] - s.vi[viT])); return;
        case 0x32:
        {
            const int16_t imm5 = static_cast<int16_t>(static_cast<int32_t>(((instr >> 6) & 0x1Fu) << 27) >> 27);
            setVi(viT, static_cast<int16_t>(s.vi[viS] + imm5));
            return;
        }
        case 0x34: setVi(viD, s.vi[viS] & s.vi[viT]); return;
        case 0x35: setVi(viD, s.vi[viS] | s.vi[viT]); return;
        case 0x3C: case 0x3D: case 0x3E: case 0x3F: break;
        default: c.stop = true; return;
        }
        const uint8_t f2 = static_cast<uint8_t>((instr & 3u) | ((instr >> 4) & 0x7Cu));
        const uint32_t fsf = (instr >> 21) & 3u, ftf = (instr >> 23) & 3u;
        auto vfAll = [&](float v)
        { o.vf[0] = o.vf[1] = o.vf[2] = o.vf[3] = v; o.vfReg = vfT; o.vfDest = dest; };
        auto queueP = [&](float v, uint32_t lat)
        {
            sync(c, c.cyc);
            v = normRes(v);
            for (int k = 0; k < 2; ++k)
                if (!c.efuValid[k])
                {
                    c.efuValid[k] = true;
                    c.efuReady[k] = c.cyc + lat;
                    c.efuValue[k] = v;
                    c.efuResourceReady = c.cyc + (lat > 0u ? lat - 1u : 0u);
                    return;
                }
            c.stop = true;
        };
        auto queueQ = [&](float v, uint32_t lat, uint32_t di)
        {
            sync(c, c.cyc);
            c.fdivPending = true;
            c.fdivReady = c.cyc + lat;
            c.fdivValue = normRes(v);
            c.fdivDi = di & 0x30u;
        };
        switch (f2)
        {
        case 0x30: std::memcpy(o.vf, s.vf[vfS], 16); o.vfReg = vfT; o.vfDest = dest; return;
        case 0x31:
            o.vf[0] = s.vf[vfS][1]; o.vf[1] = s.vf[vfS][2]; o.vf[2] = s.vf[vfS][3]; o.vf[3] = s.vf[vfS][0];
            o.vfReg = vfT; o.vfDest = dest;
            return;
        case 0x34:
        case 0x36:
        {
            int32_t base = s.vi[viS];
            if (f2 == 0x36 && viS != 0)
                base = static_cast<int16_t>(base - 1);
            const uint32_t a = (static_cast<uint32_t>(static_cast<uint16_t>(base)) * 16u) & (c.memSize - 1u);
            std::memcpy(o.vf, c.mem + a, 16);
            o.vfReg = vfT;
            o.vfDest = dest;
            if (viS != 0)
                setVi(viS, f2 == 0x34 ? static_cast<int16_t>(base + 1) : base);
            return;
        }
        case 0x35:
        case 0x37:
        {
            int32_t base = s.vi[viT];
            if (f2 == 0x37 && viT != 0)
                base = static_cast<int16_t>(base - 1);
            const uint32_t a = (static_cast<uint32_t>(static_cast<uint16_t>(base)) * 16u) & (c.memSize - 1u);
            uint32_t w[4];
            std::memcpy(w, s.vf[vfS], 16);
            store(c, a, w, dest);
            if (viT != 0)
                setVi(viT, f2 == 0x35 ? static_cast<int16_t>(base + 1) : base);
            return;
        }
        case 0x38:
        {
            const float num = nop_(s.vf[vfS][fsf]), den = nop_(s.vf[vfT][ftf]);
            uint32_t di = 0;
            float r;
            if (den == 0.0f)
            {
                di = num == 0.0f ? 0x10u : 0x20u;
                r = std::signbit(num) != std::signbit(den) ? -std::numeric_limits<float>::max() : std::numeric_limits<float>::max();
            }
            else
                r = num / den;
            queueQ(normRes(r), 7u, di);
            return;
        }
        case 0x39:
        {
            const float v = nop_(s.vf[vfT][ftf]);
            queueQ(std::sqrt(std::fabs(v)), 7u, v < 0.0f ? 0x10u : 0u);
            return;
        }
        case 0x3A:
        {
            const float num = nop_(s.vf[vfS][fsf]), rad = nop_(s.vf[vfT][ftf]);
            const float den = std::sqrt(std::fabs(rad));
            uint32_t di = rad < 0.0f ? 0x10u : 0u;
            float r;
            if (den != 0.0f)
                r = num / den;
            else
            {
                di = num == 0.0f ? 0x10u : 0x20u;
                r = std::signbit(num) ? -std::numeric_limits<float>::max() : std::numeric_limits<float>::max();
            }
            queueQ(normRes(r), 13u, di);
            return;
        }
        case 0x3B: return;
        case 0x3C:
        {
            uint32_t v;
            std::memcpy(&v, &s.vf[vfS][fsf], 4);
            setVi(viT, static_cast<int16_t>(v & 0xFFFFu));
            return;
        }
        case 0x3D:
        {
            const int32_t v = static_cast<int16_t>(s.vi[viS] & 0xFFFF);
            float f;
            std::memcpy(&f, &v, 4);
            vfAll(f);
            return;
        }
        case 0x3E:
        {
            const uint32_t a = (static_cast<uint32_t>(static_cast<uint16_t>(s.vi[viS])) * 16u) & (c.memSize - 1u);
            const int comp = (dest & 8) ? 0 : (dest & 4) ? 1 : (dest & 2) ? 2 : 3;
            uint32_t v;
            std::memcpy(&v, c.mem + a + comp * 4, 4);
            setVi(viT, static_cast<int16_t>(v & 0xFFFFu));
            return;
        }
        case 0x3F:
        {
            const uint32_t a = (static_cast<uint32_t>(static_cast<uint16_t>(s.vi[viS])) * 16u) & (c.memSize - 1u);
            const uint32_t v = static_cast<uint16_t>(s.vi[viT] & 0xFFFF);
            const uint32_t w[4] = {v, v, v, v};
            store(c, a, w, dest);
            return;
        }
        case 0x40:
        {
            const uint32_t x = (s.r >> 4) & 1u, y = (s.r >> 22) & 1u;
            s.r = (((s.r << 1) ^ x ^ y) & 0x007FFFFFu) | 0x3F800000u;
            float f;
            std::memcpy(&f, &s.r, 4);
            vfAll(f);
            return;
        }
        case 0x41:
        {
            float f;
            std::memcpy(&f, &s.r, 4);
            vfAll(f);
            return;
        }
        case 0x42:
        case 0x43:
        {
            uint32_t b;
            std::memcpy(&b, &s.vf[vfS][fsf], 4);
            s.r = 0x3F800000u | ((f2 == 0x42 ? b : (s.r ^ b)) & 0x007FFFFFu);
            return;
        }
        case 0x64: sync(c, c.cyc); vfAll(s.p); return;
        case 0x68: setVi(viT, static_cast<int32_t>(s.top & 0x3FFu)); return;
        case 0x69: setVi(viT, static_cast<int32_t>(s.itop & 0x3FFu)); return;
        case 0x6C:
            c.kickActive = true;
            c.kickSrc = (static_cast<uint32_t>(static_cast<uint16_t>(s.vi[viS])) * 16u) % c.memSize;
            c.kickCopied = c.kickTotal = c.kickTagEnd = 0;
            c.kickTagEop = false;
            c.kickStart = c.cyc;
            return;
        case 0x70: case 0x71: case 0x72: case 0x73:
        {
            const float x = nop_(s.vf[vfS][0]), y = nop_(s.vf[vfS][1]), z = nop_(s.vf[vfS][2]);
            const float sum = x * x + y * y + z * z;
            if (f2 == 0x70) queueP(sum, 11u);
            else if (f2 == 0x71) queueP(sum != 0.0f ? 1.0f / sum : sum, 18u);
            else if (f2 == 0x72) queueP(std::sqrt(sum), 18u);
            else { const float len = std::sqrt(sum); queueP(len != 0.0f ? 1.0f / len : len, 24u); }
            return;
        }
        case 0x74:
        {
            const float x = nop_(s.vf[vfS][0]), y = nop_(s.vf[vfS][1]);
            queueP(x != 0.0f ? eatan_(y / x) : 0.0f, 54u);
            return;
        }
        case 0x75:
        {
            const float x = nop_(s.vf[vfS][0]), z = nop_(s.vf[vfS][2]);
            queueP(x != 0.0f ? eatan_(z / x) : 0.0f, 54u);
            return;
        }
        case 0x76:
        {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k)
                sum += nop_(s.vf[vfS][k]);
            queueP(sum, 12u);
            return;
        }
        case 0x77:
        {
            float r = nop_(s.vf[vfS][fsf]);
            if (r >= 0.0f)
            {
                r = std::sqrt(r);
                if (r != 0.0f)
                    r = 1.0f / r;
            }
            queueP(r, 18u);
            return;
        }
        case 0x78: { const float v = nop_(s.vf[vfS][fsf]); queueP(v >= 0.0f ? std::sqrt(v) : v, 12u); return; }
        case 0x79: queueP(esin_(nop_(s.vf[vfS][fsf])), 29u); return;
        case 0x7A: { const float v = nop_(s.vf[vfS][fsf]); queueP(v != 0.0f ? 1.0f / v : v, 12u); return; }
        case 0x7B: return;
        case 0x7C: queueP(eatan_(nop_(s.vf[vfS][fsf])), 54u); return;
        case 0x7D: queueP(eexp_(nop_(s.vf[vfS][fsf])), 44u); return;
        default: c.stop = true; return;
        }
    }

    // ---- decode cache (VU1 code memory, rebuilt pair by pair after an upload)
    struct Cache
    {
        const uint8_t *code = nullptr;
        uint64_t generation = ~0ull;
        Pair pairs[0x4000 / 8];
    };

    constexpr Pair decodeWords(uint32_t lower, uint32_t upper)
    {
        Pair p{};
        p.lower = lower;
        p.upper = upper;
        p.iBit = (p.upper >> 31) & 1u;
        p.eBit = (p.upper >> 30) & 1u;
        p.dBit = (p.upper >> 28) & 1u;
        p.tBit = (p.upper >> 27) & 1u;
        p.up = upperUsage(p.upper);
        if (!p.iBit)
            p.lo = lowerUsage(p.lower);
        const uint8_t uw = p.up.vfWriteReg;
        if (uw != 0u && (p.lo.readLanes(uw) != 0u || p.lo.vfWriteReg == uw))
        {
            p.shadowReg = uw;
            p.lowerWriteSuppressed = p.lo.vfWriteReg == uw;
        }
        const uint8_t op = p.upper & 0x3Fu;
        const uint8_t sp = static_cast<uint8_t>((p.upper & 3u) | ((p.upper >> 4) & 0x7Cu));
        auto qop = [](uint8_t k) { return k == 0x1Cu || k == 0x20u || k == 0x21u || k == 0x24u || k == 0x25u; };
        p.upperReadsQ = op >= 0x3Cu ? qop(sp) : qop(op);

        // FMAC arithmetic that the SIMD path does: add/sub/madd/msub/mul with a broadcast, Q, I or vector
        {
            uint8_t kind = op;
            bool toAcc = false, ok = true;
            if (op >= 0x3Cu)
            {
                toAcc = true;
                kind = sp;
                ok = sp <= 0x0Fu || (sp >= 0x18u && sp <= 0x1Cu) || sp == 0x1Eu || (sp >= 0x20u && sp <= 0x2Au) || sp == 0x2Cu || sp == 0x2Du;
            }
            else if (op > 0x2Fu)
                ok = false;
            int form = -1, src = 0;
            if (ok)
            {
                if (kind <= 0x0Fu) { form = kind >> 2; src = 0; }
                else if (kind >= 0x18u && kind <= 0x1Bu) { form = 4; src = 0; }
                else switch (kind)
                {
                case 0x1C: form = 4; src = 1; break;
                case 0x1E: form = 4; src = 2; break;
                case 0x20: form = 0; src = 1; break;
                case 0x21: form = 2; src = 1; break;
                case 0x22: form = 0; src = 2; break;
                case 0x23: form = 2; src = 2; break;
                case 0x24: form = 1; src = 1; break;
                case 0x25: form = 3; src = 1; break;
                case 0x26: form = 1; src = 2; break;
                case 0x27: form = 3; src = 2; break;
                case 0x28: form = 0; src = 3; break;
                case 0x29: form = 2; src = 3; break;
                case 0x2A: form = 4; src = 3; break;
                case 0x2C: form = 1; src = 3; break;
                case 0x2D: form = 3; src = 3; break;
                default: break; // MAX/MINI/OPMSUB/...: execUpper
                }
            }
            const bool nop = op >= 0x3Cu && (sp == 0x2Fu || sp == 0x30u);
            const bool minmax = op < 0x30u && ((op >= 0x10u && op <= 0x17u) || op == 0x1Du || op == 0x1Fu || op == 0x2Bu || op == 0x2Fu);
            if (nop)
                p.uSimd = 2;
            else if (minmax)
            {
                p.uSimd = 3;
                p.uForm = ((op >= 0x10u && op <= 0x13u) || op == 0x1Du || op == 0x2Bu) ? 1 : 0; // 1 = max
                p.uSrc = op <= 0x17u ? 0 : (op == 0x1Du || op == 0x1Fu) ? 2 : 3;
                p.uBc = op & 3u;
            }
            else if (form >= 0)
            {
                p.uSimd = 1;
                p.uForm = static_cast<uint8_t>(form);
                p.uSrc = static_cast<uint8_t>(src);
                p.uBc = kind & 3u;
                p.uToAcc = toAcc ? 1 : 0;
            }
        }

        // stall inputs
        auto addRead = [&](uint8_t idx)
        {
            for (uint32_t k = 0; k < p.nRead; ++k)
                if (p.readIdx[k] == idx)
                    return;
            if (p.nRead < sizeof(p.readIdx))
                p.readIdx[p.nRead++] = idx;
        };
        for (const Usage *u : {&p.up, &p.lo})
        {
            for (uint32_t k = 0; k < u->vfReadCount; ++k)
                for (uint32_t l = 0; l < 4; ++l)
                    if (u->vfRead[k].lanes & laneForComponent(l))
                        addRead(static_cast<uint8_t>(u->vfRead[k].reg * 4u + l));
            for (uint32_t r = 1; r < 16; ++r)
                if (u->viRead & (1u << r))
                    addRead(static_cast<uint8_t>(128u + r));
            for (uint32_t l = 0; l < 4; ++l)
                if (u->accRead & laneForComponent(l))
                    addRead(static_cast<uint8_t>(144u + l));
        }
        // result outputs, with their latencies
        auto addWrite = [&](uint8_t idx, uint8_t lat)
        {
            if (p.nWrite < sizeof(p.writeIdx))
            {
                p.writeIdx[p.nWrite] = idx;
                p.writeLat[p.nWrite++] = lat;
            }
        };
        if (p.lo.vfWriteReg != 0u && !p.lowerWriteSuppressed)
            for (uint32_t l = 0; l < 4; ++l)
                if (p.lo.vfWriteLanes & laneForComponent(l))
                    addWrite(static_cast<uint8_t>(p.lo.vfWriteReg * 4u + l), p.lo.latency);
        if (p.up.vfWriteReg != 0u)
            for (uint32_t l = 0; l < 4; ++l)
                if (p.up.vfWriteLanes & laneForComponent(l))
                    addWrite(static_cast<uint8_t>(p.up.vfWriteReg * 4u + l), p.up.latency);
        for (uint32_t r = 1; r < 16; ++r)
            if (p.lo.viWrite & (1u << r))
                addWrite(static_cast<uint8_t>(128u + r), p.lo.viLatency ? p.lo.viLatency : p.lo.latency);
        for (uint32_t l = 0; l < 4; ++l)
            if (p.up.accWrite & laneForComponent(l))
                addWrite(static_cast<uint8_t>(144u + l), 1u);
        return p;
    }

    StepFn lookupCompiled(uint32_t lower, uint32_t upper);

    // PS2X_VU1_LOG_PAIRS=1: the pairs that ran without a compiled step go to vu1_uncompiled_pairs.txt
    // ("lower upper" per line), for tools/recomp/vu1_pairs.py to add to ps2_vu1_compiled_pairs.inc
    inline void noteUncompiled(uint32_t lower, uint32_t upper)
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_VU1_LOG_PAIRS");
            return e && e[0] && e[0] != '0';
        }();
        if (!on)
            return;
        static std::mutex mutex;
        static std::unordered_map<uint64_t, bool> seen;
        std::lock_guard<std::mutex> lock(mutex);
        if (!seen.emplace((static_cast<uint64_t>(upper) << 32) | lower, true).second)
            return;
        if (FILE *f = std::fopen("vu1_uncompiled_pairs.txt", "a"))
        {
            std::fprintf(f, "%08x %08x\n", lower, upper);
            std::fclose(f);
        }
    }

    inline const Pair &decode(Cache &cache, const uint8_t *code, uint32_t pc)
    {
        Pair &p = cache.pairs[(pc & 0x3FFFu) / 8u];
        if (p.decoded)
            return p;
        uint32_t lower = 0, upper = 0;
        std::memcpy(&lower, code + pc, 4);
        std::memcpy(&upper, code + pc + 4, 4);
        p = decodeWords(lower, upper);
        p.fn = lookupCompiled(lower, upper);
        p.decoded = true;
        if (!p.fn)
            noteUncompiled(lower, upper);
        return p;
    }

    // sho patch 0131: the VU1 check (tools/recomp/vu1bench/vu1verify.cpp) sets this on its thread; null otherwise
    struct Vu1Probe
    {
        int mode = 0; // 0 as configured, 1 the interpreter, 2 the fast path without compiled blocks
        // a block boundary where no compiled block ran: key pc << 4 | reason (1 no block starts at this pc, 2 the
        // pipeline state there was never recorded, 3 no block for this pc and state or not valid for this code);
        // value: times, and the pairs then run the general way until the next boundary
        std::unordered_map<uint64_t, std::pair<uint64_t, uint64_t>> fallbacks;
        std::pair<uint64_t, uint64_t> *current = nullptr;
        std::vector<std::pair<uint32_t, int>> blocksRun; // (pc, state signature) of each compiled block entered
        uint32_t *pcHits = nullptr; // the interpreter: pairs run, per pc / 8 (2048 counters)
    };
    inline thread_local Vu1Probe *t_vu1Probe = nullptr;

    inline bool enabled()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_VU1_INTERPRETER");
            return !(e && e[0] && e[0] != '0');
        }();
        return on && !(t_vu1Probe && t_vu1Probe->mode == 1);
    }

    inline thread_local Cache t_cache;
    inline thread_local Ctx t_ctx;

    // Runs from st.pc to the end of the program (E bit). Returns the cycles taken.
    // where a step's Pair comes from: decoded at run time, or a compile-time constant (compiled pairs)
    struct DynPair
    {
    };
    template <uint32_t L, uint32_t U>
    struct ConstPair
    {
        static constexpr Pair p = decodeWords(L, U);
    };

    // ---- compiled blocks: the pieces ps2_vu1_blocks.inc is made of (sho patch 0048)
    // Status flags: nothing in these programs reads them, so a block keeps the last op's flags (cur, 0x10 = none
    // yet) and the sticky ones it adds (stk) and puts them in st.status when it ends (vu1Flush). The value the
    // program ends with is the same: only the order of status updates matters, and fdiv's D/I bits don't overlap.
    VU_INLINE void vu1Fold(uint32_t &cur, uint32_t &stk, uint32_t c4, uint32_t extra)
    {
        cur = c4;
        stk |= c4 | extra;
    }
    VU_INLINE void vu1Flush(VU1State &st, uint32_t &cur, uint32_t &stk)
    {
        if (cur != 0x10u)
            st.status = (st.status & 0xFF0u) | cur | (stk << 6);
        cur = 0x10u;
        stk = 0;
    }
    // a VF operand: registers this block knows hold VU-normal floats skip the clamp
    template <bool Clean>
    VU_INLINE __m128 vop(const float *f)
    {
        if constexpr (Clean)
            return _mm_loadu_ps(f);
        else
            return nopv(f);
    }
    template <bool Clean>
    VU_INLINE float sop(float f)
    {
        if constexpr (Clean)
            return f;
        else
            return nop_(f);
    }
    // the upper op: result lanes to res, MAC flags to mac (if wanted), clip to clip, status to cur/stk.
    // Same arithmetic as execUpperFast / execMinMax / execUpper. Clean: bit 0 fs, bit 1 ft, bit 2 ACC hold
    // VU-normal values in the lanes the op reads.
    template <uint32_t L, uint32_t U, bool NeedMac, unsigned Clean>
    VU_INLINE void gUp(Ctx &c, VU1State &s, __m128 &res, uint32_t &mac, uint32_t &clip, uint32_t &cur, uint32_t &stk)
    {
        constexpr const Pair &p = ConstPair<L, U>::p;
        if constexpr (p.upperReadsQ)
            sync(c, c.cyc);
        if constexpr (p.uSimd == 1)
        {
            constexpr uint8_t dest = DEST(U), fs = FS(U), ft = FT(U);
            constexpr int lanes = kRev4[dest];
            const __m128 a = vop<(Clean & 1u) != 0>(s.vf[fs]);
            __m128 b;
            if constexpr (p.uSrc == 0) b = _mm_set1_ps(sop<(Clean & 2u) != 0>(s.vf[ft][p.uBc]));
            else if constexpr (p.uSrc == 1) b = _mm_set1_ps(nop_(s.q));
            else if constexpr (p.uSrc == 2) b = _mm_set1_ps(nop_(s.i));
            else b = vop<(Clean & 2u) != 0>(s.vf[ft]);
            __m128 r, prod = _mm_setzero_ps();
            constexpr bool productSum = p.uForm == 2 || p.uForm == 3;
            if constexpr (p.uForm == 0) r = _mm_add_ps(a, b);
            else if constexpr (p.uForm == 1) r = _mm_sub_ps(a, b);
            else if constexpr (p.uForm == 2) { prod = _mm_mul_ps(a, b); r = _mm_add_ps(vop<(Clean & 4u) != 0>(s.acc), prod); }
            else if constexpr (p.uForm == 3) { prod = _mm_mul_ps(a, b); r = _mm_sub_ps(vop<(Clean & 4u) != 0>(s.acc), prod); }
            else r = _mm_mul_ps(a, b);
            const int rPlain = plainLanes(r);
            const __m128i absMask = _mm_set1_epi32(0x7FFFFFFF);
            const int rZero = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_castps_si128(r), absMask), _mm_setzero_si128())));
            int factorZero = 0;
            if constexpr (p.uForm >= 2)
                factorZero = _mm_movemask_ps(_mm_castsi128_ps(_mm_or_si128(
                    _mm_cmpeq_epi32(_mm_and_si128(_mm_castps_si128(a), absMask), _mm_setzero_si128()),
                    _mm_cmpeq_epi32(_mm_and_si128(_mm_castps_si128(b), absMask), _mm_setzero_si128()))));
            int good;
            if constexpr (p.uForm <= 1)
                good = rPlain | rZero;
            else if constexpr (p.uForm == 4)
                good = rPlain | (rZero & factorZero);
            else
                good = (rPlain & plainLanes(prod)) | (factorZero & (rPlain | rZero));
            if ((good & lanes) != lanes) [[unlikely]]
            {
                UpperOut t;
                FlagEntry f{};
                execUpperSlow(c, U, t, &f);
                res = _mm_loadu_ps(t.res);
                if (f.writesStatus)
                    vu1Fold(cur, stk, f.status & 0xFu, f.extraSticky);
                if constexpr (NeedMac)
                    mac = f.mac;
                return;
            }
            res = r;
            if constexpr (dest != 0u)
            {
                const int neg = _mm_movemask_ps(r) & lanes;
                const int zero = rZero & lanes;
                uint32_t extra = 0;
                if constexpr (productSum)
                {
                    const int pneg = _mm_movemask_ps(prod) & lanes;
                    extra = (pneg ? 0x2u : 0u) | ((factorZero & lanes) ? 0x1u : 0u);
                }
                vu1Fold(cur, stk, (zero ? 0x1u : 0u) | (neg ? 0x2u : 0u), extra);
                if constexpr (NeedMac)
                    mac = static_cast<uint32_t>(kRev4[zero]) | (static_cast<uint32_t>(kRev4[neg]) << 4);
            }
        }
        else if constexpr (p.uSimd == 3)
        {
            const __m128 a = vop<(Clean & 1u) != 0>(s.vf[FS(U)]);
            __m128 b;
            if constexpr (p.uSrc == 0) b = _mm_set1_ps(sop<(Clean & 2u) != 0>(s.vf[FT(U)][p.uBc]));
            else if constexpr (p.uSrc == 2) b = _mm_set1_ps(nop_(s.i));
            else b = vop<(Clean & 2u) != 0>(s.vf[FT(U)]);
            if constexpr (p.uForm != 0)
                res = _mm_max_ps(a, b);
            else
                res = _mm_min_ps(a, b);
        }
        else if constexpr (p.uSimd == 2)
        {
            res = _mm_setzero_ps();
        }
        else
        {
            UpperOut t;
            FlagEntry f{};
            execUpper(c, U, t, &f);
            res = _mm_loadu_ps(t.res);
            if (f.writesStatus)
                vu1Fold(cur, stk, f.status & 0xFu, f.extraSticky);
            if constexpr (NeedMac)
                mac = f.mac;
            clip = f.clip;
        }
        (void)mac;
        (void)clip;
    }
    // the pair's results, as step() writes them: the upper result's place is fixed by the instruction
    template <uint32_t L, uint32_t U>
    VU_INLINE void gWb(VU1State &st, __m128 res, const LowerOut &lw)
    {
        constexpr const Pair &p = ConstPair<L, U>::p;
        if constexpr (p.up.vfWriteReg != 0u)
        {
            constexpr int m = kRev4[p.up.vfWriteLanes];
            if constexpr (m == 0xF)
                _mm_storeu_ps(st.vf[p.up.vfWriteReg], res);
            else
                _mm_storeu_ps(st.vf[p.up.vfWriteReg], _mm_blend_ps(_mm_loadu_ps(st.vf[p.up.vfWriteReg]), res, m));
        }
        if constexpr (p.up.accWrite != 0u)
        {
            constexpr int m = kRev4[p.up.accWrite];
            if constexpr (m == 0xF)
                _mm_storeu_ps(st.acc, res);
            else
                _mm_storeu_ps(st.acc, _mm_blend_ps(_mm_loadu_ps(st.acc), res, m));
        }
        if (lw.vfReg != 0u && !(p.lowerWriteSuppressed && lw.vfReg == p.shadowReg))
        {
            float *d = st.vf[lw.vfReg];
            if (lw.vfDest & 8u) d[0] = lw.vf[0];
            if (lw.vfDest & 4u) d[1] = lw.vf[1];
            if (lw.vfDest & 2u) d[2] = lw.vf[2];
            if (lw.vfDest & 1u) d[3] = lw.vf[3];
        }
        if (lw.viReg > 0)
            st.vi[lw.viReg] = static_cast<int16_t>(lw.viValue);
    }
    template <uint32_t L>
    VU_INLINE void gLoi(VU1State &st)
    {
        float imm;
        const uint32_t bits = L;
        std::memcpy(&imm, &bits, 4);
        st.i = nop_(imm);
    }
    template <uint32_t L>
    VU_INLINE void gLower(Ctx &c, VU1State &, LowerOut &lw)
    {
        execLower(c, L, lw);
    }
    // MAC/clip flag reads; st.mac/st.clip already hold what the read sees
    template <uint32_t L>
    VU_INLINE void gFlagRead(VU1State &st, LowerOut &lw)
    {
        constexpr uint8_t opHi = (L >> 25) & 0x7Fu;
        constexpr uint32_t imm24 = L & 0xFFFFFFu;
        int reg = 0;
        int32_t v = 0;
        if constexpr (opHi == 0x10u) { reg = 1; v = (st.clip & 0xFFFFFFu) == imm24 ? 1 : 0; }
        else if constexpr (opHi == 0x12u) { reg = 1; v = (st.clip & imm24) != 0u ? 1 : 0; }
        else if constexpr (opHi == 0x13u) { reg = 1; v = ((st.clip | imm24) == 0xFFFFFFu) ? 1 : 0; }
        else if constexpr (opHi == 0x1Cu) { reg = VIT(L); v = static_cast<int32_t>(st.clip & 0x0FFFu); }
        else
        {
            const uint32_t m = st.mac & 0xFFFFu, x = static_cast<uint16_t>(st.vi[VIS(L)]);
            reg = VIT(L);
            if constexpr (opHi == 0x18u) v = m == x ? 1 : 0;
            else if constexpr (opHi == 0x1Au) v = static_cast<int32_t>(st.mac & x);
            else v = static_cast<int32_t>(st.mac | x);
        }
        if (reg != 0)
        {
            lw.viReg = reg;
            lw.viValue = v;
        }
    }
    VU_INLINE void vu1FoldStatus(VU1State &st, const FlagEntry &e)
    {
        // nothing in these programs reads the status flags, so an entry's status goes in at once (the order of
        // status updates is all that matters for the value the program ends with)
        if (e.writesStatus)
        {
            const uint32_t cur = e.status & 0xFu;
            st.status = (st.status & 0xFF0u) | cur | ((cur | e.extraSticky) << 6);
        }
    }
    // the executor's state for a block start (or the cycle before an XGKICK), from the compiled code's
    inline void vu1MatBegin(Ctx &c, uint64_t cyc)
    {
        c.cyc = cyc;
        for (uint64_t &r : c.ready)
            if (r > cyc)
                r = cyc;
    }
    inline void vu1MatFlag(FlagEntry &e, uint64_t ready, uint32_t mac, bool wm, uint32_t clip, bool wc)
    {
        e = FlagEntry{};
        e.ready = ready;
        e.issue = ready - 4u;
        e.mac = mac;
        e.writesMac = wm;
        e.clip = clip;
        e.writesClip = wc;
    }
    // the executor's queued flags -> the compiled code's (status goes in at once, see vu1FoldStatus)
    inline void vu1LoadFlags(Ctx &c, VU1State &st, uint32_t *fm, uint32_t *fc)
    {
        uint32_t n = 0;
        for (uint32_t k = 0; k < c.flagCount; ++k)
        {
            const FlagEntry &e = c.flags[(c.flagHead + k) & 63u];
            vu1FoldStatus(st, e);
            if (e.writesSticky)
                st.status = (st.status & 0x03Fu) | (e.status & 0xFC0u);
            if (e.writesMac || e.writesClip)
            {
                if (n < 8u)
                {
                    fm[n] = e.mac;
                    fc[n] = e.clip;
                }
                ++n;
            }
        }
        c.flagHead = c.flagCount = 0;
    }
    inline int vu1PickBlock(const bool *valid, std::initializer_list<int> blocks)
    {
        for (int b : blocks)
            if (valid[b])
                return b;
        return -1;
    }

}
