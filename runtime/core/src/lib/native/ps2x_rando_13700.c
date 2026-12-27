/* port 13700: RANDOMIZER part 1 (see ps2x_rando_13700.h). Plain C. */
#include "ps2x_rando_13700.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Rando13700Item
{
    const char *name; /* CInventoryItemDef.<name> */
    unsigned weight;  /* how often the game itself places it (asset-index ITEMS.md, PS2 disc); weapons all 1 */
} Rando13700Item;

/* Supplies are weighted as the game places them, so a run keeps roughly the game's balance of healing and ammo. */
static const Rando13700Item kHealth[] = {{"healthdrink", 33}, {"energydrink", 14}, {"healthkit", 9}, {"ampoule", 6}};
static const Rando13700Item kAmmo[] = {{"shotgunammo", 26}, {"targetpistolammo", 27}, {"rifleammo", 20},
                                       {"ak47ammo", 16},    {"m1911pistolammo", 13},  {"magnumammo", 7}};
/* Weapons are drawn evenly, so the rare ones turn up as often as the common ones. Left out on purpose: the unlockables
   (fire axe, butcher's great sword, Tesla rifle, gauntlets), and the kinds no room places (bar stool, TV, necklace). */
static const Rando13700Item kMelee[] = {
    {"baton", 1},       {"bottle", 1},       {"brokenpole", 1}, {"brokenwood", 1},   {"butchersknife", 1}, {"crowbar", 1},
    {"curtainweights", 1}, {"cutthroatrazor", 1}, {"dripstand", 1}, {"filingcabinet", 1}, {"hammer", 1}, {"katana", 1},
    {"lamp", 1},        {"lightstand", 1},   {"meatcleaver", 1}, {"meatgaff", 1},    {"meathook", 1},      {"monkeywrench", 1},
    {"pitchfork", 1},   {"plasticcrate", 1}, {"poker", 1},      {"poolcue", 1},      {"scalpel", 1},       {"screwdriver", 1},
    {"shovel", 1},      {"spear", 1},        {"toaster", 1},    {"toolbox", 1},      {"typewriter", 1}};
static const Rando13700Item kGuns[] = {{"m1911pistol", 1}, {"targetpistol", 1}, {"magnum", 1},
                                       {"shotgun", 1},     {"rifle", 1},        {"ak47", 1}};
static const char *const kGunAmmo[] = {"m1911pistolammo", "targetpistolammo", "magnumammo", "shotgunammo", "rifleammo", "ak47ammo"};

#define RANDO_COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

enum
{
    kGroupNone,
    kGroupHealth,
    kGroupAmmo,
    kGroupMelee,
    kGroupGun
};

int ps2xRando13700Available(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_13700_OFF");
        s_on = (e != NULL && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

/* ------------------------------------------------------------------ randomizer.ini */
static void trimInPlace(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\r' || s[n - 1] == '\n' || s[n - 1] == ' ' || s[n - 1] == '\t'))
        s[--n] = '\0';
    size_t i = 0;
    while (s[i] == ' ' || s[i] == '\t')
        ++i;
    if (i > 0)
        memmove(s, s + i, n - i + 1);
}

static void lowerInPlace(char *s)
{
    for (; *s; ++s)
        *s = (char)tolower((unsigned char)*s);
}

static int parseMode(const char *v) /* ITEMS / WEAPONS */
{
    if (strcmp(v, "same") == 0 || strcmp(v, "1") == 0 || strcmp(v, "on") == 0)
        return kRando13700Same;
    if (strcmp(v, "mixed") == 0 || strcmp(v, "2") == 0)
        return kRando13700Mixed;
    return kRando13700Off;
}

static int parseEnemies(const char *v) /* port 13701 */
{
    if (strcmp(v, "area") == 0 || strcmp(v, "same") == 0 || strcmp(v, "1") == 0)
        return kRando13701Area;
    if (strcmp(v, "any") == 0 || strcmp(v, "mixed") == 0 || strcmp(v, "2") == 0)
        return kRando13701Any;
    return kRando13700Off;
}

static int parseStart(const char *v)
{
    if (strcmp(v, "melee") == 0 || strcmp(v, "1") == 0)
        return kRando13700Melee;
    if (strcmp(v, "gun") == 0 || strcmp(v, "2") == 0)
        return kRando13700Gun;
    if (strcmp(v, "any") == 0 || strcmp(v, "3") == 0)
        return kRando13700Any;
    return kRando13700Off;
}

static uint32_t parseSeed(const char *v)
{
    unsigned long long n = strtoull(v, NULL, 10);
    return n > kRando13700SeedMax ? kRando13700SeedMax : (uint32_t)n;
}

void ps2xRando13700Load(const char *path, Ps2xRando13700 *out)
{
    memset(out, 0, sizeof *out);
    FILE *f = path ? fopen(path, "r") : NULL;
    if (!f)
        return;
    char line[256];
    while (fgets(line, sizeof line, f))
    {
        char *hash = strchr(line, '#');
        if (hash)
            *hash = '\0';
        char *eq = strchr(line, '=');
        if (!eq)
            continue;
        *eq = '\0';
        char *k = line, *v = eq + 1;
        trimInPlace(k);
        trimInPlace(v);
        lowerInPlace(k);
        lowerInPlace(v);
        if (strcmp(k, "randomizer") == 0)
            out->on = strcmp(v, "1") == 0 || strcmp(v, "on") == 0;
        else if (strcmp(k, "items") == 0)
            out->items = parseMode(v);
        else if (strcmp(k, "weapons") == 0)
            out->weapons = parseMode(v);
        else if (strcmp(k, "start") == 0)
            out->start = parseStart(v);
        else if (strcmp(k, "enemies") == 0) /* port 13701 */
            out->enemies = parseEnemies(v);
        else if (strcmp(k, "keys") == 0) /* port 13702 */
            out->keys = (strcmp(v, "on") == 0 || strcmp(v, "1") == 0) ? kRando13702On : kRando13700Off;
        else if (strcmp(k, "rooms") == 0) /* port 13704 */
            out->rooms = strcmp(v, "on") == 0 || strcmp(v, "1") == 0;
        else if (strcmp(k, "unlockables") == 0) /* port 13703 */
            out->unlocks = strcmp(v, "on") == 0 || strcmp(v, "1") == 0;
        else if (strcmp(k, "seed") == 0) /* port 13703: text */
        {
            ps2xRando13703CleanSeed(v, out->seedText);
            out->seed = ps2xRando13703SeedOf(out->seedText);
        }
        else if (strcmp(k, "last_seed") == 0)
        {
            ps2xRando13703CleanSeed(v, out->lastText);
            out->lastSeed = ps2xRando13703SeedOf(out->lastText);
        }
    }
    fclose(f);
}

static const char *iniMode(int m) { return m == kRando13700Same ? "same" : m == kRando13700Mixed ? "mixed" : "off"; }
static const char *iniStart(int m)
{
    return m == kRando13700Melee ? "melee" : m == kRando13700Gun ? "gun" : m == kRando13700Any ? "any" : "off";
}

int ps2xRando13700Save(const char *path, const Ps2xRando13700 *in)
{
    FILE *f = path ? fopen(path, "w") : NULL;
    if (!f)
        return 0;
    fprintf(f, "# Silent Hill: Origins -- RANDOMIZER (port 13700). Read at every New Game; a game already started keeps the\n"
               "# seed and modes it was started with (they are in its save).\n");
    fprintf(f, "randomizer=%d  # 1 = new games are randomized, 0 = the game as it was made\n", in->on ? 1 : 0);
    fprintf(f, "items=%s  # off, same (health stays health, ammo stays ammo), mixed (any health item or ammo)\n", iniMode(in->items));
    fprintf(f, "weapons=%s  # off, same (melee stays melee, a gun stays a gun), mixed (any weapon)\n", iniMode(in->weapons));
    fprintf(f, "start=%s  # off, melee, gun (with a box of its ammo), any: a weapon in hand from the start\n", iniStart(in->start));
    fprintf(f, "enemies=%s  # off, area (each monster a random one of those its area has), any (any regular monster); bosses never change\n",
            in->enemies == kRando13701Area ? "area" : in->enemies == kRando13701Any ? "any" : "off"); /* port 13701 */
    fprintf(f, "keys=%s  # off, on (door keys trade places with health/ammo in rooms you can always walk to from the key's own spot)\n",
            in->keys == kRando13702On ? "on" : "off"); /* port 13702 */
    fprintf(f, "rooms=%s  # off, on (plain doors lead to other rooms; only shuffled where every room can still be reached)\n",
            in->rooms ? "on" : "off"); /* port 13704 */
    fprintf(f, "unlockables=%s  # off, on (the unlocked special weapons can lie in the world; a randomized New Game never hands them over)\n",
            in->unlocks ? "on" : "off"); /* port 13703 */
    fprintf(f, "seed=%s  # 0 = a new seed every New Game, or up to 16 letters/digits = always this seed (share it to play the same world)\n",
            in->seedText[0] ? in->seedText : "0"); /* port 13703 */
    fprintf(f, "last_seed=%s  # written by the game: the seed of the last New Game (put it in seed= to play it again)\n",
            in->lastText[0] ? in->lastText : "0");
    const int ok = ferror(f) == 0;
    fclose(f);
    return ok;
}

/* ------------------------------------------------------------------ seeds and picks */
uint32_t ps2xRando13700Pack(const Ps2xRando13700 *s)
{
    return (uint32_t)(s->items & 3) | (uint32_t)(s->weapons & 3) << 2 | (uint32_t)(s->start & 3) << 4 | (uint32_t)(s->enemies & 3) << 6 | 1u << 8 |
           (uint32_t)(s->keys & 3) << 9 | /* port 13702 */
           (uint32_t)(s->unlocks & 1) << 11 | /* port 13703 */
           (uint32_t)(s->rooms & 1) << 12;   /* port 13704 */
}

void ps2xRando13700Unpack(uint32_t modes, int *items, int *weapons, int *start)
{
    if (items)
        *items = (int)(modes & 3u);
    if (weapons)
        *weapons = (int)(modes >> 2 & 3u);
    if (start)
        *start = (int)(modes >> 4 & 3u);
}

static uint64_t mix64(uint64_t z) /* splitmix64's finaliser: every input bit reaches every output bit */
{
    z += 0x9E3779B97F4A7C15ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}

static uint32_t fnvLower(const char *s)
{
    uint32_t h = 2166136261u;
    for (; s && *s; ++s)
        h = (h ^ (uint8_t)tolower((unsigned char)*s)) * 16777619u;
    return h;
}

uint32_t ps2xRando13700NewSeed(const Ps2xRando13700 *s, uint64_t clockBits)
{
    if (s->seed >= 1u && s->seed <= kRando13700SeedMax)
        return s->seed;
    static uint32_t s_count;
    return (uint32_t)(mix64(clockBits ^ ((uint64_t)++s_count << 40)) % kRando13700SeedMax) + 1u;
}

/* salt keeps the separate decisions about one spot (which group, which item) from being the same number */
static uint64_t roll(uint32_t seed, const char *spot, uint32_t salt)
{
    return mix64(((uint64_t)seed << 32) ^ ((uint64_t)fnvLower(spot) << 1) ^ ((uint64_t)salt * 0x632BE59BD9B4E019ull));
}

static const char *pickFrom(const Rando13700Item *t, int n, uint64_t r)
{
    unsigned total = 0;
    for (int i = 0; i < n; ++i)
        total += t[i].weight;
    unsigned at = (unsigned)(r % total);
    for (int i = 0; i < n; ++i)
    {
        if (at < t[i].weight)
            return t[i].name;
        at -= t[i].weight;
    }
    return t[n - 1].name;
}

static int inTable(const Rando13700Item *t, int n, const char *name)
{
    for (int i = 0; i < n; ++i)
        if (strcmp(t[i].name, name) == 0)
            return 1;
    return 0;
}

static int groupOf(const char *lowerName)
{
    if (inTable(kHealth, RANDO_COUNT(kHealth), lowerName))
        return kGroupHealth;
    if (inTable(kAmmo, RANDO_COUNT(kAmmo), lowerName))
        return kGroupAmmo;
    if (inTable(kMelee, RANDO_COUNT(kMelee), lowerName))
        return kGroupMelee;
    if (inTable(kGuns, RANDO_COUNT(kGuns), lowerName))
        return kGroupGun;
    return kGroupNone;
}

const char *ps2xRando13700Pick(uint32_t seed, uint32_t modes, const char *defName, const char *spotName)
{
    if (seed == 0u || defName == NULL || spotName == NULL || spotName[0] == '\0')
        return NULL;
    char name[64];
    /* the def name may come as "CInventoryItemDef.HealthDrink": only the part after the last dot counts */
    const char *dot = strrchr(defName, '.');
    snprintf(name, sizeof name, "%s", dot ? dot + 1 : defName);
    lowerInPlace(name);
    int items, weapons;
    ps2xRando13700Unpack(modes, &items, &weapons, NULL);
    const int g = groupOf(name);
    const char *to = NULL;
    if ((g == kGroupMelee || g == kGroupGun) && ps2xRando13703Unlocks(modes) && roll(seed, spotName, 0x13704u) % 25u == 0u)
    {
        static const char *const kUnlockables[] = {"fireaxe", "butchersgreatsword", "teslarifle", "lonelymoongauntlets"};
        return kUnlockables[roll(seed, spotName, 0x13705u) % 4u]; /* port 13703 */
    }
    if ((g == kGroupHealth || g == kGroupAmmo) && items != kRando13700Off)
    {
        int as = g;
        if (items == kRando13700Mixed) /* health or ammo in the game's own proportion (62 health spots, 109 ammo) */
            as = roll(seed, spotName, 1u) % 171u < 62u ? kGroupHealth : kGroupAmmo;
        to = as == kGroupHealth ? pickFrom(kHealth, RANDO_COUNT(kHealth), roll(seed, spotName, 2u))
                                : pickFrom(kAmmo, RANDO_COUNT(kAmmo), roll(seed, spotName, 2u));
    }
    else if ((g == kGroupMelee || g == kGroupGun) && weapons != kRando13700Off)
    {
        int as = g;
        if (weapons == kRando13700Mixed) /* any weapon, evenly over all of them */
            as = roll(seed, spotName, 3u) % (unsigned)(RANDO_COUNT(kMelee) + RANDO_COUNT(kGuns)) < (unsigned)RANDO_COUNT(kMelee) ? kGroupMelee : kGroupGun;
        to = as == kGroupMelee ? pickFrom(kMelee, RANDO_COUNT(kMelee), roll(seed, spotName, 4u))
                               : pickFrom(kGuns, RANDO_COUNT(kGuns), roll(seed, spotName, 4u));
    }
    if (to && strcmp(to, name) == 0)
        return NULL; /* the same kind came up: nothing to change */
    return to;
}

const char *ps2xRando13700Start(uint32_t seed, uint32_t modes, const char **ammo)
{
    int start;
    ps2xRando13700Unpack(modes, NULL, NULL, &start);
    if (ammo)
        *ammo = NULL;
    if (seed == 0u || start == kRando13700Off)
        return NULL;
    int gun = start == kRando13700Gun;
    if (start == kRando13700Any)
        gun = roll(seed, "ps2x start", 5u) % 3u == 0u; /* a gun one game in three */
    if (!gun)
        return pickFrom(kMelee, RANDO_COUNT(kMelee), roll(seed, "ps2x start", 6u));
    const int i = (int)(roll(seed, "ps2x start", 7u) % (uint64_t)RANDO_COUNT(kGuns));
    if (ammo)
        *ammo = kGunAmmo[i];
    return kGuns[i].name;
}

void ps2xRando13700Note(const char *dir, uint32_t seed, const char *line)
{
    if (!dir || !line)
        return;
    char path[1024];
    snprintf(path, sizeof path, "%s/seed_%u.txt", dir, (unsigned)seed);
    FILE *f = fopen(path, "a");
    if (!f)
        return;
    fprintf(f, "%s\n", line);
    fclose(f);
}

const char *ps2xRando13700ModeName(int mode)
{
    return mode == kRando13700Same ? "SAME KIND" : mode == kRando13700Mixed ? "MIXED" : "OFF";
}
const char *ps2xRando13700StartName(int mode)
{
    return mode == kRando13700Melee ? "MELEE" : mode == kRando13700Gun ? "GUN" : mode == kRando13700Any ? "ANY" : "OFF";
}

/* ------------------------------------------------------------------ port 13701: monsters */
int ps2xRando13701Enemies(uint32_t modes) { return (int)(modes >> 6 & 3u); }

/* The regular monsters only (asset-index characters/MONSTERS.md, enemies-unused/ENEMY_SPAWNS.txt). Left out as a
   result: the bosses (Butcher, Caliban boss, Flauros, Momma, Sad Daddy and its tongue, the straitjacket boss), Ariel
   (she hangs from the theatre's rigging, so a spot made for her would leave another monster in the air, and her
   spots made for her alone), the 2Back with its grab (made for the open alleys; 2BackNoTNF is its room version) and the
   town's big Carrion mother (a recycler spawner kind of its own). A spawner changes only when its own monster is in
   this list too, so those spots keep theirs. */
static const char *const kMonsters[] = {"StraightJacket", "StraightJacketAlt", "Carrion", "PsychoNurse", "PsychoNurseSan",
                                        "InvisibleMan", "2BackNoTNF", "Caliban"};
enum
{
    kMonSJ = 1 << 0,
    kMonSJAlt = 1 << 1,
    kMonCarrion = 1 << 2,
    kMonNurse = 1 << 3,
    kMonNurseSan = 1 << 4,
    kMonRemnant = 1 << 5,
    kMon2Back = 1 << 6,
    kMonCaliban = 1 << 7
};
/* what each area has itself (ENEMY_SPAWNS.txt): SAME AREA picks from these */
static unsigned areaMonsters(const char *zone)
{
    if (strncmp(zone, "ho_", 3) == 0)
        return kMonNurse | kMonSJ;
    if (strncmp(zone, "sa_", 3) == 0)
        return kMonCarrion | kMonRemnant | kMonNurseSan | kMonSJ;
    if (strncmp(zone, "th_", 3) == 0)
        return kMonCarrion | kMonSJ | kMonSJAlt;
    if (strncmp(zone, "mo_", 3) == 0)
        return kMon2Back | kMonCaliban | kMonCarrion | kMonSJ;
    if (strncmp(zone, "to_", 3) == 0)
        return kMonCaliban | kMonCarrion | kMonSJ;
    return 0u; /* the other places (the intro, the burning house, the cult's room): as made */
}
/* spawners the story uses as props or in a cutscene, by their own names (room_logic.json: "deadNurse", "BSCIGCAriel") */
static int scriptedSpawner(const char *spawner)
{
    static const char *const kKept[] = {"nurse_ho_2_01", "ariel1"};
    for (int i = 0; i < RANDO_COUNT(kKept); ++i)
    {
        const char *a = spawner, *b = kKept[i];
        while (*a && *b && tolower((unsigned char)*a) == *b)
            ++a, ++b;
        if (!*a && !*b)
            return 1;
    }
    return 0;
}

const char *ps2xRando13701Enemy(uint32_t seed, uint32_t modes, const char *zone, const char *spawner, const char *type)
{
    static char out[64];
    const int mode = ps2xRando13701Enemies(modes);
    if (seed == 0u || mode == kRando13700Off || !zone || !type || strncmp(type, "CEnemyBehaviour.", 16) != 0)
        return NULL;
    if (spawner && scriptedSpawner(spawner))
        return NULL;
    const char *name = type + 16;
    int from = -1;
    for (int i = 0; i < RANDO_COUNT(kMonsters); ++i)
        if (strcmp(name, kMonsters[i]) == 0 || (name[0] && strlen(name) == strlen(kMonsters[i]) && fnvLower(name) == fnvLower(kMonsters[i])))
            from = i;
    if (from < 0)
        return NULL;
    char zl[64];
    snprintf(zl, sizeof zl, "%s", zone);
    lowerInPlace(zl);
    const unsigned allowed = mode == kRando13701Any ? (1u << RANDO_COUNT(kMonsters)) - 1u : areaMonsters(zl);
    if (allowed == 0u)
        return NULL;
    int choices[RANDO_COUNT(kMonsters)], n = 0;
    for (int i = 0; i < RANDO_COUNT(kMonsters); ++i)
        if (allowed & (1u << i))
            choices[n++] = i;
    char key[160];
    snprintf(key, sizeof key, "%s/%s", zl, spawner && spawner[0] ? spawner : "?");
    const int to = choices[roll(seed, key, 8u) % (uint64_t)n];
    if (to == from)
        return NULL;
    snprintf(out, sizeof out, "CEnemyBehaviour.%s", kMonsters[to]);
    return out;
}

const char *ps2xRando13701ModeName(int mode)
{
    return mode == kRando13701Area ? "SAME AREA" : mode == kRando13701Any ? "ANY" : "OFF";
}

/* ------------------------------------------------------------------ port 13702: KEYS */
/* The layouts: made off line by rando-13700/tools from the game's own room data (level-select/zones.txt), see the
   .inc. kKeyNames13702 = the pickups' own names, kKeyKinds13702 their kinds; a layout is a list of {spot, what goes
   there} pairs, ended by 0xFF. */
#include "ps2x_rando_keys_13702.inc"

int ps2xRando13702Keys(uint32_t modes) { return (int)(modes >> 9 & 3u); }

int ps2xRando13702Layout(uint32_t seed, uint32_t modes)
{
    const int mode = ps2xRando13702Keys(modes);
    if (seed == 0u || mode == kRando13700Off)
        return -1;
    const int count = RANDO_COUNT(kKeyLayouts13702);
    return count > 0 ? (int)(mix64((uint64_t)seed * 0x13702u + 0x6B6579u) % (uint64_t)count) : -1;
}

const char *ps2xRando13702Key(uint32_t seed, uint32_t modes, const char *spotName, const char **kind)
{
    const int at = ps2xRando13702Layout(seed, modes);
    if (at < 0 || !spotName || !spotName[0])
        return NULL;
    const uint8_t *pairs = kKeyLayouts13702[at];
    for (int i = 0; pairs[i] != 0xFFu && pairs[i + 1] != 0xFFu; i += 2)
    {
        const char *spot = kKeyNames13702[pairs[i]];
        const char *a = spot, *b = spotName;
        while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b))
            ++a, ++b;
        if (*a == '\0' && *b == '\0')
        {
            if (kind)
                *kind = kKeyKinds13702[pairs[i + 1]];
            return kKeyNames13702[pairs[i + 1]];
        }
    }
    return NULL;
}

const char *ps2xRando13702ModeName(int mode)
{
    return mode != kRando13700Off ? "ON" : "OFF";
}

/* ------------------------------------------------------------------ port 13703: text seeds */
void ps2xRando13703CleanSeed(const char *in, char out[kRando13703TextMax + 1])
{
    int n = 0;
    for (; in && *in && n < kRando13703TextMax; ++in)
    {
        const int c = toupper((unsigned char)*in);
        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
            out[n++] = (char)c;
    }
    out[n] = '\0';
    int zero = n > 0;
    for (int i = 0; i < n; ++i)
        zero &= out[i] == '0';
    if (zero)
        out[0] = '\0'; /* "0" (and "000") = a new seed every game, as before */
}

uint32_t ps2xRando13703SeedOf(const char *text)
{
    if (!text || !text[0])
        return 0u;
    int digits = 1;
    for (const char *p = text; *p; ++p)
        digits &= *p >= '0' && *p <= '9';
    if (digits && strlen(text) <= 8u) /* an old number seed: the same world as before */
    {
        const unsigned long n = strtoul(text, NULL, 10);
        if (n >= 1ul && n <= (unsigned long)kRando13700SeedMax)
            return (uint32_t)n;
    }
    uint64_t h = 1469598103934665603ull; /* FNV-1a 64, then mixed */
    for (const char *p = text; *p; ++p)
        h = (h ^ (uint8_t)toupper((unsigned char)*p)) * 1099511628211ull;
    const uint32_t v = (uint32_t)(mix64(h) >> 32);
    return v != 0u ? v : 1u;
}

uint32_t ps2xRando13703NewSeed(Ps2xRando13700 *s, uint64_t clockBits)
{
    if (s->seedText[0])
        memcpy(s->lastText, s->seedText, sizeof s->lastText);
    else
    {
        static const char kChars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
        static uint32_t s_count;
        uint64_t r = mix64(clockBits ^ ((uint64_t)++s_count << 40));
        for (int i = 0; i < kRando13703TextMax; ++i)
        {
            if (i == 8)
                r = mix64(r ^ 0x13703u);
            s->lastText[i] = kChars[r % 36u];
            r /= 36u;
        }
        s->lastText[kRando13703TextMax] = '\0';
    }
    s->lastSeed = ps2xRando13703SeedOf(s->lastText);
    return s->lastSeed;
}

void ps2xRando13703Note(const char *dir, const char *text, const char *line)
{
    if (!dir || !line || !text || !text[0])
        return;
    char path[1024];
    snprintf(path, sizeof path, "%s/seed_%s.txt", dir, text);
    FILE *f = fopen(path, "a");
    if (!f)
        return;
    fprintf(f, "%s\n", line);
    fclose(f);
}

int ps2xRando13703Unlocks(uint32_t modes) { return (int)(modes >> 11 & 1u); } /* port 13703 */

/* ------------------------------------------------------------------ port 13704: ROOMS */
#include "ps2x_rando_rooms_13704.inc"

int ps2xRando13704Rooms(uint32_t modes) { return (int)(modes >> 12 & 1u); }

enum
{
    kRoomPairCount13704 = RANDO_COUNT(kRoomPairs13704),
    kRoomEnds13704 = 2 * RANDO_COUNT(kRoomPairs13704)
};
/* door end k: pair k/2; side 0 = the door in room x (you arrive at it by spawn ey), side 1 = the door in room y (spawn ex) */
static int endRoom(int k) { return k & 1 ? kRoomPairs13704[k >> 1].y : kRoomPairs13704[k >> 1].x; }
static int endSpawn(int k) { return k & 1 ? kRoomPairs13704[k >> 1].ex : kRoomPairs13704[k >> 1].ey; }
/* 1 for the other world's copy of a room ("..._D"): a door never leads from one world into the other */
static int endWorld(int k)
{
    const char *z = kRoomZones13704[endRoom(k)];
    const size_t n = strlen(z);
    return n > 2 && z[n - 2] == '_' && (z[n - 1] == 'D' || z[n - 1] == 'd');
}

static uint32_t s_roomSeed13704;
static int s_roomBuilt13704;
static int16_t s_partner13704[kRoomEnds13704 > 0 ? kRoomEnds13704 : 1];

/* every room of the group reaches every other one, following the kept links and the doors as matched now */
static int groupConnected(int g)
{
    const uint8_t *rooms = kRoomGroupRooms13704[g];
    const int n = rooms[0];
    if (n <= 1)
        return 1;
    for (int dir = 0; dir < 2; ++dir)
    {
        uint8_t seen[256] = {0};
        int stack[256], top = 0, count = 1;
        seen[rooms[1]] = 1;
        stack[top++] = rooms[1];
        while (top > 0)
        {
            const int r = stack[--top];
            for (int i = 0; i < RANDO_COUNT(kRoomLinks13704); ++i)
            {
                const RoomLink13704 *l = &kRoomLinks13704[i];
                const int a = dir ? l->to : l->from, b = dir ? l->from : l->to;
                if (l->group == g && a == r && !seen[b])
                    seen[b] = 1, stack[top++] = b, ++count;
            }
            for (int k = 0; k < kRoomEnds13704; ++k)
                if (kRoomPairs13704[k >> 1].group == g && endRoom(k) == r)
                {
                    const int b = endRoom(s_partner13704[k]); /* doors are two-way: one direction is enough */
                    if (!seen[b])
                        seen[b] = 1, stack[top++] = b, ++count;
                }
        }
        int all = 1;
        for (int i = 1; i <= n; ++i)
            all &= seen[rooms[i]];
        if (!all)
            return 0;
        (void)count;
    }
    return 1;
}

static void buildRooms(uint32_t seed)
{
    if (s_roomBuilt13704 && s_roomSeed13704 == seed)
        return;
    for (int k = 0; k < kRoomEnds13704; ++k)
        s_partner13704[k] = (int16_t)(k ^ 1);
    const int groups = RANDO_COUNT(kRoomGroupRooms13704);
    for (int g = 0; g < groups; ++g)
    {
        int ends[kRoomEnds13704 > 0 ? kRoomEnds13704 : 1], n = 0;
        for (int k = 0; k < kRoomEnds13704; ++k)
            if (kRoomPairs13704[k >> 1].group == g)
                ends[n++] = k;
        int ok = 0;
        for (int attempt = 0; attempt < 200 && !ok; ++attempt)
        {
            uint64_t r = mix64(((uint64_t)seed << 20) ^ ((uint64_t)g << 8) ^ (uint64_t)attempt ^ 0x13704000000000ull);
            for (int i = n - 1; i > 0; --i) /* Fisher-Yates */
            {
                r = mix64(r);
                const int j = (int)(r % (uint64_t)(i + 1));
                const int t = ends[i];
                ends[i] = ends[j], ends[j] = t;
            }
            { /* this world's doors first, the other world's after (each has an even count): pairs stay in one world */
                int sorted[kRoomEnds13704 > 0 ? kRoomEnds13704 : 1], m = 0;
                for (int w = 0; w < 2; ++w)
                    for (int i = 0; i < n; ++i)
                        if (endWorld(ends[i]) == w)
                            sorted[m++] = ends[i];
                memcpy(ends, sorted, sizeof(int) * (size_t)n);
            }
            ok = 1;
            for (int i = 0; i + 1 < n && ok; i += 2)
            {
                if (endRoom(ends[i]) == endRoom(ends[i + 1]) || endWorld(ends[i]) != endWorld(ends[i + 1]))
                    ok = 0; /* a door into its own room, or into the other world */
                s_partner13704[ends[i]] = (int16_t)ends[i + 1];
                s_partner13704[ends[i + 1]] = (int16_t)ends[i];
            }
            if (ok)
                ok = groupConnected(g);
        }
        if (!ok) /* none found: this group as made */
            for (int i = 0; i < n; ++i)
                s_partner13704[ends[i]] = (int16_t)(ends[i] ^ 1);
    }
    s_roomSeed13704 = seed;
    s_roomBuilt13704 = 1;
}

static int sameNoCase(const char *a, const char *b)
{
    for (; *a && *b; ++a, ++b)
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
    return *a == *b;
}

const char *ps2xRando13704Door(uint32_t seed, uint32_t modes, const char *from, const char *to, const char *entrance, const char **newEntrance)
{
    if (seed == 0u || !ps2xRando13704Rooms(modes) || !from || !to || !entrance || kRoomEnds13704 == 0)
        return NULL;
    buildRooms(seed);
    for (int k = 0; k < kRoomEnds13704; ++k)
    {
        const int back = k ^ 1; /* where this door leads as made */
        if (sameNoCase(kRoomZones13704[endRoom(k)], from) && sameNoCase(kRoomZones13704[endRoom(back)], to) &&
            sameNoCase(kRoomEntrances13704[endSpawn(back)], entrance))
        {
            const int j = s_partner13704[k];
            if (j == back)
                return NULL;
            if (newEntrance)
                *newEntrance = kRoomEntrances13704[endSpawn(j)];
            return kRoomZones13704[endRoom(j)];
        }
    }
    return NULL;
}

int ps2xRando13704Changed(uint32_t seed, uint32_t modes, int n, const char **from, const char **to, const char **newTo)
{
    if (seed == 0u || !ps2xRando13704Rooms(modes))
        return 0;
    buildRooms(seed);
    for (int k = 0; k < kRoomEnds13704; ++k)
        if (s_partner13704[k] != (k ^ 1) && n-- == 0)
        {
            if (from)
                *from = kRoomZones13704[endRoom(k)];
            if (to)
                *to = kRoomZones13704[endRoom(k ^ 1)];
            if (newTo)
                *newTo = kRoomZones13704[endRoom(s_partner13704[k])];
            return 1;
        }
    return 0;
}
