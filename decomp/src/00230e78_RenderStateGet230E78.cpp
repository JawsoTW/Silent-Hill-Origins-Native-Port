// 0x230E78 RenderStateGet230E78(state, out) (RenderWare's PS2 render state get, the partner of 0x230338): writes the
// state's value to *out from the same GS register copies (states 1-30 by the jump table at 0x6AA900; 13, 17-19 and
// 21-28 return 0). 1 the current raster (0x6B4138, -1 = none -> 0), 2 texture address (1 when CLAMP's U and V bits
// are both clear, else 0, as the game compares them), 3 / 4 U / V (3 clamp, 1 wrap), 5 (1 while flag 0x100 is
// clear), 6 Z test, 7 shade mode (2 Gouraud, 1 flat), 8 (bit 0 of 0x6B34C4 inverted), 9 texture filter (1-6, others
// return 0), 10 / 11 blend destination / source (1, 2, 5-8; 0 returned when ALPHA_1 no longer matches the table),
// 12 0x6B413C, 14 flag 0x20, 15 fog colour (R and B swapped back, alpha 0xFF), 16 which of the fade packets is
// current (1-3, else 0), 20 0x6B4140, 29 alpha test function (8 = off), 30 alpha reference (AREF / 0.502, through the
// soft-float 0x1F6B40). Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstdlib>
#include <cstring>

PS2X_DECOMP(0x230E78, RenderStateGet230E78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ret(ctx, v0);
    };
    const uint32_t gp = reg(ctx, 28);
    auto get = [&](uint32_t a) { return ld<uint64_t>(rdram, a); };
    const uint64_t flags = get(gp - 0x7B60u);
    const uint32_t state = reg(ctx, 4), out = reg(ctx, 5);
    auto answer = [&](uint32_t v) { g.st32(out, v); finish(1); };
    // which blend table entry ALPHA_1 still matches, for the index the game holds (dst for 10, src for 11)
    auto blend = [&](bool source)
    {
        static const uint32_t kValue[6] = {1, 2, 5, 6, 7, 8};
        const uint64_t a = get(gp - 0x7B70u);
        if (static_cast<int64_t>(a) < 0)
            return finish(0);
        const int32_t src = static_cast<int32_t>(g.ld32(gp - 0x7B54u)), dst = static_cast<int32_t>(g.ld32(gp - 0x7B58u));
        const uint64_t entry = sext(g.ld32(static_cast<uint32_t>(dst) * 4u + static_cast<uint32_t>(src) * 0x18u + 0x5C0CE8u));
        if (a != (dst == 1 && src == 1 ? (entry | 0x8000000000ull) : entry))
            return finish(0);
        const uint64_t index = sext(static_cast<uint32_t>(source ? src : dst));
        if (index >= 6u)
            return finish(0);
        answer(kValue[index]);
    };

    switch (state)
    {
    case 1:
    {
        const uint32_t raster = g.ld32(0x6B4138u);
        return answer(raster == 0xFFFFFFFFu ? 0u : raster);
    }
    case 2:
    {
        const uint64_t c = get(gp - 0x7B80u);
        if ((c & 3u) != (c & 0xCu))
            return answer(0);
        return answer((c & 3u) != 0 ? 3u : 1u);
    }
    case 3:
        return answer((get(gp - 0x7B80u) & 3u) != 0 ? 3u : 1u);
    case 4:
        return answer((get(gp - 0x7B80u) & 0xCu) != 0 ? 3u : 1u);
    case 5:
        return answer((flags & 0x100u) == 0 ? 1u : 0u);
    case 6:
        return answer(((get(gp - 0x7BA0u) & 0x60000u) ^ 0x40000u) == 0 ? 1u : 0u);
    case 7:
        return answer((flags & 8u) ? 2u : 1u);
    case 8:
        return answer((g.ld32(0x6B34C4u) ^ 1u) & 1u);
    case 9:
        switch (get(gp - 0x7B78u) & 0x1E0u)
        {
        case 0: return answer(1);
        case 0x60: return answer(2);
        case 0x80: return answer(3);
        case 0x120: return answer(4);
        case 0xC0: return answer(5);
        case 0x160: return answer(6);
        default: return finish(0);
        }
    case 10:
        return blend(false);
    case 11:
        return blend(true);
    case 12:
        return answer(g.ld32(0x6B413Cu));
    case 14:
        return answer(static_cast<uint32_t>((flags >> 5) & 1u));
    case 15:
    {
        const uint64_t c = get(gp - 0x7B88u);
        return answer(static_cast<uint32_t>(((c & 0xFFu) << 16) | (c & 0xFF00u) | ((c >> 16) & 0xFFu) | 0xFF000000u));
    }
    case 16:
    {
        const uint32_t packet = g.ld32(0x6B4168u);
        return answer(packet == 0x703CD0u ? 1u : packet == 0x703DB0u ? 2u : packet == 0x703E90u ? 3u : 0u);
    }
    case 20:
        return answer(g.ld32(0x6B4140u));
    case 29:
    {
        const uint64_t t = get(gp - 0x7BA0u);
        if ((t & 1u) == 0)
            return answer(8); // alpha test off: always
        const uint32_t k = static_cast<uint32_t>(t & 0x300Eu);
        static const uint32_t kFunction[7] = {1, 8, 2, 4, 3, 7, 5};
        return answer(k < 0xEu ? kFunction[k >> 1] : 0u);
    }
    case 30:
    {
        setReg64(ctx, 4, (get(gp - 0x7BA0u) & 0xFF0u) >> 4);
        // port 5537 (12-03, the search's culprit for the freeze and the 2 GB leak after OK): the game calls the
        // soft-float 0x1F6B40 (int64 -> float) here. AREF is 0-255, so its answer is exactly (float)AREF; the
        // hand-written call into it stopped before each of its 6 helper calls (port 5504) and let other threads
        // and the vblank interrupt run in the middle of the shadow drawing (DrawShadow 0x166278 asks for state 30
        // each shadow, each frame), where the recompiled game never gives way. Now worked out here, same value,
        // no stops. PS2X_5537_OFF=1: the call as before.
        static const bool s_off5537 = []
        {
            const char *e = std::getenv("PS2X_5537_OFF");
            return e && e[0] == '1';
        }();
        if (s_off5537)
            call(rdram, ctx, runtime, 0x1F6B40u);
        else
            ctx->f[0] = static_cast<float>(static_cast<int64_t>(reg64(ctx, 4)));
        ctx->f[1] = fbits(0x3FFF0007u);
        ctx->f[0] = mul_s(ctx->f[0], ctx->f[1]);
        const int32_t ref = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &ref, 4);
        g.st32(out, static_cast<uint32_t>(ref));
        return finish(1);
    }
    default:
        return finish(0);
    }
}
