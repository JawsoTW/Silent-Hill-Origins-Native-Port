/* port 12800: THE IN-GAME DEBUGGER's core (sho_dbg_12800.h): F1 opens / closes it; the top bar pauses, steps and slows
 * the game; the tabs are the panels; the log console is the first tab. Drawn with Nuklear through sho.exe's 2D
 * triangles (uiTriangles), so it looks the same on OPENGL, DIRECTX 9 and VULKAN. Plain C.
 *
 * Keys while it is open (not while typing in a box): P pause / go on, N one game frame (2 vsyncs), M one vsync. A
 * controller: the left stick moves the pointer, A clicks, X pauses / goes on, R1 one game frame, Back + L3 closes.
 * While open, the game gets a released controller (unless "Game keeps the controller" is ticked).
 * PS2X_12800_OFF=1: sho.exe hands over none of the debugger's calls, so F1 does nothing. */
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sho_dbg_12800.h"

#include <math.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(_WIN32)
#include <direct.h>
#else
#include <sys/stat.h>
#endif

const Ps2xDebugHost *g_dbgHost12800 = NULL;

enum
{
    kKeyF1 = 290,
    kKeyBackspace = 259,
    kKeyDelete = 261,
    kKeyEnter = 257,
    kKeyTab = 258,
    kKeyRight = 262,
    kKeyLeft = 263,
    kKeyDown = 264,
    kKeyUp = 265,
    kKeyHome = 268,
    kKeyEnd = 269,
    kKeyLShift = 340,
    kKeyRShift = 344,
    kKeyLCtrl = 341,
    kKeyRCtrl = 345,
    kPadA = 7,       /* raylib GAMEPAD_BUTTON_RIGHT_FACE_DOWN */
    kPadX = 8,       /* RIGHT_FACE_LEFT */
    kPadR1 = 11,     /* RIGHT_TRIGGER_1 */
    kPadBack = 13,   /* MIDDLE_LEFT */
    kPadL3 = 16,     /* LEFT_THUMB */
    kPadDUp = 1,
    kPadDDown = 3,
    kMaxPanels = 24
};

static struct
{
    int ready, failed;
    struct nk_context ctx;
    struct nk_font_atlas atlas;
    struct nk_draw_null_texture texNull;
    struct nk_buffer cmds, verts, idx;
    uint32_t fontTex;
    float fontPx;
    /* the state */
    int open, paused, pausedByOpen, gameKeepsPad, soundWhilePaused, pauseOnOpen, markers;
    int tab;
    int closing; /* port 12808 */
    double speed;
    int chordWas, padAWas, padXWas, padR1Was;
    float cx, cy;     /* the pointer (window pixels) */
    float lastMx, lastMy;
    int padPointer;   /* the pointer moved by the stick last (drawn by the debugger) */
    uint64_t frames;
    const DbgPanel12800 *panels[kMaxPanels];
    int panelCount;
    char folder[1024];
    /* the log console */
    char logPath[1024];
    char *lines[400];
    int lineCount, lineNext;
    long logPos;
    double logAt;
    char filter[64];
    int follow;
    /* triangles for one draw */
    Ps2xUiVertex *tri;
    int triCap;
} D;

static atomic_flag s_lock = ATOMIC_FLAG_INIT;
void dbgLock12800(void)
{
    while (atomic_flag_test_and_set_explicit(&s_lock, memory_order_acquire))
        ;
}
void dbgUnlock12800(void) { atomic_flag_clear_explicit(&s_lock, memory_order_release); }

void dbgLog12800(const char *fmt, ...)
{
    if (!g_dbgHost12800 || !g_dbgHost12800->log)
        return;
    char line[1024] = "[debugger] ";
    va_list a;
    va_start(a, fmt);
    vsnprintf(line + 11, sizeof line - 11, fmt, a);
    va_end(a);
    g_dbgHost12800->log(line);
}

int dbgRead12800(uint32_t addr, void *out, uint32_t n)
{
    return g_dbgHost12800 && g_dbgHost12800->readGuest ? g_dbgHost12800->readGuest(addr, out, n) : 0;
}
int dbgWrite12800(uint32_t addr, const void *in, uint32_t n)
{
    return g_dbgHost12800 && g_dbgHost12800->writeGuest ? g_dbgHost12800->writeGuest(addr, in, n) : 0;
}
uint32_t dbgU32(uint32_t addr)
{
    uint32_t v = 0;
    return dbgRead12800(addr, &v, 4) ? v : 0u;
}
float dbgF32(uint32_t addr)
{
    float f = 0.0f;
    if (!dbgRead12800(addr, &f, 4) || !isfinite(f))
        return 0.0f;
    return f;
}
int dbgPtrOk12800(uint32_t addr)
{
    uint8_t b;
    return addr >= 0x100000u && (addr & 3u) == 0u && dbgRead12800(addr, &b, 1);
}
const char *dbgName12800(uint32_t pc, char *out, uint32_t max)
{
    if (!out || max == 0u)
        return "";
    out[0] = 0;
    if (g_dbgHost12800 && g_dbgHost12800->guestName)
        g_dbgHost12800->guestName(pc, out, max);
    return out;
}

void dbgWantCall12800(uint32_t pc, int on)
{
    if (g_dbgHost12800 && g_dbgHost12800->wantCall)
        g_dbgHost12800->wantCall(pc, on);
}

void dbgRegister12800(const DbgPanel12800 *p)
{
    if (p && D.panelCount < kMaxPanels)
        D.panels[D.panelCount++] = p;
}

static void (*s_watchAdd12800)(uint32_t, int, const char *);
void dbgSetWatchAdd12800(void (*add)(uint32_t, int, const char *)) { s_watchAdd12800 = add; }
void dbgWatchAdd12803(uint32_t addr, int type, const char *label)
{
    if (s_watchAdd12800)
        s_watchAdd12800(addr, type, label);
}

int dbgIsOpen12800(void) { return D.open; }
const struct nk_user_font *dbgFont12800(void) { return D.ready ? D.ctx.style.font : NULL; }
int dbgIsPaused12800(void) { return D.paused; }
uint64_t dbgWindowFrame12800(void) { return D.frames; }

void dbgPause12800(int pause)
{
    if (!g_dbgHost12800 || !g_dbgHost12800->setHold)
        return;
    D.paused = pause ? 1 : 0;
    g_dbgHost12800->setHold(D.paused);
    if (g_dbgHost12800->soundHold)
        g_dbgHost12800->soundHold(D.paused && !D.soundWhilePaused);
}

void dbgStep12800(int vsyncs)
{
    if (!g_dbgHost12800 || !g_dbgHost12800->addSteps)
        return;
    if (!D.paused)
        dbgPause12800(1);
    g_dbgHost12800->addSteps(vsyncs);
}

const char *dbgFolder12800(void)
{
    if (!D.folder[0] && g_dbgHost12800 && g_dbgHost12800->logsDir)
    {
        snprintf(D.folder, sizeof D.folder, "%sdebugger", g_dbgHost12800->logsDir());
#if defined(_WIN32)
        _mkdir(D.folder);
#else
        mkdir(D.folder, 0755);
#endif
        const size_t n = strlen(D.folder);
        if (n + 1 < sizeof D.folder)
        {
            D.folder[n] = '/';
            D.folder[n + 1] = 0;
        }
    }
    return D.folder;
}

int dbgProject12800(const float pos[3], float *sx, float *sy)
{
    /* RenderWare's main camera (*0x6F89DC): its frame +4, the frame's world matrix (LTM) right +0x50, up +0x60, at
     * +0x70, position +0x80; the view window +0x68 / +0x6C. Screen x = w/2 (1 - x / vw), y = h/2 (1 - y / vh) with x, y
     * the point's right / up over its depth along at (ps2x_librw_bridge.cpp, sho patch 0260) */
    const uint32_t cam = dbgU32(0x6F89DCu);
    if (!dbgPtrOk12800(cam))
        return 0;
    const uint32_t frame = dbgU32(cam + 4u);
    if (!dbgPtrOk12800(frame))
        return 0;
    float r[3], u[3], a[3], p[3];
    for (int k = 0; k < 3; ++k)
    {
        r[k] = dbgF32(frame + 0x50u + 4u * (uint32_t)k);
        u[k] = dbgF32(frame + 0x60u + 4u * (uint32_t)k);
        a[k] = dbgF32(frame + 0x70u + 4u * (uint32_t)k);
        p[k] = dbgF32(frame + 0x80u + 4u * (uint32_t)k);
    }
    const float vw = dbgF32(cam + 0x68u), vh = dbgF32(cam + 0x6Cu);
    if (!(vw > 1e-4f) || !(vh > 1e-4f))
        return 0;
    const float q[3] = {pos[0] - p[0], pos[1] - p[1], pos[2] - p[2]};
    const float z = q[0] * a[0] + q[1] * a[1] + q[2] * a[2];
    if (!(z > 0.05f))
        return 0;
    const float x = (q[0] * r[0] + q[1] * r[1] + q[2] * r[2]) / z;
    const float y = (q[0] * u[0] + q[1] * u[1] + q[2] * u[2]) / z;
    int w = 0, h = 0;
    if (g_dbgHost12800->screenSize)
        g_dbgHost12800->screenSize(&w, &h);
    if (w <= 0 || h <= 0)
        return 0;
    if (sx)
        *sx = 0.5f * (float)w * (1.0f - x / vw);
    if (sy)
        *sy = 0.5f * (float)h * (1.0f - y / vh);
    return 1;
}

/* ---- drawing: Nuklear's lists as clipped triangles ---- */

static int clipPoly(Ps2xUiVertex *in, int n, Ps2xUiVertex *out, int axis, float edge, int keepGreater)
{
    int m = 0;
    for (int i = 0; i < n; ++i)
    {
        const Ps2xUiVertex *a = &in[i], *b = &in[(i + 1) % n];
        const float va = axis ? a->y : a->x, vb = axis ? b->y : b->x;
        const int ina = keepGreater ? va >= edge : va <= edge;
        const int inb = keepGreater ? vb >= edge : vb <= edge;
        if (ina)
            out[m++] = *a;
        if (ina != inb)
        {
            const float t = (edge - va) / (vb - va);
            Ps2xUiVertex c;
            c.x = a->x + (b->x - a->x) * t;
            c.y = a->y + (b->y - a->y) * t;
            c.u = a->u + (b->u - a->u) * t;
            c.v = a->v + (b->v - a->v) * t;
            c.r = (uint8_t)(a->r + (b->r - a->r) * t);
            c.g = (uint8_t)(a->g + (b->g - a->g) * t);
            c.b = (uint8_t)(a->b + (b->b - a->b) * t);
            c.a = (uint8_t)(a->a + (b->a - a->a) * t);
            out[m++] = c;
        }
    }
    return m;
}

static void pushTri(int *n, const Ps2xUiVertex *a, const Ps2xUiVertex *b, const Ps2xUiVertex *c)
{
    if (*n + 3 > D.triCap)
    {
        const int cap = D.triCap ? D.triCap * 2 : 4096;
        Ps2xUiVertex *t = (Ps2xUiVertex *)realloc(D.tri, (size_t)cap * sizeof *t);
        if (!t)
            return;
        D.tri = t;
        D.triCap = cap;
    }
    D.tri[(*n)++] = *a;
    D.tri[(*n)++] = *b;
    D.tri[(*n)++] = *c;
}

static void render(void)
{
    static const struct nk_draw_vertex_layout_element layout[] = {
        {NK_VERTEX_POSITION, NK_FORMAT_FLOAT, 0},
        {NK_VERTEX_TEXCOORD, NK_FORMAT_FLOAT, 8},
        {NK_VERTEX_COLOR, NK_FORMAT_R8G8B8A8, 16},
        {NK_VERTEX_LAYOUT_END}};
    struct nk_convert_config cfg;
    memset(&cfg, 0, sizeof cfg);
    cfg.vertex_layout = layout;
    cfg.vertex_size = sizeof(Ps2xUiVertex);
    cfg.vertex_alignment = 4;
    cfg.tex_null = D.texNull;
    cfg.circle_segment_count = 16;
    cfg.curve_segment_count = 16;
    cfg.arc_segment_count = 16;
    cfg.global_alpha = 1.0f;
    cfg.shape_AA = NK_ANTI_ALIASING_ON;
    cfg.line_AA = NK_ANTI_ALIASING_ON;
    nk_buffer_clear(&D.cmds);
    nk_buffer_clear(&D.verts);
    nk_buffer_clear(&D.idx);
    nk_convert(&D.ctx, &D.cmds, &D.verts, &D.idx, &cfg);
    const Ps2xUiVertex *vtx = (const Ps2xUiVertex *)nk_buffer_memory_const(&D.verts);
    const nk_draw_index *ix = (const nk_draw_index *)nk_buffer_memory_const(&D.idx);
    const struct nk_draw_command *cmd;
    nk_draw_foreach(cmd, &D.ctx, &D.cmds)
    {
        if (!cmd->elem_count)
            continue;
        const float x0 = cmd->clip_rect.x, y0 = cmd->clip_rect.y;
        const float x1 = x0 + cmd->clip_rect.w, y1 = y0 + cmd->clip_rect.h;
        int n = 0;
        for (unsigned i = 0; i + 2 < cmd->elem_count; i += 3)
        {
            Ps2xUiVertex p[12], q[12];
            p[0] = vtx[ix[i]];
            p[1] = vtx[ix[i + 1]];
            p[2] = vtx[ix[i + 2]];
            int m = 3;
            const int inside = p[0].x >= x0 && p[1].x >= x0 && p[2].x >= x0 && p[0].x <= x1 && p[1].x <= x1 && p[2].x <= x1 &&
                               p[0].y >= y0 && p[1].y >= y0 && p[2].y >= y0 && p[0].y <= y1 && p[1].y <= y1 && p[2].y <= y1;
            if (!inside)
            {
                m = clipPoly(p, m, q, 0, x0, 1);
                m = clipPoly(q, m, p, 0, x1, 0);
                m = clipPoly(p, m, q, 1, y0, 1);
                m = clipPoly(q, m, p, 1, y1, 0);
            }
            for (int k = 1; k + 1 < m; ++k)
                pushTri(&n, &p[0], &p[k], &p[k + 1]);
        }
        if (n >= 3)
            g_dbgHost12800->uiTriangles(D.tri, n, (uint32_t)cmd->texture.id);
        ix += cmd->elem_count;
    }
    nk_clear(&D.ctx);
}

static void drawPointer(void)
{
    /* the debugger's own pointer (the window's may be hidden while playing): a white arrow with a dark edge */
    const float x = D.cx, y = D.cy, s = D.fontPx * 1.2f;
    Ps2xUiVertex v[6];
    memset(v, 0, sizeof v);
    const float pts[2][3][2] = {{{x - 1.5f, y - 2.5f}, {x - 1.5f, y + s + 2.5f}, {x + s * 0.75f + 2.5f, y + s * 0.75f}},
                                {{x, y}, {x, y + s}, {x + s * 0.7f, y + s * 0.7f}}};
    for (int t = 0; t < 2; ++t)
        for (int k = 0; k < 3; ++k)
        {
            Ps2xUiVertex *p = &v[t * 3 + k];
            p->x = pts[t][k][0];
            p->y = pts[t][k][1];
            p->u = D.texNull.uv.x;
            p->v = D.texNull.uv.y;
            p->r = p->g = p->b = t ? 255 : 20;
            p->a = 255;
        }
    g_dbgHost12800->uiTriangles(v, 6, D.fontTex);
}

/* ---- set-up ---- */

static int setUp(void)
{
    if (D.ready || D.failed)
        return D.ready;
    const Ps2xDebugHost *h = g_dbgHost12800;
    if (!h || !h->uiTexture || !h->uiTriangles || !h->screenSize || !h->mouse || !h->setHold)
    {
        D.failed = 1;
        dbgLog12800("port 12800: this sho.exe gives the debugger no drawing (PS2X_12800_OFF=1, or an older sho.exe): F1 does nothing");
        return 0;
    }
    int w = 0, hh = 0;
    h->screenSize(&w, &hh);
    D.fontPx = hh > 0 ? (float)hh / 50.0f : 14.0f;
    if (D.fontPx < 14.0f)
        D.fontPx = 14.0f;
    if (D.fontPx > 30.0f)
        D.fontPx = 30.0f;
    nk_font_atlas_init_default(&D.atlas);
    nk_font_atlas_begin(&D.atlas);
    struct nk_font *font = nk_font_atlas_add_default(&D.atlas, D.fontPx, NULL);
    int aw = 0, ah = 0;
    const void *img = nk_font_atlas_bake(&D.atlas, &aw, &ah, NK_FONT_ATLAS_RGBA32);
    D.fontTex = img ? h->uiTexture(img, aw, ah) : 0u;
    if (!font || !D.fontTex)
    {
        D.failed = 1;
        dbgLog12800("port 12800: the debugger's letters could not be made (%dx%d): F1 does nothing", aw, ah);
        return 0;
    }
    nk_font_atlas_end(&D.atlas, nk_handle_id((int)D.fontTex), &D.texNull);
    nk_init_default(&D.ctx, &font->handle);
    nk_buffer_init_default(&D.cmds);
    nk_buffer_init_default(&D.verts);
    nk_buffer_init_default(&D.idx);
    /* the colours: the game's dark blood red, as PC SETTINGS */
    struct nk_color table[NK_COLOR_COUNT];
    table[NK_COLOR_TEXT] = nk_rgba(225, 215, 205, 255);
    table[NK_COLOR_WINDOW] = nk_rgba(22, 12, 12, 232);
    table[NK_COLOR_HEADER] = nk_rgba(70, 16, 16, 245);
    table[NK_COLOR_BORDER] = nk_rgba(110, 40, 40, 255);
    table[NK_COLOR_BUTTON] = nk_rgba(64, 22, 22, 255);
    table[NK_COLOR_BUTTON_HOVER] = nk_rgba(96, 30, 30, 255);
    table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(130, 40, 40, 255);
    table[NK_COLOR_TOGGLE] = nk_rgba(50, 26, 26, 255);
    table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(80, 36, 36, 255);
    table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(210, 90, 70, 255);
    table[NK_COLOR_SELECT] = nk_rgba(50, 26, 26, 255);
    table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(130, 40, 40, 255);
    table[NK_COLOR_SLIDER] = nk_rgba(40, 22, 22, 255);
    table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(160, 60, 50, 255);
    table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(190, 70, 60, 255);
    table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(220, 90, 70, 255);
    table[NK_COLOR_PROPERTY] = nk_rgba(40, 22, 22, 255);
    table[NK_COLOR_EDIT] = nk_rgba(36, 20, 20, 255);
    table[NK_COLOR_EDIT_CURSOR] = nk_rgba(225, 215, 205, 255);
    table[NK_COLOR_COMBO] = nk_rgba(40, 22, 22, 255);
    table[NK_COLOR_CHART] = nk_rgba(40, 22, 22, 255);
    table[NK_COLOR_CHART_COLOR] = nk_rgba(200, 80, 60, 255);
    table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nk_rgba(255, 160, 80, 255);
    table[NK_COLOR_SCROLLBAR] = nk_rgba(30, 16, 16, 255);
    table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(100, 36, 36, 255);
    table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(130, 44, 44, 255);
    table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(160, 56, 56, 255);
    table[NK_COLOR_TAB_HEADER] = nk_rgba(70, 16, 16, 255);
    table[NK_COLOR_KNOB] = nk_rgba(40, 22, 22, 255);
    table[NK_COLOR_KNOB_CURSOR] = nk_rgba(160, 60, 50, 255);
    table[NK_COLOR_KNOB_CURSOR_HOVER] = nk_rgba(190, 70, 60, 255);
    table[NK_COLOR_KNOB_CURSOR_ACTIVE] = nk_rgba(220, 90, 70, 255);
    nk_style_from_table(&D.ctx, table);
    D.ready = 1;
    D.speed = 1.0;
    D.pauseOnOpen = 1;
    D.follow = 1;
    D.cx = (float)w * 0.5f;
    D.cy = (float)hh * 0.5f;
    dbgLog12800("port 12800: the in-game debugger is ready (F1; a controller: Back + L3), letters %.0f px, %d panels", D.fontPx, D.panelCount);
    return 1;
}

/* ---- input ---- */

static int keyDown(int k) { return g_dbgHost12800->keyDown && g_dbgHost12800->keyDown(k); }
static int keyPressed(int k) { return g_dbgHost12800->keyPressed && g_dbgHost12800->keyPressed(k); }
static int padDown(int b) { return g_dbgHost12800->padDown && g_dbgHost12800->padDown(b); }

static void feedInput(void)
{
    struct nk_context *c = &D.ctx;
    const Ps2xDebugHost *h = g_dbgHost12800;
    float mx = 0.0f, my = 0.0f, wheel = 0.0f;
    int buttons = 0;
    h->mouse(&mx, &my, &buttons, &wheel);
    if (fabsf(mx - D.lastMx) > 0.5f || fabsf(my - D.lastMy) > 0.5f)
    {
        D.cx = mx;
        D.cy = my;
        D.padPointer = 0;
    }
    D.lastMx = mx;
    D.lastMy = my;
    /* the controller's left stick moves the pointer, A clicks */
    if (h->padAxis)
    {
        float ax = h->padAxis(0), ay = h->padAxis(1);
        if (fabsf(ax) < 0.18f)
            ax = 0.0f;
        if (fabsf(ay) < 0.18f)
            ay = 0.0f;
        if (ax != 0.0f || ay != 0.0f)
        {
            const float sp = D.fontPx * 0.9f;
            D.cx += ax * fabsf(ax) * sp;
            D.cy += ay * fabsf(ay) * sp;
            D.padPointer = 1;
        }
    }
    int w = 0, hh = 0;
    h->screenSize(&w, &hh);
    D.cx = D.cx < 0.0f ? 0.0f : (D.cx > (float)w - 1 ? (float)w - 1 : D.cx);
    D.cy = D.cy < 0.0f ? 0.0f : (D.cy > (float)hh - 1 ? (float)hh - 1 : D.cy);
    const int padA = padDown(kPadA);
    nk_input_begin(c);
    nk_input_motion(c, (int)D.cx, (int)D.cy);
    nk_input_button(c, NK_BUTTON_LEFT, (int)D.cx, (int)D.cy, (buttons & 1) || padA);
    nk_input_button(c, NK_BUTTON_RIGHT, (int)D.cx, (int)D.cy, (buttons & 2) != 0);
    nk_input_button(c, NK_BUTTON_MIDDLE, (int)D.cx, (int)D.cy, (buttons & 4) != 0);
    float scroll = wheel;
    if (padDown(kPadDUp))
        scroll += 0.5f;
    if (padDown(kPadDDown))
        scroll -= 0.5f;
    if (scroll != 0.0f)
        nk_input_scroll(c, nk_vec2(0.0f, scroll));
    const int shift = keyDown(kKeyLShift) || keyDown(kKeyRShift);
    const int ctrl = keyDown(kKeyLCtrl) || keyDown(kKeyRCtrl);
    nk_input_key(c, NK_KEY_SHIFT, shift);
    nk_input_key(c, NK_KEY_CTRL, ctrl);
    nk_input_key(c, NK_KEY_DEL, keyDown(kKeyDelete));
    nk_input_key(c, NK_KEY_ENTER, keyDown(kKeyEnter));
    nk_input_key(c, NK_KEY_TAB, keyDown(kKeyTab));
    nk_input_key(c, NK_KEY_BACKSPACE, keyDown(kKeyBackspace));
    nk_input_key(c, NK_KEY_LEFT, keyDown(kKeyLeft));
    nk_input_key(c, NK_KEY_RIGHT, keyDown(kKeyRight));
    nk_input_key(c, NK_KEY_UP, keyDown(kKeyUp));
    nk_input_key(c, NK_KEY_DOWN, keyDown(kKeyDown));
    nk_input_key(c, NK_KEY_TEXT_LINE_START, keyDown(kKeyHome));
    nk_input_key(c, NK_KEY_TEXT_LINE_END, keyDown(kKeyEnd));
    nk_input_key(c, NK_KEY_COPY, ctrl && keyDown('C'));
    nk_input_key(c, NK_KEY_PASTE, ctrl && keyDown('V'));
    nk_input_key(c, NK_KEY_CUT, ctrl && keyDown('X'));
    nk_input_key(c, NK_KEY_TEXT_SELECT_ALL, ctrl && keyDown('A'));
    if (h->nextKey && !ctrl)
        for (int guard = 0; guard < 16; ++guard)
        {
            const int k = h->nextKey();
            if (k <= 0)
                break;
            int ch = 0;
            if (k >= 'A' && k <= 'Z')
                ch = shift ? k : k + 32;
            else if (k >= '0' && k <= '9')
                ch = shift ? ")!@#$%^&*("[k - '0'] : k;
            else if (k == ' ')
                ch = ' ';
            else if (k == '-')
                ch = shift ? '_' : '-';
            else if (k == '.')
                ch = shift ? '>' : '.';
            else if (k == ',')
                ch = shift ? '<' : ',';
            else if (k == '/')
                ch = shift ? '?' : '/';
            else if (k == '=')
                ch = shift ? '+' : '=';
            else if (k == ';')
                ch = shift ? ':' : ';';
            else if (k >= 320 && k <= 329) /* the number pad's digits */
                ch = '0' + (k - 320);
            if (ch)
                nk_input_char(c, (char)ch);
        }
    nk_input_end(c);
}

/* ---- the log console (the first tab): the end of logs\sho_run.log ---- */

static void logRead(void)
{
    if (!D.logPath[0] && g_dbgHost12800->logsDir)
        snprintf(D.logPath, sizeof D.logPath, "%ssho_run.log", g_dbgHost12800->logsDir());
    FILE *f = fopen(D.logPath, "rb");
    if (!f)
        return;
    fseek(f, 0, SEEK_END);
    const long end = ftell(f);
    if (end < D.logPos || D.logPos == 0)
        D.logPos = end > 65536 ? end - 65536 : 0;
    if (end > D.logPos)
    {
        long n = end - D.logPos;
        if (n > 262144)
        {
            D.logPos = end - 262144;
            n = 262144;
        }
        char *buf = (char *)malloc((size_t)n + 1);
        if (buf)
        {
            fseek(f, D.logPos, SEEK_SET);
            const size_t got = fread(buf, 1, (size_t)n, f);
            buf[got] = 0;
            /* whole lines only: the last part without its newline waits for the next read */
            size_t usable = got;
            while (usable > 0 && buf[usable - 1] != '\n')
                --usable;
            D.logPos += (long)usable;
            buf[usable] = 0;
            char *s = buf;
            while (*s)
            {
                char *e = strchr(s, '\n');
                if (e)
                    *e = 0;
                const size_t len = strlen(s);
                if (len && s[len - 1] == '\r')
                    s[len - 1] = 0;
                char *copy = (char *)malloc(strlen(s) + 1);
                if (copy)
                {
                    strcpy(copy, s);
                    free(D.lines[D.lineNext]);
                    D.lines[D.lineNext] = copy;
                    D.lineNext = (D.lineNext + 1) % 400;
                    if (D.lineCount < 400)
                        ++D.lineCount;
                }
                if (!e)
                    break;
                s = e + 1;
            }
            free(buf);
        }
    }
    fclose(f);
}

static int containsNoCase(const char *s, const char *word)
{
    if (!word[0])
        return 1;
    for (; *s; ++s)
    {
        const char *a = s, *b = word;
        while (*a && *b && ((*a | 32) == (*b | 32)))
            ++a, ++b;
        if (!*b)
            return 1;
    }
    return 0;
}

static void drawLog(struct nk_context *c)
{
    nk_layout_row_template_begin(c, D.fontPx + 10);
    nk_layout_row_template_push_static(c, D.fontPx * 4);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_push_static(c, D.fontPx * 7);
    nk_layout_row_template_end(c);
    nk_label(c, "Filter", NK_TEXT_LEFT);
    nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, D.filter, sizeof D.filter, nk_filter_default);
    nk_checkbox_label(c, "Follow", &D.follow);
    struct nk_rect area = nk_window_get_content_region(c);
    nk_layout_row_dynamic(c, area.h - (D.fontPx + 18) * 3.2f, 1);
    if (nk_group_begin(c, "log12800", NK_WINDOW_BORDER))
    {
        nk_layout_row_dynamic(c, D.fontPx + 2, 1);
        int shown = 0;
        for (int k = 0; k < D.lineCount; ++k)
        {
            const char *line = D.lines[(D.lineNext - D.lineCount + k + 400) % 400];
            if (!line || !containsNoCase(line, D.filter))
                continue;
            nk_label(c, line, NK_TEXT_LEFT);
            ++shown;
        }
        if (D.follow)
        {
            nk_uint sx = 0, sy = 0;
            nk_group_get_scroll(c, "log12800", &sx, &sy);
            nk_group_set_scroll(c, "log12800", sx, (nk_uint)(shown * (D.fontPx + 2 + c->style.window.spacing.y)));
        }
        nk_group_end(c);
    }
}

/* ---- each window frame ---- */

static const char *kSpeedNames[] = {"x 0.1", "x 0.25", "x 0.5", "x 1", "x 2", "x 4"};
static const double kSpeeds[] = {0.1, 0.25, 0.5, 1.0, 2.0, 4.0};

static void setOpen(int open)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    D.open = open;
    if (h->eatInput)
        h->eatInput(open && !D.gameKeepsPad);
    if (open && D.pauseOnOpen && !D.paused)
    {
        dbgPause12800(1);
        D.pausedByOpen = 1;
    }
    else if (!open && D.pausedByOpen)
    {
        dbgPause12800(0);
        D.pausedByOpen = 0;
    }
    dbgLog12800("port 12800: debugger %s%s", open ? "open" : "closed", D.paused ? " (the game is paused)" : "");
}

/* port 12808: open the debugger on a tab by its name (the window thread) / whether the game is closing */
void dbgShowTab12800(const char *name)
{
    if (!setUp())
        return;
    for (int i = 0; i < D.panelCount; ++i)
        if (name && strcmp(D.panels[i]->name, name) == 0)
            D.tab = i + 1;
    if (!D.open)
        setOpen(1);
}
int dbgClosing12800(void) { return D.closing; }

static void drawTopBar(struct nk_context *c)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    nk_layout_row_dynamic(c, D.fontPx + 12, 5);
    if (nk_button_label(c, D.paused ? "Go on (P)" : "Pause (P)"))
    {
        dbgPause12800(!D.paused);
        D.pausedByOpen = 0;
    }
    if (nk_button_label(c, "+1 frame (N)"))
        dbgStep12800(2);
    if (nk_button_label(c, "+1 vsync (M)"))
        dbgStep12800(1);
    if (nk_button_label(c, "+1 second"))
        dbgStep12800(60);
    int si = 3;
    for (int i = 0; i < 6; ++i)
        if (fabs(kSpeeds[i] - D.speed) < 1e-6)
            si = i;
    const int ns = nk_combo(c, kSpeedNames, 6, si, (int)(D.fontPx + 8), nk_vec2(D.fontPx * 8, D.fontPx * 14));
    if (ns != si && h->setSpeed)
    {
        D.speed = kSpeeds[ns];
        h->setSpeed(D.speed);
        dbgLog12800("port 12800: game speed %s", kSpeedNames[ns]);
    }
    nk_layout_row_dynamic(c, D.fontPx + 8, 4);
    nk_checkbox_label(c, "Pause on F1", &D.pauseOnOpen);
    if (nk_checkbox_label(c, "Sound while paused", &D.soundWhilePaused) && h->soundHold)
        h->soundHold(D.paused && !D.soundWhilePaused);
    if (nk_checkbox_label(c, "Game keeps the controller", &D.gameKeepsPad) && h->eatInput)
        h->eatInput(D.open && !D.gameKeepsPad);
    nk_checkbox_label(c, "World markers", &D.markers);
    const char *room = h->currentRoom ? h->currentRoom() : "";
    nk_layout_row_dynamic(c, D.fontPx + 4, 1);
    nk_labelf(c, NK_TEXT_LEFT, "%s   room %s   vsync %llu   window frame %llu", D.paused ? "PAUSED" : "running", room && room[0] ? room : "?",
              (unsigned long long)(h->vsyncCount ? h->vsyncCount() : 0u), (unsigned long long)D.frames);
    /* the tabs */
    const int perRow = 6;
    const int tabs = D.panelCount + 1;
    for (int t = 0; t < tabs; ++t)
    {
        if (t % perRow == 0)
            nk_layout_row_dynamic(c, D.fontPx + 10, perRow);
        const char *name = t == 0 ? "Log" : D.panels[t - 1]->name;
        nk_bool sel = D.tab == t;
        if (nk_selectable_label(c, name, NK_TEXT_CENTERED, &sel) && sel)
            D.tab = t;
    }
}

static void worldLayer(void)
{
    int w = 0, h = 0;
    g_dbgHost12800->screenSize(&w, &h);
    struct nk_context *c = &D.ctx;
    struct nk_style_item saved = c->style.window.fixed_background;
    c->style.window.fixed_background = nk_style_item_color(nk_rgba(0, 0, 0, 0));
    if (nk_begin(c, "world12800", nk_rect(0, 0, (float)w, (float)h), NK_WINDOW_NO_INPUT | NK_WINDOW_BACKGROUND | NK_WINDOW_NO_SCROLLBAR))
    {
        struct nk_command_buffer *canvas = nk_window_get_canvas(c);
        for (int i = 0; i < D.panelCount; ++i)
            if (D.panels[i]->world)
                D.panels[i]->world(canvas, nk_rect(0, 0, (float)w, (float)h));
    }
    nk_end(c);
    c->style.window.fixed_background = saved;
}

static void overlay(void)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    ++D.frames;
    for (int i = 0; i < D.panelCount; ++i)
        if (D.panels[i]->frame)
            D.panels[i]->frame();
    /* F1 / Back + L3 */
    const int chord = padDown(kPadBack) && padDown(kPadL3);
    const int toggle = keyPressed(kKeyF1) && !keyDown(kKeyLShift) && !keyDown(kKeyRShift);
    if ((toggle || (chord && !D.chordWas)) && setUp())
        setOpen(!D.open);
    D.chordWas = chord;
    if (!D.ready || (!D.open && !D.markers))
        return;
    if (D.open)
        feedInput();
    else
    {
        nk_input_begin(&D.ctx);
        nk_input_end(&D.ctx);
    }
    if (D.markers)
        worldLayer();
    if (D.open)
    {
        int w = 0, hh = 0;
        h->screenSize(&w, &hh);
        const float ww = (float)w * 0.46f < D.fontPx * 34 ? D.fontPx * 34 : (float)w * 0.46f;
        if (nk_begin(&D.ctx, "Debugger (F1 closes)", nk_rect((float)w - ww - 8, 8, ww, (float)hh * 0.86f),
                     NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_SCALABLE | NK_WINDOW_TITLE | NK_WINDOW_MINIMIZABLE))
        {
            drawTopBar(&D.ctx);
            if (D.tab == 0)
            {
                if (D.frames % 15u == 0u)
                    logRead();
                drawLog(&D.ctx);
            }
            else if (D.tab - 1 < D.panelCount && D.panels[D.tab - 1]->draw)
                D.panels[D.tab - 1]->draw(&D.ctx);
        }
        nk_end(&D.ctx);
        /* the keys (not while typing into a box) */
        if (!nk_item_is_any_active(&D.ctx))
        {
            if (keyPressed('P'))
            {
                dbgPause12800(!D.paused);
                D.pausedByOpen = 0;
            }
            if (keyPressed('N'))
                dbgStep12800(2);
            if (keyPressed('M'))
                dbgStep12800(1);
        }
        const int padX = padDown(kPadX), padR1 = padDown(kPadR1);
        if (padX && !D.padXWas)
        {
            dbgPause12800(!D.paused);
            D.pausedByOpen = 0;
        }
        if (padR1 && !D.padR1Was)
            dbgStep12800(2);
        D.padXWas = padX;
        D.padR1Was = padR1;
    }
    render();
    if (D.open)
        drawPointer();
}

/* ---- the DLL's entries (sho_debug.cpp) ---- */

void shoDbgInstall12800(const Ps2xDebugHost *host)
{
    g_dbgHost12800 = host;
    dbgInstallPanels12800();
}

void shoDbgStart12800(void)
{
    for (int i = 0; i < D.panelCount; ++i)
        if (D.panels[i]->start)
            D.panels[i]->start();
}

void shoDbgOverlay12800(void)
{
    if (g_dbgHost12800)
        overlay();
}

void shoDbgGuestCall12800(uint32_t target, uint32_t source, const uint32_t args[8], float f12)
{
    for (int i = 0; i < D.panelCount; ++i)
        if (D.panels[i]->call)
            D.panels[i]->call(target, source, args, f12);
}

void shoDbgShutdown12800(void)
{
    D.closing = 1; /* port 12808: a stopped breakpoint lets go */
    if (D.open && D.paused && g_dbgHost12800 && g_dbgHost12800->setHold)
        g_dbgHost12800->setHold(0);
}
