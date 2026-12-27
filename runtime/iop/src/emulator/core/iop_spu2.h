#pragma once

// SPU2 (sho patch 0030): the PS2's sound processor, clocked by IOP cycles (768 per 48 kHz sample).
// Two cores of 24 ADPCM voices each (ADSR envelopes, pitch, noise, pitch modulation), the core mixer
// (core 0's output feeds core 1's external input, core 1 goes to the speakers), reverb, the address-hit
// IRQ, manual (STD port) and DMA transfers to/from sound RAM, and AutoDMA (ADMA) PCM input.
// Finished stereo samples go to a ring buffer the host's audio output reads (ps2x/iop/iop_audio.h).

#include <atomic>
#include <cstdint>
#include <deque>
#include <mutex>
#include <vector>

#include "ps2x_mem_5700.h" // port 5703

namespace ps2x::iop::detail
{
    class Spu2
    {
    public:
        // sho patch 0152: 8 MB, not the PS2's 2 MB, so the PSP's full-rate sound fits (the game's sound RAM pool is extended
        // past 0x200000 by the runtime; addresses below 2 MB behave as before). Address registers keep 6 high bits.
        static constexpr uint32_t kRamHalfwords = 1u << 22;   // 8 MB
        static constexpr uint32_t kAddrHiMask = 0x3Fu;
        static constexpr uint32_t kCyclesPerSample = 768u;    // 36.864 MHz / 48 kHz

        Spu2();
        void reset();

        // the IOP's cycle counter (SPU2 time follows it) and the memory change counter (bumped when SPU2 state
        // a polling guest loop could be waiting on changes: ENDX, IRQ flags, DMA completion)
        void bind(const uint64_t *clock, uint64_t *changeGeneration);

        // offset = physical address - 0x1F900000 (0x000..0x7FF)
        [[nodiscard]] uint16_t read16(uint32_t offset);
        void write16(uint32_t offset, uint16_t value);

        // IOP DMA channel 4 (core 0) / 7 (core 1). Returns how many IOP cycles until the transfer completes.
        uint64_t dmaToSpu(int core, const uint8_t *source, uint32_t bytes);
        uint64_t dmaFromSpu(int core, uint8_t *destination, uint32_t bytes);
        // port 4814: the IOP RAM address the AutoDMA of a core has reached, like the DMA channel's MADR on the PS2:
        // the start of the block playing now (blocks of 256 left + 256 right samples). false when AutoDMA is off or
        // nothing is queued (the register then keeps what was written).
        bool admaReached(int core, const uint8_t *ramBase, uint32_t &address);
        // port 4816 (log only): IOP RAM written from outside (the EE's SIF DMA): noted when it lands in a streamed
        // sound buffer, so a repeated block can say when the game last sent sound
        void noteOutsideWrite4816(const uint8_t *ramBase, uint32_t phys, uint32_t size);
        void notePositionAsked4820(int core, uint32_t answer); // port 4820 (log only)

        // generate samples up to the current IOP time
        void advance();
        // an address-hit interrupt for a core whose IRQ is enabled is waiting to be delivered
        [[nodiscard]] bool irqPending() const noexcept { return m_irqPending.load(std::memory_order_acquire); }
        void clearIrqPending() noexcept { m_irqPending.store(false, std::memory_order_release); }
        // sho patch 5206: called on the sound card's thread when the game's sound has run (nearly) dry because the game
        // is held up (a long frame, a stall): the chip plays on by itself for `frames` samples, as the PS2's does while
        // its EE is busy. Those samples are taken off what the IOP's time asks for next while sound is piled up ahead.
        bool hostFill5206(uint32_t frames);
        // port 5206: AutoDMA frames a core played on the sound card's thread since the last call (the IOP pulls its
        // SPU2 DMA interrupt that much earlier)
        uint64_t takeHostAdma5206(int core) noexcept;
        // cores with their IRQ enabled (bit 0/1)
        [[nodiscard]] uint32_t irqEnabledMask() const noexcept;
        // upper bound on IOP cycles before something the guest might wait on can happen
        [[nodiscard]] uint64_t cyclesToNextEvent() const noexcept;
        [[nodiscard]] uint64_t samplesGenerated() const noexcept { return m_samples; }
        // raise a core's IRQ as if playback reached IRQA (fallback when nothing hits it, see iop_emulator.cpp)
        bool forceIrq(int core);

        // port 9500: NATIVE SOUND. The PC's own sound code (core ps2x_snd_9500.c) drives this chip in place of the IOP's
        // LIBSD / SDRDRV / RWA. takeForNative9500 unhooks the chip from the IOP's clock (advance() then does nothing);
        // render9500 plays `frames` samples straight into the sound card's buffer (no ring, no catching up).
        void takeForNative9500();
        void render9500(int16_t *out, uint32_t frames);
        [[nodiscard]] uint32_t voiceNaxBytes9500(int c, int v);
        [[nodiscard]] bool voiceSounding9500(int c, int v);
        void ramWrite9500(uint32_t byteAddr, const void *src, uint32_t bytes);
        void ramRead9500(uint32_t byteAddr, void *dst, uint32_t bytes);
        std::recursive_mutex &lock9500() noexcept { return m_lock5206; }
        // port 9501: the streamed sound of cutscenes (sceSdBlockTrans) played natively: the IOP RAM the AutoDMA reads,
        // a piece of it queued as the DMA would, the frames still queued, and the IOP address playing now
        void setIopRam9501(const uint8_t *ram, uint32_t bytes) noexcept { m_iopRam9501 = ram; m_iopRamBytes9501 = bytes; }
        bool admaPush9501(int c, uint32_t iopAddr, uint32_t bytes);
        [[nodiscard]] uint32_t admaQueued9501(int c);
        bool admaReached9501(int c, uint32_t &address);
        // port 9502: `bytes` of IOP RAM at addr, read straight (no IOP lock); nullptr when outside it
        [[nodiscard]] const uint8_t *iopRam9502(uint32_t addr, uint32_t bytes) const noexcept
        {
            return m_iopRam9501 && addr < m_iopRamBytes9501 && bytes <= m_iopRamBytes9501 - addr ? m_iopRam9501 + addr : nullptr;
        }
        // port 12501: MUSIC / EFFECTS / CUTSCENE VOLUME: the voices the music streams play (bit per voice, per core)
        // and the three gains (0 .. 0x8000, 0x8000 = untouched), set before each render9500 by the native sound
        void setMix12501(const uint32_t music[2], const int32_t gains[3]) noexcept
        {
            m_music12501[0] = music[0];
            m_music12501[1] = music[1];
            for (int k = 0; k < 3; ++k)
                m_gain12501[k] = gains[k] < 0 ? 0 : gains[k] > 0x8000 ? 0x8000 : gains[k];
        }

    private:
        int16_t *m_render9500 = nullptr; // port 9500: where step() writes while render9500 runs
        uint32_t m_music12501[2] = {0, 0};                 // port 12501
        int32_t m_gain12501[3] = {0x8000, 0x8000, 0x8000}; // port 12501: music, effects, cutscene
        const uint8_t *m_iopRam9501 = nullptr; // port 9501
        uint32_t m_iopRamBytes9501 = 0;
        struct Envelope
        {
            int32_t level = 0;      // 0..0x7FFF
            int32_t counter = 0;
            int phase = 0;          // 0 off, 1 attack, 2 decay, 3 sustain, 4 release
        };
        struct Volume
        {
            uint16_t reg = 0;
            int32_t value = 0;      // current, -0x8000..0x7FFF
            int32_t counter = 0;
            void set(uint16_t r);
            void tick();
        };
        struct Voice
        {
            Volume volL, volR;
            uint16_t pitch = 0;
            uint16_t adsr1 = 0, adsr2 = 0;
            uint32_t ssa = 0, lsax = 0, nax = 0;
            bool lsaxWritten = false;
            Envelope env;
            int16_t decoded[28] = {};
            int decodedIndex = 28;  // next sample in decoded[] (28 = need a block)
            uint8_t blockFlags = 0;
            int32_t prev1 = 0, prev2 = 0;
            int32_t history[4] = {};
            uint32_t counter = 0;   // pitch accumulator (0x1000 = one source sample)
            int32_t out = 0;        // last output (after envelope), for pitch modulation
            bool keyOnPending = false;
            // port 5204: a mod's sound playing in place of the game's ADPCM (pcm null: the game's own)
            const int16_t *modPcm = nullptr;
            uint32_t modFrames = 0, modLoop = 0, modPos = 0;
            bool modLoops = false;
        };
        struct Core
        {
            Voice voices[24];
            uint32_t pmon = 0, non = 0, vmixl = 0, vmixel = 0, vmixr = 0, vmixer = 0, endx = 0;
            uint16_t mmix = 0, attr = 0, admas = 0;
            uint64_t dmaEnd = 0;     // IOP cycle the running DMA transfer completes
            uint32_t irqa = 0, tsa = 0;
            Volume mvolL, mvolR;
            int16_t evolL = 0, evolR = 0, avolL = 0, avolR = 0, bvolL = 0, bvolR = 0;
            // reverb
            uint32_t esa = 0, eea = 0;
            uint32_t rvAddr[22] = {};   // 0x2E4..0x338: APF1/APF2 sizes and the buffer offsets
            int16_t rvCoef[10] = {};    // 0x774..0x786
            uint32_t rvPos = 0;
            int32_t rvInL = 0, rvInR = 0, rvOutL = 0, rvOutR = 0, rvPrevOutL = 0, rvPrevOutR = 0;
            // sho patch 5202: the reverb's 39-tap down/up sampling filters (each line twice, so 39 in a row can be read)
            int16_t rvDown5202[2][128] = {};
            int16_t rvUp5202[2][128] = {};
            uint32_t rvBufPos5202 = 0;
            // noise
            int32_t noiseTimer = 0;
            uint16_t noiseLevel = 1;
            // AutoDMA input (sho patch 0059: read from IOP RAM as it plays, not copied when the DMA starts)
            struct AdmaSegment
            {
                const uint8_t *src;  // blocks of 256 left then 256 right samples
                uint32_t frames;
            };
            std::deque<AdmaSegment> adma;
            uint32_t admaPos = 0;    // frames of the front segment already played
            size_t admaQueued = 0;   // frames not yet played
            uint32_t inputPos = 0;
            int32_t outL = 0, outR = 0;
        };

        uint16_t readReg(uint32_t offset);
        uint64_t dmaStarted(Core &c, uint64_t cycles);
        void step();                            // one 48 kHz sample
        void mixCore(int c, int32_t extL, int32_t extR);
        void admaBlockCheck4815(int c, const uint8_t *block, uint32_t segFrames); // port 4815 (log)
        struct Feed4816
        {
            const uint8_t *ramBase = nullptr;
            uint64_t lastSample = 0, writes = 0;
            uint32_t lastAddr = 0, lastSize = 0;
            bool any = false;
            // port 4820: the game asking where the sound has got to (the DMA address), since its last send
            uint64_t asks = 0, lastAskSample = 0;
            uint32_t lastAnswer = 0;
            bool asked = false;
        } m_feed4816[2];
        int32_t voiceSample(Core &core, int c, int v);
        void fetchBlock(Core &core, int c, Voice &voice);
        void envelopeTick(Voice &voice);
        void keyOn(int c, int v);
        void keyOff(int c, int v);
        void reverb(Core &core, int32_t inL, int32_t inR, int32_t &outL, int32_t &outR);
        uint32_t rvIndex(const Core &core, uint32_t offset, int32_t delta = 0) const;
        void reverb5202(Core &core, int32_t inL, int32_t inR, int32_t &outL, int32_t &outR); // sho patch 5202
        void checkIrq(uint32_t address);
        void checkIrqRange(uint32_t address, uint32_t count);
        void writeRam(uint32_t address, uint16_t value);
        void changed() noexcept
        {
            if (m_hostFilling5206)
                m_changedLater5206.store(true, std::memory_order_release); // port 5206: told on the IOP's side
            else if (m_changeGen)
                ++*m_changeGen;
        }
        std::recursive_mutex m_lock5206;      // port 5206: the IOP side and the sound card's thread both run the chip
        bool m_hostFilling5206 = false;
        std::atomic<bool> m_changedLater5206{false};
        uint64_t m_hostRun5206 = 0, m_gameRun5206 = 0; // how far the sound card's thread ran on since the game last made 10 ms
        uint64_t m_credit5206 = 0;
        bool m_gameRan5207 = false; // port 5207
        uint64_t m_hostAdmaRun5206[2] = {0, 0};
        std::atomic<uint64_t> m_hostAdma5206[2] = {0, 0};            // samples made on the sound card's thread, not yet asked for by IOP time

        std::vector<uint16_t> m_ram;
        Ps2xMemTracked5900 m_mem5703{PS2X_MEM_AUDIO}; // port 5703: the chip's sound RAM and state in the RAM counter
        Core m_core[2];
        uint16_t m_regs[0x400] = {};    // raw register file (reads of registers not modelled)
        uint16_t m_irqInfo = 0;         // 0x7C2: bit 2 core 0, bit 3 core 1
        const uint64_t *m_clock = nullptr;
        uint64_t *m_changeGen = nullptr;
        uint64_t m_lastCycle = 0;
        uint64_t m_samples = 0;
        uint32_t m_outPos = 0;
        std::atomic<bool> m_irqPending{false};
        bool m_reverbOn = true;
        bool m_outputOn = true;
    };

    void spu2Active5206(Spu2 *spu); // port 5206: the chip the sound card's thread may run
    void spu2Chip9500(Spu2 *spu);   // port 9500: the IOP's chip, for the native sound code

    // ring buffer between the SPU2 (IOP side) and the host's audio thread
    void spu2PushAudio(int16_t left, int16_t right);
}
