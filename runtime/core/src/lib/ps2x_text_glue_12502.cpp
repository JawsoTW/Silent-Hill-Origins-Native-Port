// port 12502: SUBTITLE SIZE, SUBTITLE BACKGROUND, COLOUR HELP (the settings: native/ps2x_text_12502.c, plain C).
// What it does to the game's own text calls, from PS2Runtime::dispatchGuestBranch (ps2xText12502OnCall):
//  - every text draw starts at one of the game's four text calls (0x2173B0 ApplyWithTag, 0x217510, 0x217190,
//    0x2172B0, the only callers of FontDrawTextBox 0x2157B8, the only caller of FontDrawLine 0x215088). The cutscene
//    subtitle is the one 0x2173B0 call with the box 0x338A98 (HandleMessage_186000; no other code uses that box).
//    SUBTITLE SIZE: that call's size (f12) is made bigger and its box with it (a copy at guest 0xFFF00, which nothing
//    else uses: Level Select's scratch ends at 0xFFE00), so the game breaks and fits the lines itself.
//  - SUBTITLE BACKGROUND: each subtitle line (one FontDrawLine) is first run with its 2D calls held back, to learn
//    where its letters land; a see-through black box is drawn there with the game's own 2D call (Im2DRenderPrimitive,
//    RwEngine +0x20) and the line is then drawn as usual on top. The game's registers are put back after both.
//  - COLOUR HELP: the letters' colours (each glyph's 2D vertices) are changed as they are drawn, before the 2D is
//    recorded (2134) or drawn, so every renderer shows the same.
// PS2X_12502_OFF=1: none of it (ps2xText12502Available).
#include "ps2_runtime.h"
#include "runtime/ee_scheduler.h"
#include "runtime/ps2_memory.h"
#include "native/ps2x_text_12502.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>

namespace
{
constexpr uint32_t kApplyWithTag = 0x2173B0u, kSubtitleBox = 0x338A98u, kFontDrawLine = 0x215088u;
constexpr uint32_t kEngine = 0x730FD8u; // RwEngine's hooks: +0x10 SetRenderState, +0x14 GetRenderState, +0x20 Im2DRenderPrimitive
constexpr uint32_t kBigBox = 0xFFF00u;  // the bigger subtitle box (16 bytes)
constexpr uint32_t kBack = 0x00000008u; // a return address no function has (as ps2x_save_list.cpp's call)

thread_local bool t_subtitle = false; // the text being drawn is the cutscene subtitle
thread_local bool t_measure = false;  // a subtitle line run only to learn where its letters land
thread_local bool t_colour = false;   // inside FontDrawLine with COLOUR HELP on
thread_local bool t_haveBox = false;
thread_local float t_box[4];      // x0 y0 x1 y1 of the measured line's letters
thread_local float t_alpha = 0.0f; // their alpha
thread_local uint8_t t_vertex[0x40]; // one of their vertices (z, 1 / near as the game gave them)

uint32_t reg(const R5900Context *ctx, int n)
{
    uint32_t v;
    std::memcpy(&v, &ctx->r[n], 4);
    return v;
}
void setReg(R5900Context *ctx, int n, uint32_t v)
{
    const int64_t v64 = static_cast<int32_t>(v);
    std::memcpy(&ctx->r[n], &v64, 8);
}
uint32_t ld32(uint8_t *rdram, uint32_t a)
{
    const uint8_t *p = getMemPtr(rdram, a);
    uint32_t v = 0;
    if (p)
        std::memcpy(&v, p, 4);
    return v;
}
float ldf(uint8_t *rdram, uint32_t a)
{
    const uint32_t b = ld32(rdram, a);
    float f;
    std::memcpy(&f, &b, 4);
    return f;
}
void stf(uint8_t *rdram, uint32_t a, float f)
{
    if (uint8_t *p = getMemPtr(rdram, a))
        std::memcpy(p, &f, 4);
}

// a game function called as a jal would (args a0.., v0 back; s0-s7 gp sp fp ra as they were), waiting in place
// when the callee waits (as ps2x_save_list.cpp's call)
uint32_t call(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, uint32_t fn, std::initializer_list<uint32_t> args)
{
    static const int kKept[12] = {16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31};
    std::remove_reference_t<decltype(ctx->r[0])> saved[12];
    for (int i = 0; i < 12; ++i)
        std::memcpy(&saved[i], &ctx->r[kKept[i]], sizeof saved[i]);
    int n = 4;
    for (uint32_t a : args)
        if (n <= 11)
            setReg(ctx, n++, a);
    setReg(ctx, 31, kBack);
    const uint32_t from = ctx->pc;
    EeScheduler *ee = &rt->eeScheduler();
    const int threadId = ee->currentThreadId();
    const GuestThread *self = ee->currentThread();
    const size_t depth = self ? self->invocations.size() : 0u;
    bool first = true;
    for (;;)
    {
        try
        {
            if (first)
            {
                first = false;
                if (rt->dispatchGuestBranch(rdram, ctx, fn, from, kBack, PS2Runtime::GuestBranchKind::DirectCall, "text 12502"))
                    break;
            }
            while (ctx->pc != kBack && ctx->pc != 0u && rt->hasFunction(ctx->pc))
                rt->lookupFunction(ctx->pc)(rdram, ctx, rt);
            break;
        }
        catch (const EeDispatcherTransfer &)
        {
            if (!self)
                throw;
            ee->waitInPlace(threadId, depth);
        }
    }
    const uint32_t v0 = reg(ctx, 2);
    for (int i = 0; i < 12; ++i)
        std::memcpy(&ctx->r[kKept[i]], &saved[i], sizeof saved[i]);
    ctx->pc = from;
    return v0;
}

// the called function itself, run here to its return (ra as the call set it)
void runHere(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, uint32_t fn)
{
    const uint32_t back = reg(ctx, 31);
    ctx->pc = fn;
    rt->lookupFunction(fn)(rdram, ctx, rt);
    while (ctx->pc != back && ctx->pc != 0u && rt->hasFunction(ctx->pc))
        rt->lookupFunction(ctx->pc)(rdram, ctx, rt);
}

struct Flag
{
    bool &f;
    const bool old;
    Flag(bool &flag, bool v) : f(flag), old(flag) { f = v; }
    ~Flag() { f = old; }
};

// the measured line's box, drawn with the game's 2D call (its render states put back after)
void drawBox(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, float size)
{
    const float alpha = ps2xText12502BackAlpha(t_alpha);
    if (alpha <= 0.5f)
        return;
    const float padX = size * 0.30f, padY = size * 0.18f;
    const float x0 = t_box[0] - padX, y0 = t_box[1] - padY, x1 = t_box[2] + padX, y1 = t_box[3] + padY;
    const uint32_t sp = (reg(ctx, 29) - 0x180u) & ~15u;
    setReg(ctx, 29, sp);
    const uint32_t verts = sp + 0x40u, kept = sp + 0x10u;
    const float xy[4][2] = {{x0, y0}, {x0, y1}, {x1, y0}, {x1, y1}}; // a strip, as the game's own letters
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t v = verts + k * 0x40u;
        if (uint8_t *p = getMemPtr(rdram, v))
            std::memcpy(p, t_vertex, 0x40);
        stf(rdram, v, xy[k][0]);
        stf(rdram, v + 4u, xy[k][1]);
        stf(rdram, v + 0x10u, 0.0f);
        stf(rdram, v + 0x14u, 0.0f);
        stf(rdram, v + 0x20u, 0.0f);
        stf(rdram, v + 0x24u, 0.0f);
        stf(rdram, v + 0x28u, 0.0f);
        stf(rdram, v + 0x2Cu, alpha);
    }
    const uint32_t setState = ld32(rdram, kEngine + 0x10u), getState = ld32(rdram, kEngine + 0x14u);
    const uint32_t prim = ld32(rdram, kEngine + 0x20u);
    if (!setState || !getState || !prim)
        return;
    const uint32_t states[4] = {1u, 0xAu, 0xBu, 0xCu}; // raster, source / dest blend, vertex alpha
    for (uint32_t k = 0; k < 4; ++k)
        call(rdram, ctx, rt, getState, {states[k], kept + 4u * k});
    call(rdram, ctx, rt, setState, {1u, 0u});   // no texture
    call(rdram, ctx, rt, setState, {0xCu, 1u}); // vertex alpha
    call(rdram, ctx, rt, setState, {0xAu, 5u}); // src alpha
    call(rdram, ctx, rt, setState, {0xBu, 6u}); // 1 - src alpha
    call(rdram, ctx, rt, prim, {4u, verts, 4u});
    for (uint32_t k = 0; k < 4; ++k)
        call(rdram, ctx, rt, setState, {states[k], ld32(rdram, kept + 4u * k)});
}
} // namespace

bool ps2xText12502OnCall(PS2Runtime *rt, uint8_t *rdram, R5900Context *ctx, uint32_t targetPc)
{
    if (!ps2xText12502Available())
        return false;
    if (targetPc == kApplyWithTag || targetPc == 0x217510u || targetPc == 0x217190u || targetPc == 0x2172B0u)
    {
        t_subtitle = targetPc == kApplyWithTag && reg(ctx, 6) == kSubtitleBox;
        const float scale = ps2xText12502Scale();
        if (t_subtitle && scale > 1.0f)
        {
            float in[4], out[4];
            for (uint32_t k = 0; k < 4; ++k)
                in[k] = ldf(rdram, kSubtitleBox + 4u * k);
            ps2xText12502BigBox(in, scale, out);
            for (uint32_t k = 0; k < 4; ++k)
                stf(rdram, kBigBox + 4u * k, out[k]);
            setReg(ctx, 6, kBigBox);
            ctx->f[12] *= scale;
            static bool s_said = false;
            if (!s_said)
            {
                s_said = true;
                std::fprintf(stderr, "[text] port 12502: subtitles at %d%% (box %.0f %.0f %.0f %.0f -> %.0f %.0f %.0f %.0f)\n",
                             static_cast<int>(scale * 100.0f + 0.5f), in[0], in[1], in[2], in[3], out[0], out[1], out[2], out[3]);
            }
        }
        return false;
    }
    if (targetPc == kFontDrawLine)
    {
        const bool back = t_subtitle && !t_measure && ps2xText12502Level(kText12502Back) != 0;
        const bool colour = ps2xText12502Level(kText12502Colour) != 0;
        if (t_measure || (!back && !colour))
            return false;
        if (back)
        {
            const R5900Context keep = *ctx; // the call as the game made it
            {
                const Flag m(t_measure, true);
                t_haveBox = false;
                runHere(rdram, ctx, rt, kFontDrawLine);
            }
            *ctx = keep;
            if (t_haveBox)
            {
                drawBox(rdram, ctx, rt, keep.f[13]);
                *ctx = keep;
            }
        }
        {
            const Flag c(t_colour, colour);
            runHere(rdram, ctx, rt, kFontDrawLine);
        }
        return true;
    }
    if ((t_measure || t_colour) && targetPc == ld32(rdram, kEngine + 0x20u))
    {
        const uint32_t verts = reg(ctx, 5), count = reg(ctx, 6);
        if (t_measure) // held back: only where the letters land
        {
            for (uint32_t k = 0; k < count && k < 64u; ++k)
            {
                const uint32_t v = verts + k * 0x40u;
                const float x = ldf(rdram, v), y = ldf(rdram, v + 4u);
                if (!t_haveBox)
                {
                    t_haveBox = true;
                    t_box[0] = t_box[2] = x;
                    t_box[1] = t_box[3] = y;
                    t_alpha = ldf(rdram, v + 0x2Cu);
                    if (const uint8_t *p = getMemPtr(rdram, v))
                        std::memcpy(t_vertex, p, 0x40);
                }
                t_box[0] = x < t_box[0] ? x : t_box[0];
                t_box[1] = y < t_box[1] ? y : t_box[1];
                t_box[2] = x > t_box[2] ? x : t_box[2];
                t_box[3] = y > t_box[3] ? y : t_box[3];
            }
            setReturnU32(ctx, 1u);
            ctx->pc = reg(ctx, 31);
            return true;
        }
        for (uint32_t k = 0; k < count && k < 64u; ++k) // COLOUR HELP: the letters' colours as drawn
        {
            const uint32_t v = verts + k * 0x40u;
            float rgb[3] = {ldf(rdram, v + 0x20u), ldf(rdram, v + 0x24u), ldf(rdram, v + 0x28u)};
            ps2xText12502Recolour(rgb);
            stf(rdram, v + 0x20u, rgb[0]);
            stf(rdram, v + 0x24u, rgb[1]);
            stf(rdram, v + 0x28u, rgb[2]);
        }
        return false;
    }
    return false;
}
