#include <cstdio>
#include "ps2x_debug_tools.h" // port 6405: repeated diagnostic lines only with debug\sho_debug.dll
#include <cstring>
#include <sstream>
#include "Common.h"
#include "CD.h"
#include "MPEG.h"
#include "runtime/ee_scheduler.h"
#include <atomic>
#include <chrono>
#include <deque>
#include <memory>
#include <vector>
#include "ps2x/iop/iop_audio.h" // port 4823
#include "ps2x_mem_5800.h"        // port 5800
bool ps2xNativeMovieShowing4825(uint64_t &serial); // port 7210 (MPEG.cpp): the PC's movie player shows one

// sho patch 0261: disc sectors read by the game's own sceCdRead / sceCdReadChain (not the movie / cutscene stream);
// FAST LOADING (ps2_runtime.cpp) watches it with the IOP's count
std::atomic<uint64_t> g_ps2xEeCdSectors{0};

namespace ps2_stubs
{
    void notifyMpegCdStreamPastEnd(); // MPEG.cpp
    bool ps2xNativeMovieSample4825(int16_t &l, int16_t &r); // MPEG.cpp (port 4825: the PC's movie player)
}

namespace ps2_stubs
{
    namespace
    {
        constexpr uint32_t kCdStreamBlocking = 1u;
        constexpr uint32_t kDvdSectorsPerSecondX1 = 675u;
        constexpr uint32_t kDvdSectorsPerSecondX4 = kDvdSectorsPerSecondX1 * 4u;
        constexpr uint64_t kNtScFieldsPerSecondNumerator = 60000u;
        constexpr uint64_t kNtScFieldsPerSecondDenominator = 1001u;

        struct CdStreamTimingState
        {
            bool initialized = false;
            bool active = false;
            bool paused = false;
            uint32_t capacitySectors = 64u;
            uint32_t bankCount = 4u;
            uint32_t sectorsPerBank = 16u;
            uint32_t sectorsPerSecond = kDvdSectorsPerSecondX4;
            uint64_t producedSectors = 0u;
            uint64_t consumedSectors = 0u;
            uint64_t productionRemainder = 0u;
            uint64_t lastVSyncTick = 0u;
        };

        uint32_t g_cdStReadTraceCount = 0u;
        // sho patch 0051: what the game's disc stream did since the last [perf] report
        struct CdStreamPerf
        {
            uint64_t okReads = 0u, okSectors = 0u, emptyReads = 0u, stoppedReads = 0u;
        };
        CdStreamPerf g_cdStreamPerf;
        CdStreamTimingState g_cdStreamTiming;

        uint64_t currentCdStreamTick(PS2Runtime *runtime)
        {
            return runtime != nullptr ? runtime->eeScheduler().currentVSyncTick() : 0u;
        }

        uint32_t dvdStreamSectorsPerSecond(uint8_t spindleControl)
        {
            switch (spindleControl)
            {
            case 2u: // SCECdSpinX1
                return kDvdSectorsPerSecondX1;
            case 3u: // SCECdSpinX2
                return kDvdSectorsPerSecondX1 * 2u;
            case 11u: // SCECdSpin1p6
                return 1080u;
            case 4u:  // SCECdSpinX4
            case 0u:  // SCECdSpinStm / max
            case 1u:  // optimized
            case 20u: // max
            default:
                return kDvdSectorsPerSecondX4;
            }
        }

        void resetCdStreamProduction(PS2Runtime *runtime)
        {
            g_cdStreamTiming.producedSectors = 0u;
            g_cdStreamTiming.consumedSectors = 0u;
            g_cdStreamTiming.productionRemainder = 0u;
            g_cdStreamTiming.lastVSyncTick = currentCdStreamTick(runtime);
        }

        uint64_t totalCdStreamSectors()
        {
            if (g_cdStreamingEndLbn == 0xFFFFFFFFu || g_cdStreamingEndLbn < g_cdStreamingLbn)
            {
                return std::numeric_limits<uint64_t>::max();
            }
            return g_cdStreamTiming.consumedSectors + static_cast<uint64_t>(g_cdStreamingEndLbn - g_cdStreamingLbn);
        }

        void updateCdStreamProduction(PS2Runtime *runtime)
        {
            if (!g_cdStreamTiming.active || g_cdStreamTiming.paused || runtime == nullptr)
            {
                return;
            }

            const uint64_t tick = currentCdStreamTick(runtime);
            if (tick <= g_cdStreamTiming.lastVSyncTick)
            {
                return;
            }

            const uint64_t elapsedTicks = tick - g_cdStreamTiming.lastVSyncTick;
            g_cdStreamTiming.lastVSyncTick = tick;

            // 59.94 Hz field clock: sectors = fields * sectors/s * 1001 / 60000.
            const uint64_t unitsPerTick = static_cast<uint64_t>(g_cdStreamTiming.sectorsPerSecond) * kNtScFieldsPerSecondDenominator;
            const uint64_t accumulated = g_cdStreamTiming.productionRemainder + elapsedTicks * unitsPerTick;
            const uint64_t elapsedProduction = accumulated / kNtScFieldsPerSecondNumerator;
            g_cdStreamTiming.productionRemainder = accumulated % kNtScFieldsPerSecondNumerator;
            if (elapsedProduction == 0u)
            {
                return;
            }

            const uint64_t buffered = g_cdStreamTiming.producedSectors - g_cdStreamTiming.consumedSectors;
            const uint64_t effectiveCapacity = std::max<uint32_t>(1u, g_cdStreamTiming.capacitySectors);
            const uint64_t space = buffered < effectiveCapacity ? effectiveCapacity - buffered : 0u;
            uint64_t newlyProduced = std::min(elapsedProduction, space);

            const uint64_t streamTotal = totalCdStreamSectors();
            if (streamTotal != std::numeric_limits<uint64_t>::max())
            {
                const uint64_t remainingToProduce = streamTotal > g_cdStreamTiming.producedSectors
                                                        ? streamTotal - g_cdStreamTiming.producedSectors
                                                        : 0u;
                newlyProduced = std::min(newlyProduced, remainingToProduce);
            }

            g_cdStreamTiming.producedSectors += newlyProduced;
            if (elapsedProduction > newlyProduced)
            {
                g_cdStreamTiming.productionRemainder = 0u;
            }
        }

        uint32_t bufferedCdStreamSectors(PS2Runtime *runtime)
        {
            updateCdStreamProduction(runtime);
            const uint64_t buffered = g_cdStreamTiming.producedSectors - g_cdStreamTiming.consumedSectors;
            return static_cast<uint32_t>(std::min<uint64_t>(buffered, std::numeric_limits<uint32_t>::max()));
        }

        uint32_t readableCdStreamSectors(PS2Runtime *runtime)
        {
            const uint32_t buffered = bufferedCdStreamSectors(runtime);
            if (buffered == 0u)
            {
                return 0u;
            }

            const uint64_t streamTotal = totalCdStreamSectors();
            if (streamTotal != std::numeric_limits<uint64_t>::max() && g_cdStreamTiming.producedSectors >= streamTotal)
            {
                return buffered;
            }

            const uint32_t bank = std::max(1u, g_cdStreamTiming.sectorsPerBank);
            return (buffered / bank) * bank;
        }

        uint64_t cdStreamWakeTickForSectors(PS2Runtime *runtime, uint32_t sectorsNeeded)
        {
            const uint64_t now = currentCdStreamTick(runtime);
            if (sectorsNeeded == 0u || g_cdStreamTiming.sectorsPerSecond == 0u)
            {
                return now;
            }

            const uint64_t requiredUnits = static_cast<uint64_t>(sectorsNeeded) * kNtScFieldsPerSecondNumerator;
            const uint64_t remainingUnits = requiredUnits > g_cdStreamTiming.productionRemainder
                                                ? requiredUnits - g_cdStreamTiming.productionRemainder
                                                : 0u;
            const uint64_t unitsPerTick = static_cast<uint64_t>(g_cdStreamTiming.sectorsPerSecond) * kNtScFieldsPerSecondDenominator;
            const uint64_t ticks = std::max<uint64_t>(1u, (remainingUnits + unitsPerTick - 1u) / unitsPerTick);
            return now + ticks;
        }

        void restartCdStreamAt(uint32_t lbn, PS2Runtime *runtime)
        {
            g_cdStreamingLbn = lbn;
            g_cdStreamingEndLbn = cdStreamingEndLbnForStart(lbn);
            resetCdStreamProduction(runtime);
        }

        // sho patch 0126: a seek on a running stream starts the movie over for the MPEG side too. The main menu's
        // video (MENUW.PSS) loops by seeking back to its first sector when it ends, with no sceCdStStart. Only
        // sceCdStStart told the MPEG side about a new stream, so after the seek it still had the old end of stream
        // (and 0013's "past the end" flag): demux took none of the new data, sceMpegIsEnd said "ended" at once and
        // the game seeked again, ~12 times a second, with the picture stopped.
        // port 4823: MOVIE SOUND FROM THE MOVIE FILE. 11-26 (thread "Get the game off PS2Recomp"): the Konami
        // logo's sound stuttered since the start of the project. The game plays a movie's sound by copying each sound
        // packet the demuxer hands it into a ring, and topping up a 24 KB (128 ms) buffer on the IOP from it once a
        // movie round (StartMovie 0x182568 -> FeedMcStream 0x181130). On the PC the demuxer (MPEG.cpp) runs only a few
        // pictures ahead, so at the logo the ring had no sound for ~260 ms and the SPU2 played its old 128 ms again.
        // Now, when the game starts its disc stream on a movie (sceCdStStart, a PSS file), the whole file is read from
        // the disc here and its sound taken out (every sound packet's data after its first word, the way the game's
        // WriteRingPacket 0x182990 takes it: the same bytes, in the same order, that the game's stream sends). While
        // the game's streamed sound (core 1's AutoDMA) plays, the SPU2 takes each sample from this copy instead,
        // counted from where the game's first played block is found in it. The game still does everything as
        // before (its stream, volume, mute, stop, pause), only the samples come from the file, so they never run
        // dry. The movie's pictures still come the old way. PS2X_4823_OFF=1: as before.
        struct MovieSound4823
        {
            uint32_t lbn = 0u, endLbn = 0u;
            std::vector<uint8_t> pcm; // 1024-byte blocks: 256 left samples then 256 right samples
        };
        std::deque<std::unique_ptr<MovieSound4823>> g_movieSounds4823; // the last few (the SPU2 may still be on one)
        std::atomic<const MovieSound4823 *> g_movieSoundActive4823{nullptr};
        std::atomic<uint32_t> g_movieSoundGen4823{0u}; // + 1 when the stream starts again (from the start or a seek)

        bool movieSoundOff4823()
        {
            static const bool off = [] { const char *e = std::getenv("PS2X_4823_OFF"); return e && *e == '1'; }();
            return off;
        }

        // the game's samples -> the file's (runs on the IOP thread, for each sample while an AutoDMA is on)
        bool movieSoundSample4823(int core, const uint8_t *block, uint32_t frame, int16_t &l, int16_t &r)
        {
            if (core != 1) // (the game streams movie sound on core 1 only)
                return false;
            if (frame == 0xFFFFFFFFu) // port 4825: no AutoDMA: the PC's movie player (MPEG.cpp), if one plays
                return ps2xNativeMovieSample4825(l, r);
            const MovieSound4823 *t = g_movieSoundActive4823.load(std::memory_order_acquire);
            static const MovieSound4823 *s_track = nullptr;
            static uint32_t s_gen = 0xFFFFFFFFu;
            static uint64_t s_played = 0u, s_calibAt = 0u, s_blocks = 0u, s_matched = 0u, s_differed = 0u, s_tries = 0u;
            static int64_t s_base = -1;
            static bool s_gaveUp = false;
            const uint32_t gen = g_movieSoundGen4823.load(std::memory_order_acquire);
            if (gen != s_gen || t != s_track)
            {
                if (s_track && s_blocks)
                    std::fprintf(stderr, "[movie sound] port 4823: played %llu blocks from the movie file (from byte %lld); the game's own blocks: %llu the same, %llu not (old ones played again)\n",
                                 static_cast<unsigned long long>(s_blocks), static_cast<long long>(s_base),
                                 static_cast<unsigned long long>(s_matched), static_cast<unsigned long long>(s_differed));
                s_gen = gen;
                s_track = t;
                s_played = s_calibAt = s_blocks = s_matched = s_differed = s_tries = 0u;
                s_base = -1;
                s_gaveUp = false;
            }
            if (!t)
                return false;
            const uint64_t k = s_played++;
            const std::vector<uint8_t> &pcm = t->pcm;
            if (s_base < 0)
            {
                // find the game's block in the file (not a silent or flat one: those match anywhere)
                if (s_gaveUp || !block || frame != 0u)
                    return false;
                bool flat = true;
                for (uint32_t i = 2u; i < 1024u && flat; i += 2u)
                    flat = block[i] == block[0] && block[i + 1u] == block[1];
                if (flat)
                    return false;
                for (size_t at = 0; at + 1024u <= pcm.size(); at += 2u)
                    if (pcm[at] == block[0] && std::memcmp(&pcm[at], block, 1024u) == 0)
                    {
                        s_base = static_cast<int64_t>(at);
                        s_calibAt = k;
                        break;
                    }
                if (s_base < 0)
                {
                    if (++s_tries >= 20u)
                    {
                        s_gaveUp = true;
                        std::fprintf(stderr, "[movie sound] port 4823: the game's sound was not found in the movie file; its own sound plays\n");
                    }
                    return false;
                }
                std::fprintf(stderr, "[movie sound] port 4823: the game's sound starts at byte %lld of the movie's sound (%zu bytes): playing it from the file\n",
                             static_cast<long long>(s_base), pcm.size());
            }
            const uint64_t n = k - s_calibAt;
            const size_t at = static_cast<size_t>(s_base) + static_cast<size_t>(n / 256u) * 1024u;
            if (at + 1024u > pcm.size())
                return false; // the file's sound is over: the game's (if any)
            if (n % 256u == 0u)
            {
                ++s_blocks;
                if (block && frame == 0u)
                {
                    if (std::memcmp(&pcm[at], block, 1024u) == 0)
                        ++s_matched;
                    else
                        ++s_differed;
                }
                // a wrong start (the first blocks hardly ever the same as the game's): look again
                if (s_blocks == 32u && s_matched < 4u)
                {
                    std::fprintf(stderr, "[movie sound] port 4823: the file's sound did not follow the game's (%llu of 32 the same): looking again\n",
                                 static_cast<unsigned long long>(s_matched));
                    s_base = -1;
                    s_blocks = s_matched = s_differed = 0u;
                    return false;
                }
            }
            const size_t i = static_cast<size_t>(n % 256u) * 2u;
            std::memcpy(&l, &pcm[at + i], 2u);
            std::memcpy(&r, &pcm[at + 512u + i], 2u);
            return true;
        }

        // port 7210: a movie plays now: the disc stream's movie sound is on, or the PC's movie player shows one
        bool movieBusy7210()
        {
            uint64_t serial = 0u;
            return g_movieSoundActive4823.load(std::memory_order_acquire) != nullptr || ps2xNativeMovieShowing4825(serial);
        }

        void movieSoundSourceSet4823()
        {
            static bool s_set = false;
            if (!s_set)
            {
                s_set = true;
                ps2x::iop::setMovieBusyCheck(&movieBusy7210); // port 7210 (before the source, so 5206 never sees one without it)
                ps2x::iop::setMovieSoundSource(&movieSoundSample4823);
            }
        }

        // the sound packets of a PSS (MPEG program stream) file, as the game's stream takes them
        // port 5801: a file on the disc read through one fixed 1 MB window, instead of read whole into RAM: the bytes
        // asked for are in RAM if they're in the window; otherwise the window moves there (read with readCdSectors from
        // the disc image or the folder, as the whole read was)
        struct DiscWindow5801
        {
            static constexpr size_t kBytes = 1u << 20; // (an MPEG packet is at most 64 KB)
            uint32_t lbn = 0;   // the file's first sector
            uint64_t size = 0;  // its size in bytes
            uint64_t start = 0; // the window: bytes [start, start + have) of the file
            size_t have = 0;
            std::vector<uint8_t> buf;
            uint64_t reloads = 0;
            Ps2xMemTracked5900 mem{PS2X_MEM_DISC_IOP}; // (port 5900's RAM counter: disc+IOP)
            ~DiscWindow5801() { mem.set(0); }

            // bytes [pos, pos + need) of the file, or nullptr when they're past its end, more than the window, or can't be read
            const uint8_t *at(uint64_t pos, size_t need)
            {
                if (pos >= start && pos + need <= start + have)
                    return buf.data() + (pos - start);
                if (pos > size || need > size - pos || need + kCdSectorSize > kBytes)
                    return nullptr;
                const uint64_t from = pos & ~static_cast<uint64_t>(kCdSectorSize - 1u);
                const uint64_t fileSectors = (size + kCdSectorSize - 1u) / kCdSectorSize;
                const uint32_t sectors = static_cast<uint32_t>(std::min<uint64_t>(kBytes / kCdSectorSize, fileSectors - from / kCdSectorSize));
                if (buf.size() != kBytes)
                {
                    buf.assign(kBytes, 0u);
                    mem.set(static_cast<int64_t>(buf.capacity()));
                }
                have = 0;
                if (!readCdSectors(lbn + static_cast<uint32_t>(from / kCdSectorSize), sectors, buf.data(),
                                   static_cast<size_t>(sectors) * kCdSectorSize))
                    return nullptr;
                start = from;
                have = static_cast<size_t>(std::min<uint64_t>(static_cast<uint64_t>(sectors) * kCdSectorSize, size - from));
                ++reloads;
                return pos + need <= start + have ? buf.data() + (pos - start) : nullptr;
            }
        };

        // port 5801: over any source of the file's bytes: the whole file in RAM, as
        // 4823 read it, or a 1 MB window on the disc; the same steps as 4823's
        template <class Source>
        bool movieSoundFromPssSource5801(const Source &src, std::vector<uint8_t> &pcm)
        {
            const uint64_t size = src.size();
            const uint8_t *q = size >= 4u ? src.at(0, 4) : nullptr;
            if (!q || q[0] != 0 || q[1] != 0 || q[2] != 1 || q[3] != 0xBAu)
                return false;
            size_t p = 0;
            while (p + 4u <= size)
            {
                if (!(q = src.at(p, 4)))
                    break; // (a read error: as far as it could be read)
                if (q[0] != 0 || q[1] != 0 || q[2] != 1)
                {
                    ++p; // (padding / lost sync: look for the next start code)
                    continue;
                }
                const uint8_t id = q[3];
                if (id == 0xB9u) // end of the program stream
                    break;
                if (id == 0xBAu) // pack header (MPEG-2: 14 bytes and stuffing; MPEG-1: 12)
                {
                    if (p + 14u > size || !(q = src.at(p, 14)))
                        break;
                    p += (q[4u] & 0xC0u) == 0x40u ? 14u + (q[13u] & 7u) : 12u;
                    continue;
                }
                if (p + 6u > size || !(q = src.at(p, 6)))
                    break;
                const size_t len = (static_cast<size_t>(q[4u]) << 8) | q[5u];
                const size_t end = static_cast<size_t>(std::min<uint64_t>(size, p + 6u + len));
                if (id == 0xBDu || (id >= 0xC0u && id <= 0xDFu)) // sound (as MPEG.cpp's isAudioStreamId)
                {
                    const uint8_t *packet = src.at(p, end - p);
                    if (!packet)
                        break;
                    const auto f = [packet, p](size_t x) { return packet[x - p]; }; // (the file's byte x)
                    size_t data = p + 6u;
                    if (data + 3u <= end && (f(data) & 0xC0u) == 0x80u) // MPEG-2 PES header
                        data += 3u + f(data + 2u);
                    else // MPEG-1: stuffing, buffer size, time stamps
                    {
                        while (data < end && f(data) == 0xFFu)
                            ++data;
                        if (data + 1u < end && (f(data) & 0xC0u) == 0x40u)
                            data += 2u;
                        if (data < end)
                            data += (f(data) & 0xF0u) == 0x20u ? 5u : (f(data) & 0xF0u) == 0x30u ? 10u : 1u;
                    }
                    if (data + 4u < end) // the game skips the first word (WriteRingPacket 0x182990)
                        pcm.insert(pcm.end(), packet + (data + 4u - p), packet + (end - p));
                }
                p = end > p ? end : p + 4u;
            }
            return pcm.size() >= 1024u;
        }
        struct WholeFile5801
        {
            const std::vector<uint8_t> &f;
            uint64_t size() const { return f.size(); }
            const uint8_t *at(uint64_t pos, size_t need) const { return pos + need <= f.size() ? f.data() + pos : nullptr; }
        };
        struct Windowed5801
        {
            DiscWindow5801 &w;
            uint64_t size() const { return w.size; }
            const uint8_t *at(uint64_t pos, size_t need) const { return w.at(pos, need); }
        };
        bool movieSoundFromPss4823(const std::vector<uint8_t> &f, std::vector<uint8_t> &pcm)
        {
            return movieSoundFromPssSource5801(WholeFile5801{f}, pcm);
        }
        bool movieSound5801Off()
        {
            static const bool off = [] { const char *e = std::getenv("PS2X_5801_OFF"); return e && *e == '1'; }();
            return off;
        }

        // the stream starts (again) at lbn: on a movie file, have its sound ready for the SPU2
        void movieSoundStart4823(uint32_t lbn, uint32_t endLbn)
        {
            if (movieSoundOff4823())
                return;
            movieSoundSourceSet4823();
            g_movieSoundGen4823.fetch_add(1u, std::memory_order_acq_rel);
            for (const auto &m : g_movieSounds4823)
                if (m->lbn == lbn && m->endLbn == endLbn)
                {
                    g_movieSoundActive4823.store(m.get(), std::memory_order_release);
                    return;
                }
            g_movieSoundActive4823.store(nullptr, std::memory_order_release);
            if (endLbn == 0xFFFFFFFFu || endLbn <= lbn || endLbn - lbn > 0x8000u) // (unknown end, or over 64 MB)
                return;
            const auto t0 = std::chrono::steady_clock::now();
            if (!movieSound5801Off())
            {
                // port 5801: the movie's sound read through a 1 MB window (DiscWindow5801), not the whole
                // file (up to 64 MB) into RAM first; the same bytes. PS2X_5801_OFF=1: the whole file, as before.
                DiscWindow5801 w;
                w.lbn = lbn;
                w.size = static_cast<uint64_t>(endLbn - lbn) * kCdSectorSize;
                auto m = std::make_unique<MovieSound4823>();
                m->lbn = lbn;
                m->endLbn = endLbn;
                if (!w.at(0, 4) || !movieSoundFromPssSource5801(Windowed5801{w}, m->pcm))
                    return;
                std::fprintf(stderr, "[movie sound] port 4823: read the movie's sound from the disc: %zu KB (%.1f s) in %.0f ms "
                                     "(through a %u KB window, %llu reads: port 5801)\n",
                             m->pcm.size() / 1024u, static_cast<double>(m->pcm.size()) / (48000.0 * 4.0),
                             std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(),
                             static_cast<unsigned>(DiscWindow5801::kBytes / 1024u), static_cast<unsigned long long>(w.reloads));
                g_movieSoundActive4823.store(m.get(), std::memory_order_release);
                g_movieSounds4823.push_back(std::move(m));
                while (g_movieSounds4823.size() > 3u)
                    g_movieSounds4823.pop_front();
                return;
            }
            std::vector<uint8_t> file(static_cast<size_t>(endLbn - lbn) * kCdSectorSize);
            struct Count5800 // port 5800: the whole movie file, while it is read for its sound, in the RAM counter
            {
                int64_t n;
                ~Count5800() { ps2xMemSub5900(PS2X_MEM_DISC_IOP, n); }
            } count5800{static_cast<int64_t>(file.size())};
            ps2xMemAdd5900(PS2X_MEM_DISC_IOP, count5800.n);
            if (!readCdSectors(lbn, endLbn - lbn, file.data(), file.size()))
                return;
            auto m = std::make_unique<MovieSound4823>();
            m->lbn = lbn;
            m->endLbn = endLbn;
            if (!movieSoundFromPss4823(file, m->pcm))
                return;
            std::fprintf(stderr, "[movie sound] port 4823: read the movie's sound from the disc: %zu KB (%.1f s) in %.0f ms\n",
                         m->pcm.size() / 1024u, static_cast<double>(m->pcm.size()) / (48000.0 * 4.0),
                         std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
            g_movieSoundActive4823.store(m.get(), std::memory_order_release);
            g_movieSounds4823.push_back(std::move(m));
            while (g_movieSounds4823.size() > 3u)
                g_movieSounds4823.pop_front();
        }

        void movieSoundStop4823()
        {
            g_movieSoundActive4823.store(nullptr, std::memory_order_release);
        }

        void restartCdStreamForSeek(uint32_t lbn, PS2Runtime *runtime)
        {
            restartCdStreamAt(lbn, runtime);
            if (g_cdStreamTiming.active)
            {
                notifyMpegCdStreamStart(runtime);
            }
            if (g_movieSoundActive4823.load(std::memory_order_acquire))
                g_movieSoundGen4823.fetch_add(1u, std::memory_order_acq_rel); // port 4823: find the game's place again
        }
    }

    CdDebugSnapshot getCdDebugSnapshot()
    {
        CdDebugSnapshot snapshot{};
        snapshot.initialized = g_cdInitialized;
        snapshot.lastError = g_lastCdError;
        snapshot.mode = g_cdMode;
        snapshot.streamingLbn = g_cdStreamingLbn;
        snapshot.streamingEndLbn = g_cdStreamingEndLbn;
        snapshot.nextPseudoLbn = g_nextPseudoLbn;
        snapshot.imageSizeBytes = g_cdImageSizeBytes;
        snapshot.imageSizeValid = g_cdImageSizeValid;
        snapshot.cdRoot = getCdRootPath();
        snapshot.cdImage = getCdImagePath();
        snapshot.imageSizePath = g_cdImageSizePath;
        snapshot.leafIndexRoot = g_cdLeafIndexRoot;
        snapshot.leafIndexBuilt = g_cdLeafIndexBuilt;
        snapshot.leafIndexCount = g_cdLeafIndex.size();
        snapshot.loosePathIndexCount = g_cdLoosePathIndex.size();

        snapshot.files.reserve(g_cdFilesByKey.size());
        for (const auto &[key, entry] : g_cdFilesByKey)
        {
            CdDebugFileEntry row{};
            row.key = key;
            row.hostPath = entry.hostPath;
            row.sizeBytes = entry.sizeBytes;
            row.baseLbn = entry.baseLbn;
            row.sectors = entry.sectors;
            snapshot.files.push_back(std::move(row));
        }
        std::sort(snapshot.files.begin(), snapshot.files.end(), [](const CdDebugFileEntry &a, const CdDebugFileEntry &b)
                  { return a.baseLbn < b.baseLbn; });
        return snapshot;
    }

    void sceCdRead(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4); // usually lbn
        const uint32_t a1 = getRegU32(ctx, 5); // usually sector count
        const uint32_t a2 = getRegU32(ctx, 6); // usually destination buffer

        struct CdReadArgs
        {
            uint32_t lbn = 0;
            uint32_t sectors = 0;
            uint32_t buf = 0;
            const char *tag = "";
        };

        auto clampReadBytes = [](uint32_t sectors, uint32_t offset) -> size_t
        {
            const uint64_t requested = static_cast<uint64_t>(sectors) * static_cast<uint64_t>(kCdSectorSize);
            if (requested == 0)
            {
                return 0;
            }

            const uint64_t maxBytes = static_cast<uint64_t>(g_ps2xRamBytes9711 - offset);
            const uint64_t clamped = std::min<uint64_t>(requested, maxBytes);
            return static_cast<size_t>(clamped);
        };

        auto tryRead = [&](const CdReadArgs &args) -> bool
        {
            const uint32_t offset = ps2xRamOff9711(args.buf);
            const size_t bytes = clampReadBytes(args.sectors, offset);
            if (bytes == 0)
            {
                return true;
            }

            const bool read = readCdSectors(args.lbn, args.sectors, rdram + offset, bytes);
            if (read)
                g_ps2xEeCdSectors.fetch_add(args.sectors, std::memory_order_relaxed); // sho patch 0261
            return read;
        };

        CdReadArgs selected{a0, a1, a2, "a0/a1/a2"};
        bool ok = tryRead(selected);

        if (!ok)
        {
            // Some game-side wrappers use a nonstandard register layout.
            // If primary decode does not resolve to a known LBN, try safe alternatives.
            // port 12100: the window's part in use, not the PS2's 32 MB
            const uint32_t kMaxReasonableSectors = (g_ps2xLimits12100 ? g_ps2xRamBytes9711 : PS2_RAM_SIZE) / kCdSectorSize; // PS2-LIMIT-KEPT: the old size only with PS2X_12100_OFF=1
            if (!isResolvableCdLbn(selected.lbn))
            {
                const std::array<CdReadArgs, 5> alternatives = {
                    CdReadArgs{a2, a1, a0, "a2/a1/a0"},
                    CdReadArgs{a0, a2, a1, "a0/a2/a1"},
                    CdReadArgs{a1, a0, a2, "a1/a0/a2"},
                    CdReadArgs{a1, a2, a0, "a1/a2/a0"},
                    CdReadArgs{a2, a0, a1, "a2/a0/a1"}};

                for (const CdReadArgs &candidate : alternatives)
                {
                    if (candidate.sectors > kMaxReasonableSectors)
                    {
                        continue;
                    }
                    if (!isResolvableCdLbn(candidate.lbn))
                    {
                        continue;
                    }

                    if (tryRead(candidate))
                    {
                        static uint32_t recoverLogCount = 0;
                        if (recoverLogCount < 16)
                        {
                            RUNTIME_LOG("[sceCdRead] recovered with alternate args " << candidate.tag
                                                                                     << " (pc=0x" << std::hex << ctx->pc
                                                                                     << " ra=0x" << getRegU32(ctx, 31)
                                                                                     << " a0=0x" << a0
                                                                                     << " a1=0x" << a1
                                                                                     << " a2=0x" << a2 << std::dec << ")" << std::endl);
                            ++recoverLogCount;
                        }
                        selected = candidate;
                        ok = true;
                        break;
                    }
                }
            }

            if (!ok)
            {
                const uint32_t offset = ps2xRamOff9711(a2);
                const size_t bytes = clampReadBytes(a1, offset);
                if (bytes > 0)
                {
                    std::memset(rdram + offset, 0, bytes);
                }

                static uint32_t unresolvedLogCount = 0;
                if (unresolvedLogCount < 32)
                {
                    std::cerr << "[sceCdRead] unresolved request pc=0x" << std::hex << ctx->pc
                              << " ra=0x" << getRegU32(ctx, 31)
                              << " a0=0x" << a0
                              << " a1=0x" << a1
                              << " a2=0x" << a2 << std::dec << std::endl;
                    ++unresolvedLogCount;
                }
            }
        }

        if (ok)
        {
            g_cdStreamingLbn = selected.lbn + selected.sectors;
            setReturnS32(ctx, 1); // command accepted/success
            return;
        }

        setReturnS32(ctx, 0);
    }

    void sceCdSync(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 0); // 0 = completed/not busy
    }

    void sceCdGetError(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, g_lastCdError);
    }

    void sceCdRI(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        TODO_NAMED("sceCdRI", rdram, ctx, runtime);
    }

    void sceCdRM(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        TODO_NAMED("sceCdRM", rdram, ctx, runtime);
    }

    void sceCdApplyNCmd(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 1);
    }

    void sceCdBreak(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 1);
    }

    void sceCdCallback(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 0);
    }

    void sceCdChangeThreadPriority(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 1);
    }

    void sceCdDelayThread(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 0);
    }

    void sceCdDiskReady(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 2);
    }

    void sceCdGetDiskType(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        // SCECdPS2DVD
        setReturnS32(ctx, 0x14);
    }

    void sceCdGetReadPos(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnU32(ctx, g_cdStreamingLbn);
    }

    void sceCdGetToc(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t tocAddr = getRegU32(ctx, 4);
        if (uint8_t *toc = getMemPtr(rdram, tocAddr))
        {
            std::memset(toc, 0, 1024);
        }
        setReturnS32(ctx, 1);
    }

    void sceCdInit(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_cdInitialized = true;
        g_lastCdError = 0;
        g_cdStreamTiming = {};
        setReturnS32(ctx, 1);
    }

    void sceCdInitEeCB(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 1);
    }

    void sceCdIntToPos(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t lsn = getRegU32(ctx, 4);
        uint32_t posAddr = getRegU32(ctx, 5);
        uint8_t *pos = getMemPtr(rdram, posAddr);
        if (!pos)
        {
            setReturnS32(ctx, 0);
            return;
        }

        uint32_t adjusted = lsn + 150;
        const uint32_t minutes = adjusted / (60 * 75);
        adjusted %= (60 * 75);
        const uint32_t seconds = adjusted / 75;
        const uint32_t sectors = adjusted % 75;

        pos[0] = toBcd(minutes);
        pos[1] = toBcd(seconds);
        pos[2] = toBcd(sectors);
        pos[3] = 0;
        setReturnS32(ctx, 1);
    }

    void sceCdMmode(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_cdMode = getRegU32(ctx, 4);
        setReturnS32(ctx, 1);
    }

    void sceCdNcmdDiskReady(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 2);
    }

    void sceCdPause(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 1);
    }

    void sceCdPosToInt(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t posAddr = getRegU32(ctx, 4);
        const uint8_t *pos = getConstMemPtr(rdram, posAddr);
        if (!pos)
        {
            setReturnS32(ctx, -1);
            return;
        }

        const uint32_t minutes = fromBcd(pos[0]);
        const uint32_t seconds = fromBcd(pos[1]);
        const uint32_t sectors = fromBcd(pos[2]);
        const uint32_t absolute = (minutes * 60 * 75) + (seconds * 75) + sectors;
        const int32_t lsn = static_cast<int32_t>(absolute) - 150;
        setReturnS32(ctx, lsn);
    }

    void sceCdReadChain(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t chainAddr = getRegU32(ctx, 4);
        bool ok = true;

        for (int i = 0; i < 64; ++i)
        {
            uint32_t *entry = reinterpret_cast<uint32_t *>(getMemPtr(rdram, chainAddr + (i * 16)));
            if (!entry)
            {
                ok = false;
                break;
            }

            const uint32_t lbn = entry[0];
            const uint32_t sectors = entry[1];
            const uint32_t buf = entry[2];
            if (lbn == 0xFFFFFFFFu || sectors == 0)
            {
                break;
            }

            uint32_t offset = ps2xRamOff9711(buf);
            size_t bytes = static_cast<size_t>(sectors) * kCdSectorSize;
            const size_t maxBytes = g_ps2xRamBytes9711 - offset;
            if (bytes > maxBytes)
            {
                bytes = maxBytes;
            }

            if (!readCdSectors(lbn, sectors, rdram + offset, bytes))
            {
                ok = false;
                break;
            }
            g_ps2xEeCdSectors.fetch_add(sectors, std::memory_order_relaxed); // sho patch 0261

            g_cdStreamingLbn = lbn + sectors;
        }

        setReturnS32(ctx, ok ? 1 : 0);
    }

    void sceCdReadClock(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t clockAddr = getRegU32(ctx, 4);
        uint8_t *clockData = getMemPtr(rdram, clockAddr);
        if (!clockData)
        {
            setReturnS32(ctx, 0);
            return;
        }

        std::time_t now = std::time(nullptr);
        std::tm localTm{};
#ifdef _WIN32
        localtime_s(&localTm, &now);
#else
        localtime_r(&now, &localTm);
#endif

        // sceCdCLOCK format (BCD fields).
        clockData[0] = 0;
        clockData[1] = toBcd(static_cast<uint32_t>(localTm.tm_sec));
        clockData[2] = toBcd(static_cast<uint32_t>(localTm.tm_min));
        clockData[3] = toBcd(static_cast<uint32_t>(localTm.tm_hour));
        clockData[4] = 0;
        clockData[5] = toBcd(static_cast<uint32_t>(localTm.tm_mday));
        clockData[6] = toBcd(static_cast<uint32_t>(localTm.tm_mon + 1));
        clockData[7] = toBcd(static_cast<uint32_t>((localTm.tm_year + 1900) % 100));
        setReturnS32(ctx, 1);
    }

    void sceCdReadIOPm(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        sceCdRead(rdram, ctx, runtime);
    }

    void sceCdSearchFile(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t fileAddr = getRegU32(ctx, 4);
        uint32_t pathAddr = getRegU32(ctx, 5);
        const std::string path = readPs2CStringBounded(rdram, pathAddr, 260);
        const std::string normalizedPath = normalizeCdPathNoPrefix(path);
        static uint32_t traceCount = 0;
        const uint32_t callerRa = getRegU32(ctx, 31);
        const bool shouldTrace = (traceCount < 128u) || ((traceCount % 512u) == 0u);
        if (shouldTrace)
        {
            RUNTIME_LOG("[sceCdSearchFile] pc=0x" << std::hex << ctx->pc
                                                  << " ra=0x" << callerRa
                                                  << " file=0x" << fileAddr
                                                  << " pathAddr=0x" << pathAddr
                                                  << " path=\"" << sanitizeForLog(path) << "\""
                                                  << std::dec << std::endl);
        }
        ++traceCount;

        if (path.empty())
        {
            static uint32_t emptyPathCount = 0;
            if (emptyPathCount < 64 || (emptyPathCount % 512u) == 0u)
            {
                std::ostringstream preview;
                preview << std::hex;
                for (uint32_t i = 0; i < 16; ++i)
                {
                    const uint8_t byte = *getConstMemPtr(rdram, pathAddr + i);
                    preview << (i == 0 ? "" : " ") << static_cast<uint32_t>(byte);
                }
                std::cerr << "[sceCdSearchFile] empty path at 0x" << std::hex << pathAddr
                          << " preview=" << preview.str()
                          << " ra=0x" << callerRa << std::dec << std::endl;
            }
            ++emptyPathCount;
            g_lastCdError = -1;
            setReturnS32(ctx, 0);
            return;
        }

        if (normalizedPath.empty())
        {
            static uint32_t emptyNormalizedCount = 0;
            if (emptyNormalizedCount < 64u || (emptyNormalizedCount % 512u) == 0u)
            {
                std::cerr << "sceCdSearchFile failed: " << sanitizeForLog(path)
                          << " (normalized path is empty, root: " << getCdRootPath().string() << ")"
                          << std::endl;
            }
            ++emptyNormalizedCount;
            g_lastCdError = -1;
            setReturnS32(ctx, 0);
            return;
        }

        CdFileEntry entry;
        bool found = registerCdFile(path, entry);
        CdFileEntry resolvedEntry = entry;
        std::string resolvedPath;

        if (!found)
        {
            static std::string lastFailedPath;
            static uint32_t samePathFailCount = 0;
            if (path == lastFailedPath)
            {
                ++samePathFailCount;
            }
            else
            {
                lastFailedPath = path;
                samePathFailCount = 1;
            }

            if (samePathFailCount <= 16u || (samePathFailCount % 512u) == 0u)
            {
                std::cerr << "sceCdSearchFile failed: " << sanitizeForLog(path)
                          << " (root: " << getCdRootPath().string()
                          << ", repeat=" << samePathFailCount << ")" << std::endl;
            }
            setReturnS32(ctx, 0);
            return;
        }

        if (!writeCdSearchResult(rdram, fileAddr, path, resolvedEntry))
        {
            g_lastCdError = -1;
            setReturnS32(ctx, 0);
            return;
        }

        g_cdStreamingLbn = resolvedEntry.baseLbn;
        g_cdStreamingEndLbn = resolvedEntry.baseLbn + resolvedEntry.sectors;
        if (shouldTrace)
        {
            RUNTIME_LOG("[sceCdSearchFile:ok] path=\"" << sanitizeForLog(path)
                                                       << "\" lsn=0x" << std::hex << resolvedEntry.baseLbn
                                                       << " size=0x" << resolvedEntry.sizeBytes
                                                       << " sectors=0x" << resolvedEntry.sectors
                                                       << std::dec << std::endl);
        }
        setReturnS32(ctx, 1);
    }

    void sceCdSeek(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        restartCdStreamAt(getRegU32(ctx, 4), runtime);
        setReturnS32(ctx, 1);
    }

    void sceCdStandby(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 1);
    }

    void sceCdStatus(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, g_cdInitialized ? 6 : 0);
    }

    void sceCdStInit(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t bufferSectors = getRegU32(ctx, 4);
        const uint32_t bankCount = getRegU32(ctx, 5);
        const uint32_t bufferAddr = getRegU32(ctx, 6);

        if (bufferSectors == 0u || bankCount == 0u || bufferAddr == 0u || bufferSectors / bankCount == 0u)
        {
            setReturnS32(ctx, 0);
            return;
        }

        g_cdStreamTiming.initialized = true;
        g_cdStreamTiming.active = false;
        g_cdStreamTiming.paused = false;
        g_cdStreamTiming.capacitySectors = bufferSectors;
        g_cdStreamTiming.bankCount = bankCount;
        g_cdStreamTiming.sectorsPerBank = std::max(1u, bufferSectors / bankCount);
        resetCdStreamProduction(runtime);
        setReturnS32(ctx, 1);
    }

    void sceCdStop(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 1);
    }

    void sceCdStPause(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PS2Runtime::recordRecentEvent(std::string("sceCdStPause a0=") + std::to_string(getRegU32(ctx, 4)));
        std::fprintf(stderr, "[sceCdStPause] a0=0x%x lbn=0x%x\n", getRegU32(ctx, 4), g_cdStreamingLbn); // sho patch 0051
        updateCdStreamProduction(runtime);
        g_cdStreamTiming.paused = true;
        setReturnS32(ctx, 1);
    }

    namespace
    {
        struct CdStReadContinuation
        {
            uint32_t requestedSectors = 0u;
            uint32_t buffer = 0u;
            uint32_t errorAddress = 0u;
            uint32_t sectorsRead = 0u;
        };

        void finishCdStRead(uint8_t *rdram, R5900Context *ctx, const CdStReadContinuation &state, int32_t error)
        {
            if (int32_t *errorOut = reinterpret_cast<int32_t *>(getMemPtr(rdram, state.errorAddress)); errorOut)
            {
                *errorOut = error;
            }
            setReturnS32(ctx, static_cast<int32_t>(state.sectorsRead));
        }

        void continueCdStRead(uint8_t *rdram,
                              R5900Context *ctx,
                              PS2Runtime *runtime,
                              CdStReadContinuation state)
        {
            if (!g_cdStreamTiming.active || state.requestedSectors == 0u)
            {
                finishCdStRead(rdram, ctx, state, 0);
                return;
            }

            for (;;)
            {
                uint32_t remaining = state.requestedSectors - state.sectorsRead;
                bool atEnd = false;
                if (g_cdStreamingEndLbn != 0xFFFFFFFFu)
                {
                    if (g_cdStreamingLbn >= g_cdStreamingEndLbn)
                    {
                        remaining = 0u;
                        atEnd = true;
                    }
                    else
                    {
                        const uint32_t streamRemaining = g_cdStreamingEndLbn - g_cdStreamingLbn;
                        if (remaining > streamRemaining)
                        {
                            remaining = streamRemaining;
                            atEnd = true;
                        }
                    }
                }

                if (remaining == 0u)
                {
                    if (atEnd || (g_cdStreamingEndLbn != 0xFFFFFFFFu && g_cdStreamingLbn >= g_cdStreamingEndLbn))
                    {
                        notifyMpegCdStreamEof(runtime);
                    }
                    finishCdStRead(rdram, ctx, state, 0);
                    return;
                }

                uint32_t available = readableCdStreamSectors(runtime);
                if (runtime == nullptr)
                {
                    available = remaining;
                }

                if (available == 0u)
                {
                    if (!runtime)
                    {
                        finishCdStRead(rdram, ctx, state, 0);
                        return;
                    }

                    const uint32_t bank = std::max(1u, g_cdStreamTiming.sectorsPerBank);
                    const uint32_t wakeSectors = std::min(remaining, bank);
                    const uint32_t buffered = bufferedCdStreamSectors(runtime);
                    const uint32_t needed = wakeSectors > buffered ? wakeSectors - buffered : 1u;
                    const uint64_t wakeTick = cdStreamWakeTickForSectors(runtime, needed);
                    runtime->eeScheduler().waitVSync(
                        wakeTick - 1u,
                        -1,
                        [rdram, runtime, state](R5900Context &resumeContext)
                        {
                            if (static_cast<int32_t>(getRegU32(&resumeContext, 2)) < 0)
                            {
                                return;
                            }
                            continueCdStRead(rdram, &resumeContext, runtime, state);
                        });
                }

                uint32_t sectors = std::min(remaining, available);
                const uint64_t destination64 = static_cast<uint64_t>(state.buffer) + static_cast<uint64_t>(state.sectorsRead) * kCdSectorSize;
                const uint32_t destination = static_cast<uint32_t>(destination64);
                const uint32_t offset = ps2xRamOff9711(destination);
                const size_t maxBytes = g_ps2xRamBytes9711 - offset;
                sectors = std::min<uint32_t>(sectors, static_cast<uint32_t>(maxBytes / kCdSectorSize));

                if (sectors == 0u)
                {
                    g_lastCdError = -1;
                    finishCdStRead(rdram, ctx, state, g_lastCdError);
                    return;
                }

                const uint32_t readLbn = g_cdStreamingLbn;
                const size_t readBytes = static_cast<size_t>(sectors) * kCdSectorSize;
                if (!readCdSectors(readLbn, sectors, rdram + offset, readBytes))
                {
                    finishCdStRead(rdram, ctx, state, g_lastCdError);
                    return;
                }

                g_cdStreamingLbn += sectors;
                if (runtime == nullptr)
                {
                    g_cdStreamTiming.producedSectors += sectors;
                }
                g_cdStreamTiming.consumedSectors += sectors;
                state.sectorsRead += sectors;
                ++g_cdStreamPerf.okReads;
                g_cdStreamPerf.okSectors += sectors;

                const bool hitStreamEnd = g_cdStreamingEndLbn != 0xFFFFFFFFu && g_cdStreamingLbn >= g_cdStreamingEndLbn;
                notifyMpegCdStreamDataProduced(static_cast<uint32_t>(readBytes), hitStreamEnd);

                if (ps2xDebugTools() && g_cdStReadTraceCount < 32u) // port 6405
                {
                    std::cerr << "[sceCdStRead] requested=" << state.requestedSectors
                              << " accumulated=" << state.sectorsRead
                              << " chunk=" << sectors
                              << " buffered=" << readableCdStreamSectors(runtime)
                              << " lbn=0x" << std::hex << readLbn
                              << " end=0x" << g_cdStreamingEndLbn
                              << std::dec << std::endl;
                    ++g_cdStReadTraceCount;
                }

                if (state.sectorsRead >= state.requestedSectors || hitStreamEnd)
                {
                    finishCdStRead(rdram, ctx, state, 0);
                    return;
                }

                // STMBLK is implemented by repeatedly consuming the stream ring.
                // If a complete bank is still available, keep draining it before
                // yielding.  Otherwise the next iteration parks on the producer.
            }
        }
    }

    void sceCdStRead(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t requestedSectors = getRegU32(ctx, 4);
        const uint32_t buffer = getRegU32(ctx, 5);
        const uint32_t mode = getRegU32(ctx, 6);
        const uint32_t errorAddress = getRegU32(ctx, 7);

        CdStReadContinuation state{};
        state.requestedSectors = requestedSectors;
        state.buffer = buffer;
        state.errorAddress = errorAddress;

        if (int32_t *errorOut = reinterpret_cast<int32_t *>(getMemPtr(rdram, errorAddress)); errorOut)
        {
            *errorOut = 0;
        }

        if (!g_cdStreamTiming.active || requestedSectors == 0u)
        {
            static uint64_t s_inactiveReads = 0u;
            if (s_inactiveReads < 20u || (s_inactiveReads % 200000u) == 0u)
            {
                std::ostringstream line;
                line << "sceCdStRead while the stream is " << (g_cdStreamTiming.active ? "active" : "STOPPED")
                     << " #" << s_inactiveReads << ": requested=" << requestedSectors << " lbn=0x" << std::hex
                     << g_cdStreamingLbn << std::dec;
                std::cerr << "[" << line.str() << "]" << std::endl;
                PS2Runtime::recordRecentEvent(line.str());
            }
            ++s_inactiveReads;
            ++g_cdStreamPerf.stoppedReads;
            setReturnS32(ctx, 0);
            return;
        }

        if (mode == kCdStreamBlocking)
        {
            continueCdStRead(rdram, ctx, runtime, state);
            return;
        }

        uint32_t remaining = requestedSectors;
        if (g_cdStreamingEndLbn != 0xFFFFFFFFu)
        {
            remaining = g_cdStreamingLbn < g_cdStreamingEndLbn
                            ? std::min(remaining, g_cdStreamingEndLbn - g_cdStreamingLbn)
                            : 0u;
        }

        const uint32_t available = runtime != nullptr
                                       ? readableCdStreamSectors(runtime)
                                       : remaining;
        const uint32_t sectors = std::min(remaining, available);
        // Past the end of the file: a real drive's stream doesn't stop there, it goes on reading the sectors
        // that follow. Games rely on that: they keep reading until demux refuses data after the movie's end
        // (Silent Hill: Origins retries an empty read forever). Return blank sectors and tell the MPEG side
        // the stream is past its end, so sceMpegDemuxPss consumes none of it and the movie ends.
        if (sectors == 0u && g_cdStreamingEndLbn != 0xFFFFFFFFu && g_cdStreamingLbn >= g_cdStreamingEndLbn &&
            requestedSectors <= 0x100u)
        {
            const uint32_t offset = ps2xRamOff9711(buffer);
            const size_t bytes = static_cast<size_t>(requestedSectors) * kCdSectorSize;
            if (offset + bytes <= g_ps2xRamBytes9711)
            {
                std::memset(rdram + offset, 0, bytes);
                notifyMpegCdStreamEof(runtime);
                notifyMpegCdStreamPastEnd();
                setReturnS32(ctx, static_cast<int32_t>(requestedSectors));
                return;
            }
        }
        if (sectors == 0u)
        {
            // why a stream read comes back empty (for hangs in a game's read loop)
            static uint64_t s_emptyReads = 0u;
            // sho patch 0110: every 50 million (was every 200,000: the menu polls an empty stream ~1 million times
            // a second, 14,000 lines a session)
            if (s_emptyReads < 20u || (s_emptyReads % 50000000u) == 0u)
            {
                std::ostringstream line;
                line << "sceCdStRead empty #" << s_emptyReads << ": active=" << g_cdStreamTiming.active
                     << " paused=" << g_cdStreamTiming.paused << " produced=" << g_cdStreamTiming.producedSectors
                     << " consumed=" << g_cdStreamTiming.consumedSectors << " remaining=" << remaining
                     << " lbn=0x" << std::hex << g_cdStreamingLbn << " end=0x" << g_cdStreamingEndLbn << std::dec
                     << " tick=" << currentCdStreamTick(runtime) << " lastTick=" << g_cdStreamTiming.lastVSyncTick
                     << " rate=" << g_cdStreamTiming.sectorsPerSecond << " cap=" << g_cdStreamTiming.capacitySectors;
                std::cerr << "[" << line.str() << "]" << std::endl;
                PS2Runtime::recordRecentEvent(line.str());
            }
            ++s_emptyReads;
            ++g_cdStreamPerf.emptyReads;
            if (g_cdStreamingEndLbn != 0xFFFFFFFFu && g_cdStreamingLbn >= g_cdStreamingEndLbn)
            {
                notifyMpegCdStreamEof(runtime);
            }
            setReturnS32(ctx, 0);
            return;
        }

        state.requestedSectors = sectors;
        continueCdStRead(rdram, ctx, runtime, state);
    }

    void sceCdStream(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 1);
    }

    void sceCdStResume(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PS2Runtime::recordRecentEvent(std::string("sceCdStResume a0=") + std::to_string(getRegU32(ctx, 4)));
        std::fprintf(stderr, "[sceCdStResume] a0=0x%x lbn=0x%x\n", getRegU32(ctx, 4), g_cdStreamingLbn); // sho patch 0051
        g_cdStreamTiming.paused = false;
        g_cdStreamTiming.lastVSyncTick = currentCdStreamTick(runtime);
        setReturnS32(ctx, 1);
    }

    void sceCdStSeek(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PS2Runtime::recordRecentEvent(std::string("sceCdStSeek a0=") + std::to_string(getRegU32(ctx, 4)));
        std::fprintf(stderr, "[sceCdStSeek] a0=0x%x lbn=0x%x\n", getRegU32(ctx, 4), g_cdStreamingLbn); // sho patch 0051
        restartCdStreamForSeek(getRegU32(ctx, 4), runtime);
        setReturnS32(ctx, 1);
    }

    void sceCdStSeekF(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PS2Runtime::recordRecentEvent(std::string("sceCdStSeekF a0=") + std::to_string(getRegU32(ctx, 4)));
        // sho patch 0110: the menu's music loops by seeking back to the same place over and over (28,000 lines a
        // session): logged the first times and when the place changes
        static uint32_t s_lastSeekF = 0xFFFFFFFFu;
        static uint32_t s_seekFLogs = 0u;
        if (getRegU32(ctx, 4) != s_lastSeekF || s_seekFLogs < 8u)
        {
            ++s_seekFLogs;
            std::fprintf(stderr, "[sceCdStSeekF] a0=0x%x lbn=0x%x\n", getRegU32(ctx, 4), g_cdStreamingLbn); // sho patch 0051
        }
        s_lastSeekF = getRegU32(ctx, 4);
        restartCdStreamForSeek(getRegU32(ctx, 4), runtime);
        setReturnS32(ctx, 1);
    }

    void sceCdStStart(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t lbn = getRegU32(ctx, 4);
        const uint32_t modeAddr = getRegU32(ctx, 5);
        uint8_t spindleControl = 0u;
        if (const uint8_t *mode = getConstMemPtr(rdram, modeAddr); mode)
        {
            spindleControl = mode[1u];
        }

        restartCdStreamAt(lbn, runtime);
        g_cdStreamTiming.active = true;
        g_cdStreamTiming.paused = false;
        g_cdStreamTiming.sectorsPerSecond = dvdStreamSectorsPerSecond(spindleControl);
        g_cdStReadTraceCount = 0u;

        notifyMpegCdStreamStart(runtime);
        movieSoundStart4823(g_cdStreamingLbn, g_cdStreamingEndLbn); // port 4823

        std::cerr << "[sceCdStStart] lbn=0x" << std::hex << g_cdStreamingLbn
                  << " endLbn=0x" << g_cdStreamingEndLbn << std::dec
                  << " rate=" << g_cdStreamTiming.sectorsPerSecond << " sectors/s"
                  << " buffer=" << g_cdStreamTiming.capacitySectors << " sectors"
                  << " bank=" << g_cdStreamTiming.sectorsPerBank << " sectors"
                  << std::endl;
        setReturnS32(ctx, 1);
    }

    void sceCdStStat(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t buffered = bufferedCdStreamSectors(runtime);
        const uint32_t bankSize = std::max(1u, g_cdStreamTiming.sectorsPerBank);
        setReturnS32(ctx, static_cast<int32_t>((buffered / bankSize) * bankSize));
    }

    void sceCdStStop(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PS2Runtime::recordRecentEvent(std::string("sceCdStStop a0=") + std::to_string(getRegU32(ctx, 4)));
        std::fprintf(stderr, "[sceCdStStop] a0=0x%x lbn=0x%x\n", getRegU32(ctx, 4), g_cdStreamingLbn); // sho patch 0051
        updateCdStreamProduction(runtime);
        g_cdStreamTiming.active = false;
        g_cdStreamTiming.paused = false;
        notifyMpegCdStreamEof(runtime);
        movieSoundStop4823(); // port 4823
        setReturnS32(ctx, 1);
    }

    // port 4825: a whole file from the disc (or the folder) by its PS2 path ("\\MOVIES\\L\\LOGOW.PSS;1"), found as
    // sceCdSearchFile finds it (port 2805's 16:9 movie, 0163's PSP movie); and the SPU2's movie sound source set
    bool ps2xReadDiscFile4825(const std::string &ps2Path, std::vector<uint8_t> &out)
    {
        movieSoundSourceSet4823();
        CdFileEntry e{};
        if (!registerCdFile(ps2Path, e) || e.sectors == 0u)
            return false;
        out.assign(static_cast<size_t>(e.sectors) * kCdSectorSize, 0u);
        if (!readCdSectors(e.baseLbn, e.sectors, out.data(), out.size()))
            return false;
        if (e.sizeBytes != 0u && e.sizeBytes < out.size())
            out.resize(e.sizeBytes);
        return true;
    }

    // port 5700: where a disc file's bytes are on the PC (in the disc image, or the file itself for a loose or PSP
    // movie), so the PC's movie player can read it a piece at a time on its own file handle instead of whole
    bool ps2xDiscFileHost5700(const std::string &ps2Path, std::filesystem::path &host, uint64_t &offset, uint64_t &size)
    {
        movieSoundSourceSet4823();
        CdFileEntry e{};
        if (!registerCdFile(ps2Path, e) || e.sectors == 0u || e.hostPath.empty())
            return false;
        host = e.hostPath;
        offset = 0u;
        if (ps2IsoEnabled() && e.baseLbn < kCdPspMovieLbnStart && host == ps2IsoImage())
            offset = static_cast<uint64_t>(e.baseLbn) * kCdSectorSize; // (read at the image's own offsets)
        size = e.sizeBytes != 0u ? e.sizeBytes : static_cast<uint64_t>(e.sectors) * kCdSectorSize;
        return true;
    }

    void sceCdSyncS(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        setReturnS32(ctx, 0);
    }

    void sceCdTrayReq(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t statusPtr = getRegU32(ctx, 5);
        if (uint32_t *status = reinterpret_cast<uint32_t *>(getMemPtr(rdram, statusPtr)); status)
        {
            *status = 0;
        }
        setReturnS32(ctx, 1);
    }
    // sho patch 0051: a [perf] line about the game's disc stream (cutscenes, movies), for freezes where a
    // cutscene stops reading
    void cdStreamPerfReport()
    {
        const CdStreamPerf p = g_cdStreamPerf;
        g_cdStreamPerf = {};
        if (!g_cdStreamTiming.active && p.okReads == 0u && p.emptyReads == 0u && p.stoppedReads == 0u)
            return;
        std::fprintf(ps2xDiagLog(), "[perf] disc stream: %s lbn=0x%x end=0x%x; %llu reads (%llu sectors), %llu empty, %llu while stopped\n",
                     !g_cdStreamTiming.active ? "stopped" : g_cdStreamTiming.paused ? "paused" : "running",
                     g_cdStreamingLbn, g_cdStreamingEndLbn, (unsigned long long)p.okReads, (unsigned long long)p.okSectors,
                     (unsigned long long)p.emptyReads, (unsigned long long)p.stoppedReads);
    }
}

void ps2xCdStreamPerfReport() { ps2_stubs::cdStreamPerfReport(); }
// sho patch 0261: a movie or cutscene is streaming from the disc (FAST LOADING stays off: those play in real time)
bool ps2xCdStreamRunning() { return ps2_stubs::g_cdStreamTiming.active && !ps2_stubs::g_cdStreamTiming.paused; }
