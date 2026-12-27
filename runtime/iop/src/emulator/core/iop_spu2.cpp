#include "iop_spu2.h"
#include "ps2x_iop_debug.h" // port 6404: debug / test switches need debug\sho_debug.dll

#include "ps2x/iop/iop_audio.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <unordered_map>
#include <chrono>

// sho-decomp-clean port 3100: each stereo sample the SPU2 puts out also goes here when set (reference replays,
// core ps2x_replay.cpp)
void (*g_ps2xSpu2Tap)(int16_t left, int16_t right) = nullptr;
// sho-origins-native port 6404: true when sho.exe loaded its debug tools (debug\sho_debug.dll, ps2x_iop_debug.h)
bool g_ps2xIopDebugTools = false;

namespace ps2x::iop::detail
{
    namespace
    {
        constexpr uint32_t kAddrMask = Spu2::kRamHalfwords - 1u;

        int32_t clamp16(int32_t v)
        {
            return v < -0x8000 ? -0x8000 : (v > 0x7FFF ? 0x7FFF : v);
        }

        bool envOn(const char *name, bool fallback)
        {
            const char *v = std::getenv(name);
            return v ? std::atoi(v) != 0 : fallback;
        }

        // ---- output ring (single producer: the IOP thread; single consumer: the host audio thread)
        constexpr size_t kRingFrames = 1u << 15; // ~0.68 s
        std::array<uint32_t, kRingFrames> g_ring{};
        const bool g_ringCounted5703 = (ps2xMemAdd5900(PS2X_MEM_AUDIO, static_cast<int64_t>(sizeof(g_ring))), true); // port 5703
        std::atomic<uint64_t> g_ringWrite{0};
        std::atomic<uint64_t> g_ringRead{0};

        // sho patch 0148: voice use, for the [perf] sound line (most voices sounding at once, key-ons, and key-ons
        // that cut off a voice still sounding: a sign of the game running out of voices)
        std::atomic<uint32_t> g_voicePeak{0};
        std::atomic<uint32_t> g_keyOns{0};
        std::atomic<uint32_t> g_cutOffs{0};

        // sho patch 5201: the real chip's interpolation between the 4 latest samples of a voice: a fixed 4-tap Gaussian
        // table (the PS1 SPU's, which the SPU2 kept), 256 steps between two samples. PCSX2 uses the same table by default.
        constexpr int16_t kGauss5201[256][4] = {
#include "iop_spu2_gauss.inc"
        };
        bool gauss5201()
        {
            static const bool s_on = []
            {
                const char *e = std::getenv("PS2X_5201_OFF");
                const bool on = !(e && e[0] == '1');
                std::fprintf(stderr, "[SPU2] port 5201: voices %s (PS2X_5201_OFF=1: Catmull-Rom, as before)\n",
                             on ? "smoothed with the PS2's Gaussian table" : "smoothed with Catmull-Rom (port 5201 off)");
                return on;
            }();
            return s_on;
        }

        // sho patch 5202: the reverb as the PS2 runs it (PCSX2's model, after no$psx): left on even samples, right on odd
        // ones (each at 24 kHz), its input taken down from 48 kHz and its output back up through the same 39-tap
        // half-band filter, and always running: ATTR's effect bit only lets it write its buffer. Before, pairs were
        // averaged both ways (a cruder filter: a harsher, more metallic echo). PS2X_5202_OFF=1: as before.
        constexpr int16_t kRvFilter5202[39] = {-1, 0, 2, 0, -10, 0, 35, 0, -103, 0, 266, 0, -616, 0, 1332, 0, -2960, 0, 10246,
                                               16384, 10246, 0, -2960, 0, 1332, 0, -616, 0, 266, 0, -103, 0, 35, 0, -10, 0, 2, 0, -1};
        bool reverbPs2_5202()
        {
            static const bool s_on = []
            {
                const char *e = std::getenv("PS2X_5202_OFF");
                const bool on = !(e && e[0] == '1');
                std::fprintf(stderr, "[SPU2] port 5202: reverb %s (PS2X_5202_OFF=1: as before)\n",
                             on ? "as the PS2 (39-tap filters, left/right on alternate samples)" : "averaged in pairs (port 5202 off)");
                return on;
            }();
            return s_on;
        }

        // ADPCM prediction filters
        constexpr int32_t kF0[5] = {0, 60, 115, 98, 122};
        constexpr int32_t kF1[5] = {0, 0, -52, -55, -60};

        // envelope/volume step for a 7-bit rate (bits 2..6 shift, 0..1 step), psx-spx's formula
        void rateStep(int rate, bool decrease, bool exponential, int32_t level, int32_t &cycles, int32_t &step)
        {
            const int shift = rate >> 2;
            const int s = rate & 3;
            cycles = 1 << std::max(0, shift - 11);
            step = decrease ? (-8 + s) : (7 - s);
            step <<= std::max(0, 11 - shift);
            if (exponential && !decrease && level > 0x6000)
                cycles *= 4;
            if (exponential && decrease)
                step = (step * level) >> 15;
        }
    }

    void spu2PushAudio(int16_t left, int16_t right)
    {
        if (g_ps2xSpu2Tap)
            g_ps2xSpu2Tap(left, right); // sho-decomp-clean port 3100: reference replays keep the sound
        // when the reader falls a whole ring behind, readAudio() skips ahead to the newest samples
        const uint64_t w = g_ringWrite.load(std::memory_order_relaxed);
        g_ring[w & (kRingFrames - 1u)] = static_cast<uint16_t>(left) | (static_cast<uint32_t>(static_cast<uint16_t>(right)) << 16);
        g_ringWrite.store(w + 1u, std::memory_order_release);
    }

    // sho patch 5205: envelopes and volume sweeps stepped as the real PS2 (checked against SH0SPU v2's real-PS2 reads
    // E01-E10 / V01-V05; PCSX2's model, which those reads follow): a counter that adds 0x8000 >> (shift - 11) each sample
    // and steps at 0x8000, the step applied before the phase's target is checked (so decay always takes at least one
    // step: an instant attack with sustain level F lands at 0x3FFF, as on the PS2, not 0x7FFF), a voice in sustain stops
    // when it reaches 0, and writing a volume register doesn't restart its sweep counter. PS2X_5205_OFF=1: as before.
    namespace
    {
        bool ps2Envelope5205()
        {
            static const bool s_on = []
            {
                const char *e = std::getenv("PS2X_5205_OFF");
                const bool on = !(e && e[0] == '1');
                std::fprintf(stderr, "[SPU2] port 5205: envelopes and volume sweeps %s (PS2X_5205_OFF=1: as before)\n",
                             on ? "stepped as the real PS2" : "stepped the old way (port 5205 off)");
                return on;
            }();
            return s_on;
        }

        // one sample of a PS2 envelope/sweep counter: true when the level steps; inc = the step to add
        bool ps2Rate5205(int shift, int stepBits, bool decr, bool exp, int32_t value, int32_t &counter, int32_t &inc)
        {
            uint32_t counterInc = 0x8000u >> std::max(0, shift - 11);
            int32_t levelInc = stepBits << std::max(0, 11 - shift);
            if (exp)
            {
                if (!decr && value > 0x6000)
                    counterInc >>= 2;
                if (decr)
                    levelInc = static_cast<int16_t>((levelInc * value) >> 15);
            }
            counterInc = std::max<uint32_t>(1u, counterInc);
            counter += static_cast<int32_t>(counterInc);
            inc = levelInc;
            if (counter < 0x8000)
                return false;
            counter = 0;
            return true;
        }
    }

    // ---- volumes (fixed or sweeping)

namespace
{
    // port 7214 (log only): voices that sound for a long time ("the pickup sound drags on", laptop 12-06): when a
    // voice has sounded 3 s since its key-on, one line with where it plays from, its pitch, envelope and how often
    // it looped (end block with repeat). Once per start address, 80 lines at most. PS2X_7214_OFF=1: no lines.
    uint64_t g_keyOnAt7214[2][24] = {};
    uint32_t g_loops7214[2][24] = {};
    uint64_t g_nextCheck7214 = 0;
    int g_lines7214 = 0;
    std::unordered_map<uint32_t, int> g_seen7214;
    bool long7214On()
    {
        static const bool on = [] { const char *e = std::getenv("PS2X_7214_OFF"); return !(e && *e && *e != '0'); }();
        return on;
    }
}

    void Spu2::Volume::set(uint16_t r)
    {
        reg = r;
        if ((r & 0x8000u) == 0u)
            value = static_cast<int16_t>(static_cast<uint16_t>(r << 1));
        if (!ps2Envelope5205())
            counter = 0;
    }

    void Spu2::Volume::tick()
    {
        if ((reg & 0x8000u) == 0u)
            return;
        const bool exponential = (reg & 0x4000u) != 0u;
        const bool decrease = (reg & 0x2000u) != 0u;
        const bool negative = (reg & 0x1000u) != 0u;
        if (ps2Envelope5205())
        {
            // port 5205: PCSX2's V_VolumeSlide::Update
            const int stepIdx = reg & 3, shift = (reg >> 2) & 0x1F;
            int32_t stepSize = 7 - stepIdx;
            if (decrease)
                stepSize = ~stepSize;
            uint32_t counterInc = 0x8000u >> std::max(0, shift - 11);
            int32_t levelInc = stepSize << std::max(0, 11 - shift);
            if (exponential)
            {
                if (!decrease && value > 0x6000)
                    counterInc >>= 2;
                if (decrease)
                    levelInc = static_cast<int16_t>((levelInc * value) >> 15);
            }
            if (stepIdx != 3 && shift != 0x1F)
                counterInc = std::max<uint32_t>(1u, counterInc);
            counter += static_cast<int32_t>(counterInc);
            if (!(exponential && decrease))
                levelInc = negative ? -levelInc : levelInc;
            if (counter >= 0x8000)
            {
                counter = 0;
                if (!decrease)
                    value = std::clamp<int32_t>(value + levelInc, -0x8000, 0x7FFF);
                else
                {
                    int32_t low = negative ? -0x8000 : 0, high = negative ? 0 : 0x7FFF;
                    if (exponential)
                    {
                        low = 0;
                        high = 0x7FFF;
                    }
                    value = std::clamp<int32_t>(value + levelInc, low, high);
                }
            }
            return;
        }
        int32_t level = value < 0 ? -value : value;
        if (--counter > 0)
            return;
        int32_t cycles, step;
        rateStep(reg & 0x7F, decrease, exponential, level, cycles, step);
        counter = cycles;
        level = std::clamp(level + step, 0, 0x7FFF);
        value = negative ? -level : level;
    }

    // ---- setup

    Spu2::Spu2()
        : m_ram(kRamHalfwords)
    {
        reset();
        // port 5703: AUDIO IN THE RAM COUNTER. 12-02 (thread "Cut audio memory use"): measure RAM by kind first.
        // The sound chip's 2 MB sound RAM and its state, and the 128 KB ring the sound card reads, show under "audio"
        // in the RAM counter (5900; the movie player's own buffers are counted by 5700, the PSP file cache by 5701).
        // Counting only; nothing about the sound changes.
        m_mem5703.set(static_cast<int64_t>(sizeof(Spu2) + m_ram.capacity() * sizeof(uint16_t)));
    }

    void Spu2::reset()
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        std::fill(m_ram.begin(), m_ram.end(), uint16_t{0});
        for (int i = 0; i < 2; ++i)
        {
            // the state the PS2 hands the game (PCSX2's measured defaults): every voice routed to the dry and
            // wet mixes, core 0 mixing its voices and input, core 1 also taking core 0's output, inputs at full
            Core &c = m_core[i];
            c = Core{};
            c.vmixl = c.vmixr = c.vmixel = c.vmixer = 0xFFFFFFu;
            c.mmix = i ? 0xFFCu : 0xFF0u;
            c.avolL = c.avolR = c.bvolL = c.bvolR = 0x7FFF;
        }
        std::memset(m_regs, 0, sizeof(m_regs));
        m_irqInfo = 0;
        m_lastCycle = m_clock ? *m_clock : 0u;
        m_samples = 0;
        m_outPos = 0;
        m_irqPending.store(false);
        m_reverbOn = envOn("PS2X_SPU2_REVERB", true);
        m_outputOn = envOn("PS2X_SPU2_OUTPUT", true);
    }

    void Spu2::bind(const uint64_t *clock, uint64_t *changeGeneration)
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206);
        m_clock = clock;
        m_changeGen = changeGeneration;
        spu2Active5206(clock ? this : nullptr); // port 5206
        if (clock)
            spu2Chip9500(this); // port 9500
    }

    uint32_t Spu2::irqEnabledMask() const noexcept
    {
        return ((m_core[0].attr & 0x40u) ? 1u : 0u) | ((m_core[1].attr & 0x40u) ? 2u : 0u);
    }

    uint64_t Spu2::cyclesToNextEvent() const noexcept
    {
        // samples are made in batches when the IOP's time advances; with an IRQ armed, stay within ~1 ms of it
        return irqEnabledMask() ? 48u * kCyclesPerSample : 1024u * kCyclesPerSample;
    }

    bool Spu2::forceIrq(int core)
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        if (!(m_core[core].attr & 0x40u))
            return false;
        m_irqInfo |= static_cast<uint16_t>(4u << core);
        m_irqPending.store(true);
        changed();
        return true;
    }

    // ---- sound RAM and the IRQ

    void Spu2::checkIrq(uint32_t address)
    {
        for (int c = 0; c < 2; ++c)
        {
            if ((m_core[c].attr & 0x40u) && m_core[c].irqa == (address & kAddrMask) && !(m_irqInfo & (4u << c)))
            {
                m_irqInfo |= static_cast<uint16_t>(4u << c);
                m_irqPending.store(true);
                changed();
            }
        }
    }

    void Spu2::checkIrqRange(uint32_t address, uint32_t count)
    {
        if (!irqEnabledMask())
            return;
        for (int c = 0; c < 2; ++c)
        {
            if (!(m_core[c].attr & 0x40u) || (m_irqInfo & (4u << c)))
                continue;
            const uint32_t d = (m_core[c].irqa - address) & kAddrMask;
            if (d < count)
            {
                m_irqInfo |= static_cast<uint16_t>(4u << c);
                m_irqPending.store(true);
                changed();
            }
        }
    }

    void Spu2::writeRam(uint32_t address, uint16_t value)
    {
        m_ram[address & kAddrMask] = value;
    }

    // ---- registers

    uint16_t Spu2::read16(uint32_t offset)
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        const uint16_t v = readReg(offset);
        static const long s_log = [] { const char *e = ps2xIopDebugEnv("PS2X_SPU2_LOGREADS"); return e ? std::atol(e) : 0L; }();
        static long s_logged = 0;
        if (s_logged < s_log)
        {
            ++s_logged;
            std::fprintf(stderr, "[SPU2] %llu: read %03X -> %04X\n", static_cast<unsigned long long>(m_samples), offset & 0x7FEu, v);
        }
        return v;
    }

    uint16_t Spu2::readReg(uint32_t offset)
    {
        advance();
        offset &= 0x7FEu;
        if (offset >= 0x760u)
        {
            if (offset == 0x7C2u)
                return m_irqInfo;
            if (offset < 0x7B0u)
            {
                const int c = offset >= 0x788u ? 1 : 0;
                const uint32_t r = offset - (c ? 0x788u : 0x760u);
                if (r == 0x10u)
                    return static_cast<uint16_t>(m_core[c].mvolL.value);
                if (r == 0x12u)
                    return static_cast<uint16_t>(m_core[c].mvolR.value);
            }
            return m_regs[offset >> 1];
        }
        const int c = offset >= 0x400u ? 1 : 0;
        Core &core = m_core[c];
        const uint32_t o = offset & 0x3FEu;
        if (o < 0x180u)
        {
            const Voice &voice = core.voices[o >> 4];
            switch (o & 0xFu)
            {
            case 0xA: return static_cast<uint16_t>(voice.env.level);
            case 0xC: return static_cast<uint16_t>(voice.volL.value);
            case 0xE: return static_cast<uint16_t>(voice.volR.value);
            default: return m_regs[offset >> 1];
            }
        }
        if (o >= 0x1C0u && o < 0x1C0u + 24u * 0xCu)
        {
            const Voice &voice = core.voices[(o - 0x1C0u) / 0xCu];
            switch ((o - 0x1C0u) % 0xCu)
            {
            case 0x8: return static_cast<uint16_t>((voice.nax >> 16) & kAddrHiMask); // sho patch 0152
            case 0xA: return static_cast<uint16_t>(voice.nax & 0xFFFFu);
            default: return m_regs[offset >> 1];
            }
        }
        switch (o)
        {
        case 0x198: return core.mmix;
        case 0x19A: return core.attr;
        case 0x1A8: return static_cast<uint16_t>((core.tsa >> 16) & kAddrHiMask); // sho patch 0152
        case 0x1AA: return static_cast<uint16_t>(core.tsa & 0xFFFFu);
        case 0x1AC: {
            const uint16_t v = m_ram[core.tsa];
            core.tsa = (core.tsa + 1u) & kAddrMask;
            return v;
        }
        case 0x1B0: return core.admas;
        case 0x340: return static_cast<uint16_t>(core.endx & 0xFFFFu);
        case 0x342: return static_cast<uint16_t>(core.endx >> 16);
        case 0x344:
            // bit 7: ready for DMA (a transfer mode is set in ATTR and no transfer is running). LIBSD waits for
            // it to be clear at init and set before (re)starting a transfer.
            return static_cast<uint16_t>((core.attr & 0x30u) && (!m_clock || *m_clock >= core.dmaEnd) ? 0x80u : 0u);
        default: return m_regs[offset >> 1];
        }
    }

    void Spu2::write16(uint32_t offset, uint16_t value)
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        advance();
        static const long s_log = [] { const char *e = ps2xIopDebugEnv("PS2X_SPU2_LOG"); return e ? std::atol(e) : 0L; }();
        static long s_logged = 0;
        if (s_logged < s_log)
        {
            ++s_logged;
            std::fprintf(stderr, "[SPU2] %llu: %03X = %04X\n", static_cast<unsigned long long>(m_samples), offset, value);
        }
        offset &= 0x7FEu;
        m_regs[offset >> 1] = value;
        if (offset >= 0x760u)
        {
            if (offset < 0x7B0u)
            {
                const int c = offset >= 0x788u ? 1 : 0;
                Core &core = m_core[c];
                const uint32_t r = offset - (c ? 0x788u : 0x760u);
                const int16_t s = static_cast<int16_t>(value);
                switch (r)
                {
                case 0x0: core.mvolL.set(value); break;
                case 0x2: core.mvolR.set(value); break;
                case 0x4: core.evolL = s; break;
                case 0x6: core.evolR = s; break;
                case 0x8: core.avolL = s; break;
                case 0xA: core.avolR = s; break;
                case 0xC: core.bvolL = s; break;
                case 0xE: core.bvolR = s; break;
                default:
                    if (r >= 0x14u && r <= 0x26u)
                        core.rvCoef[(r - 0x14u) / 2u] = s;
                    break;
                }
            }
            return;
        }
        const int c = offset >= 0x400u ? 1 : 0;
        Core &core = m_core[c];
        const uint32_t o = offset & 0x3FEu;
        // sho patch 0152: 6 high address bits (8 MB of sound RAM)
        auto hi = [](uint32_t &a, uint16_t v) { a = (a & 0xFFFFu) | (static_cast<uint32_t>(v & kAddrHiMask) << 16); };
        auto lo = [](uint32_t &a, uint16_t v) { a = (a & (kAddrHiMask << 16)) | v; };
        auto maskLo = [](uint32_t &m, uint16_t v) { m = (m & 0xFF0000u) | v; };
        auto maskHi = [](uint32_t &m, uint16_t v) { m = (m & 0xFFFFu) | (static_cast<uint32_t>(v & 0xFFu) << 16); };
        if (o < 0x180u)
        {
            Voice &voice = core.voices[o >> 4];
            switch (o & 0xFu)
            {
            case 0x0: voice.volL.set(value); break;
            case 0x2: voice.volR.set(value); break;
            case 0x4: voice.pitch = value; break;
            case 0x6: voice.adsr1 = value; break;
            case 0x8: voice.adsr2 = value; break;
            case 0xA: voice.env.level = value & 0x7FFF; break;
            default: break;
            }
            return;
        }
        if (o >= 0x1C0u && o < 0x1C0u + 24u * 0xCu)
        {
            Voice &voice = core.voices[(o - 0x1C0u) / 0xCu];
            switch ((o - 0x1C0u) % 0xCu)
            {
            case 0x0: hi(voice.ssa, value); break;
            case 0x2: lo(voice.ssa, value); break;
            case 0x4: hi(voice.lsax, value); voice.lsaxWritten = true; break;
            case 0x6: lo(voice.lsax, value); voice.lsaxWritten = true; break;
            case 0x8: hi(voice.nax, value); break;
            case 0xA: lo(voice.nax, value); break;
            default: break;
            }
            return;
        }
        if (o >= 0x2E4u && o <= 0x33Au)
        {
            uint32_t &a = core.rvAddr[(o - 0x2E4u) / 4u];
            if (o & 2u)
                lo(a, value);
            else
                hi(a, value);
            return;
        }
        switch (o)
        {
        case 0x180: maskLo(core.pmon, value); break;
        case 0x182: maskHi(core.pmon, value); break;
        case 0x184: maskLo(core.non, value); break;
        case 0x186: maskHi(core.non, value); break;
        case 0x188: maskLo(core.vmixl, value); break;
        case 0x18A: maskHi(core.vmixl, value); break;
        case 0x18C: maskLo(core.vmixel, value); break;
        case 0x18E: maskHi(core.vmixel, value); break;
        case 0x190: maskLo(core.vmixr, value); break;
        case 0x192: maskHi(core.vmixr, value); break;
        case 0x194: maskLo(core.vmixer, value); break;
        case 0x196: maskHi(core.vmixer, value); break;
        case 0x198: core.mmix = value; break;
        case 0x19A:
            core.attr = value;
            if (!(value & 0x40u))
                m_irqInfo &= static_cast<uint16_t>(~(4u << c)); // acknowledging = disabling the IRQ
            changed();
            break;
        case 0x19C: hi(core.irqa, value); break;
        case 0x19E: lo(core.irqa, value); break;
        case 0x1A0:
        case 0x1A2:
            for (int b = 0; b < 16; ++b)
                if (value & (1u << b))
                    keyOn(c, b + (o == 0x1A2 ? 16 : 0));
            break;
        case 0x1A4:
        case 0x1A6:
            for (int b = 0; b < 16; ++b)
                if (value & (1u << b))
                    keyOff(c, b + (o == 0x1A6 ? 16 : 0));
            break;
        case 0x1A8: hi(core.tsa, value); break;
        case 0x1AA: lo(core.tsa, value); break;
        case 0x1AC:
            checkIrq(core.tsa);
            writeRam(core.tsa, value);
            core.tsa = (core.tsa + 1u) & kAddrMask;
            break;
        case 0x1B0:
        {
            static int s_lines4821 = 0; // port 4821 (log only): the AutoDMA (streamed sound) switched on / off
            if (s_lines4821 < 100 && core.admas != value)
            {
                ++s_lines4821;
                const long long clock = static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() % 1000000);
                std::fprintf(stderr, "[SPU2] core%d AutoDMA %s at %.3f s, clock %lld ms (port 4821)\n", c, value & (1u << c) ? "on" : "off",
                             static_cast<double>(m_samples) / 48000.0, clock);
            }
        }
            core.admas = value;
            if (!(value & (1u << c)))
            {
                core.adma.clear();
                core.admaPos = 0;
                core.admaQueued = 0;
            }
            break;
        case 0x2E0: hi(core.esa, value); break;
        case 0x2E2: lo(core.esa, value); break;
        case 0x33C: core.eea = (static_cast<uint32_t>(value & kAddrHiMask) << 16) | 0xFFFFu; break; // sho patch 0152
        case 0x340: core.endx &= 0xFF0000u; changed(); break;
        case 0x342: core.endx &= 0xFFFFu; changed(); break;
        default: break;
        }
    }

    // ---- port 4823: movie sound from the movie file (iop_audio.h)
    namespace
    {
        std::atomic<MovieSoundSource> s_movieSound4823{nullptr};
        std::atomic<MovieBusyCheck> s_movieBusy7210{nullptr}; // port 7210
    }

    // ---- port 5204: swap-in point for sound mods (iop_audio.h); null = the game's own sounds
    namespace
    {
        std::atomic<ModVoiceSource> s_modVoice5204{nullptr};
    }

    // ---- DMA

    uint64_t Spu2::dmaToSpu(int core, const uint8_t *source, uint32_t bytes)
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        advance();

        Core &c = m_core[core];
        const uint32_t halfwords = bytes / 2u;
        if (c.admas & (1u << core))
        {
            // AutoDMA: blocks of 256 left samples then 256 right samples. sho patch 0059: kept as a reference to
            // the IOP RAM and read as the samples are played, like the hardware (the DMA feeds the SPU2 a block at
            // a time as it plays). Copying it all when the transfer started read a block up to a whole transfer
            // early: when the game refills its buffer just in time (FMV sound polls the play position and tops up
            // the half behind it), part of what played was the old contents -- a stutter.
            const uint32_t frames = (halfwords / 512u) * 256u;
            if (frames)
            {
                c.adma.push_back({source, frames});
                c.admaQueued += frames;
            }
            // the transfer is done when the SPU2 has played all but the last block of it. The data is taken in at
            // the start here, but on the PS2 the DMA feeds the SPU2 as it plays, so it ends only then (sho patch
            // 0046). Counting only what was queued before made the first transfer of a looping block transfer
            // (sceSdBlockTrans with SD_BLOCK_LOOP, FMV/cutscene sound) end at once: libsd started the next half of
            // the buffer immediately and it was read before the game had filled it (loud static).
            const size_t queuedAfter = c.admaQueued;
            const uint64_t ahead = queuedAfter > 256u ? queuedAfter - 256u : 0u;
            return dmaStarted(c, std::max<uint64_t>(ahead * kCyclesPerSample, 64u));
        }
        checkIrqRange(c.tsa, halfwords);
        for (uint32_t i = 0; i < halfwords; ++i)
        {
            uint16_t v;
            std::memcpy(&v, source + i * 2u, 2u);
            m_ram[(c.tsa + i) & kAddrMask] = v;
        }
        c.tsa = (c.tsa + halfwords) & kAddrMask;
        changed();
        return dmaStarted(c, std::max<uint64_t>(static_cast<uint64_t>(bytes / 4u) * 2u, 64u));
    }

    bool Spu2::admaReached(int core, const uint8_t *ramBase, uint32_t &address)
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        // port 4814: the game's FMV sound (FeedMcStream 0x181130, through libsd BlockTransStatus) refills the part of
        // its IOP buffer behind this address. It stayed at the transfer's start for the whole half, so the game was
        // told a half was free while its last block was still being read from IOP RAM (sho patch 0059 reads as it
        // plays) and refilled it under the playing sound, and it could top up only once per half -- the stutter.
        if (core < 0 || core > 1)
            return false;
        advance();
        const Core &c = m_core[core];
        if (!(c.admas & (1u << core)) || c.adma.empty())
            return false;
        const Core::AdmaSegment &seg = c.adma.front();
        address = static_cast<uint32_t>(seg.src - ramBase) + (c.admaPos / 256u) * 1024u;
        return true;
    }

    uint64_t Spu2::dmaStarted(Core &c, uint64_t cycles)
    {
        c.dmaEnd = (m_clock ? *m_clock : 0u) + cycles;
        return cycles;
    }

    uint64_t Spu2::dmaFromSpu(int core, uint8_t *destination, uint32_t bytes)
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        advance();
        Core &c = m_core[core];
        const uint32_t halfwords = bytes / 2u;
        checkIrqRange(c.tsa, halfwords);
        for (uint32_t i = 0; i < halfwords; ++i)
        {
            const uint16_t v = m_ram[(c.tsa + i) & kAddrMask];
            std::memcpy(destination + i * 2u, &v, 2u);
        }
        c.tsa = (c.tsa + halfwords) & kAddrMask;
        changed();
        return dmaStarted(c, std::max<uint64_t>(static_cast<uint64_t>(bytes / 4u) * 2u, 64u));
    }

    // ---- voices

    void Spu2::keyOn(int c, int v)
    {
        Voice &voice = m_core[c].voices[v];
        g_keyOns.fetch_add(1u, std::memory_order_relaxed); // sho patch 0148
        if (voice.env.phase >= 1 && voice.env.phase <= 3 && voice.env.level > 0)
            g_cutOffs.fetch_add(1u, std::memory_order_relaxed);
        voice.nax = voice.ssa;
        voice.decodedIndex = 28;
        voice.blockFlags = 0xFFu; // no block yet
        voice.prev1 = voice.prev2 = 0;
        std::memset(voice.history, 0, sizeof(voice.history));
        voice.counter = 0;
        voice.env.level = 0;
        voice.env.counter = 0;
        voice.env.phase = 1;
        voice.lsaxWritten = false;
        voice.modPcm = nullptr; // port 5204
        if (const ModVoiceSource mod = s_modVoice5204.load(std::memory_order_acquire))
        {
            ModVoiceSound snd;
            if (mod(c, v, voice.ssa & kAddrMask, m_ram.data(), snd) && snd.pcm && snd.frames)
            {
                voice.modPcm = snd.pcm;
                voice.modFrames = snd.frames;
                voice.modLoop = snd.loopStart < snd.frames ? snd.loopStart : 0u;
                voice.modLoops = snd.loops;
                voice.modPos = 0;
            }
        }
        m_core[c].endx &= ~(1u << v);
        g_keyOnAt7214[c & 1][v] = m_samples; // port 7214
        g_loops7214[c & 1][v] = 0u;
        changed();
    }

    void Spu2::keyOff(int c, int v)
    {
        Voice &voice = m_core[c].voices[v];
        if (voice.env.phase != 0)
        {
            voice.env.phase = 4;
            voice.env.counter = 0;
        }
    }

    void Spu2::fetchBlock(Core &core, int c, Voice &voice)
    {
        if (voice.blockFlags != 0xFFu)
        {
            // the block just played ended: follow its loop flags
            if (voice.blockFlags & 1u)
            {
                core.endx |= 1u << (&voice - core.voices);
                changed();
                voice.nax = voice.lsax & ~7u;
                if (voice.blockFlags & 2u)
                    ++g_loops7214[c & 1][(&voice - core.voices) & 31]; // port 7214
                if (!(voice.blockFlags & 2u))
                {
                    // end without repeat: the voice goes silent
                    voice.env.phase = 0;
                    voice.env.level = 0;
                }
            }
            else
            {
                voice.nax = (voice.nax + 8u) & kAddrMask;
            }
        }
        const uint32_t block = voice.nax & kAddrMask & ~7u;
        checkIrqRange(block, 8u);
        const uint16_t header = m_ram[block];
        int shift = header & 0xF;
        if (shift > 12)
            shift = 9;
        const int filter = std::min((header >> 4) & 0xF, 4);
        voice.blockFlags = static_cast<uint8_t>(header >> 8);
        if ((voice.blockFlags & 4u) && !voice.lsaxWritten)
            voice.lsax = block;
        int32_t p1 = voice.prev1, p2 = voice.prev2;
        for (int i = 0; i < 28; ++i)
        {
            const uint16_t word = m_ram[(block + 1u + static_cast<uint32_t>(i >> 2)) & kAddrMask];
            const int nibble = (word >> ((i & 3) * 4)) & 0xF;
            int32_t s = static_cast<int16_t>(static_cast<uint16_t>(nibble << 12)) >> shift;
            s += (p1 * kF0[filter] + p2 * kF1[filter] + 32) >> 6;
            s = clamp16(s);
            voice.decoded[i] = static_cast<int16_t>(s);
            p2 = p1;
            p1 = s;
        }
        voice.prev1 = p1;
        voice.prev2 = p2;
        voice.decodedIndex = 0;
        (void)c;
    }

    void Spu2::envelopeTick(Voice &voice)
    {
        Envelope &e = voice.env;
        if (e.phase == 0)
            return;
        if (ps2Envelope5205())
        {
            // port 5205: PCSX2's V_ADSR::Calculate
            int shift = 0, stepBits = 0;
            bool decr = false, exp = false;
            int32_t target = 0;
            switch (e.phase)
            {
            case 1:
                exp = (voice.adsr1 & 0x8000u) != 0u;
                shift = (voice.adsr1 >> 10) & 0x1F;
                stepBits = 7 - ((voice.adsr1 >> 8) & 3);
                target = 0x7FFF;
                break;
            case 2:
                decr = exp = true;
                shift = (voice.adsr1 >> 4) & 0xF;
                stepBits = -8;
                target = ((voice.adsr1 & 0xF) + 1) << 11;
                break;
            case 3:
                decr = (voice.adsr2 & 0x4000u) != 0u;
                exp = (voice.adsr2 & 0x8000u) != 0u;
                shift = (voice.adsr2 >> 8) & 0x1F;
                stepBits = 7 - ((voice.adsr2 >> 6) & 3);
                if (decr)
                    stepBits = ~stepBits;
                break;
            default:
                decr = true;
                exp = (voice.adsr2 & 0x20u) != 0u;
                shift = voice.adsr2 & 0x1F;
                stepBits = -8;
                break;
            }
            int32_t inc;
            if (ps2Rate5205(shift, stepBits, decr, exp, e.level, e.counter, inc))
                e.level = std::clamp(e.level + inc, 0, 0x7FFF);
            if (e.phase == 3)
            {
                if (e.level == 0)
                    e.phase = 0; // silent in sustain: the voice stops
                return;
            }
            if ((!decr && e.level >= target) || (decr && e.level <= target))
            {
                ++e.phase;
                e.counter = 0;
                if (e.phase > 4)
                {
                    e.phase = 0;
                    e.level = 0;
                }
            }
            return;
        }
        // decay lasts while the level is above the sustain level ((SL+1) * 0x800)
        if (e.phase == 2 && (e.level >> 11) <= (voice.adsr1 & 0xF))
        {
            e.phase = 3;
            e.counter = 0;
        }
        int rate = 0;
        bool decrease = false, exponential = false;
        switch (e.phase)
        {
        case 1:
            rate = (voice.adsr1 >> 8) & 0x7F;
            exponential = (voice.adsr1 & 0x8000u) != 0u;
            break;
        case 2:
            rate = ((voice.adsr1 >> 4) & 0xF) * 4;
            decrease = exponential = true;
            break;
        case 3:
            rate = (voice.adsr2 >> 6) & 0x7F;
            decrease = (voice.adsr2 & 0x4000u) != 0u;
            exponential = (voice.adsr2 & 0x8000u) != 0u;
            break;
        case 4:
            rate = (voice.adsr2 & 0x1F) * 4;
            decrease = true;
            exponential = (voice.adsr2 & 0x20u) != 0u;
            break;
        }
        if (--e.counter <= 0)
        {
            int32_t cycles, step;
            rateStep(rate, decrease, exponential, e.level, cycles, step);
            e.counter = cycles;
            e.level = std::clamp(e.level + step, 0, 0x7FFF);
        }
        if (e.phase == 1 && e.level >= 0x7FFF)
        {
            e.phase = 2;
            e.counter = 0;
        }
        else if (e.phase == 4 && e.level == 0)
            e.phase = 0;
    }

    int32_t Spu2::voiceSample(Core &core, int c, int v)
    {
        Voice &voice = core.voices[v];
        if (voice.env.phase == 0)
        {
            voice.out = 0;
            return 0;
        }
        uint32_t step = std::min<uint32_t>(voice.pitch, 0x3FFFu);
        if (v > 0 && (core.pmon & (1u << v)))
        {
            const int32_t factor = core.voices[v - 1].out + 0x8000;
            step = std::min<uint32_t>(static_cast<uint32_t>((static_cast<int64_t>(step) * factor) >> 15) & 0xFFFFu, 0x3FFFu);
        }
        voice.counter += step;
        while (voice.counter >= 0x1000u)
        {
            voice.counter -= 0x1000u;
            int16_t next;
            if (voice.modPcm) // port 5204: a mod's sound
            {
                if (voice.modPos >= voice.modFrames)
                {
                    core.endx |= 1u << v;
                    changed();
                    if (voice.modLoops)
                        voice.modPos = voice.modLoop;
                    else
                    {
                        voice.env.phase = 0;
                        voice.env.level = 0;
                        voice.modPcm = nullptr;
                        break;
                    }
                }
                next = voice.modPcm[voice.modPos++];
            }
            else
            {
                if (voice.decodedIndex >= 28)
                    fetchBlock(core, c, voice);
                next = voice.decoded[voice.decodedIndex++];
            }
            voice.history[0] = voice.history[1];
            voice.history[1] = voice.history[2];
            voice.history[2] = voice.history[3];
            voice.history[3] = next;
            if (voice.env.phase == 0)
                break;
        }
        int32_t s;
        if (core.non & (1u << v))
            s = static_cast<int16_t>(core.noiseLevel);
        else if (gauss5201())
        {
            // port 5201: history[0] is the oldest of the 4; the step between history[1] and history[2] picks the row
            const int16_t *g = kGauss5201[(voice.counter >> 4) & 0xFFu];
            const int32_t r = ((g[0] * voice.history[0]) >> 15) + ((g[1] * voice.history[1]) >> 15) +
                              ((g[2] * voice.history[2]) >> 15) + ((g[3] * voice.history[3]) >> 15);
            s = clamp16(r);
        }
        else
        {
            // 4-point (Catmull-Rom) interpolation between history[1] and history[2]
            const int32_t t = static_cast<int32_t>(voice.counter);   // 0..0xFFF
            const int64_t p0 = voice.history[0], p1 = voice.history[1], p2 = voice.history[2], p3 = voice.history[3];
            const int64_t a = -p0 + 3 * p1 - 3 * p2 + p3;
            const int64_t b = 2 * p0 - 5 * p1 + 4 * p2 - p3;
            const int64_t cc = -p0 + p2;
            int64_t r = ((((a * t) >> 12) + b) * t >> 12) + cc;
            r = ((r * t) >> 12) + 2 * p1;
            s = clamp16(static_cast<int32_t>(r >> 1));
        }
        envelopeTick(voice);
        voice.out = (s * voice.env.level) >> 15;
        voice.volL.tick();
        voice.volR.tick();
        return voice.out;
    }

    // ---- reverb (psx-spx's formula with the SPU2's register layout; runs at 24 kHz)

    uint32_t Spu2::rvIndex(const Core &core, uint32_t offset, int32_t delta) const
    {
        const int64_t size = static_cast<int64_t>(core.eea - core.esa) + 1;
        int64_t pos = static_cast<int64_t>(core.rvPos) + static_cast<int64_t>(offset) + delta;
        if (pos >= size || pos < 0)
        {
            pos %= size;
            if (pos < 0)
                pos += size;
        }
        return (core.esa + static_cast<uint32_t>(pos)) & kAddrMask;
    }

    void Spu2::reverb(Core &core, int32_t inL, int32_t inR, int32_t &outL, int32_t &outR)
    {
        if (core.eea <= core.esa)
        {
            outL = outR = 0;
            return;
        }
        const uint32_t *a = core.rvAddr;
        const int16_t *k = core.rvCoef;
        auto rd = [&](uint32_t off, int32_t d = 0) -> int32_t { return static_cast<int16_t>(m_ram[rvIndex(core, off, d)]); };
        auto wr = [&](uint32_t off, int32_t v) { m_ram[rvIndex(core, off)] = static_cast<uint16_t>(clamp16(v)); };
        auto mul = [](int32_t x, int16_t c) { return (x * c) >> 15; };
        const int16_t vIIR = k[0], vC1 = k[1], vC2 = k[2], vC3 = k[3], vC4 = k[4], vWALL = k[5], vAPF1 = k[6], vAPF2 = k[7], vLIN = k[8], vRIN = k[9];
        const uint32_t dAPF1 = a[0], dAPF2 = a[1];
        const uint32_t mLSAME = a[2], mRSAME = a[3], mLC1 = a[4], mRC1 = a[5], mLC2 = a[6], mRC2 = a[7], dLSAME = a[8], dRSAME = a[9];
        const uint32_t mLDIFF = a[10], mRDIFF = a[11], mLC3 = a[12], mRC3 = a[13], mLC4 = a[14], mRC4 = a[15], dLDIFF = a[16], dRDIFF = a[17];
        const uint32_t mLAPF1 = a[18], mRAPF1 = a[19], mLAPF2 = a[20], mRAPF2 = a[21];

        const int32_t lin = mul(inL, vLIN), rin = mul(inR, vRIN);
        wr(mLSAME, mul(lin + mul(rd(dLSAME), vWALL) - rd(mLSAME, -1), vIIR) + rd(mLSAME, -1));
        wr(mRSAME, mul(rin + mul(rd(dRSAME), vWALL) - rd(mRSAME, -1), vIIR) + rd(mRSAME, -1));
        wr(mLDIFF, mul(lin + mul(rd(dRDIFF), vWALL) - rd(mLDIFF, -1), vIIR) + rd(mLDIFF, -1));
        wr(mRDIFF, mul(rin + mul(rd(dLDIFF), vWALL) - rd(mRDIFF, -1), vIIR) + rd(mRDIFF, -1));
        int32_t l = mul(rd(mLC1), vC1) + mul(rd(mLC2), vC2) + mul(rd(mLC3), vC3) + mul(rd(mLC4), vC4);
        int32_t r = mul(rd(mRC1), vC1) + mul(rd(mRC2), vC2) + mul(rd(mRC3), vC3) + mul(rd(mRC4), vC4);
        int32_t t = rd(mLAPF1, -static_cast<int32_t>(dAPF1));
        l = l - mul(t, vAPF1); wr(mLAPF1, l); l = mul(clamp16(l), vAPF1) + t;
        t = rd(mRAPF1, -static_cast<int32_t>(dAPF1));
        r = r - mul(t, vAPF1); wr(mRAPF1, r); r = mul(clamp16(r), vAPF1) + t;
        t = rd(mLAPF2, -static_cast<int32_t>(dAPF2));
        l = l - mul(t, vAPF2); wr(mLAPF2, l); l = mul(clamp16(l), vAPF2) + t;
        t = rd(mRAPF2, -static_cast<int32_t>(dAPF2));
        r = r - mul(t, vAPF2); wr(mRAPF2, r); r = mul(clamp16(r), vAPF2) + t;
        outL = clamp16(l);
        outR = clamp16(r);
        core.rvPos = (core.rvPos + 1u) % (core.eea - core.esa + 1u);
    }

    void Spu2::reverb5202(Core &core, int32_t inL, int32_t inR, int32_t &outL, int32_t &outR)
    {
        outL = outR = 0;
        if (core.esa >= core.eea)
            return;
        const uint32_t pos = core.rvBufPos5202;
        core.rvDown5202[0][pos] = core.rvDown5202[0][pos | 64u] = static_cast<int16_t>(clamp16(inL));
        core.rvDown5202[1][pos] = core.rvDown5202[1][pos | 64u] = static_cast<int16_t>(clamp16(inR));
        const int R = static_cast<int>(m_samples & 1u);
        const uint32_t size = core.eea - core.esa + 1u;
        const uint32_t half = static_cast<uint32_t>(m_samples >> 1);
        auto at = [&](uint32_t offset) -> uint32_t { return (core.esa + (half + offset) % size) & kAddrMask; };
        const uint32_t *a = core.rvAddr;
        const int16_t *k = core.rvCoef;
        // a[]: 0 APF1 size, 1 APF2 size, 2/3 SAME dst L/R, 4/5 COMB1, 6/7 COMB2, 8/9 SAME src, 10/11 DIFF dst,
        // 12/13 COMB3, 14/15 COMB4, 16/17 DIFF src, 18/19 APF1 dst, 20/21 APF2 dst. k[]: IIR, COMB1-4, WALL, APF1, APF2, IN L/R
        const uint32_t sameSrc = at(a[8 + R]), sameDst = at(a[2 + R]), samePrv = at(a[2 + R] - 1u);
        const uint32_t diffSrc = at(a[17 - R]), diffDst = at(a[10 + R]), diffPrv = at(a[10 + R] - 1u);
        const uint32_t comb1 = at(a[4 + R]), comb2 = at(a[6 + R]), comb3 = at(a[12 + R]), comb4 = at(a[14 + R]);
        const uint32_t apf1Dst = at(a[18 + R]), apf1Src = at(a[18 + R] - a[0]);
        const uint32_t apf2Dst = at(a[20 + R]), apf2Src = at(a[20 + R] - a[1]);
        const bool fxOn = (core.attr & 0x80u) != 0u;
        if (fxOn && irqEnabledMask())
            for (uint32_t addr : {sameSrc, sameDst, samePrv, diffSrc, diffDst, diffPrv, comb1, comb2, comb3, comb4, apf1Dst, apf1Src, apf2Dst, apf2Src})
                checkIrq(addr);
        int32_t down = 0;
        {
            const uint32_t idx = (pos - 39u) & 63u;
            for (uint32_t i = 0; i < 39u; ++i)
                down += core.rvDown5202[R][idx + i] * kRvFilter5202[i];
            down = clamp16(down >> 15);
        }
        auto mem = [&](uint32_t addr) -> int32_t { return static_cast<int16_t>(m_ram[addr]); };
        auto mul = [](int32_t x, int32_t y) { return (x * y) >> 15; };
        const int32_t in = mul(k[8 + R], down);
        const int32_t same = mul(k[0], in + mul(k[5], mem(sameSrc)) - mem(samePrv)) + mem(samePrv);
        const int32_t diff = mul(k[0], in + mul(k[5], mem(diffSrc)) - mem(diffPrv)) + mem(diffPrv);
        int32_t out = mul(k[1], mem(comb1)) + mul(k[2], mem(comb2)) + mul(k[3], mem(comb3)) + mul(k[4], mem(comb4));
        const int32_t apf1 = out - mul(k[6], mem(apf1Src));
        out = mem(apf1Src) + mul(k[6], apf1);
        const int32_t apf2 = out - mul(k[7], mem(apf2Src));
        out = mem(apf2Src) + mul(k[7], apf2);
        if (fxOn)
        {
            m_ram[sameDst] = static_cast<uint16_t>(clamp16(same));
            m_ram[diffDst] = static_cast<uint16_t>(clamp16(diff));
            m_ram[apf1Dst] = static_cast<uint16_t>(clamp16(apf1));
            m_ram[apf2Dst] = static_cast<uint16_t>(clamp16(apf2));
        }
        out = clamp16(out);
        core.rvUp5202[R][pos] = core.rvUp5202[R][pos | 64u] = static_cast<int16_t>(out);
        core.rvUp5202[R ^ 1][pos] = core.rvUp5202[R ^ 1][pos | 64u] = 0;
        core.rvBufPos5202 = (pos + 1u) & 63u;
        const uint32_t idx = (core.rvBufPos5202 - 39u) & 63u;
        int32_t l = 0, r = 0;
        for (uint32_t i = 0; i < 39u; ++i)
        {
            const int32_t c = std::clamp<int32_t>(kRvFilter5202[i] * 2, -0x8000, 0x7FFF);
            l += core.rvUp5202[0][idx + i] * c;
            r += core.rvUp5202[1][idx + i] * c;
        }
        outL = clamp16(l >> 15);
        outR = clamp16(r >> 15);
    }

    // ---- mixer

    // port 4815 (log only): every block the AutoDMA starts playing is compared with what that IOP RAM block held the
    // last time it played. The same non-silent data again means the game had not refilled it in time (a repeat the
    // ear hears as a stutter). One line every 5 s while AutoDMA sound plays.
    void Spu2::notePositionAsked4820(int core, uint32_t answer)
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        if (core < 0 || core > 1)
            return;
        Feed4816 &fd = m_feed4816[core];
        ++fd.asks;
        fd.lastAskSample = m_samples;
        fd.lastAnswer = answer;
        fd.asked = true;
    }

    void Spu2::noteOutsideWrite4816(const uint8_t *ramBase, uint32_t phys, uint32_t size)
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        advance();
        for (int c = 0; c < 2; ++c)
        {
            const Core &core = m_core[c];
            if (!(core.admas & (1u << c)))
                continue;
            for (const Core::AdmaSegment &seg : core.adma)
            {
                const uint32_t start = static_cast<uint32_t>(seg.src - ramBase);
                const uint32_t end = start + (seg.frames / 256u) * 1024u;
                // the buffer around the queued transfers (both halves): a transfer's size on either side
                const uint32_t span = end - start;
                const uint32_t lo = start > span ? start - span : 0u;
                if (phys < end + span && phys + size > lo)
                {
                    Feed4816 &fd = m_feed4816[c];
                    fd.ramBase = ramBase;
                    fd.lastSample = m_samples;
                    fd.lastAddr = phys;
                    fd.lastSize = size;
                    fd.any = true;
                    ++fd.writes;
                    fd.asks = 0; // port 4820
                    break;
                }
            }
        }
    }

    void Spu2::admaBlockCheck4815(int c, const uint8_t *block, uint32_t segFrames)
    {
        static const bool s_off = [] { const char *e = std::getenv("PS2X_4815_OFF"); return e && *e == '1'; }();
        if (s_off || c < 0 || c > 1)
            return;
        static std::unordered_map<const uint8_t *, uint64_t> s_last[2];
        static uint64_t s_blocks[2] = {}, s_again[2] = {}, s_silent[2] = {}, s_lastReport = 0;
        static uint32_t s_seg[2] = {};
        uint64_t h = 1469598103934665603ull;
        bool silent = true;
        for (uint32_t i = 0; i < 1024u; ++i)
        {
            h = (h ^ block[i]) * 1099511628211ull;
            if (block[i])
                silent = false;
        }
        ++s_blocks[c];
        s_seg[c] = segFrames;
        if (silent)
            ++s_silent[c];
        else
        {
            const auto it = s_last[c].find(block);
            if (it != s_last[c].end() && it->second == h)
            {
                ++s_again[c];
                // port 4816: when and where, and when the game last sent sound into the buffer
                static int s_lines = 0;
                const Feed4816 &fd = m_feed4816[c];
                if (s_lines < 80)
                {
                    ++s_lines;
                    const Core &core = m_core[c];
                    const uint32_t at = fd.ramBase ? static_cast<uint32_t>(block - fd.ramBase) : 0u;
                    const long long clock4819 = static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() % 1000000);
                    std::fprintf(stderr, "[SPU2] core%d played block 0x%06x again unchanged at %.3f s, clock %lld ms (port 4816, 4819): %zu samples queued; game's last send %s%.1f ms ago (0x%06x, %u bytes); since then it asked where the sound is %llu times, last %.1f ms ago, told 0x%06x (port 4820)%s\n",
                                 c, at, static_cast<double>(m_samples) / 48000.0, clock4819, core.admaQueued, fd.any ? "" : "never, ",
                                 fd.any ? static_cast<double>(m_samples - fd.lastSample) / 48.0 : 0.0, fd.lastAddr, fd.lastSize,
                                 static_cast<unsigned long long>(fd.asks), fd.asked ? static_cast<double>(m_samples - fd.lastAskSample) / 48.0 : -1.0, fd.lastAnswer,
                                 s_lines == 80 ? " (no more of these lines)" : "");
                }
            }
        }
        s_last[c][block] = h;
        // port 4817: the same sound anywhere in the last ~3 s (any address): the game sent a piece of sound twice
        if (!silent)
        {
            static std::unordered_map<uint64_t, uint64_t> s_seen[2];
            static uint64_t s_dup[2] = {}, s_dupReport = 0;
            static int s_dupLines = 0;
            const auto seen = s_seen[c].find(h);
            if (seen != s_seen[c].end() && m_samples - seen->second < 48000u * 3u)
            {
                ++s_dup[c];
                if (s_dupLines < 80)
                {
                    ++s_dupLines;
                    std::fprintf(stderr, "[SPU2] core%d played the same sound as %.1f ms before, at %.3f s (port 4817)%s\n", c,
                                 static_cast<double>(m_samples - seen->second) / 48.0, static_cast<double>(m_samples) / 48000.0,
                                 s_dupLines == 80 ? " (no more of these lines)" : "");
                }
            }
            s_seen[c][h] = m_samples;
            if (s_seen[c].size() > 8192u)
                s_seen[c].clear();
            if (m_samples - s_dupReport >= 48000u * 5u)
            {
                s_dupReport = m_samples;
                if (s_dup[0] || s_dup[1])
                    std::fprintf(stderr, "[SPU2] same sound played twice in 5 s (port 4817): core0 %llu blocks, core1 %llu blocks\n",
                                 static_cast<unsigned long long>(s_dup[0]), static_cast<unsigned long long>(s_dup[1]));
                s_dup[0] = s_dup[1] = 0;
            }
        }
        if (s_last[c].size() > 4096u)
            s_last[c].clear();
        if (m_samples - s_lastReport >= 48000u * 5u)
        {
            s_lastReport = m_samples;
            std::fprintf(stderr, "[SPU2] streamed sound in 5 s (port 4815): core0 %llu blocks, %llu played again unchanged, %llu silent (transfers of %u samples); core1 %llu blocks, %llu again, %llu silent (%u samples); game sends into the buffer: core0 %llu, core1 %llu (port 4816)\n",
                         static_cast<unsigned long long>(s_blocks[0]), static_cast<unsigned long long>(s_again[0]), static_cast<unsigned long long>(s_silent[0]), s_seg[0],
                         static_cast<unsigned long long>(s_blocks[1]), static_cast<unsigned long long>(s_again[1]), static_cast<unsigned long long>(s_silent[1]), s_seg[1],
                         static_cast<unsigned long long>(m_feed4816[0].writes), static_cast<unsigned long long>(m_feed4816[1].writes));
            m_feed4816[0].writes = m_feed4816[1].writes = 0;
            for (int k = 0; k < 2; ++k)
                s_blocks[k] = s_again[k] = s_silent[k] = 0;
        }
    }

    void Spu2::mixCore(int c, int32_t extL, int32_t extR)
    {
        Core &core = m_core[c];
        int32_t dryL = 0, dryR = 0, wetL = 0, wetR = 0;
        for (int v = 0; v < 24; ++v)
        {
            Voice &voice = core.voices[v];
            if (voice.env.phase == 0)
            {
                voice.out = 0;
                continue;
            }
            int32_t s = voiceSample(core, c, v);
            // port 12501: MUSIC / EFFECTS VOLUME: what this voice plays scaled for the speakers only (voice.out, read
            // back by the game through sound RAM, stays as the chip made it)
            if (const int32_t g12501 = m_gain12501[(m_music12501[c] >> v) & 1u ? 0 : 1]; g12501 != 0x8000)
                s = (s * g12501) >> 15;
            const int32_t l = (s * voice.volL.value) >> 15;
            const int32_t r = (s * voice.volR.value) >> 15;
            const uint32_t bit = 1u << v;
            if (core.vmixl & bit) dryL += l;
            if (core.vmixr & bit) dryR += r;
            if (core.vmixel & bit) wetL += l;
            if (core.vmixer & bit) wetR += r;
        }
        // sho patch 5203: the chip clips each core's sum of voices (dry and wet) to 16 bits before mixing it with the
        // streamed input and the other core, as PCSX2 does. Before, many loud voices at once could add up past 16
        // bits and only be clipped after the master volume, so a loud moment came out louder and clipped later than
        // on the PS2. PS2X_5203_OFF=1: as before.
        static const bool s_clip5203 = []
        {
            const char *e = std::getenv("PS2X_5203_OFF");
            const bool on = !(e && e[0] == '1');
            std::fprintf(stderr, "[SPU2] port 5203: voice sums %s (PS2X_5203_OFF=1: as before)\n",
                         on ? "clipped to 16 bits before mixing, as the PS2" : "not clipped (port 5203 off)");
            return on;
        }();
        if (s_clip5203)
        {
            dryL = clamp16(dryL);
            dryR = clamp16(dryR);
            wetL = clamp16(wetL);
            wetR = clamp16(wetR);
        }

        // AutoDMA input
        int32_t inL = 0, inR = 0;
        // (port 5206: not while the chip plays on by itself on the sound card's thread: the movie code isn't made for it)
        const MovieSoundSource movie4823 = m_hostFilling5206 ? nullptr : s_movieSound4823.load(std::memory_order_acquire); // port 4823
        if (core.admas & (1u << c))
        {
            if (!core.adma.empty())
            {
                const Core::AdmaSegment &seg = core.adma.front();
                const uint32_t f = core.admaPos;
                const uint8_t *block = seg.src + static_cast<size_t>(f / 256u) * 1024u;
                if (f % 256u == 0u)
                    admaBlockCheck4815(c, block, seg.frames);
                int16_t l, r;
                std::memcpy(&l, block + (f % 256u) * 2u, 2u);
                std::memcpy(&r, block + 512u + (f % 256u) * 2u, 2u);
                if (movie4823)
                    movie4823(c, block, f % 256u, l, r);
                inL = l;
                inR = r;
                --core.admaQueued;
                if (m_hostFilling5206)
                    ++m_hostAdmaRun5206[c]; // port 5206: played ahead of IOP time
                if (++core.admaPos >= seg.frames)
                {
                    core.adma.pop_front();
                    core.admaPos = 0;
                }
            }
            else if (int16_t l = 0, r = 0; movie4823 && movie4823(c, nullptr, 0u, l, r)) // port 4823: the file has it
            {
                inL = l;
                inR = r;
            }
            else
            {
                // sho patch 0059: the sound streamed in (FMVs, music) ran dry -- logged once a second when it
                // happens (a gap in the sound)
                static uint64_t s_dry[2] = {0, 0}, s_lastReport = 0;
                ++s_dry[c];
                if (m_samples - s_lastReport >= 48000u)
                {
                    s_lastReport = m_samples;
                    if (s_dry[0] < 40000u && s_dry[1] < 40000u) // not just idle (streaming stopped)
                        std::fprintf(stderr, "[SPU2] AutoDMA ran dry: core0 %llu, core1 %llu samples in the last second\n",
                                 static_cast<unsigned long long>(s_dry[0]), static_cast<unsigned long long>(s_dry[1]));
                    s_dry[0] = s_dry[1] = 0;
                }
            }
            checkIrq(0x2000u + static_cast<uint32_t>(c) * 0x400u + core.inputPos);
            checkIrq(0x2200u + static_cast<uint32_t>(c) * 0x400u + core.inputPos);
            core.inputPos = (core.inputPos + 1u) & 0x1FFu;
        }
        inL = (inL * core.bvolL) >> 15;
        inR = (inR * core.bvolR) >> 15;
        if (m_gain12501[2] != 0x8000) // port 12501: CUTSCENE VOLUME (the streamed input: in-game cutscenes, movies)
        {
            inL = (inL * m_gain12501[2]) >> 15;
            inR = (inR * m_gain12501[2]) >> 15;
        }
        extL = (extL * core.avolL) >> 15;
        extR = (extR * core.avolR) >> 15;

        const uint16_t m = core.mmix;
        int32_t outL = ((m & 0x800) ? dryL : 0) + ((m & 0x080) ? inL : 0) + ((m & 0x008) ? extL : 0);
        int32_t outR = ((m & 0x400) ? dryR : 0) + ((m & 0x040) ? inR : 0) + ((m & 0x004) ? extR : 0);
        const int32_t fxL = ((m & 0x200) ? wetL : 0) + ((m & 0x020) ? inL : 0) + ((m & 0x002) ? extL : 0);
        const int32_t fxR = ((m & 0x100) ? wetR : 0) + ((m & 0x010) ? inR : 0) + ((m & 0x001) ? extR : 0);

        if (m_reverbOn && reverbPs2_5202())
        {
            // port 5202: runs every sample, with or without ATTR's effect bit (which only lets it write)
            int32_t rl, rr;
            reverb5202(core, fxL, fxR, rl, rr);
            outL += (rl * core.evolL) >> 15;
            outR += (rr * core.evolR) >> 15;
        }
        else if ((core.attr & 0x80u) && m_reverbOn)
        {
            // reverb runs every other sample on the average of the pair, and its output is held for both
            core.rvInL += clamp16(fxL);
            core.rvInR += clamp16(fxR);
            if (m_samples & 1u)
            {
                core.rvPrevOutL = core.rvOutL;
                core.rvPrevOutR = core.rvOutR;
                reverb(core, core.rvInL / 2, core.rvInR / 2, core.rvOutL, core.rvOutR);
                core.rvInL = core.rvInR = 0;
            }
            const int32_t rl = (m_samples & 1u) ? core.rvOutL : (core.rvOutL + core.rvPrevOutL) / 2;
            const int32_t rr = (m_samples & 1u) ? core.rvOutR : (core.rvOutR + core.rvPrevOutR) / 2;
            outL += (rl * core.evolL) >> 15;
            outR += (rr * core.evolR) >> 15;
        }

        core.mvolL.tick();
        core.mvolR.tick();
        core.outL = clamp16((clamp16(outL) * core.mvolL.value) >> 15);
        core.outR = clamp16((clamp16(outR) * core.mvolR.value) >> 15);
        // port 4825: the PC's own movie player (the game's movie code doesn't run, so no AutoDMA): its sound joins
        // core 1's output at the level the game's movie sound had (input 0x7FFF, SetTwoHandlers_181A60; master 0x3FFF,
        // SetChannels_1819F8: half)
        if (c == 1 && !(core.admas & (1u << c)) && movie4823)
            if (int16_t l = 0, r = 0; movie4823(c, nullptr, 0xFFFFFFFFu, l, r))
            {
                const int32_t g12501 = (0x3FFF * m_gain12501[2]) >> 15; // port 12501: CUTSCENE VOLUME on the movie's sound too
                core.outL = clamp16(core.outL + ((static_cast<int32_t>(l) * g12501) >> 15));
                core.outR = clamp16(core.outR + ((static_cast<int32_t>(r) * g12501) >> 15));
            }
    }

    void Spu2::step()
    {
        // noise generator (per core, clocked by ATTR bits 8..13)
        for (Core &core : m_core)
        {
            const int clock = (core.attr >> 8) & 0x3F;
            const int noiseStep = (clock & 3) + 4;
            const int noiseShift = clock >> 2;
            core.noiseTimer -= noiseStep;
            const uint16_t n = core.noiseLevel;
            const uint16_t parity = static_cast<uint16_t>(((n >> 15) ^ (n >> 12) ^ (n >> 11) ^ (n >> 10) ^ 1u) & 1u);
            if (core.noiseTimer < 0)
            {
                core.noiseLevel = static_cast<uint16_t>((n << 1) | parity);
                core.noiseTimer += 0x20000 >> noiseShift;
                if (core.noiseTimer < 0)
                    core.noiseTimer += 0x20000 >> noiseShift;
            }
        }
        mixCore(0, 0, 0);
        mixCore(1, m_core[0].outL, m_core[0].outR);
        { // sho patch 0148: voices sounding now
            uint32_t on = 0;
            for (const Core &core : m_core)
                for (const Voice &voice : core.voices)
                    on += voice.env.phase != 0 ? 1u : 0u;
            if (on > g_voicePeak.load(std::memory_order_relaxed))
                g_voicePeak.store(on, std::memory_order_relaxed);
        }
        // each core writes voices 1 and 3 (after their envelopes) to sound RAM as it plays: core 0 at
        // 0x400/0x600, core 1 at 0xC00/0xE00, 0x200 samples each, round and round. Games time things by
        // putting IRQA in there (RWA alternates it between 0x400 and 0x500: an IRQ every 256 samples).
        for (int c = 0; c < 2; ++c)
        {
            const uint32_t base = c ? 0xC00u : 0x400u;
            checkIrq(base + m_outPos);
            writeRam(base + m_outPos, static_cast<uint16_t>(m_core[c].voices[1].out));
            checkIrq(base + 0x200u + m_outPos);
            writeRam(base + 0x200u + m_outPos, static_cast<uint16_t>(m_core[c].voices[3].out));
        }
        m_outPos = (m_outPos + 1u) & 0x1FFu;
        ++m_samples;
        if (m_render9500) // port 9500: straight into the sound card's buffer
        {
            *m_render9500++ = static_cast<int16_t>(m_core[1].outL);
            *m_render9500++ = static_cast<int16_t>(m_core[1].outR);
            if (g_ps2xSpu2Tap)
                g_ps2xSpu2Tap(static_cast<int16_t>(m_core[1].outL), static_cast<int16_t>(m_core[1].outR));
        }
        else if (m_outputOn)
            spu2PushAudio(static_cast<int16_t>(m_core[1].outL), static_cast<int16_t>(m_core[1].outR));
    }

    // ---- port 9500: NATIVE SOUND (12-16 "Alright native sound next"). The game's sound no longer runs on the
    // emulated IOP: the PC's own code (core ps2x_snd_9500.c) answers the game's sound commands and drives this chip
    // directly, and the sound card's thread plays it (render9500) at its own pace. Same chip, same 8 MB sound RAM
    // (0152), same mod hook (5204), movie hooks (4823/4825), voice stats (0148) and RAM counter (5703).

    void Spu2::takeForNative9500()
    {
        std::lock_guard<std::recursive_mutex> lock(m_lock5206);
        m_clock = nullptr;      // advance() now does nothing: IOP time no longer makes samples
        m_changeGen = nullptr;
        m_credit5206 = 0;
        spu2Active5206(nullptr); // 5206's play-on-by-itself is not needed: the sound card's thread runs the chip
    }

    void Spu2::render9500(int16_t *out, uint32_t frames)
    {
        std::lock_guard<std::recursive_mutex> lock(m_lock5206);
        m_render9500 = out;
        for (uint32_t i = 0; i < frames; ++i)
            step();
        m_render9500 = nullptr;
    }

    // port 9501: 12-16 9:25 PM CT, the first in-game cutscene had no sound and a grey screen followed it. Cutscene
    // sound is streamed: the game fills a ring in IOP RAM and libsd's sceSdBlockTrans feeds it to core 1's AutoDMA,
    // half after half. 9500 only pretended (the movie player's sound comes another way), so nothing played, and the
    // game's stop (StopMcStream 0x181530 waits for BlockTransStatus 0) never saw the end. Now the native code queues
    // the halves here as the DMA did (read as played, 0059) and asks where the AutoDMA is (4814).
    bool Spu2::admaPush9501(int c, uint32_t iopAddr, uint32_t bytes)
    {
        if (!m_iopRam9501 || c < 0 || c > 1 || bytes < 1024u || iopAddr >= m_iopRamBytes9501 || bytes > m_iopRamBytes9501 - iopAddr)
            return false;
        std::lock_guard<std::recursive_mutex> lock(m_lock5206);
        if (!(m_core[c].admas & (1u << c)))
            return false;
        dmaToSpu(c, m_iopRam9501 + iopAddr, bytes);
        return true;
    }

    uint32_t Spu2::admaQueued9501(int c)
    {
        std::lock_guard<std::recursive_mutex> lock(m_lock5206);
        return static_cast<uint32_t>(m_core[c & 1].admaQueued);
    }

    bool Spu2::admaReached9501(int c, uint32_t &address)
    {
        return m_iopRam9501 && admaReached(c & 1, m_iopRam9501, address);
    }

    uint32_t Spu2::voiceNaxBytes9500(int c, int v)
    {
        std::lock_guard<std::recursive_mutex> lock(m_lock5206);
        return (m_core[c & 1].voices[v % 24].nax & kAddrMask) * 2u;
    }

    bool Spu2::voiceSounding9500(int c, int v)
    {
        std::lock_guard<std::recursive_mutex> lock(m_lock5206);
        const Voice &voice = m_core[c & 1].voices[v % 24];
        return voice.env.level != 0 || (voice.env.phase >= 1 && voice.env.phase <= 3) || voice.keyOnPending;
    }

    void Spu2::ramWrite9500(uint32_t byteAddr, const void *src, uint32_t bytes)
    {
        std::lock_guard<std::recursive_mutex> lock(m_lock5206);
        uint8_t *ram = reinterpret_cast<uint8_t *>(m_ram.data());
        const uint8_t *s = static_cast<const uint8_t *>(src);
        constexpr uint32_t kBytes = kRamHalfwords * 2u;
        for (uint32_t done = 0; done < bytes;)
        {
            const uint32_t at = (byteAddr + done) & (kBytes - 1u);
            const uint32_t n = std::min(bytes - done, kBytes - at);
            std::memcpy(ram + at, s + done, n);
            done += n;
        }
    }

    void Spu2::ramRead9500(uint32_t byteAddr, void *dst, uint32_t bytes)
    {
        std::lock_guard<std::recursive_mutex> lock(m_lock5206);
        const uint8_t *ram = reinterpret_cast<const uint8_t *>(m_ram.data());
        uint8_t *d = static_cast<uint8_t *>(dst);
        constexpr uint32_t kBytes = kRamHalfwords * 2u;
        for (uint32_t done = 0; done < bytes;)
        {
            const uint32_t at = (byteAddr + done) & (kBytes - 1u);
            const uint32_t n = std::min(bytes - done, kBytes - at);
            std::memcpy(d + done, ram + at, n);
            done += n;
        }
    }

    void Spu2::advance()
    {
        std::lock_guard<std::recursive_mutex> lock5206(m_lock5206); // port 5206
        if (!m_clock)
            return;
        const uint64_t now = *m_clock;
        if (now < m_lastCycle)
        {
            m_lastCycle = now;
            return;
        }
        if (m_changedLater5206.exchange(false, std::memory_order_acq_rel) && m_changeGen)
            ++*m_changeGen; // port 5206: what changed while the sound card's thread ran the chip
        uint64_t n = (now - m_lastCycle) / kCyclesPerSample;
        if (n == 0)
            return;
        m_lastCycle += n * kCyclesPerSample;
        // port 5206: samples already made on the sound card's thread while the game was held up. If the game's clock
        // then jumps ahead to catch up, they stand in for that jump (the sound isn't made twice and doesn't run fast);
        // once the game has made 10 ms of its own sound since the last fill, the held-up time was simply lost, and
        // they're forgotten.
        if (m_samples >= g_nextCheck7214 && g_lines7214 < 80 && long7214On())
        {
            g_nextCheck7214 = m_samples + 24000u; // port 7214: twice a second
            for (int c = 0; c < 2; ++c)
                for (int v = 0; v < 24; ++v)
                {
                    const Voice &voice = m_core[c].voices[v];
                    if (voice.env.phase == 0 || m_samples - g_keyOnAt7214[c][v] < 144000u)
                        continue;
                    const uint32_t key = (voice.ssa & kAddrMask) | (static_cast<uint32_t>(c) << 31);
                    if (g_seen7214[key]++ != 0 || g_lines7214 >= 80)
                        continue;
                    ++g_lines7214;
                    std::fprintf(stderr,
                                 "[SPU2] port 7214: core %d voice %d sounding %.1f s since key-on: start 0x%05X loop 0x%05X "
                                 "now 0x%05X, looped %u times, pitch 0x%04X, adsr %04X/%04X, envelope phase %d level %d, "
                                 "auto-DMA %s (log only)\n",
                                 c, v, static_cast<double>(m_samples - g_keyOnAt7214[c][v]) / 48000.0,
                                 voice.ssa & kAddrMask, voice.lsax & kAddrMask, voice.nax & kAddrMask, g_loops7214[c][v],
                                 voice.pitch, voice.adsr1, voice.adsr2, static_cast<int>(voice.env.phase),
                                 static_cast<int>(voice.env.level), (m_core[c].admas & (1u << c)) ? "on" : "off");
                }
        }
        const uint64_t asked5206 = n;
        if (m_credit5206)
        {
            const uint64_t take = std::min(n, m_credit5206);
            m_credit5206 -= take;
            n -= take;
        }
        m_gameRun5206 += asked5206;
        m_gameRan5207 = true; // port 5207: the game has run the chip itself
        if (m_gameRun5206 >= 480u)
        {
            m_hostRun5206 = 0;
            m_credit5206 = 0;
        }
        if (n == 0)
            return;
        if (n > 48000u * 2u)
            n = 48000u * 2u; // a long jump (loading, a stall): no more than 2 s of sound
        while (n--)
            step();
    }
}

namespace ps2x::iop::detail
{
    namespace
    {
        std::atomic<Spu2 *> s_active5206{nullptr};
    }

    bool Spu2::hostFill5206(uint32_t frames)
    {
        // port 5207: the sound card's thread never waits here. If the IOP side has the chip right now, or the game
        // hasn't run the chip itself yet (start-up: the sound device opens before the IOP runs), it doesn't fill, and
        // the callback carries on as before 5206 (0092). A wait here held up SDL's device thread, and with it the
        // device opening on the main thread (black screen after "[librw] started", Ally 11-28).
        std::unique_lock<std::recursive_mutex> lock5206(m_lock5206, std::try_to_lock);
        if (!lock5206.owns_lock() || !m_clock || !m_gameRan5207)
            return false;
        // at most 250 ms ahead of the game: the game's music streams are refilled by the IOP, so playing on much
        // longer would loop old stream data; past that the old slow-down (0092) takes over again
        if (m_hostRun5206 >= 12000u)
            return false;
        // nor during a movie: its sound comes from the movie file (4823), paced by the movie player
        // port 7210 (12-06: "a change in pitch in the save menu on the stairs in the sanitarium"): the movie
        // sound source (4823) is set once, at the first movie (the logo), and stays set, so this said "a movie" for
        // the rest of the run and 5206 / 7003 never ran (no "[SPU2] port 5206" line in any 12-05 / 12-06 log): every
        // hold-up (the save list reading 41 saves: "played slower (the game behind) by 69 ms", the pickups' 100-225 ms)
        // fell to 0092's slow-down, the pitch dropping. Now it asks whether a movie plays now (the disc stream's movie
        // sound, or the PC's movie player). PS2X_7210_OFF=1: as before
        // port 7601 (12-06: "item pickups are still making the sound out there which we fixed before"): the
        // drag outdoors came back with 7210, when 5206 started running again after the first movie. 7210 is off by
        // default now (5206 stays inactive after movies, as the build the tester found fixed); PS2X_7210_ON=1 turns it on.
        static const bool s_off7210 = [] {
            const char *on = std::getenv("PS2X_7210_ON");
            const char *off = std::getenv("PS2X_7210_OFF");
            const bool o = !(on && *on == '1') || (off && *off == '1');
            std::fprintf(stderr, "[SPU2] port 7601: 7210 %s (PS2X_7210_ON=1: on)\n", o ? "off: 5206 not run after movies, as before 7210" : "on");
            return o;
        }();
        if (s_movieSound4823.load(std::memory_order_acquire))
        {
            const MovieBusyCheck busy7210 = s_off7210 ? nullptr : s_movieBusy7210.load(std::memory_order_acquire);
            if (!busy7210 || busy7210())
                return false;
        }
        frames = std::min<uint32_t>(frames, std::min<uint32_t>(4096u, static_cast<uint32_t>(12000u - m_hostRun5206)));
        // port 7212 (12-06 after 7210: "the glitchy long pickup sound came back ... but only in the outside
        // area"): the streamed sounds (rwa's streams: the outdoor ambience, music) are refilled by the IOP when the
        // SPU2 interrupts at the stream buffer's IRQ address (rwa Spu2Irq). Played on past that while the IOP is held
        // up, the voice ran into the half it hadn't refilled yet and played old stream data: a long glitchy sound.
        // Now the chip doesn't play on while an interrupt waits for the IOP, and stops at the sample that raises one;
        // the old slow-down (0092) covers the rest. Rooms without such a stream play on as 5206 did.
        // PS2X_7212_OFF=1: as 7210
        static const bool s_off7212 = [] { const char *e = std::getenv("PS2X_7212_OFF"); return e && *e == '1'; }();
        const uint16_t irqWas7212 = static_cast<uint16_t>(m_irqInfo & 0xCu);
        if (!s_off7212 && irqWas7212 != 0u && irqEnabledMask() != 0u)
        {
            static uint64_t s_held7212 = 0;
            if (s_held7212++ % 200u == 0u)
                std::fprintf(stderr, "[SPU2] port 7212: an SPU2 interrupt waits for the IOP (a stream to refill): the sound isn't played on by itself (%llu times)\n",
                             static_cast<unsigned long long>(s_held7212));
            return false;
        }
        m_hostFilling5206 = true;
        for (uint32_t i = 0; i < frames; ++i)
        {
            step();
            if (!s_off7212 && (m_irqInfo & 0xCu) != irqWas7212) // port 7212: a stream's interrupt: the IOP must refill first
            {
                frames = i + 1u;
                break;
            }
        }
        m_hostFilling5206 = false;
        // the AutoDMA input played ahead: a transfer ends when the chip has played it (0046), so it ends that much
        // sooner in IOP time too (STATX here, the DMA interrupt in the IOP through takeHostAdma5206), else after a
        // stall the next half would start late and the music stream would run dry for a moment
        for (int c = 0; c < 2; ++c)
        {
            const uint64_t ran = m_hostAdmaRun5206[c];
            m_hostAdmaRun5206[c] = 0;
            if (!ran)
                continue;
            const uint64_t now = *m_clock;
            const uint64_t pull = ran * kCyclesPerSample;
            Core &core = m_core[c];
            core.dmaEnd = core.dmaEnd > now + pull ? core.dmaEnd - pull : std::min(core.dmaEnd, now);
            m_hostAdma5206[c].fetch_add(ran, std::memory_order_acq_rel);
        }
        m_credit5206 += frames;
        m_hostRun5206 += frames;
        m_gameRun5206 = 0;
        static uint64_t s_filled = 0, s_calls = 0, s_lastReport = 0;
        s_filled += frames;
        ++s_calls;
        if (m_samples - s_lastReport >= 48000u * 5u)
        {
            std::fprintf(stderr, "[SPU2] port 5206: the sound played on by itself for %.0f ms in the last 5 s (%llu times) while the game was held up\n",
                         static_cast<double>(s_filled) / 48.0, static_cast<unsigned long long>(s_calls));
            s_lastReport = m_samples;
            s_filled = s_calls = 0;
        }
        return true;
    }

    uint64_t Spu2::takeHostAdma5206(int core) noexcept
    {
        return (core == 0 || core == 1) ? m_hostAdma5206[core].exchange(0u, std::memory_order_acq_rel) : 0u;
    }

    void spu2Active5206(Spu2 *spu) { s_active5206.store(spu, std::memory_order_release); }

    namespace
    {
        std::atomic<Spu2 *> s_chip9500{nullptr}; // port 9500
        std::atomic<bool> s_taken9500{false};
    }
    void spu2Chip9500(Spu2 *spu)
    {
        Spu2 *none = nullptr;
        s_chip9500.compare_exchange_strong(none, spu, std::memory_order_acq_rel); // the first (only) chip
    }
}

namespace ps2x::iop
{
    // port 9500: NATIVE SOUND (see iop_audio.h)
    bool native9500Take() noexcept
    {
        detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire);
        if (!spu)
            return false;
        if (!detail::s_taken9500.exchange(true, std::memory_order_acq_rel))
            spu->takeForNative9500();
        return true;
    }
    bool native9500Taken() noexcept { return detail::s_taken9500.load(std::memory_order_acquire); }
    void native9500Render(int16_t *out, size_t frames) noexcept
    {
        detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire);
        if (spu && native9500Taken())
            spu->render9500(out, static_cast<uint32_t>(frames));
        else
            std::memset(out, 0, frames * 2u * sizeof(int16_t));
    }
    uint16_t native9500Read(uint32_t offset) noexcept
    {
        detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire);
        return spu ? spu->read16(offset & 0x7FEu) : 0u;
    }
    void native9500Write(uint32_t offset, uint16_t value) noexcept
    {
        if (detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire))
            spu->write16(offset & 0x7FEu, value);
    }
    void native9500RamWrite(uint32_t byteAddr, const void *src, uint32_t bytes) noexcept
    {
        if (detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire))
            spu->ramWrite9500(byteAddr, src, bytes);
    }
    void native9500RamRead(uint32_t byteAddr, void *dst, uint32_t bytes) noexcept
    {
        if (detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire))
            spu->ramRead9500(byteAddr, dst, bytes);
        else
            std::memset(dst, 0, bytes);
    }
    uint32_t native9500VoiceNax(int core, int voice) noexcept
    {
        detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire);
        return spu ? spu->voiceNaxBytes9500(core, voice) : 0u;
    }
    bool native9500VoiceSounding(int core, int voice) noexcept
    {
        detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire);
        return spu && spu->voiceSounding9500(core, voice);
    }
    void native12501SetMix(const uint32_t music[2], const int32_t gains[3]) noexcept // port 12501
    {
        if (detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire))
            spu->setMix12501(music, gains);
    }
    bool native9501AdmaPush(int core, uint32_t iopAddr, uint32_t bytes) noexcept // port 9501
    {
        detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire);
        return spu && spu->admaPush9501(core, iopAddr, bytes);
    }
    uint32_t native9501AdmaQueued(int core) noexcept
    {
        detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire);
        return spu ? spu->admaQueued9501(core) : 0u;
    }
    bool native9501AdmaReached(int core, uint32_t &address) noexcept
    {
        detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire);
        return spu && spu->admaReached9501(core, address);
    }
    const uint8_t *native9502IopRam(uint32_t addr, uint32_t bytes) noexcept // port 9502
    {
        detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire);
        return spu ? spu->iopRam9502(addr, bytes) : nullptr;
    }
    void native9500Lock() noexcept
    {
        if (detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire))
            spu->lock9500().lock();
    }
    void native9500Unlock() noexcept
    {
        if (detail::Spu2 *spu = detail::s_chip9500.load(std::memory_order_acquire))
            spu->lock9500().unlock();
    }
}

namespace ps2x::iop
{
    bool fillAudio5206(size_t frames) noexcept
    {
        detail::Spu2 *spu = detail::s_active5206.load(std::memory_order_acquire);
        if (!spu || frames == 0)
            return false;
        return spu->hostFill5206(static_cast<uint32_t>(frames));
    }

    void setMovieBusyCheck(MovieBusyCheck check) noexcept // port 7210
    {
        detail::s_movieBusy7210.store(check, std::memory_order_release);
    }

    void setMovieSoundSource(MovieSoundSource source) noexcept // port 4823
    {
        detail::s_movieSound4823.store(source, std::memory_order_release);
    }

    void setModVoiceSource(ModVoiceSource source) noexcept // port 5204
    {
        detail::s_modVoice5204.store(source, std::memory_order_release);
    }

    size_t readAudio(int16_t *out, size_t frames) noexcept
    {
        using namespace detail;
        const uint64_t w = g_ringWrite.load(std::memory_order_acquire);
        uint64_t r = g_ringRead.load(std::memory_order_relaxed);
        if (w - r > kRingFrames)
            r = w - kRingFrames;
        const size_t n = static_cast<size_t>(std::min<uint64_t>(frames, w - r));
        for (size_t i = 0; i < n; ++i)
        {
            const uint32_t v = g_ring[(r + i) & (kRingFrames - 1u)];
            out[2 * i] = static_cast<int16_t>(v & 0xFFFFu);
            out[2 * i + 1] = static_cast<int16_t>(v >> 16);
        }
        g_ringRead.store(r + n, std::memory_order_release);
        return n;
    }

    size_t audioBuffered() noexcept
    {
        using namespace detail;
        const uint64_t w = g_ringWrite.load(std::memory_order_acquire);
        const uint64_t r = g_ringRead.load(std::memory_order_acquire);
        return static_cast<size_t>(std::min<uint64_t>(w - r, kRingFrames));
    }

    uint64_t audioProduced() noexcept
    {
        return detail::g_ringWrite.load(std::memory_order_acquire);
    }

    uint32_t audioVoiceStats(uint32_t &keyOns, uint32_t &cutOffs) noexcept // sho patch 0148
    {
        keyOns = detail::g_keyOns.exchange(0u, std::memory_order_relaxed);
        cutOffs = detail::g_cutOffs.exchange(0u, std::memory_order_relaxed);
        return detail::g_voicePeak.exchange(0u, std::memory_order_relaxed);
    }
}
