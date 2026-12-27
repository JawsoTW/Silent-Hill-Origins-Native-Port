/* port 12806: THE DEBUGGER'S RENDERER TAB (the in-game debugger, port 12800). What the renderer drew, from the frame
 * recorder (port 12600: it wraps the shared renderer base, so it sees every draw on every renderer). Opening the tab
 * turns the recorder on in memory (no files unless a slow frame or the bug button asks for one).
 *  - Timeline: the last 300 frames as bars (height = how long the frame took; red past 33 ms). Click a bar to look at
 *    that frame: its room, draws, triangles, texture uploads, program builds, disc reads.
 *  - Draws: the picked frame's draws in order: target, program and texture hashes, mode, vertex count, blend /
 *    depth / cull. Picking a draw and "Hide" makes the renderer skip that draw number in every frame from now on
 *    (up to 64 at once), "Blink" hides it every other half second so it is easy to see on screen; "Show all" undoes.
 *    The draw numbers count from the frame's start, so they match frame to frame while the scene stays the same. The
 *    game's own memory and GS state are never touched: only the PC renderer's draw is left out. Plain C. */
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sho_dbg_12800.h"

#include <stdio.h>
#include <string.h>

enum
{
    kFrames = 300,
    kMaxDraws = 4096,
    kMaxHidden = 64
};

static struct
{
    int kept;
    int back; /* the picked frame, frames ago */
    int picked; /* draw index, -1 none */
    int hidden[kMaxHidden], hiddenCount;
    int blink, blinkOn;
    int follow; /* keep looking at the newest frame */
    Ps2xDbgFrame frames[kFrames];
    int frameCount;
    Ps2xDbgDraw draws[kMaxDraws];
    int drawCount;
    uint32_t drawTotal;
    uint64_t lastRead;
} G = {.picked = -1, .follow = 1};

static int isHidden(int i)
{
    for (int k = 0; k < G.hiddenCount; ++k)
        if (G.hidden[k] == i)
            return 1;
    return 0;
}

static void setHidden(int i, int on)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    if (!h->recSkipDraw)
        return;
    if (on && !isHidden(i) && G.hiddenCount < kMaxHidden)
        G.hidden[G.hiddenCount++] = i;
    if (!on)
        for (int k = 0; k < G.hiddenCount; ++k)
            if (G.hidden[k] == i)
            {
                G.hidden[k] = G.hidden[--G.hiddenCount];
                break;
            }
    h->recSkipDraw((uint32_t)i, on);
}

static void onFrame(void)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    if (!G.blink || G.picked < 0 || !h->recSkipDraw)
        return;
    const int on = (int)((dbgWindowFrame12800() / 30u) & 1u);
    if (on != G.blinkOn)
    {
        G.blinkOn = on;
        h->recSkipDraw((uint32_t)G.picked, on || isHidden(G.picked));
    }
}

static void readFrames(void)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    G.frameCount = 0;
    if (!h->recFrame)
        return;
    for (int b = 0; b < kFrames; ++b)
    {
        if (!h->recFrame(b, &G.frames[b]))
            break;
        ++G.frameCount;
    }
    if (G.back >= G.frameCount)
        G.back = G.frameCount > 0 ? G.frameCount - 1 : 0;
    G.drawCount = h->recDraws ? h->recDraws(G.back, G.draws, kMaxDraws, &G.drawTotal) : 0;
}

static void drawRender(struct nk_context *c)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    const float row = c->style.font->height + 6;
    if (!h->recKeep || !h->recFrame)
    {
        nk_layout_row_dynamic(c, row, 1);
        nk_label(c, "This sho.exe has no frame recorder (port 12600).", NK_TEXT_LEFT);
        return;
    }
    if (!G.kept)
    {
        h->recKeep();
        G.kept = 1;
        dbgLog12800("port 12806: frame recorder kept on for the debugger");
    }
    /* read again a few times a second, or when paused only when asked */
    const uint64_t now = dbgWindowFrame12800();
    if (G.follow && !dbgIsPaused12800() && now - G.lastRead >= 15u)
    {
        G.back = 1; /* the last finished frame */
        readFrames();
        G.lastRead = now;
    }
    else if (G.lastRead == 0)
    {
        readFrames();
        G.lastRead = now;
    }
    nk_layout_row_dynamic(c, row + 4, 4);
    nk_checkbox_label(c, "Follow the newest", &G.follow);
    if (nk_button_label(c, "Read again"))
        readFrames();
    if (nk_button_label(c, "Show all draws"))
    {
        if (h->recSkipNone)
            h->recSkipNone();
        G.hiddenCount = 0;
        G.blink = 0;
    }
    nk_labelf(c, NK_TEXT_LEFT, "%d hidden", G.hiddenCount);
    /* the timeline */
    nk_layout_row_dynamic(c, row * 4, 1);
    struct nk_rect area;
    const enum nk_widget_layout_states st = nk_widget(&area, c);
    if (st != NK_WIDGET_INVALID)
    {
        struct nk_command_buffer *cv = nk_window_get_canvas(c);
        nk_fill_rect(cv, area, 0, nk_rgba(0, 0, 0, 160));
        const float bw = area.w / (float)kFrames;
        for (int b = 0; b < G.frameCount; ++b)
        {
            const float ms = (float)G.frames[b].ms;
            float hgt = ms / 50.0f * area.h;
            if (hgt > area.h)
                hgt = area.h;
            const float x = area.x + area.w - (float)(b + 1) * bw;
            const struct nk_color col = b == G.back ? nk_rgb(255, 255, 255) : ms > 33.4f ? nk_rgb(220, 40, 40) : nk_rgb(120, 160, 120);
            nk_fill_rect(cv, nk_rect(x, area.y + area.h - hgt, bw > 1.5f ? bw - 0.5f : bw, hgt), 0, col);
        }
        const float y33 = area.y + area.h - 33.4f / 50.0f * area.h;
        nk_stroke_line(cv, area.x, y33, area.x + area.w, y33, 1.0f, nk_rgba(255, 255, 255, 80));
        if (nk_input_is_mouse_click_in_rect(&c->input, NK_BUTTON_LEFT, area))
        {
            const int b = (int)((area.x + area.w - c->input.mouse.pos.x) / bw);
            if (b >= 0 && b < G.frameCount)
            {
                G.back = b;
                G.follow = 0;
                G.drawCount = h->recDraws ? h->recDraws(G.back, G.draws, kMaxDraws, &G.drawTotal) : 0;
            }
        }
    }
    if (G.frameCount <= 0)
    {
        nk_layout_row_dynamic(c, row, 1);
        nk_label(c, "No frames kept yet (they come in once the game draws).", NK_TEXT_LEFT);
        return;
    }
    const Ps2xDbgFrame *f = &G.frames[G.back];
    nk_layout_row_dynamic(c, row, 1);
    nk_labelf(c, NK_TEXT_LEFT, "Frame %llu (%d ago) in %s: %.2f ms, %u draws, %u triangles, %u clears, %u copies", (unsigned long long)f->index, G.back,
              f->room[0] ? f->room : "?", f->ms, f->draws, f->tris, f->clears, f->blits);
    nk_labelf(c, NK_TEXT_LEFT, "  textures: %u new, %u uploads (%llu KB); programs built %u (%.2f ms); disc reads %u (%llu KB)", f->texNew, f->texUploads,
              (unsigned long long)(f->texBytes / 1024u), f->progs, f->progMs, f->reads, (unsigned long long)(f->readBytes / 1024u));
    /* the picked draw */
    if (G.picked >= 0)
    {
        nk_layout_row_dynamic(c, row + 4, 4);
        nk_labelf(c, NK_TEXT_LEFT, "Draw %d", G.picked);
        int hid = isHidden(G.picked);
        if (nk_checkbox_label(c, "Hide", &hid))
            setHidden(G.picked, hid);
        const int wasBlink = G.blink;
        nk_checkbox_label(c, "Blink", &G.blink);
        if (wasBlink && !G.blink && h->recSkipDraw)
            h->recSkipDraw((uint32_t)G.picked, isHidden(G.picked));
        if (nk_button_label(c, "Unpick"))
        {
            if (G.blink && h->recSkipDraw)
                h->recSkipDraw((uint32_t)G.picked, isHidden(G.picked));
            G.blink = 0;
            G.picked = -1;
        }
    }
    nk_layout_row_dynamic(c, row, 1);
    nk_labelf(c, NK_TEXT_LEFT, "%d of %u draws listed:", G.drawCount, G.drawTotal);
    for (int i = 0; i < G.drawCount; ++i)
    {
        const Ps2xDbgDraw *d = &G.draws[i];
        char text[200];
        snprintf(text, sizeof text, "%4d  target %u  prog %08X  tex %08X %ux%u  mode %u x%u  blend %u%s%s cull %u%s", i, d->target, d->prog, d->tex0, d->w0,
                 d->h0, d->mode, d->count, d->blend, d->depthTest ? " ztest" : "", d->depthWrite ? " zwrite" : "", d->cull,
                 d->skipped ? "  HIDDEN" : "");
        if (nk_select_label(c, text, NK_TEXT_LEFT, G.picked == i))
        {
            if (G.picked != i && G.blink && G.picked >= 0 && h->recSkipDraw)
                h->recSkipDraw((uint32_t)G.picked, isHidden(G.picked));
            G.picked = i;
        }
    }
}

static const DbgPanel12800 kRender = {"Renderer", drawRender, onFrame, NULL, NULL, NULL};

void dbgInstallRender12806(void) { dbgRegister12800(&kRender); }
