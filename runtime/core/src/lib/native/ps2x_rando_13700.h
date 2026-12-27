/* port 13700 (12-25, "For the randomizer", with his Silent Hill 1 PC randomizer as the model; "Since everything
   is exposed for us, we should be able to do it better"): RANDOMIZER, part 1.
   One seed per game, picked at New Game and kept in that game's own save (so a save always plays the world it was
   started with, whatever randomizer.ini says later). Modes, each with its own line:
     ITEMS    OFF / SAME KIND (a health item stays a health item, ammo stays ammo) / MIXED (any health item or ammo)
     WEAPONS  OFF / SAME KIND (melee stays melee, a gun stays a gun) / MIXED (any weapon)
     START    OFF / MELEE / GUN (with a box of its ammo) / ANY: a weapon in hand from the start
     ENEMIES  OFF / SAME AREA (each spawner a random monster of those its area has) / ANY (any regular monster);
              port 13701. Bosses, the scripted dead nurse and the scripted Ariel never change.
   What lies at a spot depends only on the seed and the spot's own name, so the same seed gives the same world on
   every PC, and an item already picked up never comes back as something else. Notes, outfits and the unlockables
   are never touched; keys only by KEYS (port 13702), monsters by ENEMIES (port 13701).
   Settings: randomizer.ini next to sho_pc.ini (the game rewrites sho_pc.ini, so the randomizer keeps its own
   file, as SH1's randomizer.cfg): randomizer=0/1, items=, weapons=, start=, seed=0 (a new seed every New Game) or
   1..99999999 (that seed every New Game), last_seed= (written by the game: the seed of the last New Game).
   A list of what changed, room by room as rooms load, goes to saves\randomizer\seed_<N>.txt (a spoiler file).
   PS2X_13700_OFF=1: nothing installed, the game as it was made. Log lines "[rando] port 13700:". Plain C. */
#ifndef PS2X_RANDO_13700_H
#define PS2X_RANDO_13700_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

enum
{
    kRando13700Off = 0,
    kRando13700Same = 1,  /* ITEMS / WEAPONS: within its own kind */
    kRando13700Mixed = 2, /* ITEMS / WEAPONS: any of the group */
    kRando13700Melee = 1, /* START */
    kRando13700Gun = 2,
    kRando13700Any = 3,
    kRando13700SeedMax = 99999999,
    kRando13701Area = 1, /* ENEMIES (port 13701) */
    kRando13701Any = 2,
    kRando13702On = 1 /* KEYS (port 13702) */
};

typedef struct Ps2xRando13700
{
    int on;      /* randomizer= : the master switch for new games */
    int items;   /* items= off / same / mixed */
    int weapons; /* weapons= off / same / mixed */
    int start;   /* start= off / melee / gun / any */
    int enemies; /* enemies= off / area / any (port 13701) */
    int keys;    /* keys= off / on (port 13702) */
    uint32_t seed;     /* seed= : 0 = a new one every New Game (port 13703: worked out from seedText) */
    uint32_t lastSeed; /* last_seed= */
    int rooms;         /* port 13704: rooms= off / on */
    int unlocks;       /* port 13703: unlockables= off / on: the unlocked special weapons can lie in the world */
    char seedText[17]; /* port 13703: seed= as typed, up to 16 letters / digits (upper case), "" = a new one every New Game */
    char lastText[17]; /* port 13703: last_seed= as text */
} Ps2xRando13700;

int ps2xRando13700Available(void); /* 0 with PS2X_13700_OFF=1 */
/* randomizer.ini: read (a missing file = everything off) and written back with every line explained */
void ps2xRando13700Load(const char *path, Ps2xRando13700 *out);
int ps2xRando13700Save(const char *path, const Ps2xRando13700 *in);

/* the modes of one game, packed into one word for its save (and back) */
uint32_t ps2xRando13700Pack(const Ps2xRando13700 *s);
void ps2xRando13700Unpack(uint32_t modes, int *items, int *weapons, int *start);

/* a seed for a New Game: the fixed one, else a new one from the clock and a counter (1..99999999) */
uint32_t ps2xRando13700NewSeed(const Ps2xRando13700 *s, uint64_t clockBits);

/* what lies at a spot: the item kind now there (its def name, any case) and the spot's own name. Returns the kind
   to put there instead (lower case, a CInventoryItemDef name), or NULL to leave it as it is. */
const char *ps2xRando13700Pick(uint32_t seed, uint32_t modes, const char *defName, const char *spotName);

/* the weapon handed over at New Game (NULL = none) and, for a gun, its ammo (else NULL) */
const char *ps2xRando13700Start(uint32_t seed, uint32_t modes, const char **ammo);

/* one line added to the spoiler file dir/seed_<seed>.txt (dir is made by the caller) */
void ps2xRando13700Note(const char *dir, uint32_t seed, const char *line);

/* port 13701: the monster a spawner makes. zone = the room being loaded, spawner = the spawner's own name, type = its
   monster ("CEnemyBehaviour.<Name>"). Returns the monster to make instead (same spelling style), or NULL. */
int ps2xRando13701Enemies(uint32_t modes);
const char *ps2xRando13701Enemy(uint32_t seed, uint32_t modes, const char *zone, const char *spawner, const char *type);
const char *ps2xRando13701ModeName(int mode); /* OFF, SAME AREA, ANY */

/* port 13702: KEYS. Door keys trade places with health / ammo pickups lying in rooms you can always walk to from the
   key's own spot (no locked, flagged or one-way door between them, worked out from the game's own door, trigger and
   message data), so every key is reachable exactly when it was in the unchanged game and none can end up behind its
   own door; every layout was also walked through by a checker of that data (rando-13700/tools/keysim.py). 256
   layouts, the seed picks one. Keys whose room has no such spot (the hospital's, the two area-end keys) stay put.
   spotName = the pickup's own name (item+0xC0). Returns the name the pickup takes instead (its new own name) and in
   *kind its kind (a CInventoryItemDef name), or NULL to leave it as it is. */
int ps2xRando13702Keys(uint32_t modes);
const char *ps2xRando13702Key(uint32_t seed, uint32_t modes, const char *spotName, const char **kind);
const char *ps2xRando13702ModeName(int mode); /* OFF, ON */
int ps2xRando13702Layout(uint32_t seed, uint32_t modes); /* which proven layout this seed plays (-1 = none) */

/* port 13703 (12-26: "add the seed number and make you be able to type into it as a 16 character seed", "so
   seed and a random button"): the seed is text, up to 16 letters A-Z and digits 0-9 (any case typed, kept upper case).
   An old number seed (1..99999999, digits only) still plays the same world as before. */
enum
{
    kRando13703TextMax = 16
};
void ps2xRando13703CleanSeed(const char *in, char out[kRando13703TextMax + 1]); /* A-Z 0-9 only, upper case; "0" = "" */
uint32_t ps2xRando13703SeedOf(const char *text);                               /* the number the picks use (0 for "") */
/* New Game: the typed seed, else a new 16-character one from the clock; kept in s->lastText / s->lastSeed */
uint32_t ps2xRando13703NewSeed(Ps2xRando13700 *s, uint64_t clockBits);
/* one line added to the spoiler file dir/seed_<text>.txt */
void ps2xRando13703Note(const char *dir, const char *text, const char *line);

/* port 13703 (12-26: "with the randomizer enabled, don't start with the special items from unlocks, but they can
   spawn in the world, like with another option unlockables in what changes"): UNLOCKABLES ON = about one weapon
   spot in 25 holds one of the unlockable weapons (fire axe, butcher's great sword, Tesla rifle, Lonely Moon
   gauntlets) instead, whatever WEAPONS says. A randomized New Game never hands the unlocked extras over (the
   Extras page's 13105 asks ps2xRandoNewGameBlocksExtras13703). */
int ps2xRando13703Unlocks(uint32_t modes);

/* port 13704 (12-26: "room randomizer option would be nice as well replacing starting weapon"): ROOMS ON = the
   two-way plain doors lead to other rooms. Doors only trade places inside a group of rooms you can always walk
   between (no lock, flag or one-way rule on the way, from the game's own door, trigger and message data), and a
   group is only shuffled into a layout where every room of it can still reach every other one; locked doors, story
   doors, mirrors, the streets and the burning house / ending areas are never touched. So everything is reachable
   exactly when it was in the unchanged game. Going through a door: from = the room you leave, to / entrance = where
   the door leads (Setup_179FF8's a1 / a2). Returns the room to go to instead (and in *entrance where you arrive), or
   NULL to go where the door leads. */
int ps2xRando13704Rooms(uint32_t modes);
const char *ps2xRando13704Door(uint32_t seed, uint32_t modes, const char *from, const char *to, const char *entrance, const char **newEntrance);
/* for the spoiler file: the n-th changed door of this seed (0..), as "from -> to" texts; 0 past the last one */
int ps2xRando13704Changed(uint32_t seed, uint32_t modes, int n, const char **from, const char **to, const char **newTo);

/* names for the log and the spoiler file */
const char *ps2xRando13700ModeName(int mode);  /* ITEMS / WEAPONS: OFF, SAME KIND, MIXED */
const char *ps2xRando13700StartName(int mode); /* OFF, MELEE, GUN, ANY */

#ifdef __cplusplus
}
#endif
#endif
