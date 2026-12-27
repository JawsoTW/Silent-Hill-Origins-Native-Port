#pragma once

// Sound output of the emulated SPU2 (sho patch 0030): 48 kHz stereo, 16-bit, interleaved L/R.
// The IOP side writes samples as the SPU2 produces them (in emulated time); the host's audio thread reads.

#include <cstddef>
#include <cstdint>

namespace ps2x::iop
{
    // copies up to `frames` stereo frames into `out` (2 * frames int16); returns how many were available
    size_t readAudio(int16_t *out, size_t frames) noexcept;
    // frames waiting to be read
    size_t audioBuffered() noexcept;
    // port 5206: the sound card's thread asks the chip to play on by itself for `frames` samples (into the ring) when
    // the game's sound has run dry because the game is held up. false when there is no chip.
    bool fillAudio5206(size_t frames) noexcept;
    // frames produced since start
    uint64_t audioProduced() noexcept;
    // sho patch 0148: since the last call: most SPU2 voices sounding at once (of 48), key-ons, and key-ons that cut
    // off a voice still sounding
    uint32_t audioVoiceStats(uint32_t &keyOns, uint32_t &cutOffs) noexcept;

    // port 4823: MOVIE SOUND FROM THE MOVIE FILE. The program can give the SPU2 the sound of the movie that is playing,
    // read whole from the disc. While a core's AutoDMA (streamed sound) is on, the SPU2 asks this for each sample it
    // plays: block = the 1024 bytes (256 left then 256 right samples) the game's stream gives at that moment (null when
    // it ran dry), frame = the sample in it. Return true with l / r set to play those instead of the game's.
    // port 4825: also asked with block null and frame 0xFFFFFFFF while the AutoDMA is off (the PC's movie player).
    using MovieSoundSource = bool (*)(int core, const uint8_t *block, uint32_t frame, int16_t &l, int16_t &r);
    void setMovieSoundSource(MovieSoundSource source) noexcept;
    // port 7210: whether a movie is playing right now (the source above stays set for the whole run once the first
    // movie has been seen); 5206 runs the chip on by itself only when this says no
    using MovieBusyCheck = bool (*)();
    void setMovieBusyCheck(MovieBusyCheck check) noexcept;

    // port 5204: SWAP-IN POINT FOR SOUND MODS (nothing sets it yet; mods don't load while PS2Recomp is in). When set,
    // it is asked at every key-on which sound the game is starting: core, voice, and the sound RAM address the voice
    // starts at (SSA, in halfwords; each game sound has its own), with the game's ADPCM at `ram` there. Return true with
    // `out` filled to play that sound instead (mono PCM at the rate the game's sound was made for, so the game's own
    // pitch, envelope, volume and reverb still apply). The PCM must stay valid until the voice stops or is keyed on again.
    struct ModVoiceSound
    {
        const int16_t *pcm = nullptr;
        uint32_t frames = 0;
        uint32_t loopStart = 0; // frame the loop goes back to
        bool loops = false;     // false: the voice ends at the last frame (ENDX set, as an end block does)
    };
    using ModVoiceSource = bool (*)(int core, int voice, uint32_t ssa, const uint16_t *ram, ModVoiceSound &out);
    void setModVoiceSource(ModVoiceSource source) noexcept;

    // port 9500: NATIVE SOUND. The PC's own sound code (core ps2x_snd_9500.c) drives the sound chip in place of the
    // IOP's sound modules. native9500Take unhooks the chip from IOP time (false: no chip yet); after it, the sound card's
    // thread calls native9500Render for its samples. Register offsets as the IOP's (0x000..0x7FF from 0x1F900000),
    // sound RAM addresses in bytes, NAX in bytes. Lock/Unlock hold the chip across several writes.
    bool native9500Take() noexcept;
    bool native9500Taken() noexcept;
    void native9500Render(int16_t *out, size_t frames) noexcept;
    uint16_t native9500Read(uint32_t offset) noexcept;
    void native9500Write(uint32_t offset, uint16_t value) noexcept;
    void native9500RamWrite(uint32_t byteAddr, const void *src, uint32_t bytes) noexcept;
    void native9500RamRead(uint32_t byteAddr, void *dst, uint32_t bytes) noexcept;
    uint32_t native9500VoiceNax(int core, int voice) noexcept;
    bool native9500VoiceSounding(int core, int voice) noexcept;
    // port 9501: cutscene sound (sceSdBlockTrans) into core's AutoDMA from IOP RAM; frames still queued; where it is
    bool native9501AdmaPush(int core, uint32_t iopAddr, uint32_t bytes) noexcept;
    uint32_t native9501AdmaQueued(int core) noexcept;
    bool native9501AdmaReached(int core, uint32_t &address) noexcept;
    // port 12501: MUSIC / EFFECTS / CUTSCENE VOLUME: the music streams' voices (bit per voice, per core) and the gains
    // (0 .. 0x8000) the chip uses from its next sample
    void native12501SetMix(const uint32_t music[2], const int32_t gains[3]) noexcept;
    // port 9502: IOP RAM read straight, without the IOP's lock (the native sound code runs under the chip's)
    const uint8_t *native9502IopRam(uint32_t addr, uint32_t bytes) noexcept;
    void native9500Lock() noexcept;
    void native9500Unlock() noexcept;
}
