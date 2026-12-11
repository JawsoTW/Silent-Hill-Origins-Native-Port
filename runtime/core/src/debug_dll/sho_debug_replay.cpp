// sho-decomp-clean port 3100: reference replays (NATIVE_RUNTIME_PLAN.md step 1).
// port 6402: moved from sho.exe (src/lib/ps2x_replay.cpp) into the debug tools DLL (debug\sho_debug.dll): sho.exe
// keeps only the calls (ps2x_replay.cpp) and the window picture; without the DLL, PS2X_REPLAY_* do nothing.
//
// Records what the current PS2Recomp build does, so every later step (native files, controller, memory card,
// threads, movies, sound, drawing) can be checked against it. Off unless one of these is set (the .bat files next
// to play.bat set them):
//     PS2X_REPLAY_RECORD=<name>   record a new replay into <exe folder>\replays\<name>\
//     PS2X_REPLAY_PLAY=<name>     play that replay's controller input back; this run's results go to
//                                 replays\<name>\play_<date>_<time>\
//     PS2X_REPLAY_SNAP=<n>        a RAM snapshot and a window picture every n pad reads (default 1800, about 30 s)
//     PS2X_REPLAY_HASH=<n>        a RAM hash line every n pad reads (default 60, about once a second)
//
// What goes in the folder:
//     pad.bin        recording only: the controller as the game read it, 32 bytes per scePadRead of port 0
//                    ("SH0PAD01", then one record per read: u32 read number, the 32 bytes the game got)
//     ram_hash.txt   "read <n> vsync <v> hash <16 hex>": a 64-bit hash of the 32 MB game RAM every PS2X_REPLAY_HASH reads
//     ram_<n>.bin    the whole 32 MB game RAM at read n (every PS2X_REPLAY_SNAP reads)
//     shot_<n>.png   the window as shown at read n (the next frame drawn after it)
//     audio.wav      everything the sound chip played, 48 kHz stereo (as it left the SPU2, before the PC's volume)
//     saves\         the .sav files as they were when the game closed
//     replay.txt     when, which disc, sho_pc.ini and decomp.ini as they were
//
// Playing back: the recorded 32 bytes replace what the controller gives, read for read, from the first pad read on;
// when the recording runs out, the controller works again ("[replay] finished" in the log). The PC keys (F-keys,
// fast-forward) are not recorded. Compare two runs with tools\replay_compare.py <recording folder> <play folder>.
//
// The PS2Recomp build runs the game on several host threads (the game, the IOP, the GS), so two runs of the same
// input need not give the same RAM: the hash lines show from which read on they part. That is what this measures.
// [replay] lines in sho_run.log say what happens.

#include "sho_debug_internal.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <system_error>
#include <vector>

namespace
{
    namespace fs = std::filesystem;
    constexpr uint32_t PS2_RAM_SIZE = 32u * 1024u * 1024u; // (runtime/ps2_memory_constants.h)

    // port 6402: what sho.exe gave (ps2x_debug_api.h)
    std::string ps2xUserDir() { return shodebug::g_host->userDir(); }
    const char *envGet(const char *name) { return shodebug::env(name); }
    void setTap(void (*tap)(int16_t, int16_t)) { shodebug::g_host->setSoundTap(tap); }

    enum class Mode
    {
        Off,
        Record,
        Play
    };

    struct Replay
    {
        Mode mode = Mode::Off;
        fs::path dir;           // where this run's results go
        fs::path recording;     // replays\<name> (pad.bin is read from / written to here)
        uint32_t snapEvery = 1800u;
        uint32_t hashEvery = 60u;
        uint64_t reads = 0;     // scePadRead calls of port 0 so far
        std::FILE *pad = nullptr;
        std::FILE *hashes = nullptr;
        std::vector<uint8_t> played; // play: the recording's records
        size_t playedCount = 0;
        bool finishedLogged = false;
        // sound
        std::mutex audioMutex;
        std::vector<int16_t> audio; // interleaved L R, written out in pieces
        std::FILE *wav = nullptr;
        uint64_t wavFrames = 0;
        bool finished = false;
    };

    Replay &replay()
    {
        static Replay s;
        return s;
    }

    std::atomic<uint64_t> g_vsyncs{0};
    std::mutex g_shotMutex;
    std::string g_shotPending; // the next window picture's file, taken by the main loop

    uint32_t envNumber(const char *name, uint32_t fallback)
    {
        const char *e = envGet(name);
        if (!e || !*e)
            return fallback;
        const unsigned long v = std::strtoul(e, nullptr, 10);
        return v == 0ul ? fallback : static_cast<uint32_t>(v);
    }

    std::string stamp(const char *format)
    {
        const std::time_t now = std::time(nullptr);
        const std::tm tm = *std::localtime(&now); // only the game thread and start-up ask
        char text[64];
        std::strftime(text, sizeof text, format, &tm);
        return text;
    }

    // a fast 64-bit hash of the game RAM, 8 bytes at a time
    uint64_t ramHash(const uint8_t *ram)
    {
        uint64_t h = 0xCBF29CE484222325ull;
        for (uint32_t i = 0; i < PS2_RAM_SIZE; i += 8u)
        {
            uint64_t w;
            std::memcpy(&w, ram + i, 8);
            h = (h ^ w) * 0x100000001B3ull;
            h ^= h >> 29;
        }
        return h;
    }

    void writeWavHeader(std::FILE *f, uint64_t frames)
    {
        const uint32_t dataBytes = static_cast<uint32_t>(std::min<uint64_t>(frames * 4u, 0xFFFFFFFFull - 36u));
        uint8_t h[44];
        auto u32 = [&](int at, uint32_t v) { for (int i = 0; i < 4; ++i) h[at + i] = static_cast<uint8_t>(v >> (8 * i)); };
        auto u16 = [&](int at, uint16_t v) { h[at] = static_cast<uint8_t>(v); h[at + 1] = static_cast<uint8_t>(v >> 8); };
        std::memcpy(h, "RIFF", 4);
        u32(4, 36u + dataBytes);
        std::memcpy(h + 8, "WAVEfmt ", 8);
        u32(16, 16u);
        u16(20, 1u);          // PCM
        u16(22, 2u);          // stereo
        u32(24, 48000u);      // the SPU2's rate
        u32(28, 48000u * 4u); // bytes per second
        u16(32, 4u);
        u16(34, 16u);
        std::memcpy(h + 36, "data", 4);
        u32(40, dataBytes);
        std::fseek(f, 0, SEEK_SET);
        std::fwrite(h, 1, sizeof h, f);
        std::fseek(f, 0, SEEK_END);
    }

    void audioTap(int16_t left, int16_t right)
    {
        Replay &r = replay();
        std::lock_guard<std::mutex> lock(r.audioMutex);
        if (r.finished)
            return;
        r.audio.push_back(left);
        r.audio.push_back(right);
    }

    // the sound so far to audio.wav (header kept up to date, so a run that crashes still leaves a playable file)
    void flushAudio()
    {
        Replay &r = replay();
        std::vector<int16_t> piece;
        {
            std::lock_guard<std::mutex> lock(r.audioMutex);
            piece.swap(r.audio);
        }
        if (!r.wav || piece.empty())
            return;
        std::fwrite(piece.data(), sizeof(int16_t), piece.size(), r.wav);
        r.wavFrames += piece.size() / 2u;
        writeWavHeader(r.wav, r.wavFrames);
        std::fflush(r.wav);
    }

    fs::path savesDir()
    {
        if (const char *e = envGet("PS2X_SAVE_DIR"); e && *e)
            return fs::path(e);
        if (const char *e = envGet("PS2X_MC_ROOT"); e && *e)
            return fs::path(e);
        return fs::path(ps2xUserDir()) / "gamedata" / "saves";
    }

    void copyIfThere(const fs::path &from, const fs::path &to)
    {
        std::error_code ec;
        if (fs::exists(from, ec))
            fs::copy_file(from, to, fs::copy_options::overwrite_existing, ec);
    }

    void finish()
    {
        Replay &r = replay();
        if (r.mode == Mode::Off || r.finished)
            return;
        flushAudio();
        {
            std::lock_guard<std::mutex> lock(r.audioMutex);
            r.finished = true;
        }
        setTap(nullptr);
        if (r.wav)
            std::fclose(r.wav), r.wav = nullptr;
        if (r.pad)
            std::fclose(r.pad), r.pad = nullptr;
        if (r.hashes)
            std::fclose(r.hashes), r.hashes = nullptr;
        std::error_code ec;
        const fs::path saves = r.dir / "saves";
        fs::create_directories(saves, ec);
        for (const auto &e : fs::directory_iterator(savesDir(), ec))
            if (e.is_regular_file(ec) && e.path().extension() == ".sav")
                copyIfThere(e.path(), saves / e.path().filename());
        std::fprintf(stderr, "[replay] done: %llu pad reads, %.1f s of sound, results in %s (port 3100)\n",
                     static_cast<unsigned long long>(r.reads), static_cast<double>(r.wavFrames) / 48000.0,
                     r.dir.string().c_str());
    }
}

// sho-decomp-clean port 3100: called once at start (PS2Runtime::run)
static void replayInstall()
{
    Replay &r = replay();
    const char *rec = envGet("PS2X_REPLAY_RECORD");
    const char *play = envGet("PS2X_REPLAY_PLAY");
    const bool recording = rec && *rec;
    const bool playing = !recording && play && *play;
    if (!recording && !playing)
        return;
    r.snapEvery = envNumber("PS2X_REPLAY_SNAP", 1800u);
    r.hashEvery = envNumber("PS2X_REPLAY_HASH", 60u);
    r.recording = fs::path(ps2xUserDir()) / "replays" / (recording ? rec : play);
    std::error_code ec;
    if (recording)
    {
        r.dir = r.recording;
        if (fs::exists(r.dir / "pad.bin", ec))
        {
            // never write over an earlier recording: this one gets the time in its name
            r.recording = r.dir = fs::path(r.dir.string() + "_" + stamp("%Y%m%d_%H%M%S"));
        }
        fs::create_directories(r.dir, ec);
        r.pad = std::fopen((r.dir / "pad.bin").string().c_str(), "wb");
        if (!r.pad)
        {
            std::fprintf(stderr, "[replay] can't write %s: not recording (port 3100)\n", (r.dir / "pad.bin").string().c_str());
            return;
        }
        std::fwrite("SH0PAD01", 1, 8, r.pad);
        r.mode = Mode::Record;
    }
    else
    {
        std::ifstream in(r.recording / "pad.bin", std::ios::binary);
        std::vector<uint8_t> all((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        if (all.size() < 8u || std::memcmp(all.data(), "SH0PAD01", 8) != 0)
        {
            std::fprintf(stderr, "[replay] %s is not a recording (no pad.bin): playing normally (port 3100)\n",
                         r.recording.string().c_str());
            return;
        }
        r.played.assign(all.begin() + 8, all.end());
        r.playedCount = r.played.size() / 36u;
        r.dir = r.recording / ("play_" + stamp("%Y%m%d_%H%M%S"));
        fs::create_directories(r.dir, ec);
        r.mode = Mode::Play;
    }
    r.hashes = std::fopen((r.dir / "ram_hash.txt").string().c_str(), "w");
    r.wav = std::fopen((r.dir / "audio.wav").string().c_str(), "wb");
    if (r.wav)
    {
        writeWavHeader(r.wav, 0);
        setTap(audioTap);
    }
    {
        std::ofstream info(r.dir / "replay.txt");
        info << (r.mode == Mode::Record ? "recorded " : "played ") << stamp("%Y-%m-%d %H:%M:%S") << "\n";
        if (r.mode == Mode::Play)
            info << "recording: " << r.recording.string() << " (" << r.playedCount << " pad reads)\n";
        info << "RAM hash every " << r.hashEvery << " pad reads, snapshot every " << r.snapEvery << "\n";
        for (const char *e : {"PS2X_ISO", "PS2X_FILES", "PS2X_PAD", "PS2X_SAVES", "PS2X_FAST_LOADING"})
            if (const char *v = envGet(e))
                info << e << "=" << v << "\n";
    }
    copyIfThere(fs::path(ps2xUserDir()) / "sho_pc.ini", r.dir / "sho_pc.ini");
    copyIfThere(fs::path(ps2xUserDir()) / "decomp.ini", r.dir / "decomp.ini");
    // (port 6402: finish() runs at the game's close through onShutdown: sho.exe ends with _Exit, which skipped the
    // atexit this was before)
    std::fprintf(stderr, "[replay] %s %s: RAM hash every %u pad reads, RAM + picture every %u (port 3100)\n",
                 r.mode == Mode::Record ? "recording into" : "playing back, results in", r.dir.string().c_str(),
                 r.hashEvery, r.snapEvery);
}

// sho-decomp-clean port 3100: every scePadRead (Kernel/Stubs/Pad.cpp), with the 32 bytes the game gets, before the
// PC's own uses of them (2600, 2700). Play mode puts the recorded input in their place.
static void replayOnPadRead(uint8_t *rdram, uint8_t *data, int port, int slot)
{
    Replay &r = replay();
    if (r.mode == Mode::Off || r.finished || port != 0 || slot != 0 || !data)
        return;
    const uint64_t n = r.reads++;
    if (r.mode == Mode::Record)
    {
        const uint32_t n32 = static_cast<uint32_t>(n);
        std::fwrite(&n32, 4, 1, r.pad);
        std::fwrite(data, 1, 32, r.pad);
        if ((n & 63u) == 63u)
            std::fflush(r.pad);
    }
    else if (n < r.playedCount)
    {
        // the recorded bytes as the game got them (mode byte included: the recording and this run start alike)
        std::memcpy(data, r.played.data() + n * 36u + 4u, 32);
    }
    else if (!r.finishedLogged)
    {
        r.finishedLogged = true;
        std::fprintf(stderr, "[replay] finished: all %zu recorded pad reads played, the controller works again (port 3100)\n",
                     r.playedCount);
    }

    if (rdram && r.hashes && n % r.hashEvery == 0u)
    {
        std::fprintf(r.hashes, "read %llu vsync %llu hash %016llx\n", static_cast<unsigned long long>(n),
                     static_cast<unsigned long long>(g_vsyncs.load(std::memory_order_relaxed)),
                     static_cast<unsigned long long>(ramHash(rdram)));
        std::fflush(r.hashes);
        flushAudio();
    }
    if (rdram && n != 0u && n % r.snapEvery == 0u)
    {
        char name[32];
        std::snprintf(name, sizeof name, "ram_%06llu.bin", static_cast<unsigned long long>(n));
        if (std::FILE *f = std::fopen((r.dir / name).string().c_str(), "wb"))
        {
            std::fwrite(rdram, 1, PS2_RAM_SIZE, f);
            std::fclose(f);
        }
        std::snprintf(name, sizeof name, "shot_%06llu.png", static_cast<unsigned long long>(n));
        std::lock_guard<std::mutex> lock(g_shotMutex);
        g_shotPending = (r.dir / name).string();
    }
}

// sho-decomp-clean port 3100: the main loop's frame count (for the hash lines)
static void replayOnFrame()
{
    g_vsyncs.fetch_add(1u, std::memory_order_relaxed);
}

// sho-decomp-clean port 3100: the main loop asks this before it shows a frame: a file name when the window
// picture for a snapshot is due (then the loop saves the window there), else empty
static int replayTakeShot(char *out, uint32_t outSize)
{
    if (replay().mode == Mode::Off || !out || outSize == 0u)
        return 0;
    std::lock_guard<std::mutex> lock(g_shotMutex);
    if (g_shotPending.empty() || g_shotPending.size() + 1u > outSize)
        return 0;
    std::memcpy(out, g_shotPending.c_str(), g_shotPending.size() + 1u);
    g_shotPending.clear();
    return 1;
}

namespace shodebug
{
    void installReplay(Ps2xDebugTools &t)
    {
        t.replayInstall = replayInstall;
        t.replayOnPadRead = replayOnPadRead;
        t.replayTakeShot = replayTakeShot;
        t.replayOnFrame = replayOnFrame;
    }
    void replayShutdown() { finish(); }
}
