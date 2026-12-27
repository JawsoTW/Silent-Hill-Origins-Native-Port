/* port 12804: THE DEBUGGER'S ANIMATIONS TAB (the in-game debugger, port 12800). What is moving now and where it is in
 * its animation, from the game's own calls (game map):
 *  - every animation player (RenderWare's RtAnimInterpolator): AnimInterpolatorSetCurrentAnim_275570(interp, anim)
 *    starts an animation (interp[0] = anim, its time +4 = 0), AnimInterpolatorAddTime_275930(interp, delta f12)
 *    plays it on (the animation's length is anim +0xC; past it the time wraps). The tab lists the players that played
 *    in the last second: animation, time / length, the step per frame, and who called (the function).
 *  - effects and animated props: StepEffect_1077C8(effect, motion): time +0x28, rate +0x24, its motion's length
 *    ((+0x1C)->+0x20->+0 ->+0xC); it ends at the length (SetTime_1074A0).
 *  - in-engine cutscene cameras: StepCamera_183A90(cam): state +0x9C (1 starting, 2 playing, 3 ending), its clump
 *    +0xA0 whose animation player is +0x20.
 * A picked line's time can be set (best while paused) or frozen (the Watch tab freezes it). Plain C. */
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sho_dbg_12800.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
    kSetAnim = 0x275570u,
    kAddTime = 0x275930u,
    kStepEffect = 0x1077C8u,
    kStepCamera = 0x183A90u,
    kMax = 512,
    kKindAnim = 0,
    kKindEffect = 1,
    kKindCamera = 2
};

typedef struct
{
    uint32_t obj;  /* interpolator, effect or camera */
    uint32_t anim; /* the animation (players), last seen */
    uint32_t site; /* who called */
    float lastDelta;
    uint64_t seen; /* window frame */
    uint32_t starts, steps;
    int kind;
} Mover12804;

static struct
{
    Mover12804 m[kMax];
    int count;
    uint32_t lost;
    /* window side */
    int showAnim, showEffect, showCamera;
    uint32_t picked;
    int pickedKind;
    char edit[32];
} A = {.showAnim = 1, .showEffect = 1, .showCamera = 1};

static Mover12804 *find(uint32_t obj, int kind) /* under the lock */
{
    const uint64_t now = dbgWindowFrame12800();
    int oldest = -1;
    for (int i = 0; i < A.count; ++i)
    {
        if (A.m[i].obj == obj && A.m[i].kind == kind)
            return &A.m[i];
        if (oldest < 0 || A.m[i].seen < A.m[oldest].seen)
            oldest = i;
    }
    Mover12804 *m;
    if (A.count < kMax)
        m = &A.m[A.count++];
    else if (oldest >= 0 && now - A.m[oldest].seen > 120u)
        m = &A.m[oldest];
    else
    {
        ++A.lost;
        return NULL;
    }
    memset(m, 0, sizeof *m);
    m->obj = obj;
    m->kind = kind;
    return m;
}

static void onCall(uint32_t target, uint32_t source, const uint32_t args[8], float f12)
{
    const uint32_t obj = args[0];
    if (!dbgPtrOk12800(obj))
        return;
    const uint64_t now = dbgWindowFrame12800();
    dbgLock12800();
    Mover12804 *m = NULL;
    switch (target)
    {
    case kSetAnim:
        if ((m = find(obj, kKindAnim)) != NULL)
        {
            m->anim = args[1];
            ++m->starts;
        }
        break;
    case kAddTime:
        if ((m = find(obj, kKindAnim)) != NULL)
        {
            m->lastDelta = f12;
            ++m->steps;
        }
        break;
    case kStepEffect:
        if ((m = find(obj, kKindEffect)) != NULL)
            ++m->steps;
        break;
    case kStepCamera:
        if ((m = find(obj, kKindCamera)) != NULL)
            ++m->steps;
        break;
    default:
        break;
    }
    if (m)
    {
        m->seen = now;
        m->site = source;
    }
    dbgUnlock12800();
}

static void onStart(void)
{
    dbgWantCall12800(kSetAnim, 1);
    dbgWantCall12800(kAddTime, 1);
    dbgWantCall12800(kStepEffect, 1);
    dbgWantCall12800(kStepCamera, 1);
}

/* the time's place and the length for a line */
static uint32_t timeAddr(const Mover12804 *m)
{
    if (m->kind == kKindAnim)
        return m->obj + 4u;
    if (m->kind == kKindEffect)
        return m->obj + 0x28u;
    const uint32_t interp = dbgU32(dbgU32(m->obj + 0xA0u) + 0x20u);
    return dbgPtrOk12800(interp) ? interp + 4u : 0u;
}

static float lengthOf(const Mover12804 *m)
{
    if (m->kind == kKindAnim)
        return dbgF32(dbgU32(m->obj) + 0xCu);
    if (m->kind == kKindEffect)
        return dbgF32(dbgU32(dbgU32(dbgU32(m->obj + 0x1Cu) + 0x20u)) + 0xCu);
    const uint32_t interp = dbgU32(dbgU32(m->obj + 0xA0u) + 0x20u);
    return dbgPtrOk12800(interp) ? dbgF32(dbgU32(interp) + 0xCu) : 0.0f;
}

static void drawAnims(struct nk_context *c)
{
    const float row = c->style.font->height + 6;
    nk_layout_row_dynamic(c, row + 4, 3);
    nk_checkbox_label(c, "Animations", &A.showAnim);
    nk_checkbox_label(c, "Effects / props", &A.showEffect);
    nk_checkbox_label(c, "Cutscene cameras", &A.showCamera);
    /* a copy of the list (the game thread adds to it) */
    static Mover12804 copy[kMax];
    dbgLock12800();
    const int n = A.count;
    memcpy(copy, A.m, sizeof copy[0] * (size_t)n);
    const uint32_t lost = A.lost;
    dbgUnlock12800();
    const uint64_t now = dbgWindowFrame12800();
    const int paused = dbgIsPaused12800();
    /* the picked one */
    for (int i = 0; i < n; ++i)
    {
        const Mover12804 *m = &copy[i];
        if (m->obj != A.picked || m->kind != A.pickedKind)
            continue;
        const uint32_t t = timeAddr(m);
        nk_layout_row_dynamic(c, row, 1);
        nk_labelf(c, NK_TEXT_LEFT, "Picked %08X: time %.3f of %.3f", m->obj, t ? dbgF32(t) : 0.0f, lengthOf(m));
        nk_layout_row_template_begin(c, row + 4);
        nk_layout_row_template_push_static(c, row * 4);
        nk_layout_row_template_push_dynamic(c);
        nk_layout_row_template_push_static(c, row * 4);
        nk_layout_row_template_push_static(c, row * 7);
        nk_layout_row_template_end(c);
        nk_label(c, "Time", NK_TEXT_LEFT);
        nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, A.edit, sizeof A.edit, nk_filter_float);
        if (nk_button_label(c, "Set") && t && A.edit[0])
        {
            const float f = (float)atof(A.edit);
            dbgWrite12800(t, &f, 4);
            dbgLog12800("port 12804: %08X time set to %.3f", m->obj, f);
        }
        if (nk_button_label(c, "Watch the time") && t)
            dbgWatchAdd12803(t, 1, m->kind == kKindAnim ? "animation time" : m->kind == kKindEffect ? "effect time" : "cutscene camera time");
        if (m->kind == kKindEffect)
        {
            nk_layout_row_dynamic(c, row, 1);
            nk_labelf(c, NK_TEXT_LEFT, "  rate +0x24 = %.3f, model +0x20 = %08X, started +0x34 = %u", dbgF32(m->obj + 0x24u), dbgU32(m->obj + 0x20u),
                      dbgU32(m->obj + 0x34u));
        }
        if (m->kind == kKindCamera)
        {
            nk_layout_row_dynamic(c, row, 1);
            nk_labelf(c, NK_TEXT_LEFT, "  state +0x9C = %u (1 starting, 2 playing, 3 ending), clump +0xA0 = %08X", dbgU32(m->obj + 0x9Cu),
                      dbgU32(m->obj + 0xA0u));
        }
    }
    int shown = 0;
    nk_layout_row_dynamic(c, row, 1);
    for (int i = 0; i < n; ++i)
    {
        const Mover12804 *m = &copy[i];
        /* while paused every line stays; else only what played in the last second */
        if (!paused && now - m->seen > 60u)
            continue;
        if ((m->kind == kKindAnim && !A.showAnim) || (m->kind == kKindEffect && !A.showEffect) || (m->kind == kKindCamera && !A.showCamera))
            continue;
        const uint32_t t = timeAddr(m);
        char site[96];
        dbgName12800(m->site, site, sizeof site);
        char text[256];
        if (m->kind == kKindAnim)
            snprintf(text, sizeof text, "anim  %08X  animation %08X  %.2f / %.2f s  step %.4f  (%s)", m->obj, dbgU32(m->obj), t ? dbgF32(t) : 0.0f,
                     lengthOf(m), m->lastDelta, site[0] ? site : "?");
        else if (m->kind == kKindEffect)
            snprintf(text, sizeof text, "effect %08X  %.2f / %.2f  rate %.3f  (%s)", m->obj, t ? dbgF32(t) : 0.0f, lengthOf(m), dbgF32(m->obj + 0x24u),
                     site[0] ? site : "?");
        else
            snprintf(text, sizeof text, "cutscene camera %08X  state %u  %.2f / %.2f s", m->obj, dbgU32(m->obj + 0x9Cu), t ? dbgF32(t) : 0.0f, lengthOf(m));
        if (nk_select_label(c, text, NK_TEXT_LEFT, A.picked == m->obj && A.pickedKind == m->kind))
        {
            A.picked = m->obj;
            A.pickedKind = m->kind;
        }
        ++shown;
    }
    nk_labelf(c, NK_TEXT_LEFT, "%d playing%s; %u not listed (list full)", shown, paused ? " (paused: all seen this run)" : "", lost);
}

static const DbgPanel12800 kAnims = {"Animations", drawAnims, NULL, NULL, onCall, onStart};

void dbgInstallAnims12804(void) { dbgRegister12800(&kAnims); }
