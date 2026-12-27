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
       "game logic paused" / "game logic runs") (copy: no photo mode). Held: every flake, streak,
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
    return t[0] == 'n' || t[0] == 'N' ? 1 : t[0] == 'k' || t[0] == 'K' ? 2 : 0;
}
const char *ps2xRainColour13409IniName(int level) { return level == 1 ? "normal" : level == 2 ? "kills" : "blood"; }
const char *ps2xRainColour13409MenuName(int level) { return level == 1 ? "NORMAL" : level == 2 ? "KILLS" : "BLOOD"; }
void ps2xRainColour13409SetKills(float kills) { s_kills13409 = kills > 0.0f && kills < 1e6f ? kills : 0.0f; }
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
    "        if (upN > 0.6 && (onT < 0.5 || uMore.w < 1.5) || upN > 0.15 && onT > 0.5 && uMore.w > 1.5)\n"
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
    "            if (h.w < 0.35 * uKind.z)\n"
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
    int kind, level, grids, cells, k, sprinkle, psp;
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
        if (!s_paused12315) /* (copy: no photo mode) */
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
    G.Uniform4f(s11791.uKind, (float)kind, psp ? 0.0f : (float)cells, (float)grids, dens); /* (port 13402: PSP rain: no streaks here) */
    len = sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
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
    if (psp) /* port 13402: the game's own rain's streaks */
        pspRain13402(f, upW, t);
    ++s11791.frames;
    if (s11791.frames == 1u || s11791.frames % 1800u == 0u)
        fprintf(stderr, "[librw] port 11791: %s %s: %lu frames (%d grid(s), %d cells a pixel at most)\n",
                sprinkle ? "LIGHT GREY RAIN" : kind == kWeather11791Rain ? "BLOOD RAIN" : "FALLING ASH", kMenu11791[level], s11791.frames, grids, cells);
    return 1;
#undef G
}
