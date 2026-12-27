/* port 12802: THE DEBUGGER'S WORLD TAB AND MARKERS (the in-game debugger, port 12800). With "World markers" ticked
 * (top bar), things are drawn over the game's picture where they are in the room, through RenderWare's main camera
 * (*0x6F89DC, dbgProject12800): Travis with an arrow the way he faces and rings 1 m and 5 m around his feet, the
 * objects the Objects tab marks (port 12801), and pins: drop one where Travis stands, with a note, to find a spot
 * again (kept in logs\debugger\pins.txt with the room, so they come back next time). The tab shows the camera itself:
 * where it is, which way it looks, its view window and near / far planes (RwCamera +0x68 / +0x6C / +0x80 / +0x84), and
 * its projection (+0x14: 2 = parallel). Plain C. */
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sho_dbg_12800.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

enum
{
    kMaxPins = 256
};

typedef struct
{
    char room[48];
    char note[64];
    float p[3];
} Pin12802;

static struct
{
    int travis, rings, pins;
    Pin12802 pin[kMaxPins];
    int pinCount, loaded;
    char note[64];
} W = {.travis = 1, .rings = 1, .pins = 1};

static void pinsPath(char *out, size_t max) { snprintf(out, max, "%spins.txt", dbgFolder12800()); }

static void pinsLoad(void)
{
    W.loaded = 1;
    char path[1024];
    pinsPath(path, sizeof path);
    FILE *f = fopen(path, "rb");
    if (!f)
        return;
    char line[256];
    while (W.pinCount < kMaxPins && fgets(line, sizeof line, f))
    {
        Pin12802 *p = &W.pin[W.pinCount];
        memset(p, 0, sizeof *p);
        char note[64] = "";
        if (sscanf(line, "pin room=%47s pos %f %f %f note %63[^\r\n]", p->room, &p->p[0], &p->p[1], &p->p[2], note) >= 4)
        {
            snprintf(p->note, sizeof p->note, "%s", note);
            ++W.pinCount;
        }
    }
    fclose(f);
}

static void pinsSave(void)
{
    char path[1024];
    pinsPath(path, sizeof path);
    FILE *f = fopen(path, "wb");
    if (!f)
        return;
    for (int i = 0; i < W.pinCount; ++i)
        fprintf(f, "pin room=%s pos %.4f %.4f %.4f note %s\n", W.pin[i].room[0] ? W.pin[i].room : "?", W.pin[i].p[0], W.pin[i].p[1], W.pin[i].p[2],
                W.pin[i].note);
    fclose(f);
}

static const char *room(void)
{
    const char *r = g_dbgHost12800->currentRoom ? g_dbgHost12800->currentRoom() : "";
    return r && r[0] ? r : "?";
}

static int travisFrame(float m[4][3])
{
    const uint32_t p = dbgPlayer12801();
    const uint32_t frame = p ? dbgU32(p + 0x40u) : 0u;
    if (!dbgPtrOk12800(frame))
        return 0;
    for (int r = 0; r < 4; ++r)
        for (int k = 0; k < 3; ++k)
            m[r][k] = dbgF32(frame + 0x50u + 0x10u * (uint32_t)r + 4u * (uint32_t)k); /* the LTM: where he is in the world */
    return 1;
}

static void drawWorldTab(struct nk_context *c)
{
    const float row = c->style.font->height + 6;
    nk_layout_row_dynamic(c, row + 4, 3);
    nk_checkbox_label(c, "Travis", &W.travis);
    nk_checkbox_label(c, "Rings 1 m / 5 m", &W.rings);
    nk_checkbox_label(c, "Pins", &W.pins);
    nk_layout_row_dynamic(c, row, 1);
    nk_label(c, dbgIsOpen12800() ? "(tick World markers in the top bar to see them over the picture)" : "", NK_TEXT_LEFT);
    /* the camera */
    const uint32_t cam = dbgU32(0x6F89DCu);
    if (dbgPtrOk12800(cam))
    {
        const uint32_t frame = dbgU32(cam + 4u);
        float a[3] = {0}, p[3] = {0};
        for (int k = 0; k < 3; ++k)
        {
            a[k] = dbgF32(frame + 0x70u + 4u * (uint32_t)k);
            p[k] = dbgF32(frame + 0x80u + 4u * (uint32_t)k);
        }
        nk_labelf(c, NK_TEXT_LEFT, "Main camera %08X (frame %08X)%s", cam, frame, dbgU32(cam + 0x14u) == 2u ? ", parallel" : "");
        nk_labelf(c, NK_TEXT_LEFT, "  at %.3f %.3f %.3f, looking %.3f %.3f %.3f", p[0], p[1], p[2], a[0], a[1], a[2]);
        nk_labelf(c, NK_TEXT_LEFT, "  view window %.4f x %.4f, near %.3f, far %.1f", dbgF32(cam + 0x68u), dbgF32(cam + 0x6Cu), dbgF32(cam + 0x80u),
                  dbgF32(cam + 0x84u));
        if (nk_button_label(c, "Watch the camera's place"))
            dbgWatchAdd12803(frame + 0x80u, 3, "main camera position");
    }
    else
        nk_label(c, "No main camera yet.", NK_TEXT_LEFT);
    /* pins */
    if (!W.loaded)
        pinsLoad();
    nk_layout_row_template_begin(c, row + 4);
    nk_layout_row_template_push_static(c, row * 3);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_push_static(c, row * 8);
    nk_layout_row_template_end(c);
    nk_label(c, "Note", NK_TEXT_LEFT);
    nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, W.note, sizeof W.note, nk_filter_default);
    float m[4][3];
    if (nk_button_label(c, "Pin where Travis is") && travisFrame(m) && W.pinCount < kMaxPins)
    {
        Pin12802 *p = &W.pin[W.pinCount++];
        memset(p, 0, sizeof *p);
        snprintf(p->room, sizeof p->room, "%s", room());
        snprintf(p->note, sizeof p->note, "%s", W.note[0] ? W.note : "pin");
        for (int k = 0; k < 3; ++k)
            p->p[k] = m[3][k];
        pinsSave();
        dbgLog12800("port 12802: pin \"%s\" in %s at %.2f %.2f %.2f", p->note, p->room, p->p[0], p->p[1], p->p[2]);
    }
    nk_layout_row_dynamic(c, row, 1);
    nk_labelf(c, NK_TEXT_LEFT, "%d pins (logs\\debugger\\pins.txt); this room's:", W.pinCount);
    for (int i = 0; i < W.pinCount; ++i)
    {
        if (strcmp(W.pin[i].room, room()) != 0)
            continue;
        nk_layout_row_template_begin(c, row + 2);
        nk_layout_row_template_push_dynamic(c);
        nk_layout_row_template_push_static(c, row * 4);
        nk_layout_row_template_end(c);
        nk_labelf(c, NK_TEXT_LEFT, "%s  (%.2f %.2f %.2f)", W.pin[i].note, W.pin[i].p[0], W.pin[i].p[1], W.pin[i].p[2]);
        if (nk_button_label(c, "Remove"))
        {
            W.pin[i] = W.pin[--W.pinCount];
            pinsSave();
            break;
        }
    }
}

static void line3(struct nk_command_buffer *cv, const float a[3], const float b[3], struct nk_color col, float thick)
{
    float ax, ay, bx, by;
    if (dbgProject12800(a, &ax, &ay) && dbgProject12800(b, &bx, &by))
        nk_stroke_line(cv, ax, ay, bx, by, thick, col);
}

static void ring(struct nk_command_buffer *cv, const float c[3], float r, struct nk_color col)
{
    float prev[3] = {c[0] + r, c[1], c[2]};
    for (int i = 1; i <= 32; ++i)
    {
        const float t = (float)i / 32.0f * 6.2831853f;
        const float p[3] = {c[0] + r * cosf(t), c[1], c[2] + r * sinf(t)};
        line3(cv, prev, p, col, 1.5f);
        memcpy(prev, p, sizeof prev);
    }
}

static void label(struct nk_command_buffer *cv, const float p[3], const char *text, struct nk_color col)
{
    float sx, sy;
    const struct nk_user_font *f = dbgFont12800();
    if (!f || !dbgProject12800(p, &sx, &sy))
        return;
    nk_fill_circle(cv, nk_rect(sx - 4, sy - 4, 8, 8), col);
    nk_draw_text(cv, nk_rect(sx + 6, sy - f->height * 0.5f, 500, f->height + 2), text, (int)strlen(text), f, nk_rgba(0, 0, 0, 0), col);
}

static void worldDraw(struct nk_command_buffer *cv, struct nk_rect screen)
{
    (void)screen;
    float m[4][3];
    const int haveT = travisFrame(m);
    if (haveT && W.travis)
    {
        const float tip[3] = {m[3][0] + m[2][0] * 0.8f, m[3][1] + m[2][1] * 0.8f, m[3][2] + m[2][2] * 0.8f};
        line3(cv, m[3], tip, nk_rgba(255, 90, 60, 255), 3.0f);
        label(cv, m[3], "Travis", nk_rgba(255, 90, 60, 255));
    }
    if (haveT && W.rings)
    {
        ring(cv, m[3], 1.0f, nk_rgba(255, 255, 255, 140));
        ring(cv, m[3], 5.0f, nk_rgba(255, 255, 255, 90));
    }
    if (W.pins)
    {
        if (!W.loaded)
            pinsLoad();
        const char *r = room();
        for (int i = 0; i < W.pinCount; ++i)
            if (strcmp(W.pin[i].room, r) == 0)
                label(cv, W.pin[i].p, W.pin[i].note, nk_rgba(120, 255, 120, 255));
    }
}

static const DbgPanel12800 kWorld = {"World", drawWorldTab, NULL, worldDraw, NULL, NULL};

void dbgInstallWorld12802(void) { dbgRegister12800(&kWorld); }
