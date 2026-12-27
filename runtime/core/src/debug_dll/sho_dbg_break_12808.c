/* port 12808: THE DEBUGGER'S BREAKPOINTS TAB (the in-game debugger, port 12800). Stops the game when one of its
 * functions is called (by its address; the tab shows the function's name from the game map), or only writes a line
 * per call. Stopped, the game's thread waits inside the call, before the function runs; the tab shows who called and
 * the arguments a0..a3, t0..t3 (as words, floats and names) and f12, and the other tabs still work (Watch, Travis,
 * Objects ...). Continue lets it run on (or "Step to the next call" stops at the next call of any breakpoint). A stop
 * lets go by itself after 30 s, so a held lock can't freeze the window for good. An "a0 =" value stops only calls with
 * that first argument (one object). "Call trail" lists the last 64 calls the game made (any function: slower while
 * on), newest first; click one to break on it. Plain C. */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 199309L /* nanosleep */
#endif
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sho_dbg_12800.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <time.h>
#endif

#ifdef __STDC_NO_ATOMICS__
#error "port 12808 needs C11 atomics"
#endif
#include <stdatomic.h>

enum
{
    kMaxBreaks = 32,
    kTrail = 64,
    kHoldMs = 30000
};

typedef struct
{
    uint32_t pc;
    int on, logOnly, useA0;
    uint32_t a0;
    uint32_t hits;
} Break12808;

static struct
{
    Break12808 b[kMaxBreaks];
    int count;
    /* the stop (the game thread fills it, then waits for go) */
    atomic_int stopped, go;
    uint32_t target, source, args[8];
    float f12;
    int stopIndex;
    /* window side */
    char addPc[24], addA0[24];
    int addLog;
    int trail, stepNext;
    char status[200];
} K;

static void sleepMs(int ms)
{
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    struct timespec t = {ms / 1000, (long)(ms % 1000) * 1000000L};
    nanosleep(&t, NULL);
#endif
}

static void onCall(uint32_t target, uint32_t source, const uint32_t args[8], float f12)
{
    int hit = -1, logOnly = 0;
    dbgLock12800();
    for (int i = 0; i < K.count; ++i)
    {
        Break12808 *b = &K.b[i];
        if (!b->on || b->pc != target || (b->useA0 && b->a0 != args[0]))
            continue;
        ++b->hits;
        hit = i;
        logOnly = b->logOnly && !K.stepNext;
        break;
    }
    dbgUnlock12800();
    if (hit < 0)
        return;
    char name[96], from[96];
    dbgName12800(target, name, sizeof name);
    dbgName12800(source, from, sizeof from);
    if (logOnly)
    {
        dbgLog12800("port 12808: call %08X %s from %08X %s: a0 %08X a1 %08X a2 %08X a3 %08X f12 %g", target, name, source, from, args[0], args[1], args[2],
                    args[3], (double)f12);
        return;
    }
    /* stop here */
    dbgLock12800();
    K.target = target;
    K.source = source;
    memcpy(K.args, args, sizeof K.args);
    K.f12 = f12;
    K.stopIndex = hit;
    K.stepNext = 0;
    dbgUnlock12800();
    atomic_store(&K.go, 0);
    atomic_store(&K.stopped, 1);
    dbgLog12800("port 12808: stopped at %08X %s (from %08X %s)", target, name, source, from);
    int waited = 0;
    while (!atomic_load(&K.go) && waited < kHoldMs && !dbgClosing12800())
    {
        sleepMs(5);
        waited += 5;
    }
    atomic_store(&K.stopped, 0);
    if (waited >= kHoldMs)
        dbgLog12800("port 12808: let go after 30 s at %08X %s", target, name);
}

static void addBreak(uint32_t pc, int logOnly, int useA0, uint32_t a0)
{
    dbgLock12800();
    int i = 0;
    for (; i < K.count; ++i)
        if (K.b[i].pc == pc && K.b[i].useA0 == useA0 && K.b[i].a0 == a0)
            break;
    if (i == K.count && K.count < kMaxBreaks)
    {
        memset(&K.b[i], 0, sizeof K.b[i]);
        K.b[i].pc = pc;
        ++K.count;
    }
    if (i < K.count)
    {
        K.b[i].on = 1;
        K.b[i].logOnly = logOnly;
        K.b[i].useA0 = useA0;
        K.b[i].a0 = a0;
    }
    dbgUnlock12800();
    dbgWantCall12800(pc, 1);
}

static void refreshWanted(uint32_t pc) /* a pc no breakpoint uses any more stops being asked for */
{
    int used = 0;
    dbgLock12800();
    for (int i = 0; i < K.count; ++i)
        if (K.b[i].pc == pc && K.b[i].on)
            used = 1;
    dbgUnlock12800();
    dbgWantCall12800(pc, used);
}

static void argLine(struct nk_context *c, const char *reg, uint32_t v)
{
    char name[96];
    dbgName12800(v, name, sizeof name);
    float f;
    memcpy(&f, &v, 4);
    nk_labelf(c, NK_TEXT_LEFT, "  %s = %08X  (%d, %g)%s%s", reg, v, (int32_t)v, (double)f, name[0] ? "  " : "", name);
}

static void drawBreaks(struct nk_context *c)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    const float row = c->style.font->height + 6;
    /* stopped? */
    if (atomic_load(&K.stopped))
    {
        static const char *kRegs[8] = {"a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3"};
        char name[96], from[96];
        dbgLock12800();
        const uint32_t target = K.target, source = K.source;
        uint32_t args[8];
        memcpy(args, K.args, sizeof args);
        const float f12 = K.f12;
        dbgUnlock12800();
        dbgName12800(target, name, sizeof name);
        dbgName12800(source, from, sizeof from);
        nk_layout_row_dynamic(c, row, 1);
        nk_labelf(c, NK_TEXT_LEFT, "STOPPED at %08X %s", target, name[0] ? name : "");
        nk_labelf(c, NK_TEXT_LEFT, "  called from %08X %s", source, from[0] ? from : "");
        for (int i = 0; i < 8; ++i)
            argLine(c, kRegs[i], args[i]);
        nk_labelf(c, NK_TEXT_LEFT, "  f12 = %g", (double)f12);
        nk_layout_row_dynamic(c, row * 1.6f, 3);
        if (nk_button_label(c, "Continue"))
        {
            if (dbgIsPaused12800())
                dbgPause12800(0); /* runs on, not into the pause at the next vsync */
            atomic_store(&K.go, 1);
        }
        if (nk_button_label(c, "Step to the next call"))
        {
            K.stepNext = 1;
            atomic_store(&K.go, 1);
        }
        if (nk_button_label(c, "Watch a0 + 0"))
            dbgWatchAdd12803(args[0], 0, "breakpoint a0");
    }
    /* add */
    nk_layout_row_template_begin(c, row + 4);
    nk_layout_row_template_push_static(c, row * 4);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_push_static(c, row * 2);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_push_static(c, row * 4);
    nk_layout_row_template_push_static(c, row * 3);
    nk_layout_row_template_end(c);
    nk_label(c, "Function", NK_TEXT_LEFT);
    nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, K.addPc, sizeof K.addPc, nk_filter_hex);
    nk_label(c, "a0 =", NK_TEXT_LEFT);
    nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, K.addA0, sizeof K.addA0, nk_filter_hex);
    nk_checkbox_label(c, "Log only", &K.addLog);
    if (nk_button_label(c, "Add") && K.addPc[0])
    {
        const uint32_t pc = (uint32_t)strtoul(K.addPc, NULL, 16);
        char name[96];
        dbgName12800(pc, name, sizeof name);
        if (pc < 0x100000u || pc >= 0x340000u || (pc & 3u))
            snprintf(K.status, sizeof K.status, "%08X is not a game function address (0x100000 - 0x340000)", pc);
        else
        {
            addBreak(pc, K.addLog, K.addA0[0] != 0, (uint32_t)strtoul(K.addA0, NULL, 16));
            snprintf(K.status, sizeof K.status, "Breakpoint on %08X %s%s", pc, name, name[0] ? "" : "(no name: the address should be a function's start)");
            K.addPc[0] = K.addA0[0] = 0;
        }
    }
    nk_layout_row_dynamic(c, row, 1);
    if (K.status[0])
        nk_label(c, K.status, NK_TEXT_LEFT);
    /* the list */
    int remove = -1;
    for (int i = 0; i < K.count; ++i)
    {
        Break12808 *b = &K.b[i];
        char name[96];
        dbgName12800(b->pc, name, sizeof name);
        nk_layout_row_template_begin(c, row + 4);
        nk_layout_row_template_push_static(c, row * 3);
        nk_layout_row_template_push_dynamic(c);
        nk_layout_row_template_push_static(c, row * 4);
        nk_layout_row_template_push_static(c, row * 4);
        nk_layout_row_template_end(c);
        const int was = b->on;
        nk_checkbox_label(c, "On", &b->on);
        if (was != b->on)
            refreshWanted(b->pc);
        char a0[24] = "";
        if (b->useA0)
            snprintf(a0, sizeof a0, " a0=%08X", b->a0);
        nk_labelf(c, NK_TEXT_LEFT, "%08X %s%s  %u calls", b->pc, name, a0, b->hits);
        nk_checkbox_label(c, "Log only", &b->logOnly);
        if (nk_button_label(c, "Remove"))
            remove = i;
    }
    if (remove >= 0)
    {
        const uint32_t pc = K.b[remove].pc;
        dbgLock12800();
        K.b[remove] = K.b[--K.count];
        dbgUnlock12800();
        refreshWanted(pc);
    }
    /* the call trail */
    nk_layout_row_dynamic(c, row + 4, 1);
    if (nk_checkbox_label(c, "Call trail (the last 64 calls; slower while on)", &K.trail) && h->setTrail)
        h->setTrail(K.trail);
    if (K.trail && h->getTrail)
    {
        uint32_t t[kTrail], s[kTrail];
        const int n = h->getTrail(t, s, kTrail);
        nk_layout_row_dynamic(c, row, 1);
        for (int i = 0; i < n; ++i)
        {
            char name[96], from[96], text[240];
            dbgName12800(t[i], name, sizeof name);
            dbgName12800(s[i], from, sizeof from);
            snprintf(text, sizeof text, "%08X %s  <-  %08X %s", t[i], name, s[i], from);
            if (nk_select_label(c, text, NK_TEXT_LEFT, 0))
                snprintf(K.addPc, sizeof K.addPc, "%X", t[i]);
        }
    }
}

static void onFrame(void) /* a stop opens the debugger on this tab (the window thread) */
{
    static int was;
    const int now = atomic_load(&K.stopped);
    if (now && !was)
        dbgShowTab12800("Breakpoints");
    was = now;
}

static const DbgPanel12800 kBreaks = {"Breakpoints", drawBreaks, onFrame, NULL, onCall, NULL};

void dbgInstallBreaks12808(void) { dbgRegister12800(&kBreaks); }
