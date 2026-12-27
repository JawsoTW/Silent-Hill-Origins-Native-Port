/* port 13104 (12-24, the on-hold list's new unlockables: "Music Player"): PC SETTINGS > Extras > Gallery >
   MUSIC PLAYER OFF (the default) / one of the game's 75 music tracks (its MUSIC\*\*.RWS files, by file name).
   Picking a track (left / right) plays it from its start, then the next one, and so on; the game's own music is
   silent meanwhile (its music voices get gain 0 where 12501 scales them), and OFF gives it back. The track is read
   from the disc on the sound card's own handle (as the native sound's music streams, port 9500), its PS-ADPCM
   decoded here and added to the sound card's buffer (48 kHz), at MUSIC VOLUME. Not kept in sho_pc.ini.
   Needs the native sound (9500, the default); with sound=iop the player is silent.
   PS2X_13104_OFF=1: the line shows OFF and does nothing. Log lines "[audio] port 13104:". Plain C. */
#ifndef PS2X_MUSIC_13104_H
#define PS2X_MUSIC_13104_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Ps2xMusicHost13104
{
    void *(*open)(const char *gamePath, uint32_t *size);
    uint32_t (*read)(void *handle, uint32_t offset, void *dst, uint32_t bytes);
    void (*close)(void *handle);
} Ps2xMusicHost13104;

int ps2xMusic13104Available(void);
void ps2xMusic13104SetHost(const Ps2xMusicHost13104 *host); /* the native sound's file calls */
int ps2xMusic13104Count(void);
const char *ps2xMusic13104Name(int track);
int ps2xMusic13104Seconds(int track);
/* the line: -1 = OFF, else the track asked for (it starts from its beginning) */
int ps2xMusic13104Track(void);
void ps2xMusic13104Pick(int track);
/* the line's text: "OFF" or "12 SANTHEME 2:13" */
const char *ps2xMusic13104MenuText(char *buf, int n);
/* the sound card's thread: 1 while a track plays (the game's music then gets gain 0) */
int ps2xMusic13104Playing(void);
/* the sound card's thread: the track added to out (frames of stereo int16 at 48 kHz), scaled by gain (0 .. 0x8000) */
void ps2xMusic13104Mix(int16_t *out, unsigned int frames, int gain);

#ifdef __cplusplus
}
#endif
#endif
