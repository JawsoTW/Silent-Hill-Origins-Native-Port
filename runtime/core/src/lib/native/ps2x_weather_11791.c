/* port 11791: FALLING ASH and BLOOD RAIN (see ps2x_weather_11791.h). Plain C. */
#include "ps2x_weather_11791.h"

#include "ps2x_scenefx_11710.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static volatile int s_ash11791 = 0, s_rain11791 = 0;
static int s_gaveUp11791 = 0;

int ps2xWeather11791Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0;
#else
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11791_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[librw] port 11791: FALLING ASH, BLOOD RAIN %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11791_OFF=1: never drawn)" : "never drawn (PS2X_11791_OFF=1)");
    }
    return v;
#endif
}

static int clamp11791(int v) { return v < 0 || v > 2 ? 0 : v; }
static int parse11791(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (t[0] == '2' || t[0] == 'h' || t[0] == 'H')
        return 2;
    if (t[0] == '1' || t[0] == 'l' || t[0] == 'L')
        return 1;
    return 0;
}
static const char *const kIni11791[3] = {"off", "low", "high"}, *const kMenu11791[3] = {"OFF", "LOW", "HIGH"};

int ps2xAsh11791Level(void) { return s_ash11791; }
void ps2xAsh11791SetLevel(int level) { s_ash11791 = clamp11791(level); }
int ps2xAsh11791Parse(const char *t) { return parse11791(t); }
const char *ps2xAsh11791IniName(int level) { return kIni11791[clamp11791(level)]; }
const char *ps2xAsh11791MenuName(int level) { return kMenu11791[clamp11791(level)]; }

int ps2xRain11791Level(void) { return s_rain11791; }
void ps2xRain11791SetLevel(int level) { s_rain11791 = clamp11791(level); }
int ps2xRain11791Parse(const char *t) { return parse11791(t); }
const char *ps2xRain11791IniName(int level) { return kIni11791[clamp11791(level)]; }
const char *ps2xRain11791MenuName(int level) { return kMenu11791[clamp11791(level)]; }

/* the rooms, from the whole-game map (asset-index rooms/TO.md): the town's rooms are TO_*; to_darkstreet is the
   Otherworld town (its map is Mp_DarkTown); the fog town's streets are the ones the game calls outdoors (to_ca,
   to_ce, to_ho, to_mo, to_sa, to_th, ...: their zone's kind 3), the shops and the apartment are not */
int ps2xWeather11791ForRoom(const char *room, int outdoor)
{
    /* port 13407 (12-25: "in the silent hill intro do very light rain, like it's down to a sprinkle." + "normal
       rain"): the intro road (zone IntroRoad) gets a light sprinkle of ordinary grey rain, under the same WEATHER switch
       (its level is BLOOD RAIN's). PS2X_13407_OFF=1: no weather there, as before */
    if (room && strcmp(room, "introroad") == 0)
    {
        static int v = -1;
        if (v < 0)
        {
            const char *e = getenv("PS2X_13407_OFF");
            v = !(e && *e == '1');
            fprintf(stderr, "[librw] port 13407: a light sprinkle of grey rain on the intro road: %s\n", v ? "on (PS2X_13407_OFF=1: none)" : "off (PS2X_13407_OFF=1)");
        }
        return v ? kWeather11791Sprinkle : kWeather11791None;
    }
    if (!room || strncmp(room, "to_", 3) != 0)
        return kWeather11791None;
    if (strcmp(room, "to_darkstreet") == 0)
        return kWeather11791Rain;
    return outdoor ? kWeather11791Ash : kWeather11791None;
}

int ps2xWeather11791Wanted(void)
{
    return !s_gaveUp11791 && (s_ash11791 > 0 || s_rain11791 > 0) && ps2xWeather11791Available();
}

/* port 11796: the soft round ash that melts on the ground (PS2X_11796_OFF=1: the ragged flakes 11791 drew) */
static int ps2xAshSoft11796(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11796_OFF");
        v = !(e && *e && atoi(e) != 0);
        fprintf(stderr, "[librw] port 11796: FALLING ASH as soft round flakes that melt on the ground: %s\n",
                v ? "on (PS2X_11796_OFF=1: as 11791)" : "off (PS2X_11796_OFF=1)");
    }
    return v;
}

/* port 12314 (12-25: "the snow isn't very performance friendly ... a blinking part of it next to the flakes",
   "make the snow hit the ground and stay for a little bit before fading away"): falling ash keeps its size down to
   the ground (the ground hides it from there; no per-flake look at the ground under it, which every pixel paid for
   every cell it walked, up to 32 depth reads a pixel), and ash that has landed lies on the ground the camera sees
   for about a second, then fades. PS2X_12314_OFF=1: as 11796 (melting in the air, nothing on the ground) */
static int ps2xAshLands12314(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_12314_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 12314: FALLING ASH lands, stays a moment and fades (no ground reads in the air): %s\n",
                v ? "on (PS2X_12314_OFF=1: as 11796)" : "off (PS2X_12314_OFF=1)");
    }
    return v;
}

/* port 12315 (12-25: "make the rain and snow pause when I pause also make the blood rain darker in color and
   let snow and rain also land on travis. and make rain more performance friendly"):
     - the weather's clock runs only while the game's logic runs: StepFrame_1D6C08 switches its update set to
       SelectSet 0x1D6B40 when the pause / inventory screen opens and back to 0x1D6A78 when it closes (7641's run:
       "game logic paused" / "game logic runs"). Held: every flake, streak,
       landed flake and splash stays where it is
     - blood rain darker: its colour x 0.55, the torch's red on it x 0.6 (the splashes follow)
     - snow lands on Travis and rain splashes on him: upward-facing parts of him (shoulders, head, arms) get their own
       small grid that moves and turns with him (0.08 m cells for ash, 0.1 m for rain, smaller splashes), so what lands
       on him rides along. Travis = the nearest skinned model with the player's light group (4), as the frame drew it
     - rain cheaper: like 12314 for ash, a streak no longer looks at the ground under its cell for every cell each
       pixel walks; the ground in the picture already hides what is below it
   PS2X_12315_OFF=1: none of these (as 12314) */
static volatile int s_paused12315 = 0;
static float s_tr12315[16]; /* pos 3, right 3, forward 3, box lo 3, box hi 3, on */
static int ps2xWeather12315On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_12315_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 12315: weather holds while paused, darker blood rain, snow / rain land on Travis, rain without ground reads: %s\n",
                v ? "on (PS2X_12315_OFF=1: as 12314)" : "off (PS2X_12315_OFF=1)");
    }
    return v;
}
void ps2xWeather12315SetPaused(int paused) { s_paused12315 = paused ? 1 : 0; }
int ps2xWeather12315TravisWanted(void) { return ps2xWeather11791Wanted() && ps2xWeather12315On(); }
void ps2xWeather12315SetTravis(const float pos[3], const float axes[9], const float lo[3], const float hi[3], int on)
{
    if (!on)
    {
        s_tr12315[15] = 0.0f;
        return;
    }
    memcpy(s_tr12315, pos, 3 * sizeof(float));
    memcpy(s_tr12315 + 3, axes, 6 * sizeof(float)); /* (the right and forward axes; made level with the world in the pass) */
    memcpy(s_tr12315 + 9, lo, 3 * sizeof(float));
    memcpy(s_tr12315 + 12, hi, 3 * sizeof(float));
    s_tr12315[15] = 1.0f;
}

/* port 13408: rain on a grating beads and drips through instead of a ring (PS2X_13408_OFF=1: as 13407) */
/* port 14001 (12-25: "can you reduce the rain by half in the intro?"): the intro road's sprinkle (13407) has half
   the drops (a drop in 1 cell of 14 on HIGH, 20 on LOW) and half the splashes. PS2X_14001_OFF=1: as 13407 */
static int ps2xIntroHalf14001(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_14001_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 14001: the intro road's rain at half: %s\n", v ? "on (PS2X_14001_OFF=1: as 13407)" : "off (PS2X_14001_OFF=1)");
    }
    return v;
}

static int ps2xGrate13408(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_13408_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 13408: rain beads on gratings and falls through (no splash ring on them): %s\n", v ? "on (PS2X_13408_OFF=1: as before)" : "off (PS2X_13408_OFF=1)");
    }
    return v;
}

/* port 13405: rain splashes on Travis on any upward-facing part of him, lighter (PS2X_13405_OFF=1: as 13404) */
static int ps2xTravisSplash13405(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_13405_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 13405: rain splashes show on Travis's shoulders, back and arms: %s\n", v ? "on (PS2X_13405_OFF=1: as before)" : "off (PS2X_13405_OFF=1)");
    }
    return v;
}

/* port 13404: rain splashes lit by the flashlight, bigger and more often on Travis (PS2X_13404_OFF=1: as 13403) */
static int ps2xSplashLit13404(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_13404_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 13404: rain splashes lit by the flashlight, more on Travis: %s\n", v ? "on (PS2X_13404_OFF=1: as before)" : "off (PS2X_13404_OFF=1)");
    }
    return v;
}

/* port 13402 (12-25, of the game's unused full-screen rain CFullScreenRain: "Still could have it as an
   option"): RAIN STYLE PSP / ENHANCED (the default: the rain above). PSP draws the rain as the PSP code
   (game_mechanics.md 10.1, from BOOT.BIN 0x637A8 / 0x63AF8 / 0x64BDC) would: 600 drops in a 40 m box round the camera
   (falling 0.5 box a second along the world's down, wrapping round), each a camera-facing streak 1.6 m long along
   the trail (against its motion as the camera sees it, so streaks lean when Travis moves), grey 0.6, added over the
   picture, hidden behind what is nearer (the game kept depth testing, it only didn't write depth). The game's rain
   texture is never loaded by any room, so its look across the streak is ours: a thin soft core, 4 cm, never under a
   pixel. Its splashes: the rain's ground splashes (11797) in grey. Fog fades them as the rest. Plain C.
   PS2X_13402_OFF=1: no RAIN STYLE (always ENHANCED) */
/* port 14200 (12-25: "we don't need rain style anymore. It's affected by how many kills we do on a second
   playthrough after beating the game"): the RAIN STYLE and RAIN COLOUR lines are gone from PC SETTINGS and the
   launcher; the rain is always ENHANCED and always follows 13410's BUTCHER rule (normal rain; blood rain once the game
   has been beaten before and this game has 100 or more kills). An old rain_style= / rain_colour= in sho_pc.ini is
   left alone and does nothing. PS2X_14200_OFF=1: both lines back, as 13402 / 13410 */
static int ps2xRain14200On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_14200_OFF");
        on = !(e && *e == '1');
        if (on)
            fprintf(stderr, "[librw] port 14200: rain colour from your kills after beating the game (no RAIN STYLE / RAIN COLOUR lines)\n");
    }
    return on;
}
static volatile int s_rainStyle13402 = 1; /* 0 PSP, 1 ENHANCED */
int ps2xRainStyle13402Available(void)
{
    if (ps2xRain14200On()) /* port 14200: no RAIN STYLE: ENHANCED */
        return 0;
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_13402_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 13402: RAIN STYLE (PSP: the game's own unused rain): %s\n", v ? "on (PS2X_13402_OFF=1: ENHANCED always)" : "off (PS2X_13402_OFF=1)");
    }
    return v;
}
int ps2xRainStyle13402Level(void) { return ps2xRainStyle13402Available() ? s_rainStyle13402 : 1; }
void ps2xRainStyle13402SetLevel(int level) { s_rainStyle13402 = level == 0 ? 0 : 1; }
int ps2xRainStyle13402Parse(const char *t)
{
    while (t && (*t == ' ' || *t == '\t'))
        ++t;
    return t && (t[0] == 'p' || t[0] == 'P' || t[0] == '0') ? 0 : 1;
}
const char *ps2xRainStyle13402IniName(int level) { return level == 0 ? "psp" : "enhanced"; }
const char *ps2xRainStyle13402MenuName(int level) { return level == 0 ? "PSP" : "ENHANCED"; }

/* port 13409 (12-25: "can you make a normal rain appearance option ... the rain color can be based on the number
   of creatures killed to represent you turning into the butcher"): RAIN COLOUR BLOOD / NORMAL / KILLS for the
   Otherworld town's rain. NORMAL: the intro road's grey water rain (13407's colour), as many drops as BLOOD RAIN's
   level. KILLS: grey at 0 kills, blending to the blood red by 100 (the game's melee + gun + fist kill counts). */
static volatile int s_rainColour13409 = 0;
static volatile float s_kills13409 = 0.0f;
static volatile int s_beaten13410 = 0; /* port 13410: the game beaten before (system save or games-completed stat) */
int ps2xRainColour13409Available(void)
{
    if (ps2xRain14200On()) /* port 14200: no RAIN COLOUR line (the level is BUTCHER, below) */
        return 0;
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_13409_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 13409: RAIN COLOUR (blood, normal, or by your kills): %s\n", v ? "on (PS2X_13409_OFF=1: BLOOD always)" : "off (PS2X_13409_OFF=1)");
    }
    return v;
}
int ps2xRainColour13409Level(void) { return ps2xRain14200On() ? 2 : ps2xRainColour13409Available() ? s_rainColour13409 : 0; } /* (port 14200: always BUTCHER) */
void ps2xRainColour13409SetLevel(int level) { s_rainColour13409 = level == 1 || level == 2 ? level : 0; }
int ps2xRainColour13409Parse(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    return t[0] == 'n' || t[0] == 'N' ? 1 : t[0] == 'k' || t[0] == 'K' || ((t[0] == 'b' || t[0] == 'B') && (t[1] == 'u' || t[1] == 'U')) ? 2 : 0; /* (port 13410: butcher; kills as 13409 saved it) */
}
const char *ps2xRainColour13409IniName(int level) { return level == 1 ? "normal" : level == 2 ? "butcher" : "blood"; } /* (port 13410: was kills) */
const char *ps2xRainColour13409MenuName(int level) { return level == 1 ? "NORMAL" : level == 2 ? "BUTCHER" : "BLOOD"; } /* (port 13410: was KILLS) */
void ps2xRainColour13409SetKills(float kills) { s_kills13409 = kills > 0.0f && kills < 1e6f ? kills : 0.0f; }
void ps2xRainColour13410SetBeaten(int beaten) { s_beaten13410 = beaten ? 1 : 0; }
/* how grey the Otherworld rain is now: 0 blood .. 1 grey */
static float grey13409(void)
{
    static int lastK = -1;
    float g;
    int lv = ps2xRainColour13409Level();
    if (lv == 0)
        return 0.0f;
    if (lv == 1)
        return 1.0f;
    /* port 13410 (12-25: "just do regular rain vs bloodrain instead. 100+ is the butcher ending, only if you have
       beaten the game before. ie. have a beaten game system save file."): BUTCHER is a switch, no blend: blood once the
       game has been beaten before (13105's system save says finished, or the games-completed stat) and this game's
       kills are 100 or more; normal rain otherwise. PS2X_13410_OFF=1: 13409's blend by kills */
    {
        static int off = -1;
        if (off < 0)
        {
            const char *e = getenv("PS2X_13410_OFF");
            off = e && *e == '1';
            fprintf(stderr, "[librw] port 13410: RAIN COLOUR BUTCHER: blood rain once beaten before and 100+ kills, else normal: %s\n", off ? "off (PS2X_13410_OFF=1: 13409's blend)" : "on");
        }
        if (!off)
        {
            const int blood = s_beaten13410 && s_kills13409 >= 100.0f;
            if (blood * 1000000 + (int)s_kills13409 + s_beaten13410 * 500000 != lastK)
            {
                lastK = blood * 1000000 + (int)s_kills13409 + s_beaten13410 * 500000;
                fprintf(stderr, "[librw] port 13410: RAIN COLOUR BUTCHER: %d kills, beaten before: %s -> %s rain\n", (int)s_kills13409, s_beaten13410 ? "yes" : "no", blood ? "blood" : "normal");
            }
            return blood ? 0.0f : 1.0f;
        }
    }
    g = 1.0f - s_kills13409 / 100.0f;
    if ((int)s_kills13409 != lastK)
    {
        lastK = (int)s_kills13409;
        fprintf(stderr, "[librw] port 13409: RAIN COLOUR KILLS: %d kills, the rain %d%% blood\n", lastK, (int)(100.0f * (1.0f - (g < 0.0f ? 0.0f : g)) + 0.5f));
    }
    return g < 0.0f ? 0.0f : g > 1.0f ? 1.0f : g;
}

/* port 11797: blood rain stops at the ground and splashes (PS2X_11797_OFF=1: falls through it, as 11791) */
static int ps2xRainSplash11797(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11797_OFF");
        v = !(e && *e && atoi(e) != 0);
        fprintf(stderr, "[librw] port 11797: BLOOD RAIN stops at the ground with little splashes: %s\n",
                v ? "on (PS2X_11797_OFF=1: as 11791)" : "off (PS2X_11797_OFF=1)");
    }
    return v;
}

/* ---------------------------------------------------------------- the pass
   Each pixel walks its view through a world grid (cell by cell, nearest first, as far as the nearest of: the
   surface it sees, the fog's end, 40 m). The grid is fixed in a space that falls (and drifts on the wind) through
   the world, so every cell's flake falls with it; a cell holds one flake (or none) at a place, size and sway its
   own number gives. A flake (ash: a soft ragged disc; rain: a thin streak along its fall) covers the pixel by how
   close the view passes it, at least a pixel wide (then fainter, so far flakes don't sparkle), is faded into the
   game's fog by its distance, lit by the flashlight inside its cone, and left out when the camera sees a
   downward-facing surface right above it (a roof, an awning). The flakes go over the picture nearest first. */
static const char *const kFsWeather11791 = PS2X_SFX11710_GLSL
    "uniform sampler2D uColor;\n"
    "uniform sampler2D uNd;\n"
    "uniform vec4 uVr0;\n"     /* world -> camera rows: x y z, t */
    "uniform vec4 uVr1;\n"
    "uniform vec4 uVr2;\n"
    "uniform vec4 uUpV;\n"     /* the world's up in camera space */
    "uniform vec4 uUpW;\n"     /* the world's up in the world, w: seconds (wrapped) */
    "uniform vec4 uOff0;\n"    /* grid 0: the falling space's offset (world), w: cell size */
    "uniform vec4 uOff1;\n"    /* grid 1 */
    "uniform vec4 uKind;\n"    /* 1 ash / 2 rain, cells to walk, grids (1/2), how many cells hold a flake (0..1) */
    "uniform vec4 uFall;\n"    /* the fall's direction (world, unit), w: the streak's half length */
    "uniform vec4 uTorchP;\n"  /* camera space, w: on */
    "uniform vec4 uTorchD;\n"  /* camera space, w: the cone's cos */
    "uniform vec4 uTorchC;\n"  /* colour */
    "uniform vec4 uFogC;\n"    /* the fog's colour */
    "uniform vec4 uTrP;\n"    /* port 12315: Travis: his place, w 1 = known */
    "uniform vec4 uTrR;\n"    /* his right, level (world, unit) */
    "uniform vec4 uTrF;\n"    /* his forward, level */
    "uniform vec4 uTrLo;\n"   /* his box in the world */
    "uniform vec4 uTrHi;\n"   /* w: the lowest height over the box's bottom that counts as him (not the ground at his feet) */
    "uniform vec4 uGrate;\n"  /* port 13408: x 1 = rain on a grating beads and drips through (no ring) */
    "uniform vec4 uMore;\n"   /* port 12315: x 1 = darker blood rain, y 1 = rain without ground reads */
    "uniform vec4 uLand;\n"    /* port 14602: x 1 = the cards' drops / flakes make their own splashes / landed ash on the ground */
    "uniform vec4 uSoft;\n"    /* port 11796: x 1 = soft round ash that melts on the ground; port 11797: y 1 = rain stops at the ground and splashes; port 12314: z 1 = ash lands and stays a moment */
    "vec4 hash11791(vec3 p)\n"
    "{\n"
    "    vec4 q = fract(vec4(p.xyzx) * vec4(0.1031, 0.1030, 0.0973, 0.1099));\n"
    "    q += dot(q, q.wzxy + 33.33);\n"
    "    return fract((q.xxyz + q.yzzw) * q.zywx);\n"
    "}\n"
    "vec3 cam11791(vec3 W) { return vec3(dot(uVr0.xyz, W) + uVr0.w, dot(uVr1.xyz, W) + uVr1.w, dot(uVr2.xyz, W) + uVr2.w); }\n"
    "vec3 world11791(vec3 P)\n"
    "{\n"
    "    vec3 q = P - vec3(uVr0.w, uVr1.w, uVr2.w);\n"
    "    return q.x * uVr0.xyz + q.y * uVr1.xyz + q.z * uVr2.xyz;\n"
    "}\n"
    /* 1 = the camera sees a downward-facing surface above W (at most 1.2 m to the side, 0.3..9 m up) */
    "float roof11791(vec3 W, float k)\n"
    "{\n"
    "    vec3 Q = cam11791(W + uUpW.xyz * k);\n"
    "    if (Q.z < 0.2)\n"
    "        return 0.0;\n"
    "    vec3 q = uvAt(Q);\n"
    "    if (q.x < 0.0 || q.x > 1.0 || q.y < 0.0 || q.y > 1.0)\n"
    "        return 0.0;\n"
    "    vec4 nd = textureLod(uNd, q.xy, 0.0);\n"
    "    if (nd.w <= 0.0 || nd.w > Q.z - 0.25 || dot(nd.xyz, uUpV.xyz) > -0.35)\n"
    "        return 0.0;\n"
    "    vec3 H = world11791(viewAt(q.xy, nd.w)) - W;\n"
    "    float up = dot(H, uUpW.xyz);\n"
    "    vec3 side = H - uUpW.xyz * up;\n"
    "    return up > 0.3 && up < 9.0 && dot(side, side) < 1.44 ? 1.0 : 0.0;\n"
    "}\n"
    /* port 11796 (12-24: "make it melt away on the ground"): how high W is over the ground the camera sees
       under it (an upward-facing surface at most 0.6 m to the side), or 99 when it sees none */
    "float ground11791(vec3 W)\n"
    "{\n"
    "    vec3 Q = cam11791(W - uUpW.xyz * 0.25);\n"
    "    if (Q.z < 0.2)\n"
    "        return 99.0;\n"
    "    vec3 q = uvAt(Q);\n"
    "    if (q.x < 0.0 || q.x > 1.0 || q.y < 0.0 || q.y > 1.0)\n"
    "        return 99.0;\n"
    "    vec4 nd = textureLod(uNd, q.xy, 0.0);\n"
    "    if (nd.w <= 0.0 || dot(nd.xyz, uUpV.xyz) < 0.5)\n"
    "        return 99.0;\n"
    "    vec3 H = W - world11791(viewAt(q.xy, nd.w));\n"
    "    float up = dot(H, uUpW.xyz);\n"
    "    vec3 side = H - uUpW.xyz * up;\n"
    "    return dot(side, side) < 0.36 ? up : 99.0;\n"
    "}\n"
    /* port 12315: the grid a landing uses at W: Travis's own (cell cT, moving with him) where W is on him, else the
       world's (cell cW) */
    "vec2 surf12315(vec3 W, vec3 e1, vec3 e2, float cW, float cT, out float onT)\n"
    "{\n"
    "    onT = 0.0;\n"
    "    if (uTrP.w > 0.5 && all(greaterThan(W, uTrLo.xyz - 0.03)) && all(lessThan(W, uTrHi.xyz + 0.03)) &&\n"
    "        dot(W, uUpW.xyz) - min(dot(uTrLo.xyz, uUpW.xyz), dot(uTrHi.xyz, uUpW.xyz)) > uTrHi.w)\n"
    "    {\n"
    "        onT = 1.0;\n"
    "        vec3 L = W - uTrP.xyz;\n"
    "        return vec2(dot(L, uTrR.xyz), dot(L, uTrF.xyz)) / cT;\n"
    "    }\n"
    "    return vec2(dot(W, e1), dot(W, e2)) / cW;\n"
    "}\n"
    "void main()\n"
    "{\n"
    "    vec4 c = textureLod(uColor, vUv, 0.0);\n"
    "    float dPic = textureLod(uNd, vUv, 0.0).w;\n"
    "    vec3 rc = normalize(viewAt(vUv, 1.0));\n"
    "    vec3 dW = normalize(rc.x * uVr0.xyz + rc.y * uVr1.xyz + rc.z * uVr2.xyz);\n"
    "    vec3 camW = world11791(vec3(0.0));\n"
    "    float zEnd = uFogSfx.x > 0.5 ? uFogSfx.y : 40.0;\n"
    "    if (dPic > 0.0) zEnd = min(zEnd, dPic);\n"
    "    float tMax = min(zEnd / max(rc.z, 0.05), 40.0);\n"
    "    bool rain = uKind.x > 1.5;\n"
    "    float fogL = dot(uFogC.rgb, vec3(0.299, 0.587, 0.114));\n"
    "    bool grey = uSoft.w > 1.5;\n" /* port 13407: the intro road's sprinkle */
    "    float gry = grey ? 1.0 : clamp(uSoft.w, 0.0, 1.0);\n" /* port 13409: how grey (RAIN COLOUR) */
    "    vec3 tR = mix(vec3(0.95, 0.16, 0.1) * (uMore.x > 0.5 ? 0.48 : 0.8), vec3(0.75, 0.78, 0.85) * 0.6, gry);\n" /* (its colour in the flashlight) */
    "    vec3 base = rain ? mix(vec3(0.34, 0.035, 0.03) * (0.55 + 0.9 * fogL) * (uMore.x > 0.5 ? 0.55 : 1.0),\n"
    "                           vec3(0.62, 0.65, 0.70) * (0.4 + 0.6 * clamp(fogL * 1.4, 0.0, 1.0)), gry)\n"
    "                     : vec3(0.80, 0.79, 0.77) * (0.45 + 0.55 * clamp(fogL * 1.4, 0.0, 1.0));\n"
    "    vec3 b1 = cross(dW, uUpW.xyz);\n"
    "    b1 = dot(b1, b1) > 1e-6 ? normalize(b1) : vec3(1.0, 0.0, 0.0);\n"
    "    vec3 b2 = cross(dW, b1);\n"
    "    float pixK = 2.0 * uSize.w / max(uProjB.y, 1e-4);\n" /* a pixel's size per metre of distance */
    "    vec3 TD = normalize(uTorchD.xyz + vec3(0.0, 0.0, 1e-6));\n"
    "    vec3 acc = vec3(0.0);\n"
    "    float A = 0.0;\n"
    "    if (uKind.y > 0.5)\n" /* port 14600: no walk at all when the cards draw the flakes (one branch for the whole picture) */
    "    for (int g = 0; g < 2; ++g)\n"
    "    {\n"
    "        if (float(g) < uKind.z)\n"
    "        {\n"
    "            vec4 off = g == 0 ? uOff0 : uOff1;\n"
    "            float S = off.w;\n"
    "            vec3 o = camW + off.xyz;\n"
    "            vec3 cell = floor(o / S);\n"
    "            vec3 sv = step(0.0, dW) * 2.0 - 1.0;\n"
    "            vec3 inv = 1.0 / max(abs(dW), vec3(1e-5));\n"
    "            vec3 tDelta = S * inv;\n"
    "            vec3 tNext = ((cell + step(0.0, dW)) * S - o) * sv * inv;\n"
    "            float tCur = 0.0;\n"
    "            for (int i = 0; i < 16; ++i)\n"
    "            {\n"
    "                if (float(i) < uKind.y && tCur < tMax && A < 0.98)\n"
    "                {\n"
    "                    vec4 h = hash11791(mod(cell, 64.0) + vec3(float(g) * 17.0, 0.0, 0.0));\n"
    "                    if (h.w < uKind.w)\n"
    "                    {\n"
    "                        vec3 cU = (cell + 0.25 + 0.5 * h.xyz) * S;\n"
    "                        float a = 0.0, t = 0.0;\n"
    "                        if (rain)\n"
    "                        {\n"
    "                            vec3 w0 = o - cU;\n"
    "                            float b = dot(dW, uFall.xyz), d1 = dot(dW, w0), e1 = dot(uFall.xyz, w0);\n"
    "                            float den = max(1.0 - b * b, 1e-4);\n"
    "                            float sHi = uFall.w;\n"
    /* port 11797 (12-24: "make it hit the ground ... and make little splashes"): a streak ends at the ground
       the camera sees under it (none of it below; one wholly under the ground is not drawn) */
    "                            if (uSoft.y > 0.5 && uMore.y < 0.5)\n"
    "                            {\n"
    "                                float gh = ground11791(cU - off.xyz);\n"
    "                                if (gh < 50.0)\n"
    "                                    sHi = min(sHi, gh / max(-dot(uFall.xyz, uUpW.xyz), 0.3));\n"
    "                            }\n"
    "                            float s = clamp((e1 - b * d1) / den, -uFall.w, max(sHi, -uFall.w));\n"
    "                            vec3 Qs = cU + uFall.xyz * s;\n"
    "                            t = dot(Qs - o, dW);\n"
    "                            float dist = length(o + dW * t - Qs);\n"
    "                            float r = 0.004 * (0.7 + 0.6 * h.x);\n"
    "                            float re = max(r, pixK * t * rc.z * 0.75);\n"
    "                            a = (1.0 - smoothstep(re * 0.4, re, dist)) * (r / re) * 0.55;\n"
    "                            if (sHi < -uFall.w)\n" /* port 11797: under the ground */
    "                                a = 0.0;\n"
    "                        }\n"
    "                        else\n"
    "                        {\n"
    "                            float ph = 6.2831853 * h.y;\n"
    "                            cU += vec3(0.12 * S * sin(uUpW.w * (0.8 + 0.7 * h.x) + ph), 0.0, 0.12 * S * cos(uUpW.w * (0.7 + 0.6 * h.z) + ph));\n"
    "                            vec3 v = cU - o;\n"
    "                            t = dot(v, dW);\n"
    "                            vec3 wv = v - dW * t;\n"
    "                            float dist = length(wv);\n"
    /* port 11796 (12-24: "make the snow softer like little soft circles and make it melt away on the
       ground to disappear"): a round flake that fades out softly from its middle (was a ragged disc), melting as it
       nears the ground: smaller and fainter over its last 0.6 m, gone at the ground. uSoft 0: as 11791 drew it. */
    "                            if (uSoft.x > 0.5)\n"
    "                            {\n"
    "                                float melt = uSoft.z > 0.5 ? 1.0 : clamp(ground11791(cU - off.xyz) / 0.6, 0.0, 1.0);\n" /* port 12314: whole down to the ground */
    "                                melt = melt * melt * (3.0 - 2.0 * melt);\n"
    "                                float r = 0.024 * (0.6 + 0.8 * h.x) * (0.45 + 0.55 * melt);\n"
    "                                float re = max(r, pixK * t * rc.z * 0.9);\n"
    "                                float x = dist / re;\n"
    "                                a = exp(-3.2 * x * x) * (1.0 - smoothstep(0.8, 1.0, x)) * (r / re) * (r / re) * 0.8 * melt;\n"
    "                                a *= 0.85 + 0.15 * sin(uUpW.w * (1.5 + 1.5 * h.y) + ph);\n" /* (tumbling, gentler) */
    "                            }\n"
    "                            else\n"
    "                            {\n"
    "                                float r = 0.02 * (0.6 + 0.8 * h.x);\n"
    "                                float re = max(r, pixK * t * rc.z * 0.75);\n"
    "                                float ang = atan(dot(wv, b2), dot(wv, b1) + 1e-6);\n"
    "                                float rr = re * (1.0 + 0.3 * sin(3.0 * ang + 6.2831853 * h.z + uUpW.w * (1.0 + h.x)));\n"
    "                                a = (1.0 - smoothstep(rr * 0.55, rr, dist)) * (r / re) * (r / re) * 0.85;\n"
    "                                a *= 0.75 + 0.25 * sin(uUpW.w * (2.0 + 2.0 * h.y) + ph);\n" /* (tumbling) */
    "                            }\n"
    "                        }\n"
    "                        if (a > 0.003 && t > 0.05 && t < tMax)\n"
    "                        {\n"
    "                            vec3 cW = cU - off.xyz;\n"
    "                            if (roof11791(cW, 2.0) > 0.5 || roof11791(cW, 5.0) > 0.5)\n"
    "                                a = 0.0;\n"
    "                            float z = t * rc.z;\n"
    "                            float keep = fogKeep(z);\n"
    "                            vec3 lit = base;\n"
    "                            if (uTorchP.w > 0.5)\n"
    "                            {\n"
    "                                vec3 L = rc * t - uTorchP.xyz;\n"
    "                                float l = length(L);\n"
    "                                float cone = smoothstep(uTorchD.w, mix(uTorchD.w, 1.0, 0.35), dot(L / max(l, 1e-4), TD));\n"
    "                                float fade = 1.0 / (1.0 + l * l * (1.0 / 25.0));\n"
    "                                lit += (rain ? tR : base * 1.2) * uTorchC.rgb * (cone * fade * 2.0);\n"
    "                            }\n"
    "                            vec3 col = mix(uFogC.rgb, lit, keep);\n"
    "                            a *= 0.4 + 0.6 * keep;\n"
    "                            acc += (1.0 - A) * a * col;\n"
    "                            A += (1.0 - A) * a;\n"
    "                        }\n"
    "                    }\n"
    "                    if (tNext.x < tNext.y && tNext.x < tNext.z) { cell.x += sv.x; tCur = tNext.x; tNext.x += tDelta.x; }\n"
    "                    else if (tNext.y < tNext.z) { cell.y += sv.y; tCur = tNext.y; tNext.y += tDelta.y; }\n"
    "                    else { cell.z += sv.z; tCur = tNext.z; tNext.z += tDelta.z; }\n"
    "                }\n"
    "            }\n"
    "        }\n"
    "    }\n"
    /* port 11797: little splashes where the rain lands. Ground the camera sees (an upward-facing surface, solid:
       through the holes of a grate or a chain-link fence the camera sees what is behind, so they get none) within
       12 m holds a flat grid of 0.45 m cells; a cell's drop lands at its own place and time, every 0.5..1.2 s, as a
       ring that widens to 7 cm and fades in 0.25 s. None under a roof or an awning. LOW: half the cells. */
    "    vec3 sCol = vec3(0.0);\n"
    "    float sA = 0.0;\n"
    "    float landK = uLand.x;\n" /* port 14602 (DIRECTX 9's cards can't: the random ones, as before) */
    "#ifdef PS2X_SM3\n"
    "    landK = 0.0;\n"
    "#endif\n"
    "    if (rain && uSoft.y > 0.5 && dPic > 0.0 && dPic < 12.0)\n"
    "    {\n"
    /* port 13405 (12-25 on 13404: "can't see it bounce off of travis still"): a splash needed a surface facing
       up (0.6), and on Travis seen from behind that is only the top of his shoulders and head: in a test figure 1 in 500
       of his pixels a frame. On him any surface facing up at all (0.15: shoulders, upper back, arms) takes them, and
       they are a lighter red, a little stronger, so they read on his dark jacket. PS2X_13405_OFF=1: as 13404 */
    "        vec4 ndP = textureLod(uNd, vUv, 0.0);\n"
    "        float upN = dot(ndP.xyz, uUpV.xyz);\n"
    "        vec3 Pv = viewAt(vUv, dPic);\n"
    "        vec3 P = world11791(Pv);\n"
    "        vec3 e1 = normalize(abs(uUpW.y) < 0.9 ? cross(uUpW.xyz, vec3(0.0, 1.0, 0.0)) : cross(uUpW.xyz, vec3(1.0, 0.0, 0.0)));\n"
    "        vec3 e2 = cross(uUpW.xyz, e1);\n"
    "        float onT;\n"
    /* port 13408 (12-25: "the rain should hit and fall through grating as little droplets instead of splash on
       it. Can you tell what is grating?"): yes, from the picture itself: a grating is an upward-facing surface with
       holes a few cm apart, so 5 cm to both sides of a bar the camera sees much farther down (the ground below). Where
       a pair of opposite taps (across, along or on a diagonal) both find such a hole it is a grating's bar (a ledge's
       edge only ever has one side): no ring there,
       a drop beads on the bar for an instant and drips off, smaller cells (0.2 m), and the falling rain already goes on
       through the holes to the ground below, where it splashes as before. PS2X_13408_OFF=1: as 13407 */
    "        float grate = 0.0;\n"
    "        if (uGrate.x > 0.5 && upN > 0.6 && dPic < 12.0)\n"
    "        {\n"
    "            vec3 v1 = vec3(dot(uVr0.xyz, e1), dot(uVr1.xyz, e1), dot(uVr2.xyz, e1)) * 0.05;\n"
    "            vec3 v2 = vec3(dot(uVr0.xyz, e2), dot(uVr1.xyz, e2), dot(uVr2.xyz, e2)) * 0.05;\n"
    "            for (int i = 0; i < 4; ++i)\n"
    "            {\n"
    "                vec3 o = i == 0 ? v1 : i == 1 ? v2 : i == 2 ? (v1 + v2) * 0.7071 : (v1 - v2) * 0.7071;\n"
    "                vec3 qa = uvAt(Pv + o), qb = uvAt(Pv - o);\n"
    "                float da = textureLod(uNd, qa.xy, 0.0).w, db = textureLod(uNd, qb.xy, 0.0).w;\n"
    "                if ((da <= 0.0 || da > qa.z + 0.15) && (db <= 0.0 || db > qb.z + 0.15))\n"
    "                    grate = 1.0;\n"
    "            }\n"
    "        }\n"
    "        vec2 g2 = upN > 0.6 || uTrHi.w > 0.0 && uMore.w > 1.5 ? surf12315(P, e1, e2, grate > 0.5 ? 0.2 : 0.45, 0.1, onT) : vec2(0.0);\n"
    "        if (onT > 0.5) grate = 0.0;\n"
    "        if ((onT > 0.5 || landK < 0.5) && (upN > 0.6 && (onT < 0.5 || uMore.w < 1.5) || upN > 0.15 && onT > 0.5 && uMore.w > 1.5))\n"
    "        {\n"
    "            vec2 cl = floor(g2);\n"
    "            vec4 h = hash11791(vec3(mod(cl, 64.0), 5.0 + 3.0 * onT + 7.0 * grate));\n"
    "            if (h.w < 0.5 * uKind.z * (grey ? 0.35 * (uGrate.y > 0.0 ? uGrate.y : 1.0) : 1.0))\n" /* port 14001: y = the sprinkle's splashes scaled */
    "            {\n"
    "                float per = (0.5 + 0.7 * h.x) * (uMore.w > 0.5 && onT > 0.5 ? 0.6 : 1.0);\n"
    "                float age = fract(uUpW.w / per + h.y) * per;\n"
    "                if (age < 0.25)\n"
    "                {\n"
    "                    float k = age / 0.25;\n"
    "                    vec2 at = cl + 0.2 + 0.6 * h.zx;\n"
    "                    float dist = length(g2 - at) * (onT > 0.5 ? 0.1 : grate > 0.5 ? 0.2 : 0.45);\n"
    "                    float rad = (0.012 + 0.058 * sqrt(k)) * (onT > 0.5 ? (uMore.w > 0.5 ? 0.8 : 0.5) : 1.0);\n"
    "                    float w = max(0.006, pixK * dPic * 0.8);\n"
    "                    float ring = 1.0 - smoothstep(w * 0.5, w * 1.5, abs(dist - rad));\n"
    "                    float dot0 = (1.0 - smoothstep(0.0, 0.25, k)) * (1.0 - smoothstep(0.004, max(0.012, w), dist));\n"
    "                    if (grate > 0.5)\n" /* port 13408: a bead, no ring */
    "                    {\n"
    "                        ring = 0.0;\n"
    "                        dot0 = 1.0 - smoothstep(0.006, max(0.014, w * 1.2), dist);\n"
    "                    }\n"
    "                    float sa = max(ring * 0.55, dot0 * (grate > 0.5 ? 0.85 : 0.7)) * (1.0 - k) * (1.0 - smoothstep(8.0, 12.0, dPic));\n"
    "                    if (sa > 0.003 && roof11791(P, 2.0) < 0.5 && roof11791(P, 5.0) < 0.5)\n"
    "                    {\n"
    "                        float keep = fogKeep(dPic);\n"
    /* port 13404 (12-25 on 13403: "still the barrel and I couldn't see the rain hit travis either"): the splashes
       were lit only by the room's base colour, never by the flashlight (the falling streaks and the landed ash are), so
       in the dark Otherworld town, where the flashlight is the light, the drops hitting the barrel and Travis didn't
       show. Now a splash in the flashlight's cone is lit as a streak there is; on Travis they come 1.7 x as often and
       are 1.6 x wider (0.8 of a ground one) */
    "                        vec3 litS = base * 1.35;\n"
    "                        if (uMore.w > 0.5 && uTorchP.w > 0.5)\n"
    "                        {\n"
    "                            vec3 L = Pv - uTorchP.xyz;\n"
    "                            float l = length(L);\n"
    "                            float cone = smoothstep(uTorchD.w, mix(uTorchD.w, 1.0, 0.35), dot(L / max(l, 1e-4), TD));\n"
    "                            litS += tR * uTorchC.rgb * (cone * 2.0 / (1.0 + l * l * (1.0 / 25.0)));\n"
    "                        }\n"
    "                        if (onT > 0.5 && uMore.w > 1.5) { litS = max(litS, base * 1.35 + mix(vec3(0.42, 0.1, 0.08), vec3(0.2), gry)); sa = min(sa * 1.5, 0.9); }\n" /* port 13405 */
    "                        sCol = mix(uFogC.rgb, uMore.z > 0.5 ? min(c.rgb + 0.4, vec3(1.0)) : litS, keep);\n" /* port 13402: PSP: grey, added */
    "                        sA = sa * (0.4 + 0.6 * keep);\n"
    "                    }\n"
    "                }\n"
    "            }\n"
    "        }\n"
    "    }\n"
    /* port 12314: ash that has landed. Ground the camera sees (upward-facing) within 15 m holds a flat grid of 0.3 m
       cells; a cell's flake lands at its own place and time, every 3..5 s, lies there for most of its 1.6..2.4 s and
       fades out over the rest. Lit and fogged as the falling ones; none under a roof or an awning */
    "    if (!rain && uSoft.z > 0.5 && dPic > 0.0 && dPic < 15.0)\n"
    "    {\n"
    "        vec4 ndL = textureLod(uNd, vUv, 0.0);\n"
    "        if (dot(ndL.xyz, uUpV.xyz) > 0.6)\n"
    "        {\n"
    "            vec3 Pv = viewAt(vUv, dPic);\n"
    "            vec3 P = world11791(Pv);\n"
    "            vec3 e1 = normalize(abs(uUpW.y) < 0.9 ? cross(uUpW.xyz, vec3(0.0, 1.0, 0.0)) : cross(uUpW.xyz, vec3(1.0, 0.0, 0.0)));\n"
    "            vec3 e2 = cross(uUpW.xyz, e1);\n"
    "            float onT;\n"
    "            vec2 g2 = surf12315(P, e1, e2, 0.3, 0.08, onT);\n"
    "            vec2 cl = floor(g2);\n"
    "            vec4 h = hash11791(vec3(mod(cl, 64.0), 9.0 + 3.0 * onT));\n"
    "            if (h.w < 0.35 * uKind.z && (onT > 0.5 || landK < 0.5))\n"
    "            {\n"
    "                float per = 3.0 + 2.0 * h.x;\n"
    "                float life = 1.6 + 0.8 * h.z;\n"
    "                float age = fract(uUpW.w / per + h.y) * per;\n"
    "                if (age < life)\n"
    "                {\n"
    "                    vec2 at = cl + 0.2 + 0.6 * h.zx;\n"
    "                    float dist = length(g2 - at) * (onT > 0.5 ? 0.08 : 0.3);\n"
    "                    float r = 0.018 * (0.6 + 0.8 * h.x);\n"
    "                    float re = max(r, pixK * dPic * 0.9);\n"
    "                    float x = dist / re;\n"
    "                    float la = exp(-3.2 * x * x) * (1.0 - smoothstep(0.8, 1.0, x)) * (r / re) * (r / re) * 0.75;\n"
    "                    la *= smoothstep(0.0, 0.06, age) * (1.0 - smoothstep(life * 0.55, life, age)) * (1.0 - smoothstep(10.0, 15.0, dPic));\n"
    "                    if (la > 0.003 && roof11791(P, 2.0) < 0.5 && roof11791(P, 5.0) < 0.5)\n"
    "                    {\n"
    "                        vec3 lit = base;\n"
    "                        if (uTorchP.w > 0.5)\n"
    "                        {\n"
    "                            vec3 L = Pv - uTorchP.xyz;\n"
    "                            float l = length(L);\n"
    "                            float cone = smoothstep(uTorchD.w, mix(uTorchD.w, 1.0, 0.35), dot(L / max(l, 1e-4), TD));\n"
    "                            lit += base * 1.2 * uTorchC.rgb * (cone * 2.0 / (1.0 + l * l * (1.0 / 25.0)));\n"
    "                        }\n"
    "                        float keep = fogKeep(dPic);\n"
    "                        sCol = mix(uFogC.rgb, lit, keep);\n"
    "                        sA = la * (0.4 + 0.6 * keep);\n"
    "                    }\n"
    "                }\n"
    "            }\n"
    "        }\n"
    "    }\n"
    "    c.rgb = c.rgb * (1.0 - sA) + sCol * sA;\n"
    "    finalColor = vec4(c.rgb * (1.0 - A) + acc, c.a);\n"
    "}\n";

static struct
{
    int tried, ok;
    GLuint11710 p;
    GLint11710 uColor, uNd, uVr0, uVr1, uVr2, uUpV, uUpW, uOff0, uOff1, uKind, uFall, uTorchP, uTorchD, uTorchC, uFogC;
    GLint11710 uSoft; /* port 11796 */
    GLint11710 uLand; /* port 14602 */
    GLint11710 uTrP, uTrR, uTrF, uTrLo, uTrHi, uMore; /* port 12315 */
    GLint11710 uGrate; /* port 13408 */
    double clock12315, last12315;
    unsigned long frames;
    int lastKind;
} s11791;

static int make11791(void)
{
#define G g_sfxGl11710
    if (s11791.tried)
        return s11791.ok;
    s11791.tried = 1;
    s11791.p = ps2xSfx11710Program(kFsWeather11791, "weather");
    if (!s11791.p)
        return 0;
    s11791.uColor = G.GetUniformLocation(s11791.p, "uColor");
    s11791.uNd = G.GetUniformLocation(s11791.p, "uNd");
    s11791.uVr0 = G.GetUniformLocation(s11791.p, "uVr0");
    s11791.uVr1 = G.GetUniformLocation(s11791.p, "uVr1");
    s11791.uVr2 = G.GetUniformLocation(s11791.p, "uVr2");
    s11791.uUpV = G.GetUniformLocation(s11791.p, "uUpV");
    s11791.uUpW = G.GetUniformLocation(s11791.p, "uUpW");
    s11791.uOff0 = G.GetUniformLocation(s11791.p, "uOff0");
    s11791.uLand = G.GetUniformLocation(s11791.p, "uLand"); /* port 14602 */
    s11791.uOff1 = G.GetUniformLocation(s11791.p, "uOff1");
    s11791.uKind = G.GetUniformLocation(s11791.p, "uKind");
    s11791.uFall = G.GetUniformLocation(s11791.p, "uFall");
    s11791.uTorchP = G.GetUniformLocation(s11791.p, "uTorchP");
    s11791.uTorchD = G.GetUniformLocation(s11791.p, "uTorchD");
    s11791.uTorchC = G.GetUniformLocation(s11791.p, "uTorchC");
    s11791.uFogC = G.GetUniformLocation(s11791.p, "uFogC");
    s11791.uSoft = G.GetUniformLocation(s11791.p, "uSoft"); /* port 11796 */
    s11791.uTrP = G.GetUniformLocation(s11791.p, "uTrP"); /* port 12315 */
    s11791.uTrR = G.GetUniformLocation(s11791.p, "uTrR");
    s11791.uTrF = G.GetUniformLocation(s11791.p, "uTrF");
    s11791.uTrLo = G.GetUniformLocation(s11791.p, "uTrLo");
    s11791.uTrHi = G.GetUniformLocation(s11791.p, "uTrHi");
    s11791.uMore = G.GetUniformLocation(s11791.p, "uMore");
    s11791.uGrate = G.GetUniformLocation(s11791.p, "uGrate"); /* port 13408 */
    s11791.ok = 1;
    fprintf(stderr, "[librw] port 11791: the weather shader built\n");
    return 1;
#undef G
}

/* port 13402: the PSP rain's streaks */
static const char *const kVsRain13402 =
    "#version 330\n"
    "in vec3 aPos;\n"   /* camera space: a point on the streak's line */
    "in vec3 aPerp;\n"  /* across the streak, facing the camera */
    "in vec2 aSide;\n"  /* -1 / 1 across, 0 / 1 along */
    "uniform vec4 uProjA;\n"
    "uniform vec4 uProjB;\n"
    "uniform vec4 uSize;\n"
    "out vec2 vS;\n"
    "out float vZ;\n"
    "out float vK;\n"
    "void main()\n"
    "{\n"
    "    float pixK = 2.0 * uSize.w / max(uProjB.y, 1e-4);\n"
    "    float w = max(0.02, pixK * aPos.z * 0.75);\n"
    "    vec3 P = aPos + aPerp * (aSide.x * w);\n"
    "    vS = aSide;\n"
    "    vZ = P.z;\n"
    "    vK = 0.02 / w;\n"
    "    gl_Position = vec4(P.x * uProjB.x + uProjB.z * uProjA.z * P.z, P.y * uProjB.y + uProjB.w * uProjA.z * P.z, 0.0, P.z);\n"
    "}\n";
static const char *const kFsRain13402 =
    "#version 330\n"
    "uniform sampler2D uColor;\n"
    "uniform sampler2D uNd;\n"
    "uniform vec4 uFogSfx;\n"
    "in vec2 vS;\n"
    "in float vZ;\n"
    "in float vK;\n"
    "out vec4 finalColor;\n"
    "void main()\n"
    "{\n"
    "    ivec2 at = ivec2(gl_FragCoord.xy);\n"
    "    float d = texelFetch(uNd, at, 0).w;\n"
    "    if (d > 0.0 && vZ > d)\n"
    "        discard;\n"
    "    vec4 c = texelFetch(uColor, at, 0);\n"
    "    float keep = uFogSfx.x > 0.5 ? clamp((uFogSfx.y - vZ) / max(uFogSfx.y - uFogSfx.z, 1e-3), 0.0, 1.0) : 1.0;\n"
    "    float a = exp(-3.0 * vS.x * vS.x) * sin(3.14159265 * clamp(vS.y, 0.0, 1.0)) * vK;\n"
    "    finalColor = vec4(min(c.rgb + vec3(0.6) * a * keep, vec3(1.0)), c.a);\n"
    "}\n";
#define kDrops13402 600
static struct
{
    int tried, ok;
    GLuint11710 p, vao, vbo;
    GLint11710 uColor, uNd;
    float drop[kDrops13402][3];
    float v[kDrops13402 * 6 * 8];
    double lastT;
    float lastCam[3], camVel[3];
    int haveCam;
} s13402;

static GLuint11710 shader13402(GLenum11710 kind, const char *text)
{
#define G g_sfxGl11710
    GLuint11710 s = G.CreateShader(kind);
    GLint11710 ok = 0;
    if (!s)
        return 0;
    G.ShaderSource(s, 1, &text, NULL);
    G.CompileShader(s);
    G.GetShaderiv(s, 0x8B81 /* COMPILE_STATUS */, &ok);
    if (!ok)
    {
        char log[1024];
        GLsizei11710 n = 0;
        log[0] = 0;
        G.GetShaderInfoLog(s, (GLsizei11710)sizeof log - 1, &n, log);
        log[n > 0 && n < (GLsizei11710)sizeof log ? n : 0] = 0;
        fprintf(stderr, "[librw] port 13402: the PSP rain's shader didn't build: %s\n", log);
        G.DeleteShader(s);
        return 0;
    }
    return s;
#undef G
}

static int make13402(void)
{
#define G g_sfxGl11710
    GLuint11710 vs, fs;
    GLint11710 ok = 0;
    unsigned seed = 0x13402u;
    int i, k;
    if (s13402.tried)
        return s13402.ok;
    s13402.tried = 1;
    vs = shader13402(0x8B31 /* VERTEX_SHADER */, kVsRain13402);
    fs = vs ? shader13402(0x8B30 /* FRAGMENT_SHADER */, kFsRain13402) : 0;
    if (!vs || !fs)
    {
        if (vs)
            G.DeleteShader(vs);
        return 0;
    }
    s13402.p = G.CreateProgram();
    G.AttachShader(s13402.p, vs);
    G.AttachShader(s13402.p, fs);
    G.BindAttribLocation(s13402.p, 0, "aPos");
    G.BindAttribLocation(s13402.p, 1, "aPerp");
    G.BindAttribLocation(s13402.p, 2, "aSide");
    G.LinkProgram(s13402.p);
    G.GetProgramiv(s13402.p, 0x8B82 /* LINK_STATUS */, &ok);
    G.DeleteShader(vs);
    G.DeleteShader(fs);
    if (!ok)
    {
        fprintf(stderr, "[librw] port 13402: the PSP rain's program didn't link\n");
        return 0;
    }
    s13402.uColor = G.GetUniformLocation(s13402.p, "uColor");
    s13402.uNd = G.GetUniformLocation(s13402.p, "uNd");
    G.GenVertexArrays(1, &s13402.vao);
    G.BindVertexArray(s13402.vao);
    G.GenBuffers(1, &s13402.vbo);
    G.BindBuffer(0x8892 /* ARRAY_BUFFER */, s13402.vbo);
    for (i = 0; i < 3; ++i)
        G.EnableVertexAttribArray((GLuint11710)i);
    G.VertexAttribPointer(0, 3, 0x1406 /* FLOAT */, 0, 32, (const void *)0);
    G.VertexAttribPointer(1, 3, 0x1406, 0, 32, (const void *)12);
    G.VertexAttribPointer(2, 2, 0x1406, 0, 32, (const void *)24);
    for (i = 0; i < kDrops13402; ++i) /* the drops' places in the 0..1 box (the PSP's +0x40 table is random too) */
        for (k = 0; k < 3; ++k)
        {
            seed = seed * 1664525u + 1013904223u;
            s13402.drop[i][k] = (float)((seed >> 8) & 0xFFFFFFu) / 16777216.0f;
        }
    s13402.ok = 1;
    fprintf(stderr, "[librw] port 13402: the PSP rain built (%d drops)\n", kDrops13402);
    return 1;
#undef G
}

static void pspRain13402(const Ps2xSfx11710Frame *f, const float upW[3], double t)
{
#define G g_sfxGl11710
    const float *R = f->view; /* rows: right, up, ahead (x y z t) */
    const float box = 20.0f, len = 1.6f;
    float cam[3], trail[3], vv[3], l;
    double dt;
    int i, k, n = 0;
    GLuint11710 nd, copy;
    if (!make13402())
        return;
    for (k = 0; k < 3; ++k) /* the camera in the world */
        cam[k] = -(R[k] * R[3] + R[4 + k] * R[7] + R[8 + k] * R[11]);
    dt = t - s13402.lastT;
    if (s13402.haveCam && dt > 1e-4 && dt < 0.25) /* the camera's motion (the PSP adds it to the drops' as it draws) */
        for (k = 0; k < 3; ++k)
        {
            float v = (float)((cam[k] - s13402.lastCam[k]) / dt);
            v = v > 10.0f ? 10.0f : v < -10.0f ? -10.0f : v;
            s13402.camVel[k] = 0.7f * s13402.camVel[k] + 0.3f * v;
        }
    if (dt != 0.0 || !s13402.haveCam)
    {
        memcpy(s13402.lastCam, cam, sizeof cam);
        s13402.lastT = t;
        s13402.haveCam = 1;
    }
    for (k = 0; k < 3; ++k) /* the trail: against the drops' motion as the camera sees it (0.5 box a second = 20 m/s) */
        vv[k] = -upW[k] * 2.0f * box * 0.5f - s13402.camVel[k];
    l = sqrtf(vv[0] * vv[0] + vv[1] * vv[1] + vv[2] * vv[2]);
    for (k = 0; k < 3; ++k)
        trail[k] = l > 1e-3f ? -vv[k] / l : upW[k];
    for (i = 0; i < kDrops13402; ++i)
    {
        float w[3], a[3], b[3], e[3], p[3], pl;
        int s;
        for (k = 0; k < 3; ++k)
        {
            double u = (double)s13402.drop[i][k] - (double)upW[k] * 0.5 * t - (double)cam[k] / (2.0 * box);
            u -= floor(u);
            w[k] = cam[k] + (float)(u - 0.5) * 2.0f * box;
        }
        for (k = 0; k < 3; ++k)
        {
            a[k] = R[4 * k] * w[0] + R[4 * k + 1] * w[1] + R[4 * k + 2] * w[2] + R[4 * k + 3];
            b[k] = a[k] + (R[4 * k] * trail[0] + R[4 * k + 1] * trail[1] + R[4 * k + 2] * trail[2]) * len;
        }
        if (a[2] < 0.3f || b[2] < 0.3f) /* (in front of the camera only) */
            continue;
        if (fabsf(a[0] * f->proj[0] / a[2]) > 1.3f && fabsf(b[0] * f->proj[0] / b[2]) > 1.3f) /* (inside the view's sides) */
            continue;
        if (fabsf(a[1] * f->proj[5] / a[2]) > 1.3f && fabsf(b[1] * f->proj[5] / b[2]) > 1.3f)
            continue;
        for (k = 0; k < 3; ++k)
            e[k] = b[k] - a[k];
        p[0] = e[1] * a[2] - e[2] * a[1], p[1] = e[2] * a[0] - e[0] * a[2], p[2] = e[0] * a[1] - e[1] * a[0];
        pl = sqrtf(p[0] * p[0] + p[1] * p[1] + p[2] * p[2]);
        if (pl < 1e-6f)
            continue;
        for (k = 0; k < 3; ++k)
            p[k] /= pl;
        for (s = 0; s < 6; ++s) /* two triangles: (a -), (a +), (b +), (a -), (b +), (b -) */
        {
            static const float side[6] = {-1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f}, along[6] = {0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f};
            float *o = &s13402.v[(size_t)n * 8u];
            const float *q = along[s] > 0.5f ? b : a;
            o[0] = q[0], o[1] = q[1], o[2] = q[2];
            o[3] = p[0], o[4] = p[1], o[5] = p[2];
            o[6] = side[s], o[7] = along[s];
            ++n;
        }
    }
    if (n == 0)
        return;
    nd = ps2xSfx11710Normals();
    copy = ps2xSfx11710Copy();
    if (!nd || !copy)
        return;
    G.BindFramebuffer(0x8D40 /* FRAMEBUFFER */, f->fbo);
    G.Viewport(0, 0, f->w, f->h);
    G.UseProgram(s13402.p);
    ps2xSfx11710FrameUniforms(s13402.p);
    ps2xSfx11710Tex(0, copy, s13402.uColor);
    ps2xSfx11710Tex(1, nd, s13402.uNd);
    G.BindVertexArray(s13402.vao);
    G.BindBuffer(0x8892, s13402.vbo);
    G.BufferData(0x8892, (GLsizeiptr11710)((size_t)n * 8u * sizeof(float)), s13402.v, 0x88E0 /* STREAM_DRAW */);
    G.DrawArrays(0x0004 /* TRIANGLES */, 0, (GLsizei11710)n);
    ps2xSfx11710Changed();
#undef G
}

/* ---------------------------------------------------------------- port 14600: the flakes and drops as cards
   (12-26: "weather is absurdly hard to run again."). Why it cost so much: the pass above walks the flake grid
   for EVERY pixel of the 3D picture: two grids x 16 cells on HIGH, so 32 cells a pixel, every frame, at the picture's
   full size (2560 x 1600 on the laptop = 131 million cell visits a frame), though only about 1 pixel in 50 has a flake
   on it. His 12-26 log, fog town (to_ca), FALLING ASH HIGH: about 330 fps with it, about 780 without; the 3D's
   "models" GPU time 2.1-2.4 ms with it (the 8 models there are 4,872 triangles).
   Now each flake (or drop) is drawn once, as a small card round it, and only its own pixels work it out, with the
   very same sums as the walk: which cells (the walk reaches a cell after exactly as many steps as it is cells away
   along x + y + z, so: the cells at most 15 steps away, 11 on LOW), which hold a flake (the same number per cell),
   where it is and how big, hidden under roofs (the same two looks above it, once per flake), and per pixel: the walk
   reaches the cell before the ground / fog end / 40 m, the same cover, fog and flashlight. Grid 0 goes over grid 1, as
   the walk put it. The landed ash, the rain's splashes and beads stay in the full-screen pass (they are cheap: only
   ground near the camera), which no longer walks the grid. Checked on the CPU with these sums (sky, fog to 23 m, ash
   and rain, three moments): the same picture, 0 pixels different; 0.3 card pixels a pixel worked out for ash and 3 for
   rain, instead of 32 cells a pixel. Only where two flakes cross in one pixel can the order differ (a pixel, a frame).
   Only with a real OpenGL driver (DIRECTX 9 / VULKAN go through our translation: as before), with soft landing ash
   (11796 + 12314) and rain without ground reads (12315), not RAIN STYLE PSP. Plain C. PS2X_14600_OFF=1: as before */
/* port 14602 (12-26: "make rain drops create their own splashes instead of having random splashes? also same
   for snow, every flake goes onto the ground and melts away instead of random dots appearing and disappearing"): each
   card's drop / flake finds where its own fall meets the ground the camera sees (from where it was a splash's life
   ago: 0.25 s for rain, 1.6..2.4 s for ash) and when; once there, its card turns into its splash (a ring, or a bead on a
   grating) or its landed flake (lying where it landed, shrinking and fading as it melts), and once that is over it is
   gone. The full-screen pass then draws no random splashes / landed ash on the ground (on Travis it still does: he
   moves). DIRECTX 9 (shader model 3: no depth reads in its vertex shaders) keeps the random ones. Plain C.
   PS2X_14602_OFF=1: random splashes and landed ash, as 14601 */
static int ps2xLand14602On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_14602_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 14602: every raindrop makes its own splash, every ash flake lands and melts: %s\n",
                v ? "on (PS2X_14602_OFF=1: random splashes and landed ash, as before)" : "off (PS2X_14602_OFF=1)");
    }
    return v;
}
static float s_land14602[4];  /* x 1 = on this frame, y the fall's speed (m/s) */
static float s_tr14602[12];   /* Travis's place (w on), box low, box high (w: the height that counts as him), as 12315 */
static float s_grate14602;    /* port 13408's beads on gratings */
static float s_lit14602;      /* port 13404's flashlight on splashes */

/* port 14601: the same cards on DIRECTX 9 and VULKAN too (through the shared base's translation): the shaders no longer
   use gl_FragCoord (the pixel's place comes from the vertex shader), the hidden-card test reads a fixed 2 x 2 tiles,
   and shader model 3 (DIRECTX 9) skips the tile test (more cards drawn, same look). If the translation can't build
   them, the weather is drawn as before. PS2X_14601_OFF=1: cards only with a real OpenGL driver (14600) */
static int ps2xCards14601On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_14601_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 14601: weather cards on every renderer: %s\n",
                v ? "on (PS2X_14601_OFF=1: real OpenGL only)" : "off (PS2X_14601_OFF=1)");
    }
    return v;
}

static int ps2xCards14600On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_14600_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 14600: weather flakes and drops drawn as small cards, only where they are (same look): %s\n",
                v ? "on (PS2X_14600_OFF=1: every pixel walks the grid, as before)" : "off (PS2X_14600_OFF=1)");
    }
    return v;
}

#define GLSL_COMMON14600                                                                                              \
    "#version 330\n"                                                                                                  \
    "uniform vec4 uProjA;\n"                                                                                          \
    "uniform vec4 uProjB;\n"                                                                                          \
    "uniform vec4 uSize;\n"                                                                                           \
    "uniform vec4 uFogSfx;\n"                                                                                         \
    "uniform sampler2D uNd;\n"                                                                                        \
    "uniform vec4 uVr0;\n"                                                                                            \
    "uniform vec4 uVr1;\n"                                                                                            \
    "uniform vec4 uVr2;\n"                                                                                            \
    "uniform vec4 uUpV;\n"                                                                                            \
    "uniform vec4 uUpW;\n"                                                                                            \
    "uniform vec4 uOff;\n"  /* this grid: the falling space's offset (world), w: cell size */                         \
    "uniform vec4 uKind;\n" /* 1 ash / 2 rain, cells to walk, this grid (0/1), how many cells hold a flake */         \
    "uniform vec4 uFall;\n"                                                                                           \
    "vec3 viewAt(vec2 uv, float d)\n"                                                                                 \
    "{\n"                                                                                                             \
    "    vec2 ndc = uv * 2.0 - 1.0;\n"                                                                                \
    "    return vec3(d * (ndc.x - uProjB.z * uProjA.z) / uProjB.x, d * (ndc.y - uProjB.w * uProjA.z) / uProjB.y, d);\n" \
    "}\n"                                                                                                             \
    "vec3 uvAt(vec3 P)\n"                                                                                             \
    "{\n"                                                                                                             \
    "    vec2 ndc = vec2(P.x * uProjB.x / P.z + uProjB.z * uProjA.z, P.y * uProjB.y / P.z + uProjB.w * uProjA.z);\n"   \
    "    return vec3(ndc * 0.5 + 0.5, P.z);\n"                                                                        \
    "}\n"                                                                                                             \
    "float fogKeep(float d) { return uFogSfx.x > 0.5 ? clamp((uFogSfx.y - d) / max(uFogSfx.y - uFogSfx.z, 1e-3), 0.0, 1.0) : 1.0; }\n" \
    "vec4 hash11791(vec3 p)\n"                                                                                        \
    "{\n"                                                                                                             \
    "    vec4 q = fract(vec4(p.xyzx) * vec4(0.1031, 0.1030, 0.0973, 0.1099));\n"                                      \
    "    q += dot(q, q.wzxy + 33.33);\n"                                                                              \
    "    return fract((q.xxyz + q.yzzw) * q.zywx);\n"                                                                 \
    "}\n"                                                                                                             \
    "vec3 cam11791(vec3 W) { return vec3(dot(uVr0.xyz, W) + uVr0.w, dot(uVr1.xyz, W) + uVr1.w, dot(uVr2.xyz, W) + uVr2.w); }\n" \
    "vec3 world11791(vec3 P)\n"                                                                                       \
    "{\n"                                                                                                             \
    "    vec3 q = P - vec3(uVr0.w, uVr1.w, uVr2.w);\n"                                                                \
    "    return q.x * uVr0.xyz + q.y * uVr1.xyz + q.z * uVr2.xyz;\n"                                                  \
    "}\n"

/* a card per cell (6 corners each) of the cells at most n steps (x + y + z) from the camera's cell (a list made once:
   4,991 cards for 16 cells, 2,301 for 12); cells without a flake, flakes out of sight or under a roof make an empty card */
/* the pass's own roof test (port 14601: a macro, so the cards' fragment shader can use it too on DIRECTX 9) */
#define GLSL_ROOF14601 \
    "float roof11791(vec3 W, float k)\n" /* (the pass's own, unchanged) */ \
    "{\n" \
    "    vec3 Q = cam11791(W + uUpW.xyz * k);\n" \
    "    if (Q.z < 0.2)\n" \
    "        return 0.0;\n" \
    "    vec3 q = uvAt(Q);\n" \
    "    if (q.x < 0.0 || q.x > 1.0 || q.y < 0.0 || q.y > 1.0)\n" \
    "        return 0.0;\n" \
    "    vec4 nd = textureLod(uNd, q.xy, 0.0);\n" \
    "    if (nd.w <= 0.0 || nd.w > Q.z - 0.25 || dot(nd.xyz, uUpV.xyz) > -0.35)\n" \
    "        return 0.0;\n" \
    "    vec3 H = world11791(viewAt(q.xy, nd.w)) - W;\n" \
    "    float up = dot(H, uUpW.xyz);\n" \
    "    vec3 side = H - uUpW.xyz * up;\n" \
    "    return up > 0.3 && up < 9.0 && dot(side, side) < 1.44 ? 1.0 : 0.0;\n" \
    "}\n"

/* port 14602: the pass's own ground test (11796), a flake's sway at a time, and port 12315's "is W on Travis" */
#define GLSL_LAND14602 \
    "uniform vec4 uLand;\n" /* x 1 = drops / flakes land (port 14602), y: the fall's speed (m/s) */ \
    "uniform vec4 uTrP;\n" \
    "uniform vec4 uTrLo;\n" \
    "uniform vec4 uTrHi;\n" \
    "float ground14602(vec3 W)\n" /* (11796's ground test, at W's own pixel (not 0.25 m under it: far off, where the \
    camera sees the ground nearly edge-on, that pixel shows ground too far away), the surface point taken at the \
    pixel's middle, where its distance is: steady from frame to frame) */ \
    "{\n" \
    "    vec3 Q = cam11791(W);\n" \
    "    if (Q.z < 0.2)\n" \
    "        return 99.0;\n" \
    "    vec3 q = uvAt(Q);\n" \
    "    if (q.x < 0.0 || q.x > 1.0 || q.y < 0.0 || q.y > 1.0)\n" \
    "        return 99.0;\n" \
    "    q.xy = (floor(q.xy * uSize.xy) + 0.5) * uSize.zw;\n" \
    "    vec4 nd = textureLod(uNd, q.xy, 0.0);\n" \
    "    if (nd.w <= 0.0 || dot(nd.xyz, uUpV.xyz) < 0.5)\n" \
    "        return 99.0;\n" \
    "    vec3 H = W - world11791(viewAt(q.xy, nd.w));\n" \
    "    float up = dot(H, uUpW.xyz);\n" \
    "    vec3 side = H - uUpW.xyz * up;\n" \
    "    return dot(side, side) < 0.36 ? up : 99.0;\n" \
    "}\n" \
    "vec3 sway14602(vec4 h, float S, float w)\n" \
    "{\n" \
    "    float ph = 6.2831853 * h.y;\n" \
    "    return vec3(0.12 * S * sin(w * (0.8 + 0.7 * h.x) + ph), 0.0, 0.12 * S * cos(w * (0.7 + 0.6 * h.z) + ph));\n" \
    "}\n" \
    "bool onTravis14602(vec3 W)\n" \
    "{\n" \
    "    return uTrP.w > 0.5 && all(greaterThan(W, uTrLo.xyz - 0.03)) && all(lessThan(W, uTrHi.xyz + 0.03)) &&\n" \
    "           dot(W, uUpW.xyz) - min(dot(uTrLo.xyz, uUpW.xyz), dot(uTrHi.xyz, uUpW.xyz)) > uTrHi.w;\n" \
    "}\n"

static const char *const kVsCards14600 = GLSL_COMMON14600 GLSL_ROOF14601 GLSL_LAND14602
    "in vec4 aCell;\n" /* a cell's place in the block (x fastest .. z slowest, before uAx turns it), w: the corner 0..5 */
    "flat out vec3 vCell;\n"
    "flat out vec3 vC;\n"
    "flat out vec4 vH;\n"
    "flat out vec4 vS;\n" /* port 14602: x 1 = landed (its splash / lying flake, at vC), y: since it landed (s), z: how long it lasts */
    "out vec2 vUv;\n" /* port 14601: the pixel's place, worked out here (DIRECTX 9 / VULKAN have no gl_FragCoord here) */
    "uniform sampler2D uTile;\n" /* the farthest surface in each 16 x 16 pixel tile (sky: 60000), a little over */
    "uniform vec4 uAx0;\n" /* the block's axes, signed, the camera's least-facing first: the cards go far to near, so */
    "uniform vec4 uAx1;\n" /* where two flakes cross the nearer goes over, as the walk put it */
    "uniform vec4 uAx2;\n"
    "float reach14600(vec3 P, float R)\n" /* how far (pixels) R metres round P can land from where P does */
    "{\n"
    "    return max(R * abs(uProjB.x) / P.z * sqrt(1.0 + (P.x / P.z) * (P.x / P.z)) * uSize.x,\n"
    "               R * abs(uProjB.y) / P.z * sqrt(1.0 + (P.y / P.z) * (P.y / P.z)) * uSize.y) * 0.6;\n" /* (0.5: to pixels; 1.2 spare) */
    "}\n"
    "void main()\n"
    "{\n"
    "    int n = int(uKind.y + 0.5) - 1;\n"
    "    int k = int(aCell.w + 0.5);\n"
    "    vec3 i3 = aCell.xyz;\n"
    "    ivec3 d = ivec3(round(i3.x * uAx0.xyz + i3.y * uAx1.xyz + i3.z * uAx2.xyz));\n" /* (far cells first: see uAx0) */
    "    gl_Position = vec4(2.0, 2.0, 2.0, 1.0);\n"
    "    vCell = vec3(0.0);\n"
    "    vC = vec3(0.0);\n"
    "    vH = vec4(1.0);\n"
    "    vUv = vec2(0.0);\n"
    "    vS = vec4(0.0);\n"
    "    if (abs(d.x) + abs(d.y) + abs(d.z) > n)\n"
    "        return;\n"
    "    float S = uOff.w;\n"
    "    vec3 o = world11791(vec3(0.0)) + uOff.xyz;\n"
    "    vec3 cell = floor(o / S) + vec3(d);\n"
    "    vec4 h = hash11791(mod(cell, 64.0) + vec3(uKind.z * 17.0, 0.0, 0.0));\n"
    "    if (h.w >= uKind.w)\n"
    "        return;\n"
    "    bool rain = uKind.x > 1.5;\n"
    "    vec3 cU = (cell + 0.25 + 0.5 * h.xyz) * S;\n"
    "    if (!rain)\n"
    "    {\n"
    "        float ph = 6.2831853 * h.y;\n"
    "        cU += vec3(0.12 * S * sin(uUpW.w * (0.8 + 0.7 * h.x) + ph), 0.0, 0.12 * S * cos(uUpW.w * (0.7 + 0.6 * h.z) + ph));\n"
    "    }\n"
    "    vec3 cW = cU - uOff.xyz;\n"
    /* port 14602: where does its fall meet the ground, and when? The ground: the surface the camera sees where the
       drop is now (in front of it once it has gone under), taken level there, its height then checked once more
       where the fall meets it (11796's ground test). Since then less than a splash's life: its splash / its flake
       lying where it landed; longer: nothing. Not found: it falls as before */
    "#ifndef PS2X_SM3\n"
    "    if (uLand.x > 0.5)\n"
    "    {\n"
    "        float T = rain ? 0.25 : 2.5 + 1.5 * h.z;\n" /* (a splash; a landed flake melts in 2.5..4 s: about as much ash lies about as 12314 showed) */
    "        vec3 swN = rain ? vec3(0.0) : sway14602(h, S, uUpW.w);\n"
    "        vec3 Pn = cW - swN;\n" /* (on its straight fall, without the sway) */
    "        vec3 Qn = cam11791(cW);\n"
    "        vec3 qn = uvAt(Qn);\n"
    "        float vy = uLand.y * dot(uFall.xyz, uUpW.xyz);\n" /* (its speed up: below 0) */
    "        if (Qn.z > 0.2 && vy < -0.01 && qn.x >= 0.0 && qn.x <= 1.0 && qn.y >= 0.0 && qn.y <= 1.0)\n"
    "        {\n"
    "            qn.xy = (floor(qn.xy * uSize.xy) + 0.5) * uSize.zw;\n"
    "            vec4 nd = textureLod(uNd, qn.xy, 0.0);\n"
    "            if (nd.w > 0.0 && dot(nd.xyz, uUpV.xyz) > 0.5)\n"
    "            {\n"
    "                float tL = dot(world11791(viewAt(qn.xy, nd.w)) - Pn, uUpW.xyz) / vy;\n" /* (from now: + ahead, - past) */
    "                vec3 L = Pn + uFall.xyz * (uLand.y * tL);\n"
    "                float g = ground14602(L);\n"
    "                if (abs(g) < 0.3)\n"
    "                {\n"
    "                    tL -= g / vy;\n"
    "                    L = Pn + uFall.xyz * (uLand.y * tL);\n"
    "                    g = ground14602(L);\n"
    "                    float age = -tL;\n"
    "                    if (abs(g) < 0.05 && age >= T)\n" /* (landed, and that is over) */
    "                        return;\n"
    "                    if (abs(g) < 0.05 && age >= 0.0)\n"
    "                    {\n"
    "                        if (!rain)\n" /* (where its sway had it when it landed) */
    "                        {\n"
    "                            L += sway14602(h, S, uUpW.w - age);\n"
    "                            float g2 = ground14602(L);\n"
    "                            if (abs(g2) < 0.3)\n"
    "                                L -= uUpW.xyz * g2;\n"
    "                        }\n"
    "                        if (onTravis14602(L) || roof11791(L, 2.0) > 0.5 || roof11791(L, 5.0) > 0.5)\n"
    "                            return;\n" /* (on Travis the full-screen pass does it, as before; none under a roof) */
    "                        vec3 Q = cam11791(L);\n"
    "                        float Rl = rain ? 0.09 : 0.05;\n"
    "                        if (Q.z - Rl < 0.2 || Q.z > (rain ? 12.0 : 15.0) + Rl)\n"
    "                            return;\n"
    "                        vec2 pq = uvAt(Q).xy * uSize.xy;\n"
    "                        float rq = reach14600(Q, Rl) + 1.5;\n"
    "                        if (pq.x + rq < 0.0 || pq.x - rq > uSize.x || pq.y + rq < 0.0 || pq.y - rq > uSize.y)\n"
    "                            return;\n"
    "                        vec2 q = pq + vec2(k == 2 || k == 4 || k == 5 ? rq : -rq, k == 1 || k == 2 || k == 4 ? rq : -rq);\n"
    "                        gl_Position = vec4(q * uSize.zw * 2.0 - 1.0, 0.0, 1.0);\n"
    "                        vUv = q * uSize.zw;\n"
    "                        vCell = cell;\n"
    "                        vC = L;\n"
    "                        vH = h;\n"
    "                        vS = vec4(1.0, age, T, 0.0);\n"
    "                        return;\n"
    "                    }\n"
    "                }\n"
    "            }\n"
    "        }\n"
    "    }\n"
    "#endif\n"
    "    float hl = rain ? uFall.w : 0.0;\n"
    "    vec3 A = cam11791(cW - uFall.xyz * hl), B = cam11791(cW + uFall.xyz * hl);\n"
    "    float zLo = min(A.z, B.z), zHi = max(A.z, B.z);\n"
    "    float pixK = 2.0 * uSize.w / max(uProjB.y, 1e-4);\n"
    "    float zEnd = uFogSfx.x > 0.5 ? uFogSfx.y : 40.0;\n"
    "    float r = rain ? 0.004 * (0.7 + 0.6 * h.x) : 0.024 * (0.6 + 0.8 * h.x);\n"
    "    float R = max(r, pixK * (zHi + 0.05) * (rain ? 0.75 : 0.9)) * 1.3 + pixK * zHi;\n"
    "    if (zLo - R < 0.02 || zLo > zEnd + R || min(length(A), length(B)) > 40.0 + R)\n"
    "        return;\n"
    "    vec2 pa = uvAt(A).xy * uSize.xy, pb = uvAt(B).xy * uSize.xy;\n"
    "    float rr = max(reach14600(A, R), reach14600(B, R)) + 1.5;\n"
    "    if (max(pa.x, pb.x) + rr < 0.0 || min(pa.x, pb.x) - rr > uSize.x || max(pa.y, pb.y) + rr < 0.0 || min(pa.y, pb.y) - rr > uSize.y)\n"
    "        return;\n"
    /* wholly behind what the picture shows everywhere it could land (the walk stops at the surface, so these never
       showed): no card. Only for cards over at most 2 x 2 tiles (the big near ones are few) */
    "    vec2 lo = min(pa, pb) - rr, hi = max(pa, pb) + rr;\n"
    "    ivec2 t0 = ivec2(floor(max(lo, vec2(0.0)) / 16.0)), t1 = ivec2(floor(min(hi, uSize.xy - 1.0) / 16.0));\n"
    /* port 14601: a fixed 2 x 2 read (the same tiles again where the card is narrower), so shader model 3 can
       build it; DIRECTX 9 skips it (no float texture reads in its vertex shaders everywhere) */
    "#ifndef PS2X_SM3\n"
    "    if (t1.x - t0.x <= 1 && t1.y - t0.y <= 1)\n"
    "    {\n"
    "        float m = 0.0;\n"
    "        for (int j = 0; j < 2; ++j)\n"
    "            for (int i = 0; i < 2; ++i)\n"
    "                m = max(m, texelFetch(uTile, min(t0 + ivec2(i, j), t1), 0).r);\n"
    "        if (m < zLo - R)\n"
    "            return;\n"
    "    }\n"
    "#endif\n"
    "#ifndef PS2X_SM3\n" /* (port 14601: DIRECTX 9 tests the roof per pixel instead: no vertex texture reads there) */
    "    if (roof11791(cW, 2.0) > 0.5 || roof11791(cW, 5.0) > 0.5)\n"
    "        return;\n"
    "#endif\n"
    "    vec2 e = pb - pa;\n"
    "    float l = length(e);\n"
    "    e = l > 1e-3 ? e / l : vec2(1.0, 0.0);\n"
    "    vec2 q = pa + e * (k == 2 || k == 4 || k == 5 ? l + rr : -rr) + vec2(-e.y, e.x) * (k == 1 || k == 2 || k == 4 ? rr : -rr);\n"
    "    gl_Position = vec4(q * uSize.zw * 2.0 - 1.0, 0.0, 1.0);\n"
    "    vUv = q * uSize.zw;\n" /* (straight across the card: exact at every pixel, w is 1) */
    "    vCell = cell;\n"
    "    vC = cU;\n"
    "    vH = h;\n"
    "}\n";

/* the farthest surface (distance) in each 16 x 16 tile of the distance picture; nothing there (sky) = 60000. Rounded
   up so a half float never makes it nearer than it is */
static const char *const kFsTile14600 =
    "#version 330\n"
    "in vec2 vUv;\n"
    "out vec4 finalColor;\n"
    "uniform sampler2D uNd;\n"
    "void main()\n"
    "{\n"
    "#ifdef PS2X_SM3\n" /* port 14601: too many reads for shader model 3: nothing hidden (no card culled) */
    "    finalColor = vec4(max(textureLod(uNd, vUv, 0.0).w, 60000.0), 0.0, 0.0, 1.0);\n" /* (uNd kept in use) */
    "#else\n"
    "    ivec2 sz = textureSize(uNd, 0);\n"
    "    ivec2 b = ivec2(vUv * vec2((sz + 15) / 16)) * 16;\n" /* (port 14601: the tile from vUv, not gl_FragCoord) */
    "    float m = 0.0;\n"
    "    for (int y = 0; y < 16; ++y)\n"
    "        for (int x = 0; x < 16; ++x)\n"
    "        {\n"
    "            ivec2 q = b + ivec2(x, y);\n"
    "            if (q.x < sz.x && q.y < sz.y)\n"
    "            {\n"
    "                float d = texelFetch(uNd, q, 0).w;\n"
    "                m = max(m, d <= 0.0 ? 60000.0 : d);\n"
    "            }\n"
    "        }\n"
    "    finalColor = vec4(min(m * 1.002 + 0.02, 60000.0), 0.0, 0.0, 1.0);\n"
    "#endif\n"
    "}\n";

/* the pass's sums for one flake at this pixel; premultiplied out (drawn ONE, ONE_MINUS_SRC_ALPHA) */
static const char *const kFsCards14600 = GLSL_COMMON14600 GLSL_ROOF14601 GLSL_LAND14602
    "uniform vec4 uTorchP;\n"
    "uniform vec4 uTorchD;\n"
    "uniform vec4 uTorchC;\n"
    "uniform vec4 uFogC;\n"
    "uniform vec4 uMore;\n"
    "uniform vec4 uSoft;\n"
    "flat in vec3 vCell;\n"
    "flat in vec3 vC;\n"
    "flat in vec4 vH;\n"
    "flat in vec4 vS;\n" /* port 14602 */
    "uniform vec4 uGrate;\n" /* port 14602: x 1 = port 13408's beads on gratings */
    "in vec2 vUv;\n" /* (port 14601: from the vertex shader, was gl_FragCoord) */
    "out vec4 finalColor;\n"
    "void main()\n"
    "{\n"
    "#ifdef PS2X_SM3\n" /* port 14601: the flake's roof test, here instead of in the vertex shader (same test, same flake) */
    "    if (roof11791(vC - uOff.xyz, 2.0) > 0.5 || roof11791(vC - uOff.xyz, 5.0) > 0.5)\n"
    "    {\n"
    "        finalColor = vec4(0.0);\n"
    "        return;\n"
    "    }\n"
    "#endif\n"
    "    bool rain = uKind.x > 1.5;\n"
    "    float pixK = 2.0 * uSize.w / max(uProjB.y, 1e-4);\n"
    "    float fogL = dot(uFogC.rgb, vec3(0.299, 0.587, 0.114));\n"
    "    bool grey = uSoft.w > 1.5;\n"
    "    float gry = grey ? 1.0 : clamp(uSoft.w, 0.0, 1.0);\n"
    "    vec3 tR = mix(vec3(0.95, 0.16, 0.1) * (uMore.x > 0.5 ? 0.48 : 0.8), vec3(0.75, 0.78, 0.85) * 0.6, gry);\n"
    "    vec3 base = rain ? mix(vec3(0.34, 0.035, 0.03) * (0.55 + 0.9 * fogL) * (uMore.x > 0.5 ? 0.55 : 1.0),\n"
    "                           vec3(0.62, 0.65, 0.70) * (0.4 + 0.6 * clamp(fogL * 1.4, 0.0, 1.0)), gry)\n"
    "                     : vec3(0.80, 0.79, 0.77) * (0.45 + 0.55 * clamp(fogL * 1.4, 0.0, 1.0));\n"
    "    vec3 TD = normalize(uTorchD.xyz + vec3(0.0, 0.0, 1e-6));\n"
    /* port 14602: a drop that has landed: its splash (11797's ring, or 13408's bead on a grating), or a flake lying
       where it landed, melting (12314's look, smaller as it goes): on the surface the camera sees round vC */
    "#ifndef PS2X_SM3\n" /* (DIRECTX 9's cards never land: left out there) */
    "    if (vS.x > 0.5)\n"
    "    {\n"
    "        vec4 ndP = textureLod(uNd, vUv, 0.0);\n"
    "        float dP = ndP.w;\n"
    "        if (dP <= 0.0 || dot(ndP.xyz, uUpV.xyz) < 0.6)\n"
    "            discard;\n"
    "        vec3 Pv = viewAt(vUv, dP);\n"
    "        vec3 Hs = world11791(Pv) - vC;\n"
    "        float hu = dot(Hs, uUpW.xyz);\n"
    "        if (abs(hu) > 0.1)\n" /* (another surface, nearer or farther) */
    "            discard;\n"
    "        float dist = length(Hs - uUpW.xyz * hu);\n"
    "        float keepS = fogKeep(dP);\n"
    "        float la;\n"
    "        vec3 litS;\n"
    "        if (rain)\n"
    "        {\n"
    "            float kk = clamp(vS.y / vS.z, 0.0, 1.0);\n"
    "            float grate = 0.0;\n"
    "            if (uGrate.x > 0.5)\n" /* (13408: a bar with a hole 5 cm to both sides) */
    "            {\n"
    "                vec3 e1 = normalize(abs(uUpW.y) < 0.9 ? cross(uUpW.xyz, vec3(0.0, 1.0, 0.0)) : cross(uUpW.xyz, vec3(1.0, 0.0, 0.0)));\n"
    "                vec3 e2 = cross(uUpW.xyz, e1);\n"
    "                vec3 v1 = vec3(dot(uVr0.xyz, e1), dot(uVr1.xyz, e1), dot(uVr2.xyz, e1)) * 0.05;\n"
    "                vec3 v2 = vec3(dot(uVr0.xyz, e2), dot(uVr1.xyz, e2), dot(uVr2.xyz, e2)) * 0.05;\n"
    "                for (int i = 0; i < 4; ++i)\n"
    "                {\n"
    "                    vec3 o2 = i == 0 ? v1 : i == 1 ? v2 : i == 2 ? (v1 + v2) * 0.7071 : (v1 - v2) * 0.7071;\n"
    "                    vec3 qa = uvAt(Pv + o2), qb = uvAt(Pv - o2);\n"
    "                    float da = textureLod(uNd, qa.xy, 0.0).w, db = textureLod(uNd, qb.xy, 0.0).w;\n"
    "                    if ((da <= 0.0 || da > qa.z + 0.15) && (db <= 0.0 || db > qb.z + 0.15))\n"
    "                        grate = 1.0;\n"
    "                }\n"
    "            }\n"
    "            float rad = 0.012 + 0.058 * sqrt(kk);\n"
    "            float w = max(0.006, pixK * dP * 0.8);\n"
    "            float ring = 1.0 - smoothstep(w * 0.5, w * 1.5, abs(dist - rad));\n"
    "            float dot0 = (1.0 - smoothstep(0.0, 0.25, kk)) * (1.0 - smoothstep(0.004, max(0.012, w), dist));\n"
    "            if (grate > 0.5)\n"
    "            {\n"
    "                ring = 0.0;\n"
    "                dot0 = 1.0 - smoothstep(0.006, max(0.014, w * 1.2), dist);\n"
    "            }\n"
    "            la = max(ring * 0.55, dot0 * (grate > 0.5 ? 0.85 : 0.7)) * (1.0 - kk) * (1.0 - smoothstep(8.0, 12.0, dP));\n"
    "            litS = base * 1.35;\n"
    "            if (uMore.w > 0.5 && uTorchP.w > 0.5)\n"
    "            {\n"
    "                vec3 L = Pv - uTorchP.xyz;\n"
    "                float l = length(L);\n"
    "                float cone = smoothstep(uTorchD.w, mix(uTorchD.w, 1.0, 0.35), dot(L / max(l, 1e-4), TD));\n"
    "                litS += tR * uTorchC.rgb * (cone * 2.0 / (1.0 + l * l * (1.0 / 25.0)));\n"
    "            }\n"
    "        }\n"
    "        else\n"
    "        {\n"
    "            float life = vS.z, age = vS.y;\n"
    "            float r = 0.022 * (0.6 + 0.8 * vH.x) * (1.0 - 0.4 * smoothstep(0.0, life, age));\n" /* (melting: smaller) */
    "            float re = max(r, pixK * dP * 0.9);\n"
    "            float x = dist / re;\n"
    "            la = exp(-3.2 * x * x) * (1.0 - smoothstep(0.8, 1.0, x)) * (r / re) * (r / re) * 0.75;\n"
    "            la *= (1.0 - smoothstep(life * 0.55, life, age)) * (1.0 - smoothstep(10.0, 15.0, dP));\n"
    "            litS = base;\n"
    "            if (uTorchP.w > 0.5)\n"
    "            {\n"
    "                vec3 L = Pv - uTorchP.xyz;\n"
    "                float l = length(L);\n"
    "                float cone = smoothstep(uTorchD.w, mix(uTorchD.w, 1.0, 0.35), dot(L / max(l, 1e-4), TD));\n"
    "                litS += base * 1.2 * uTorchC.rgb * (cone * 2.0 / (1.0 + l * l * (1.0 / 25.0)));\n"
    "            }\n"
    "        }\n"
    "        if (la <= 0.003)\n"
    "            discard;\n"
    "        la *= 0.4 + 0.6 * keepS;\n"
    "        finalColor = vec4(mix(uFogC.rgb, litS, keepS) * la, la);\n"
    "        return;\n"
    "    }\n"
    "#endif\n"
    "    float dPic = textureLod(uNd, vUv, 0.0).w;\n"
    "    vec3 rc = normalize(viewAt(vUv, 1.0));\n"
    "    vec3 dW = normalize(rc.x * uVr0.xyz + rc.y * uVr1.xyz + rc.z * uVr2.xyz);\n"
    "    vec3 camW = world11791(vec3(0.0));\n"
    "    float zEnd = uFogSfx.x > 0.5 ? uFogSfx.y : 40.0;\n"
    "    if (dPic > 0.0) zEnd = min(zEnd, dPic);\n"
    "    float tMax = min(zEnd / max(rc.z, 0.05), 40.0);\n"
    "    float S = uOff.w;\n"
    "    vec3 o = camW + uOff.xyz;\n"
    /* the walk reaches this cell only if this pixel's view goes through it, entering before tMax */
    "    vec3 ds = (step(0.0, dW) * 2.0 - 1.0) * max(abs(dW), vec3(1e-5));\n"
    "    vec3 t1 = (vCell * S - o) / ds, t2 = ((vCell + 1.0) * S - o) / ds;\n"
    "    vec3 tn = min(t1, t2), tf = max(t1, t2);\n"
    "    float tIn = max(max(tn.x, tn.y), max(tn.z, 0.0)), tOut = min(min(tf.x, tf.y), tf.z);\n"
    "    if (tIn > tOut || tIn >= tMax)\n"
    "        discard;\n"
    "    vec3 cU = vC;\n"
    "    vec4 h = vH;\n"
    "    float a = 0.0, t = 0.0;\n"
    "    if (rain)\n"
    "    {\n"
    "        vec3 w0 = o - cU;\n"
    "        float b = dot(dW, uFall.xyz), d1 = dot(dW, w0), e1 = dot(uFall.xyz, w0);\n"
    "        float den = max(1.0 - b * b, 1e-4);\n"
    "        float s = clamp((e1 - b * d1) / den, -uFall.w, max(uFall.w, -uFall.w));\n"
    "        vec3 Qs = cU + uFall.xyz * s;\n"
    "        t = dot(Qs - o, dW);\n"
    "        float dist = length(o + dW * t - Qs);\n"
    "        float r = 0.004 * (0.7 + 0.6 * h.x);\n"
    "        float re = max(r, pixK * t * rc.z * 0.75);\n"
    "        a = (1.0 - smoothstep(re * 0.4, re, dist)) * (r / re) * 0.55;\n"
    "    }\n"
    "    else\n"
    "    {\n"
    "        float ph = 6.2831853 * h.y;\n"
    "        vec3 v = cU - o;\n"
    "        t = dot(v, dW);\n"
    "        float dist = length(v - dW * t);\n"
    "        float r = 0.024 * (0.6 + 0.8 * h.x);\n"
    "        float re = max(r, pixK * t * rc.z * 0.9);\n"
    "        float x = dist / re;\n"
    "        a = exp(-3.2 * x * x) * (1.0 - smoothstep(0.8, 1.0, x)) * (r / re) * (r / re) * 0.8;\n"
    "        a *= 0.85 + 0.15 * sin(uUpW.w * (1.5 + 1.5 * h.y) + ph);\n"
    "    }\n"
    "    if (!(a > 0.003 && t > 0.05 && t < tMax))\n"
    "        discard;\n"
    "    float z = t * rc.z;\n"
    "    float keep = fogKeep(z);\n"
    "    vec3 lit = base;\n"
    "    if (uTorchP.w > 0.5)\n"
    "    {\n"
    "        vec3 L = rc * t - uTorchP.xyz;\n"
    "        float l = length(L);\n"
    "        float cone = smoothstep(uTorchD.w, mix(uTorchD.w, 1.0, 0.35), dot(L / max(l, 1e-4), TD));\n"
    "        float fade = 1.0 / (1.0 + l * l * (1.0 / 25.0));\n"
    "        lit += (rain ? tR : base * 1.2) * uTorchC.rgb * (cone * fade * 2.0);\n"
    "    }\n"
    "    vec3 col = mix(uFogC.rgb, lit, keep);\n"
    "    a *= 0.4 + 0.6 * keep;\n"
    "    finalColor = vec4(col * a, a);\n"
    "}\n";

static struct
{
    int tried, ok;
    GLuint11710 p, vao, vbo;
    int listCells, listCorners; /* (the cell list's size: made again when the cells to walk change) */
    GLint11710 uNd, uVr0, uVr1, uVr2, uUpV, uUpW, uOff, uKind, uFall, uTorchP, uTorchD, uTorchC, uFogC, uMore, uSoft;
    GLint11710 uAx[3], uTile;
    GLint11710 uLand, uTrP, uTrLo, uTrHi, uGrate; /* port 14602 */
    GLuint11710 tileP, tileTex, tileFbo; /* the 16 x 16 tiles' farthest surface */
    GLint11710 tileNd;
    int tileW, tileH;
    unsigned long frames;
} s14600;

static GLuint11710 shader14600(GLenum11710 kind, const char *text)
{
#define G g_sfxGl11710
    GLuint11710 s = G.CreateShader(kind);
    GLint11710 ok = 0;
    if (!s)
        return 0;
    G.ShaderSource(s, 1, &text, NULL);
    G.CompileShader(s);
    G.GetShaderiv(s, 0x8B81 /* COMPILE_STATUS */, &ok);
    if (!ok)
    {
        char log[1024];
        GLsizei11710 n = 0;
        log[0] = 0;
        G.GetShaderInfoLog(s, (GLsizei11710)sizeof log - 1, &n, log);
        log[n > 0 && n < (GLsizei11710)sizeof log ? n : 0] = 0;
        fprintf(stderr, "[librw] port 14600: the weather cards' %s shader didn't build (weather drawn as before): %s\n",
                kind == 0x8B31 ? "vertex" : "fragment", log);
        G.DeleteShader(s);
        return 0;
    }
    return s;
#undef G
}

/* 1 = the cards can draw this kind of weather this frame (built on first use) */
static int cardsWanted14600(int kind, int psp)
{
#define G g_sfxGl11710
    GLuint11710 vs, fs;
    GLint11710 ok = 0;
    if (psp || !ps2xCards14600On() || !G.BlendFuncSeparate || !G.BlendEquationSeparate)
        return 0;
    if (!ps2xSfx11710RealGl() && !ps2xCards14601On())
        return 0; /* (port 14601 off: our translation draws the weather as before) */
    if (kind == kWeather11791Ash ? !(ps2xAshSoft11796() && ps2xAshLands12314()) : (ps2xRainSplash11797() && !ps2xWeather12315On()))
        return 0; /* (the older looks: the full-screen walk, as before) */
    if (s14600.tried)
        return s14600.ok;
    s14600.tried = 1;
    vs = shader14600(0x8B31 /* VERTEX_SHADER */, kVsCards14600);
    fs = vs ? shader14600(0x8B30 /* FRAGMENT_SHADER */, kFsCards14600) : 0;
    if (!vs || !fs)
    {
        if (vs)
            G.DeleteShader(vs);
        return 0;
    }
    s14600.p = G.CreateProgram();
    G.AttachShader(s14600.p, vs);
    G.AttachShader(s14600.p, fs);
    G.BindAttribLocation(s14600.p, 0, "aCell");
    G.LinkProgram(s14600.p);
    G.GetProgramiv(s14600.p, 0x8B82 /* LINK_STATUS */, &ok);
    G.DeleteShader(vs);
    G.DeleteShader(fs);
    if (!ok)
    {
        fprintf(stderr, "[librw] port 14600: the weather cards' program didn't link (weather drawn as before)\n");
        return 0;
    }
    s14600.uNd = G.GetUniformLocation(s14600.p, "uNd");
    s14600.uVr0 = G.GetUniformLocation(s14600.p, "uVr0");
    s14600.uVr1 = G.GetUniformLocation(s14600.p, "uVr1");
    s14600.uVr2 = G.GetUniformLocation(s14600.p, "uVr2");
    s14600.uUpV = G.GetUniformLocation(s14600.p, "uUpV");
    s14600.uUpW = G.GetUniformLocation(s14600.p, "uUpW");
    s14600.uOff = G.GetUniformLocation(s14600.p, "uOff");
    s14600.uKind = G.GetUniformLocation(s14600.p, "uKind");
    s14600.uFall = G.GetUniformLocation(s14600.p, "uFall");
    s14600.uTorchP = G.GetUniformLocation(s14600.p, "uTorchP");
    s14600.uTorchD = G.GetUniformLocation(s14600.p, "uTorchD");
    s14600.uTorchC = G.GetUniformLocation(s14600.p, "uTorchC");
    s14600.uFogC = G.GetUniformLocation(s14600.p, "uFogC");
    s14600.uMore = G.GetUniformLocation(s14600.p, "uMore");
    s14600.uSoft = G.GetUniformLocation(s14600.p, "uSoft");
    s14600.uAx[0] = G.GetUniformLocation(s14600.p, "uAx0");
    s14600.uAx[1] = G.GetUniformLocation(s14600.p, "uAx1");
    s14600.uAx[2] = G.GetUniformLocation(s14600.p, "uAx2");
    s14600.uTile = G.GetUniformLocation(s14600.p, "uTile");
    s14600.uLand = G.GetUniformLocation(s14600.p, "uLand"); /* port 14602 */
    s14600.uTrP = G.GetUniformLocation(s14600.p, "uTrP");
    s14600.uTrLo = G.GetUniformLocation(s14600.p, "uTrLo");
    s14600.uTrHi = G.GetUniformLocation(s14600.p, "uTrHi");
    s14600.uGrate = G.GetUniformLocation(s14600.p, "uGrate");
    s14600.tileP = ps2xSfx11710Program(kFsTile14600, "weather tiles");
    if (!s14600.tileP)
    {
        fprintf(stderr, "[librw] port 14600: the weather cards' tile shader didn't build (weather drawn as before)\n");
        return 0;
    }
    s14600.tileNd = G.GetUniformLocation(s14600.tileP, "uNd");
    s14600.ok = 1;
    fprintf(stderr, "[librw] port 14600: the weather cards built\n");
    return 1;
#undef G
}

/* the flakes / drops over the 3D picture (after the full-screen pass drew the splashes and landed ash). off: each
   grid's falling-space offset (w: cell size); the rest as the pass gave its own uniforms */
static void cards14600(const Ps2xSfx11710Frame *f, GLuint11710 nd, int kind, int cells, int grids, float dens,
                       const float off[2][4], const float fall[4], const float upW[4], const float soft[4], float darker)
{
#define G g_sfxGl11710
    GLint11710 srcRgb = 1, dstRgb = 0, srcA = 1, dstA = 0, eqRgb = 0x8006, eqA = 0x8006;
    int g, n = cells - 1;
    if (cells < 1)
        return;
    if (!s14600.vao)
    {
        G.GenVertexArrays(1, &s14600.vao);
        G.GenBuffers(1, &s14600.vbo);
        G.BindVertexArray(s14600.vao);
        G.BindBuffer(0x8892 /* ARRAY_BUFFER */, s14600.vbo);
        G.EnableVertexAttribArray(0);
        G.VertexAttribPointer(0, 4, 0x1406 /* FLOAT */, 0, 16, (const void *)0);
    }
    if (s14600.listCells != cells) /* the cells at most n steps away, z slowest, then y, then x; 6 corners each */
    {
        int x, y, z, m = 0, cap = (2 * n + 1) * (2 * n + 1) * (2 * n + 1) * 6;
        float *v = (float *)malloc((size_t)cap * 4u * sizeof(float));
        if (!v)
            return;
        for (z = -n; z <= n; ++z)
            for (y = -n; y <= n; ++y)
                for (x = -n; x <= n; ++x)
                    if (abs(x) + abs(y) + abs(z) <= n)
                    {
                        int kc;
                        for (kc = 0; kc < 6; ++kc, ++m)
                        {
                            v[m * 4 + 0] = (float)x, v[m * 4 + 1] = (float)y, v[m * 4 + 2] = (float)z;
                            v[m * 4 + 3] = (float)kc;
                        }
                    }
        G.BindVertexArray(s14600.vao);
        G.BindBuffer(0x8892, s14600.vbo);
        G.BufferData(0x8892, (GLsizeiptr11710)((size_t)m * 4u * sizeof(float)), v, 0x88E4 /* STATIC_DRAW */);
        free(v);
        s14600.listCells = cells;
        s14600.listCorners = m;
    }
    if (!ps2xSfx11710Target(&s14600.tileTex, &s14600.tileFbo, &s14600.tileW, &s14600.tileH, (f->w + 15) / 16, (f->h + 15) / 16, 1, 0))
        return;
    G.UseProgram(s14600.tileP); /* the tiles' farthest surface (one read of the distance picture) */
    ps2xSfx11710Tex(1, nd, s14600.tileNd);
    ps2xSfx11710Draw(s14600.tileFbo, s14600.tileW, s14600.tileH);
    G.BindFramebuffer(0x8D40 /* FRAMEBUFFER */, f->fbo);
    G.Viewport(0, 0, f->w, f->h);
    G.UseProgram(s14600.p);
    ps2xSfx11710FrameUniforms(s14600.p);
    G.Uniform4f(s14600.uVr0, f->view[0], f->view[1], f->view[2], f->view[3]);
    G.Uniform4f(s14600.uVr1, f->view[4], f->view[5], f->view[6], f->view[7]);
    G.Uniform4f(s14600.uVr2, f->view[8], f->view[9], f->view[10], f->view[11]);
    G.Uniform4f(s14600.uUpV, f->up[0], f->up[1], f->up[2], 0.0f);
    G.Uniform4f(s14600.uUpW, upW[0], upW[1], upW[2], upW[3]);
    G.Uniform4f(s14600.uFall, fall[0], fall[1], fall[2], fall[3]);
    G.Uniform4f(s14600.uTorchP, f->torchPos[0], f->torchPos[1], f->torchPos[2], f->torchOn ? 1.0f : 0.0f);
    G.Uniform4f(s14600.uTorchD, f->torchDir[0], f->torchDir[1], f->torchDir[2], f->torchCos > 0.3f && f->torchCos < 0.999f ? f->torchCos : 0.866f);
    G.Uniform4f(s14600.uTorchC, f->torchColor[0], f->torchColor[1], f->torchColor[2], 1.0f);
    G.Uniform4f(s14600.uFogC, f->fogColor[0], f->fogColor[1], f->fogColor[2], 0.0f);
    G.Uniform4f(s14600.uMore, darker, 0.0f, 0.0f, s_lit14602); /* (port 14602: w = 13404's flashlight on splashes) */
    G.Uniform4f(s14600.uLand, s_land14602[0], s_land14602[1], 0.0f, 0.0f); /* port 14602 */
    G.Uniform4f(s14600.uTrP, s_tr14602[0], s_tr14602[1], s_tr14602[2], s_tr14602[3]);
    G.Uniform4f(s14600.uTrLo, s_tr14602[4], s_tr14602[5], s_tr14602[6], 0.0f);
    G.Uniform4f(s14600.uTrHi, s_tr14602[8], s_tr14602[9], s_tr14602[10], s_tr14602[11]);
    G.Uniform4f(s14600.uGrate, s_grate14602, 0.0f, 0.0f, 0.0f);
    G.Uniform4f(s14600.uSoft, soft[0], soft[1], soft[2], soft[3]);
    ps2xSfx11710Tex(1, nd, s14600.uNd);
    ps2xSfx11710Tex(2, s14600.tileTex, s14600.uTile);
    { /* the order the cards go in: the axis the camera faces most is the slowest, each axis from its far end */
        int ax[3] = {0, 1, 2}, i, j;
        const float *fwd = f->view + 8; /* (the camera's ahead in the world) */
        for (i = 0; i < 3; ++i)
            for (j = i + 1; j < 3; ++j)
                if (fabsf(fwd[ax[j]]) < fabsf(fwd[ax[i]]))
                {
                    int s = ax[i];
                    ax[i] = ax[j];
                    ax[j] = s;
                }
        for (i = 0; i < 3; ++i)
        {
            float v[3] = {0.0f, 0.0f, 0.0f};
            v[ax[i]] = fwd[ax[i]] > 0.0f ? -1.0f : 1.0f; /* (ahead along +: start at the + end) */
            G.Uniform4f(s14600.uAx[i], v[0], v[1], v[2], 0.0f);
        }
    }
    G.GetIntegerv(0x80C9 /* BLEND_SRC_RGB */, &srcRgb);
    G.GetIntegerv(0x80C8 /* BLEND_DST_RGB */, &dstRgb);
    G.GetIntegerv(0x80CB /* BLEND_SRC_ALPHA */, &srcA);
    G.GetIntegerv(0x80CA /* BLEND_DST_ALPHA */, &dstA);
    G.GetIntegerv(0x8009 /* BLEND_EQUATION_RGB */, &eqRgb);
    G.GetIntegerv(0x883D /* BLEND_EQUATION_ALPHA */, &eqA);
    G.Enable(0x0BE2 /* BLEND */);
    G.BlendEquationSeparate(0x8006 /* FUNC_ADD */, 0x8006);
    G.BlendFuncSeparate(1 /* ONE */, 0x0303 /* ONE_MINUS_SRC_ALPHA */, 0 /* ZERO */, 1 /* ONE */);
    G.ColorMask(1, 1, 1, 0); /* (the picture's alpha left as it is) */
    G.BindVertexArray(s14600.vao);
    for (g = grids - 1; g >= 0; --g) /* (grid 1 first: grid 0 goes over it, as the walk put it) */
    {
        G.Uniform4f(s14600.uOff, off[g][0], off[g][1], off[g][2], off[g][3]);
        G.Uniform4f(s14600.uKind, (float)kind, (float)cells, (float)g, dens);
        G.DrawArrays(0x0004 /* TRIANGLES */, 0, (GLsizei11710)s14600.listCorners);
    }
    G.ColorMask(1, 1, 1, 1);
    G.Disable(0x0BE2);
    G.BlendFuncSeparate((GLenum11710)srcRgb, (GLenum11710)dstRgb, (GLenum11710)srcA, (GLenum11710)dstA);
    G.BlendEquationSeparate((GLenum11710)eqRgb, (GLenum11710)eqA);
    ps2xSfx11710Changed();
    ++s14600.frames;
    if (s14600.frames == 1u || s14600.frames % 1800u == 0u)
        fprintf(stderr, "[librw] port 14600: weather cards: %lu frames (%d grid(s), cells up to %d steps away, %d cards a grid at most)\n",
                s14600.frames, grids, n, s14600.listCorners / 6);
#undef G
}

/* the falling space's offset for a grid of cell size S at time t: -velocity x t, wrapped every 64 cells (the
   shader's grid repeats every 64 cells, so the wrap doesn't show) */
static double wrap11791(double v, double period)
{
    double r = fmod(v, period);
    return r < 0.0 ? r + period : r;
}

int ps2xWeather11791Pass(void)
{
#define G g_sfxGl11710
    const Ps2xSfx11710Frame *f = ps2xSfx11710FrameNow();
    int kind, level, grids, cells, k, sprinkle, psp, cards = 0;
    float upW[3], len, vel[3], speed, cellS[2], dens, half;
    GLuint11710 nd, copy;
    double t;
    if (!f || !ps2xWeather11791Wanted())
        return 0;
    kind = f->weather;
    sprinkle = kind == kWeather11791Sprinkle; /* port 13407: drawn as rain, grey, light */
    if (sprinkle)
        kind = kWeather11791Rain;
    level = kind == kWeather11791Ash ? s_ash11791 : kind == kWeather11791Rain ? s_rain11791 : 0;
    if (f->weather != s11791.lastKind)
    {
        s11791.lastKind = f->weather;
        fprintf(stderr, "[librw] port 11791: this room's weather: %s\n",
                kind == kWeather11791Ash ? "FALLING ASH" : sprinkle ? "LIGHT GREY RAIN (port 13407)" : kind == kWeather11791Rain ? "BLOOD RAIN" : "none");
    }
    if (level <= 0)
        return 0;
    if (!make11791())
    {
        s_gaveUp11791 = 1;
        fprintf(stderr, "[librw] port 11791: the weather gave up for this run (see the line above)\n");
        return 0;
    }
    nd = ps2xSfx11710Normals();
    copy = ps2xSfx11710Copy();
    if (!nd || !copy)
    {
        s_gaveUp11791 = 1;
        fprintf(stderr, "[librw] port 11791: the weather gave up for this run (no %s)\n", !nd ? "distance picture" : "picture copy");
        return 0;
    }
    /* the world's up in the world (the camera space's up turned back: the rows' transpose); unknown: +Y */
    for (k = 0; k < 3; ++k)
        upW[k] = f->up[0] * f->view[k] + f->up[1] * f->view[4 + k] + f->up[2] * f->view[8 + k];
    len = sqrtf(upW[0] * upW[0] + upW[1] * upW[1] + upW[2] * upW[2]);
    if (len < 0.5f)
    {
        upW[0] = 0.0f;
        upW[1] = 1.0f;
        upW[2] = 0.0f;
        len = 1.0f;
    }
    for (k = 0; k < 3; ++k)
        upW[k] /= len;
    if (kind == kWeather11791Rain)
    { /* 7.5 m/s down, a little wind; streaks 0.35 m long; LOW 1 grid of 1.1 m cells, HIGH + one of 0.75 m */
        speed = 7.5f;
        vel[0] = 0.9f;
        vel[2] = 0.35f;
        cellS[0] = 1.1f;
        cellS[1] = 0.75f;
        dens = level == 2 ? 0.6f : 0.45f;
        half = 0.175f;
        if (sprinkle) /* port 13407: a sprinkle: one grid of 1.1 m cells, a drop in 1 cell of 7 (HIGH) or 10 (LOW), slower */
        {
            dens = level == 2 ? 0.14f : 0.1f;
            if (ps2xIntroHalf14001()) /* port 14001: half the drops */
                dens *= 0.5f;
            speed = 6.5f;
            vel[0] = 0.5f;
            vel[2] = 0.2f;
        }
    }
    else
    { /* 0.6 m/s down on a slow breeze; LOW 1 grid of 1.3 m cells, HIGH + one of 0.9 m */
        speed = 0.6f;
        vel[0] = 0.18f;
        vel[2] = 0.08f;
        cellS[0] = 1.3f;
        cellS[1] = 0.9f;
        dens = level == 2 ? 0.6f : 0.5f;
        half = 0.0f;
    }
    vel[1] = 0.0f;
    for (k = 0; k < 3; ++k)
        vel[k] -= speed * upW[k];
    grids = level == 2 && !sprinkle ? 2 : 1;
    cells = level == 2 ? 16 : 12;
    psp = kind == kWeather11791Rain && !sprinkle && ps2xRainStyle13402Level() == 0; /* port 13402 (13407: never on the intro road) */
    t = (double)f->time;
    if (ps2xWeather12315On()) /* port 12315: the weather's own clock, held while the game is paused */
    {
        double dt = t - s11791.last12315;
        s11791.last12315 = t;
        if (dt < 0.0 || dt > 0.25)
            dt = dt < 0.0 ? 0.0 : 0.25;
        if (!s_paused12315) // (port 14301: photo mode removed)
            s11791.clock12315 += dt;
        t = s11791.clock12315;
    }
    G.UseProgram(s11791.p);
    ps2xSfx11710FrameUniforms(s11791.p);
    G.Uniform4f(s11791.uVr0, f->view[0], f->view[1], f->view[2], f->view[3]);
    G.Uniform4f(s11791.uVr1, f->view[4], f->view[5], f->view[6], f->view[7]);
    G.Uniform4f(s11791.uVr2, f->view[8], f->view[9], f->view[10], f->view[11]);
    G.Uniform4f(s11791.uUpV, f->up[0], f->up[1], f->up[2], 0.0f);
    G.Uniform4f(s11791.uUpW, upW[0], upW[1], upW[2], (float)wrap11791(t, 6283.185307));
    G.Uniform4f(s11791.uOff0, (float)wrap11791(-vel[0] * t, 64.0 * cellS[0]), (float)wrap11791(-vel[1] * t, 64.0 * cellS[0]),
                (float)wrap11791(-vel[2] * t, 64.0 * cellS[0]), cellS[0]);
    G.Uniform4f(s11791.uOff1, (float)wrap11791(-vel[0] * t, 64.0 * cellS[1]), (float)wrap11791(-vel[1] * t, 64.0 * cellS[1]),
                (float)wrap11791(-vel[2] * t, 64.0 * cellS[1]), cellS[1]);
    cards = cardsWanted14600(kind, psp); /* port 14600: the flakes / drops as cards, after this pass */
    G.UseProgram(s11791.p); /* (port 14600: set again after the cards' program may have been built) */
    G.Uniform4f(s11791.uKind, (float)kind, psp || cards ? 0.0f : (float)cells, (float)grids, dens); /* (port 13402: PSP rain: no streaks here; port 14600: the cards draw them) */
    len = sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
    /* port 14602: the cards' drops make their own splashes (rain: with 11797's splashes and 12315's ground-free rain,
       as the cards need) and their flakes land (ash: 12314, as the cards need) */
    s_land14602[0] = cards && ps2xLand14602On() && (kind != kWeather11791Rain || (ps2xRainSplash11797() && ps2xWeather12315On())) ? 1.0f : 0.0f;
    s_land14602[1] = len;
    G.Uniform4f(s11791.uLand, s_land14602[0], s_land14602[1], 0.0f, 0.0f);
    G.Uniform4f(s11791.uFall, vel[0] / len, vel[1] / len, vel[2] / len, half);
    G.Uniform4f(s11791.uTorchP, f->torchPos[0], f->torchPos[1], f->torchPos[2], f->torchOn ? 1.0f : 0.0f);
    G.Uniform4f(s11791.uTorchD, f->torchDir[0], f->torchDir[1], f->torchDir[2], f->torchCos > 0.3f && f->torchCos < 0.999f ? f->torchCos : 0.866f);
    G.Uniform4f(s11791.uTorchC, f->torchColor[0], f->torchColor[1], f->torchColor[2], 1.0f);
    G.Uniform4f(s11791.uFogC, f->fogColor[0], f->fogColor[1], f->fogColor[2], 0.0f);
    G.Uniform4f(s11791.uSoft, ps2xAshSoft11796() ? 1.0f : 0.0f, ps2xRainSplash11797() ? 1.0f : 0.0f,
                ps2xAshSoft11796() && ps2xAshLands12314() ? 1.0f : 0.0f, sprinkle ? 2.0f : kind == kWeather11791Rain ? grey13409() : 0.0f); /* ports 11796, 11797, 12314; port 13407: w 2 = the intro's sprinkle; port 13409: 0..1 = how grey the Otherworld rain is */
    { /* port 12315: Travis's grid: his right and forward made level with the world */
        float r[3], fw[3], d, on = ps2xWeather12315On() && s_tr12315[15] > 0.5f ? 1.0f : 0.0f;
        d = s_tr12315[6] * upW[0] + s_tr12315[7] * upW[1] + s_tr12315[8] * upW[2];
        for (k = 0; k < 3; ++k)
            fw[k] = s_tr12315[6 + k] - d * upW[k];
        d = sqrtf(fw[0] * fw[0] + fw[1] * fw[1] + fw[2] * fw[2]);
        if (d < 0.2f) /* (his forward points up or down: his right made level instead) */
        {
            d = s_tr12315[3] * upW[0] + s_tr12315[4] * upW[1] + s_tr12315[5] * upW[2];
            for (k = 0; k < 3; ++k)
                r[k] = s_tr12315[3 + k] - d * upW[k];
            d = sqrtf(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
            if (d < 0.2f)
                on = 0.0f, d = 1.0f;
            for (k = 0; k < 3; ++k)
                r[k] /= d;
            fw[0] = upW[1] * r[2] - upW[2] * r[1], fw[1] = upW[2] * r[0] - upW[0] * r[2], fw[2] = upW[0] * r[1] - upW[1] * r[0];
        }
        else
        {
            for (k = 0; k < 3; ++k)
                fw[k] /= d;
            r[0] = fw[1] * upW[2] - fw[2] * upW[1], r[1] = fw[2] * upW[0] - fw[0] * upW[2], r[2] = fw[0] * upW[1] - fw[1] * upW[0];
        }
        G.Uniform4f(s11791.uTrP, s_tr12315[0], s_tr12315[1], s_tr12315[2], on);
        s_tr14602[0] = s_tr12315[0], s_tr14602[1] = s_tr12315[1], s_tr14602[2] = s_tr12315[2], s_tr14602[3] = on; /* port 14602 */
        s_tr14602[4] = s_tr12315[9], s_tr14602[5] = s_tr12315[10], s_tr14602[6] = s_tr12315[11];
        s_tr14602[8] = s_tr12315[12], s_tr14602[9] = s_tr12315[13], s_tr14602[10] = s_tr12315[14], s_tr14602[11] = 0.4f;
        s_grate14602 = ps2xGrate13408() ? 1.0f : 0.0f;
        s_lit14602 = ps2xSplashLit13404() ? 1.0f : 0.0f;
        G.Uniform4f(s11791.uTrR, r[0], r[1], r[2], 0.0f);
        G.Uniform4f(s11791.uTrF, fw[0], fw[1], fw[2], 0.0f);
        G.Uniform4f(s11791.uTrLo, s_tr12315[9], s_tr12315[10], s_tr12315[11], 0.0f);
        G.Uniform4f(s11791.uTrHi, s_tr12315[12], s_tr12315[13], s_tr12315[14], 0.4f);
        G.Uniform4f(s11791.uGrate, ps2xGrate13408() ? 1.0f : 0.0f, sprinkle && ps2xIntroHalf14001() ? 0.5f : 0.0f, 0.0f, 0.0f); /* port 13408; port 14001: y = the sprinkle's splashes at half */
        G.Uniform4f(s11791.uMore, ps2xWeather12315On() ? 1.0f : 0.0f, ps2xWeather12315On() ? 1.0f : 0.0f,
                    psp ? 1.0f : 0.0f, ps2xSplashLit13404() ? (ps2xTravisSplash13405() ? 2.0f : 1.0f) : 0.0f); /* (port 13402: z = PSP rain's grey splashes; port 13404: w = splashes lit by the flashlight; port 13405: 2 = and plainer on Travis) */
    }
    ps2xSfx11710Tex(0, copy, s11791.uColor);
    ps2xSfx11710Tex(1, nd, s11791.uNd);
    ps2xSfx11710Draw(f->fbo, f->w, f->h);
    ps2xSfx11710Changed();
    if (cards) /* port 14600: the same flakes / drops, each worked out only on its own pixels */
    {
        const double tw = t;
        float off[2][4], fall[4], up4[4], soft[4];
        for (k = 0; k < 2; ++k)
        {
            off[k][0] = (float)wrap11791(-vel[0] * tw, 64.0 * cellS[k]);
            off[k][1] = (float)wrap11791(-vel[1] * tw, 64.0 * cellS[k]);
            off[k][2] = (float)wrap11791(-vel[2] * tw, 64.0 * cellS[k]);
            off[k][3] = cellS[k];
        }
        len = sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
        fall[0] = vel[0] / len, fall[1] = vel[1] / len, fall[2] = vel[2] / len, fall[3] = half;
        up4[0] = upW[0], up4[1] = upW[1], up4[2] = upW[2], up4[3] = (float)wrap11791(t, 6283.185307);
        soft[0] = ps2xAshSoft11796() ? 1.0f : 0.0f, soft[1] = ps2xRainSplash11797() ? 1.0f : 0.0f;
        soft[2] = ps2xAshSoft11796() && ps2xAshLands12314() ? 1.0f : 0.0f;
        soft[3] = sprinkle ? 2.0f : kind == kWeather11791Rain ? grey13409() : 0.0f;
        cards14600(f, nd, kind, cells, grids, dens, (const float(*)[4])off, fall, up4, soft, ps2xWeather12315On() ? 1.0f : 0.0f);
    }
    if (psp) /* port 13402: the game's own rain's streaks */
        pspRain13402(f, upW, t);
    ++s11791.frames;
    if (s11791.frames == 1u || s11791.frames % 1800u == 0u)
        fprintf(stderr, "[librw] port 11791: %s %s: %lu frames (%d grid(s), %d cells a pixel at most)\n",
                sprinkle ? "LIGHT GREY RAIN" : kind == kWeather11791Rain ? "BLOOD RAIN" : "FALLING ASH", kMenu11791[level], s11791.frames, grids, cells);
    return 1;
#undef G
}
