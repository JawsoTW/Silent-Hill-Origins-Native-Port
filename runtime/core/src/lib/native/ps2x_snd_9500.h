/* port 9500: NATIVE SOUND (12-16 "Alright native sound next").
 *
 * The game's sound no longer runs on the emulated IOP. On the PS2 the game (EE) sends its sound commands to three IOP
 * modules: RWA.IRX (RenderWare Audio: the sound effect voices, the music streams, the sound RAM uploads), LIBSD.IRX
 * (the sound chip's library) and SDRDRV.IRX (the "sound remote" the movie code calls). This file is all three, as
 * plain C, on the PC: it answers the game's SIF commands the way RWA did (same answers, same order), drives the
 * sound chip (the same SPU2 chip model, 0030) directly, and plays the music files itself on the chip's own voices
 * (RWS files read from the disc a half-ring at a time, as RWA's sample streamer did).
 *
 * Plain C (12-11: new code in plain C where possible). Everything outside (game memory, the chip, the disc,
 * sending an answer to the game) comes in through Snd9500Host, filled by the C++ side (ps2x_snd_glue_9500.cpp).
 * Off switch: PS2X_9500_OFF=1 or sound=iop in sho_pc.ini (the IOP modules load and run as before).
 */
#ifndef PS2X_SND_9500_H
#define PS2X_SND_9500_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Snd9500Host
{
    /* game (EE) memory: a pointer to `bytes` bytes at addr, or 0 when not all of it is game RAM */
    uint8_t *(*ee)(uint32_t addr, uint32_t bytes);
    /* an answer to the game, as the IOP's SIF command 1 (12 words, the first 4 filled by the host); `bytes` of data
     * are written to game memory at eeDst first, as the IOP's DMA did */
    void (*answer)(const uint32_t packet[12], uint32_t eeDst, const void *data, uint32_t bytes);
    /* the sound chip: registers (offset 0x000..0x7FF from 0x1F900000), sound RAM (byte addresses) */
    uint16_t (*spuRead)(uint32_t offset);
    void (*spuWrite)(uint32_t offset, uint16_t value);
    void (*ramWrite)(uint32_t addr, const void *src, uint32_t bytes);
    void (*ramRead)(uint32_t addr, void *dst, uint32_t bytes);
    int (*voiceSounding)(int core, int voice);
    /* the chip's own lock (recursive): every call into this file runs under it */
    void (*chipLock)(int on);
    /* disc files (the game's path, e.g. "dvd:\MUSIC\M\MOTELL1.RWS"): open gives a handle and the size, 0 when missing */
    void *(*fileOpen)(const char *gamePath, uint32_t *size);
    uint32_t (*fileRead)(void *file, uint32_t offset, void *dst, uint32_t bytes);
    void (*fileClose)(void *file);
    /* IOP memory (the movie code's sound data still goes there) */
    int (*iopRead)(uint32_t addr, void *dst, uint32_t bytes);
    /* samples played since the sound started (48 kHz) */
    uint64_t (*played)(void);
    /* one line for the game log (no newline) */
    void (*log)(const char *line);
    /* port 9501: cutscene sound (sceSdBlockTrans): `bytes` of IOP memory at iopAddr queued for the core's AutoDMA
     * (1 = queued), the frames still queued, and the IOP address it plays now (1 = known). 0 = not available. */
    int (*admaPush)(int core, uint32_t iopAddr, uint32_t bytes);
    uint32_t (*admaQueued)(int core);
    int (*admaReached)(int core, uint32_t *iopAddr);
    /* port 9502: IOP memory read straight (`bytes` at iopAddr, 0 when outside it), without the IOP's own lock: this
     * file runs under the sound chip's lock, and the IOP thread takes the chip's lock while it holds its own (4816) */
    const uint8_t *(*iopPtr)(uint32_t iopAddr, uint32_t bytes);
} Snd9500Host;

void snd9500Init(const Snd9500Host *host);

/* a SIF command 0 the game sends (RwaRPCTransfer's 0x30-byte record as 12 words) with its extra data (in game
 * memory at eeData, `dataBytes` long; 0 when none). Returns 1 (taken). */
int snd9500Command(const uint32_t record[12], uint32_t eeData, uint32_t dataBytes);

/* a sceSifSetDma of the game: 1 when it was to one of the native music streams (taken; nothing goes to IOP memory) */
int snd9500SetDma(uint32_t eeSrc, uint32_t iopDst, uint32_t bytes);

/* the sound remote (the game's McCallRpc 0x2F88B0, server 0x80000701): a libsd command with its six argument words;
 * returns the answer word */
uint32_t snd9500Remote(uint32_t cmd, const uint32_t args[6]);

/* the sound card's thread, before it plays `frames` samples: music rings refilled, cutscene sound queued (9501) */
void snd9500BeforeRender(uint32_t frames);
/* port 12501: the voices the music streams hold now (bit per voice, mask[core]) */
void snd9500MusicVoices12501(uint32_t mask[2]);

#ifdef __cplusplus
}
#endif

#endif
