/* port 12700 (12-24: "All settings should be right away except for a few like renderer swap and GPU swap"):
   the PSP section's settings (GEOMETRY, ROOMS, TEXTURES, SKY DOMES, ITEM / CHARACTER / TRAVIS / MONSTER MODELS,
   ANIMATIONS, SOUNDS) and BUG FIXES switched while the game runs, without a restart. The PSP data is one file
   (psp\SH_psp_v2.pak) whose changed files are put together into the SH.ARC the game sees, laid out for the settings in
   use (ps2_pak_v2.cpp layout). The game reads SH.ARC's table (where each file is, how big) once, at boot, and keeps it
   in its memory: a switch lays the archive out again for the new settings and writes the new places and sizes into
   the game's own copy of the table, found by its contents (every file's place, packed size and full size in a row).
   The game then reads the new versions the next time it loads a file: from the next room. Plain C (port rule 12-11).
   PS2X_12700_OFF=1: a PSP setting waits for the next start, as before. */
#pragma once
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int ps2xLive12700Off(void);

/* The game's copies of SH.ARC's table in ram (ramBytes long): oldHead / newHead are the archive's 20-byte header and
   count 16-byte entries {name offset, place, packed size, full size} as the game was given them (old) and for the new
   settings (new). Every copy whose places and sizes all match oldHead's gets newHead's (the name word is left as the
   game keeps it). Returns the copies changed (0: none found, nothing written); *firstAt = the first one's address. */
int ps2xLiveArcTable12700(uint8_t *ram, uint32_t ramBytes, const uint8_t *oldHead, const uint8_t *newHead, uint32_t count,
                          uint32_t *firstAt);

/* A help line that ends "At the next start." (or the same words in the game's other languages) with "From the next
   room." in that language instead; other text is returned as it is. buf: room for the new text. */
const char *ps2xLiveHelp12700(const char *text, char *buf, size_t size);

#ifdef __cplusplus
}
#endif
