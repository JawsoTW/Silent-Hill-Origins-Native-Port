/* port 13300 (12-24: start the on-hold list; mod loading was held until PS2Recomp was gone, and it is): the
   MOD LOADER. Plain C, used by the game (sho) and the launcher (its Mods tab, port 13304).

   A mod is one folder in mods\ next to sho.exe (Linux: next to the game's settings, PS2X_HOME) with a mod.ini:

       mods\
         mod_order.txt          which mods are on, one folder name a line, the top one wins
         my_mod\
           mod.ini              [mod] id, name, version, author, description, game, needs_api; [needs] mod = other
           disc_files\          files with the same path as a file on the disc: the game reads the mod's copy
             MOVIES\L\LOGOW.PSS   (a whole disc file: movies, music, cutscene sound too; port 13301)
             SH.ARC\<name>        (one file inside the disc's SH.ARC, by its name in the archive; port 13302)
           hd_fonts\            add-on files in the layout of gamedata\hd_fonts (HD letters, buttons; port 13303)

   mod_order.txt: a line is a mod's folder name; '#' starts a note; "mods = off" anywhere turns every mod off (the
   launcher's LOAD MODS box writes it; not in sho_pc.ini, which the game writes anew from its own settings). With no
   mod_order.txt at all, every folder that has a mod.ini is on, in name order (so a mod dropped in works without the
   launcher). A mod is skipped (logged) when its mod.ini says game = something other than SLUS_217.31, or needs_api is
   above this game's (1). A [needs] mod that is missing, off or below it is a warning only.
   The game reads this once, at start: changes take effect at the next start. "[mods]" lines in the log say what was
   loaded and every file a mod replaced. PS2X_13300_OFF=1: no mods at all (the mods folder is not looked at). */
#ifndef PS2X_MODS_13300_H
#define PS2X_MODS_13300_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

#define PS2X_MODS_API_13300 1 /* bumped only when the mod rules change */
#define PS2X_MODS_MAX_13300 64

typedef struct Ps2xModInfo13300
{
    char folder[128];       /* the mod's folder name in mods\ */
    char id[64], name[96], version[32], author[96], description[400], game[32];
    int needsApi;
    char needs[4][64];      /* [needs] mod = ... (up to 4) */
    int needsCount;
    int hasIni;             /* 1: mod.ini was read */
    int listed;             /* its place in mod_order.txt (0 = first), -1 = not listed */
    int on;                 /* will load (listed, or no mod_order.txt) and not skipped */
    char problem[200];      /* why it's skipped, or a warning ("" = none) */
    int skipped;            /* 1: problem keeps it from loading */
} Ps2xModInfo13300;

/* every mod folder under <gameDir>mods\ (gameDir ends with a separator, or is "" for the working folder), in load
   order: on ones first, top (winning) first, then the off ones by name. Returns how many (at most max). allOff is set
   to 1 when mod_order.txt says "mods = off"; orderFile to 1 when mod_order.txt exists. */
int ps2xMods13300Scan(const char *gameDir, Ps2xModInfo13300 *out, int max, int *allOff, int *orderFile);
/* writes <gameDir>mods\mod_order.txt: the on mods in order (folder names), "mods = off" first when allOff. 1 = done */
int ps2xMods13300WriteOrder(const char *gameDir, const char *const *onFolders, int count, int allOff);

/* the game's side: reads the mods once (logs [mods] lines). Later calls do nothing. */
void ps2xMods13300Init(const char *gameDir);
/* how many mods are loaded (0 when off or none), and each one's folder path (ends with a separator) and id, top first */
int ps2xMods13300Count(void);
const char *ps2xMods13300Dir(int i);
const char *ps2xMods13300Id(int i);
/* the file <mod>\<sub>\<rel> of the first (top) mod that has it: rel uses / or \, its case doesn't matter (each part
   is matched without case on Linux too); ".." parts are refused. Writes its full path to out; returns the mod's index,
   or -1 when no mod has it. */
int ps2xMods13300Find(const char *sub, const char *rel, char *out, size_t outSize);
/* same, for a folder: the top mod's <mod>\<sub>\<rel>\ when it is a folder (rel "" = sub itself) */
int ps2xMods13300FindDir(int fromMod, const char *sub, const char *rel, char *out, size_t outSize);

/* small portable file helpers (UTF-8 paths, also on Windows) used by 13302 */
int ps2xMods13300IsFile(const char *path, unsigned long long *size);
int ps2xMods13300IsDir(const char *path);
void *ps2xMods13300Open(const char *path); /* a FILE * opened "rb" */
/* calls fn for every file under dir (relative path with '/', its full path, its size), sorted by name; depth <= 8 */
typedef void (*Ps2xModsEach13300)(void *user, const char *rel, const char *full, unsigned long long size);
void ps2xMods13300EachFile(const char *dir, Ps2xModsEach13300 fn, void *user);

#ifdef __cplusplus
}
#endif
#endif
