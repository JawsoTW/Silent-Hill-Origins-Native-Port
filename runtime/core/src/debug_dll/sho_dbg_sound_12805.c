/* port 12805: THE DEBUGGER'S SOUND TAB (the in-game debugger, port 12800). Which sounds the game asks for, from its
 * own call: Audio::CAudioRelay::GetCueHandle_10F398(relay, name) finds a sound cue by name for every sound it plays
 * (ports 4852 / 12600 watch the same call). The tab lists each cue name asked for this run: how often, when last
 * (frames ago), and who asked (the function), newest first, with a filter; and, while the frame recorder (port 12600)
 * keeps frames for the debugger, the files the game opened and its big disc reads. "Mute the game" silences the
 * game's sound (the same silence as a pause, port 12800: the mixer gives silence; movie sound still plays). Plain C. */
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sho_dbg_12800.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
    kGetCue = 0x10F398u,
    kMaxCues = 1024,
    kEvents = 256
};

typedef struct
{
    char name[64];
    uint32_t count, site;
    uint64_t last; /* window frame */
} Cue12805;

static struct
{
    Cue12805 cue[kMaxCues];
    int count;
    uint32_t total, lost;
    /* window side */
    char filter[48];
    int mute, files, wasMuted;
} N;

static void onCall(uint32_t target, uint32_t source, const uint32_t args[8], float f12)
{
    (void)f12;
    if (target != kGetCue || !dbgPtrOk12800(args[1]))
        return;
    char name[64];
    if (!dbgRead12800(args[1], name, sizeof name - 1))
        return;
    name[sizeof name - 1] = 0;
    if (!name[0])
        return;
    const uint64_t now = dbgWindowFrame12800();
    dbgLock12800();
    ++N.total;
    int i = 0;
    for (; i < N.count; ++i)
        if (strcmp(N.cue[i].name, name) == 0)
            break;
    if (i == N.count)
    {
        if (N.count < kMaxCues)
        {
            memset(&N.cue[i], 0, sizeof N.cue[i]);
            snprintf(N.cue[i].name, sizeof N.cue[i].name, "%s", name);
            ++N.count;
        }
        else
        {
            ++N.lost;
            dbgUnlock12800();
            return;
        }
    }
    ++N.cue[i].count;
    N.cue[i].last = now;
    N.cue[i].site = source;
    dbgUnlock12800();
}

static void onStart(void) { dbgWantCall12800(kGetCue, 1); }

static void onFrame(void)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    if (!h->soundHold)
        return;
    if (N.mute)
        h->soundHold(1);
    else if (N.wasMuted)
        dbgPause12800(dbgIsPaused12800()); /* back to what the pause wants (its "Sound while paused" too) */
    N.wasMuted = N.mute;
}

static int byLast(const void *a, const void *b)
{
    const Cue12805 *x = (const Cue12805 *)a, *y = (const Cue12805 *)b;
    return x->last < y->last ? 1 : x->last > y->last ? -1 : 0;
}

static int has(const char *hay, const char *needle)
{
    if (!needle[0])
        return 1;
    for (; *hay; ++hay)
    {
        const char *h = hay, *n = needle;
        while (*h && *n && ((*h | 0x20) == (*n | 0x20)))
            ++h, ++n;
        if (!*n)
            return 1;
    }
    return 0;
}

static void drawSound(struct nk_context *c)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    const float row = c->style.font->height + 6;
    nk_layout_row_template_begin(c, row + 4);
    nk_layout_row_template_push_static(c, row * 3);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_push_static(c, row * 7);
    nk_layout_row_template_push_static(c, row * 9);
    nk_layout_row_template_end(c);
    nk_label(c, "Find", NK_TEXT_LEFT);
    nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, N.filter, sizeof N.filter, nk_filter_default);
    nk_checkbox_label(c, "Mute the game", &N.mute);
    if (nk_checkbox_label(c, "Files and disc reads", &N.files) && N.files && h->recKeep)
        h->recKeep();
    static Cue12805 copy[kMaxCues];
    dbgLock12800();
    const int n = N.count;
    memcpy(copy, N.cue, sizeof copy[0] * (size_t)n);
    const uint32_t total = N.total, lost = N.lost;
    dbgUnlock12800();
    qsort(copy, (size_t)n, sizeof copy[0], byLast);
    const uint64_t now = dbgWindowFrame12800();
    nk_layout_row_dynamic(c, row, 1);
    nk_labelf(c, NK_TEXT_LEFT, "%d sound cues asked for, %u times this run%s", n, total, lost ? " (list full: some not listed)" : "");
    if (N.files && h->recEvents)
    {
        static Ps2xDbgEvent ev[kEvents];
        const int ne = h->recEvents(ev, kEvents);
        int shown = 0;
        nk_label(c, "Newest files opened / big disc reads (frame recorder):", NK_TEXT_LEFT);
        for (int i = 0; i < ne && shown < 12; ++i)
        {
            if (ev[i].kind == 1 && has(ev[i].text, N.filter))
                nk_labelf(c, NK_TEXT_LEFT, "  frame %llu  open %s", (unsigned long long)ev[i].frame, ev[i].text);
            else if (ev[i].kind == 3)
                nk_labelf(c, NK_TEXT_LEFT, "  frame %llu  disc read %llu bytes at %llu", (unsigned long long)ev[i].frame, (unsigned long long)ev[i].b,
                          (unsigned long long)ev[i].a);
            else
                continue;
            ++shown;
        }
        if (!ne)
            nk_label(c, "  (nothing kept yet)", NK_TEXT_LEFT);
    }
    nk_layout_row_template_begin(c, row);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_push_static(c, row * 4);
    nk_layout_row_template_push_static(c, row * 6);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_end(c);
    nk_label(c, "Cue", NK_TEXT_LEFT);
    nk_label(c, "Times", NK_TEXT_RIGHT);
    nk_label(c, "Frames ago", NK_TEXT_RIGHT);
    nk_label(c, "Asked by", NK_TEXT_LEFT);
    for (int i = 0; i < n; ++i)
    {
        if (!has(copy[i].name, N.filter))
            continue;
        char site[96];
        dbgName12800(copy[i].site, site, sizeof site);
        const int recent = now - copy[i].last < 30u;
        const struct nk_color col = recent ? nk_rgb(255, 220, 120) : nk_rgb(200, 200, 200);
        nk_label_colored(c, copy[i].name, NK_TEXT_LEFT, col);
        nk_labelf_colored(c, NK_TEXT_RIGHT, col, "%u", copy[i].count);
        nk_labelf_colored(c, NK_TEXT_RIGHT, col, "%llu", (unsigned long long)(now - copy[i].last));
        nk_label_colored(c, site[0] ? site : "?", NK_TEXT_LEFT, col);
    }
}

static const DbgPanel12800 kSound = {"Sound", drawSound, onFrame, NULL, onCall, onStart};

void dbgInstallSound12805(void) { dbgRegister12800(&kSound); }
