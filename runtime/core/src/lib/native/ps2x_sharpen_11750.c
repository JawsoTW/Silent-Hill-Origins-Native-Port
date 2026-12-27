/* port 11750: SHARPENING (see ps2x_sharpen_11750.h). Plain C. */
#include "ps2x_sharpen_11750.h"

#include <stdio.h>
#include <stdlib.h>

static int s_level11750 = 0;

int ps2xSharpen11750Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0;
#else
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11750_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[pc] port 11750: SHARPENING %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11750_OFF=1: never drawn)" : "never drawn (PS2X_11750_OFF=1)");
    }
    return v;
#endif
}

static const char *const kNames11750[kSharpen11750Count] = {"0", "10", "20", "30", "40", "50", "60", "70", "80", "90", "100"};

int ps2xSharpen11750Level(void) { return s_level11750; }
void ps2xSharpen11750SetLevel(int level) { s_level11750 = level < 0 || level >= kSharpen11750Count ? 0 : level; }
int ps2xSharpen11750Wanted(void) { return s_level11750 > 0 && ps2xSharpen11750Available(); }
float ps2xSharpen11750Amount(void) { return (float)s_level11750 / 10.0f; }

const char *ps2xSharpen11750IniName(int level) { return kNames11750[level < 0 || level >= kSharpen11750Count ? 0 : level]; }
const char *ps2xSharpen11750MenuName(int level)
{
    return level <= 0 || level >= kSharpen11750Count ? "OFF" : kNames11750[level];
}

int ps2xSharpen11750Parse(const char *t)
{
    int n;
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    n = atoi(t); /* "off" -> 0; 0..100, to the nearest 10 */
    if (n <= 0)
        return 0;
    if (n > 100)
        n = 100;
    return (n + 5) / 10;
}

/* CAS's idea: the 3 x 3 around each pixel; how much headroom its darkest and brightest leave says how hard to sharpen
   (soft detail: more; a crisp edge already near black / white: less), as a negative-lobe cross filter. A grain-size
   dead band (1.5 / 255 of the change) keeps FILM GRAIN and dither as they are. Plain float maths, fixed loops (it goes
   through the DirectX 9 translation too) */
static const char kFs11750[] =
    "#version 330\n"
    "in vec2 fragTexCoord;\n"
    "in vec4 fragColor;\n"
    "uniform sampler2D texture0;\n"
    "uniform vec2 uTexel;\n"
    "uniform float uAmount;\n"
    "out vec4 finalColor;\n"
    "vec3 at(vec2 o) { return textureLod(texture0, fragTexCoord + o * uTexel, 0.0).rgb; }\n"
    "void main()\n"
    "{\n"
    "    vec3 a = at(vec2(-1.0, -1.0)), b = at(vec2(0.0, -1.0)), c = at(vec2(1.0, -1.0));\n"
    "    vec3 d = at(vec2(-1.0, 0.0)), e = at(vec2(0.0, 0.0)), f = at(vec2(1.0, 0.0));\n"
    "    vec3 g = at(vec2(-1.0, 1.0)), h = at(vec2(0.0, 1.0)), i = at(vec2(1.0, 1.0));\n"
    "    vec3 mn = min(min(min(d, e), min(f, b)), h);\n"
    "    vec3 mx = max(max(max(d, e), max(f, b)), h);\n"
    "    mn += min(mn, min(min(a, c), min(g, i)));\n"
    "    mx += max(mx, max(max(a, c), max(g, i)));\n"
    "    vec3 amp = clamp(min(mn, 2.0 - mx) / max(mx, vec3(1e-4)), 0.0, 1.0);\n"
    "    amp = sqrt(amp);\n"
    "    float peak = -1.0 / mix(8.0, 5.0, clamp(uAmount, 0.0, 1.0));\n"
    "    vec3 w = amp * peak;\n"
    "    vec3 s = clamp((b + d + f + h) * w + e, 0.0, 1.0) / (1.0 + 4.0 * w);\n"
    "    vec3 delta = s - e;\n"
    "    vec3 band = vec3(1.5 / 255.0);\n"
    "    delta = sign(delta) * max(abs(delta) - band, vec3(0.0));\n"
    "    finalColor = vec4(clamp(e + delta, 0.0, 1.0), 1.0);\n"
    "}\n";

/* port 12306 (12-24: "We have multiple sharpening things, we may not need more than texture sharpening or
   instead just a clarity feature. Like we have in homecoming."): the line is CLARITY now, a local-contrast filter in
   the same place (after ANTI-ALIASING / UPSCALING): each pixel's brightness against the average of 16 places around it
   out to 1.2% of the picture's height (each by how alike it is, so a strong edge doesn't pull: no halos), the
   difference added back x the level, most in the middle tones, at most 12%, the colour's hue kept; a grain-size dead
   band keeps FILM GRAIN as it is. TEXTURE QUALITY stays the texture sharpening; FSR SHARPNESS stays part of FSR.
   PS2X_12306_OFF=1: SHARPENING (11750's contrast-adaptive sharpen) */
static const char kFs12306[] =
    "#version 330\n"
    "in vec2 fragTexCoord;\n"
    "in vec4 fragColor;\n"
    "uniform sampler2D texture0;\n"
    "uniform vec2 uTexel;\n"
    "uniform float uAmount;\n"
    "out vec4 finalColor;\n"
    "float lum12306(vec3 c) { return dot(c, vec3(0.299, 0.587, 0.114)); }\n"
    "void main()\n"
    "{\n"
    "    vec3 e = textureLod(texture0, fragTexCoord, 0.0).rgb;\n"
    "    float l = lum12306(e);\n"
    "    vec2 R = vec2(uTexel.x / max(uTexel.y, 1e-6), 1.0) * 0.012;\n"
    "    float sum = l, wsum = 1.0;\n"
    "    for (int i = 0; i < 16; ++i)\n"
    "    {\n"
    "        float k = (float(i) + 0.5) / 16.0;\n"
    "        float a = float(i) * 2.3999632;\n"
    "        vec2 o = vec2(cos(a), sin(a)) * (sqrt(k) * R);\n"
    "        float ls = lum12306(textureLod(texture0, fragTexCoord + o, 0.0).rgb);\n"
    "        float w = exp(-abs(ls - l) * 5.0);\n"
    "        sum += ls * w;\n"
    "        wsum += w;\n"
    "    }\n"
    "    float d = l - sum / wsum;\n"
    "    float mid = 4.0 * l * (1.0 - l);\n"
    "    float b = clamp(d * clamp(uAmount, 0.0, 1.0) * 1.6 * (0.35 + 0.65 * mid), -0.12, 0.12);\n"
    "    b = sign(b) * max(abs(b) - 1.5 / 255.0, 0.0);\n"
    "    vec3 o = l > 1e-4 ? e * ((l + b) / l) : e + vec3(b);\n"
    "    finalColor = vec4(clamp(o, 0.0, 1.0), 1.0);\n"
    "}\n";

int ps2xClarity12306On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_12306_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[pc] port 12306: %s\n", v ? "CLARITY (local contrast) in SHARPENING's place (PS2X_12306_OFF=1: SHARPENING)" : "SHARPENING as 11750 (PS2X_12306_OFF=1)");
    }
    return v;
}

const char *ps2xSharpen11750Shader(void) { return ps2xClarity12306On() ? kFs12306 : kFs11750; }
