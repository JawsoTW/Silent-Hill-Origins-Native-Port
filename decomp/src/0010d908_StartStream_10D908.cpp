// 0x10D908 StartStream_10D908(voice, name, fade, find): with no name the stream is stopped (+0x1358 = "",
// +0x13D8 = +0x1350 = 1, +0x13DC = 0). A name already playing (+0x12D0, func_317258 (0x317258)) does nothing. With
// find,
// the file name is built (func_313F10 (0x313F10) from "0x68A130" with the name's first letter and "0x68A138" with
// func_205D68 (0x205D68)(1)), lower-cased (func_3175B0 (0x3175B0)) and looked up (func_205E08 (0x205E08)); when it is
// missing, func_107A18 (0x107A18) reports it. Otherwise the name is copied to +0x1358 (func_3129C8 (0x3129C8)),
// +0x13DC =
// !find, +0x1350 = 1, +0x13D8 = 0. With fade the level +0x13E0 becomes 1 from 0, at most 1 otherwise; without it, 0.
// Returns 1 when started (the lookup's answer with find), else 0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10D908, StartStream_10D908, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = arg(ctx, 0), name = arg(ctx, 1), fade = arg(ctx, 2), find = arg(ctx, 3);
    const Frame frame(ctx, 0x100);
    const uint32_t path = frame.at(0), letter = frame.at(0x80);
    auto setLevel = [&](uint32_t one) {
        if (fade == 0)
        {
            g.st32(voice + 0x13E0, 0);
            return;
        }
        ctx->f[1] = g.ldf(voice + 0x13E0);
        ctx->f[0] = 0.0f;
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[1], ctx->f[0])))
        {
            ctx->f[0] = 1.0f;
            g.stf(voice + 0x13E0, ctx->f[0]);
            return;
        }
        ctx->f[0] = 1.0f;
        g.stf(one, ctx->f[0]);
        ctx->f[0] = setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])) ? g.ldf(one) : g.ldf(voice + 0x13E0);
        g.stf(voice + 0x13E0, ctx->f[0]);
    };
    if (name == 0)
    {
        g.st8(voice + 0x1358, 0);
        g.st32(voice + 0x13DC, 0);
        g.st32(voice + 0x13D8, 0);
        g.st32(voice + 0x13D8, 1);
        g.st32(voice + 0x1350, 1);
        setLevel(frame.at(0x90));
        ret(ctx, 0);
        return;
    }
    if (static_cast<int8_t>(g.ld8(name)) == 0)
    {
        setReg(ctx, 4, voice + 0x12D0); // a0: set in the branch's delay slot
        ret(ctx, 0);
        return;
    }
    if (static_cast<int8_t>(g.ld8(voice + 0x12D0)) != 0 &&
        call(rdram, ctx, runtime, 0x317258u, {voice + 0x12D0, name}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t started = 1;
    if (find != 0)
    {
        const uint8_t sep = g.ld8(0x68A128u);
        g.st8(path, sep);
        call(rdram, ctx, runtime, 0x3124F4u, {path + 1, 0, 0x7F});
        g.st8(letter, sep);
        call(rdram, ctx, runtime, 0x3124F4u, {letter + 1, 0, 7});
        call(rdram, ctx, runtime, 0x313F10u,
             {letter, 0x68A130u, static_cast<uint32_t>(static_cast<int8_t>(g.ld8(name)))});
        const uint32_t disc = call(rdram, ctx, runtime, 0x205D68u, {1});
        call(rdram, ctx, runtime, 0x313F10u, {path, 0x68A138u, disc, letter, name});
        call(rdram, ctx, runtime, 0x3175B0u, {path});
        started = call(rdram, ctx, runtime, 0x205E08u, {path, path, 1, 1});
        if (started == 0)
        {
            call(rdram, ctx, runtime, 0x107A18u, {0x68A158u, path});
            ret(ctx, 0);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x3129C8u, {voice + 0x1358, name});
    g.st32(voice + 0x13DC, find ^ 1);
    g.st32(voice + 0x1350, 1);
    g.st32(voice + 0x13D8, 0);
    setLevel(frame.at(0x94));
    ret(ctx, started);
}
