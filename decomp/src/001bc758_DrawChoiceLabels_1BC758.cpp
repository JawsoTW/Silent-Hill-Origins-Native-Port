// 0x1BC758 DrawChoiceLabels_1BC758(menu): when the menu has a text window (+0x68) it draws its four choices.
// Choice i is placed at the position stored at 0x69D798 moved down by i * 15 (0x1B37C0 turns it into screen
// space, 0x1B22E8 says whether to keep x or move it 20 left) and is skipped while its state (+0x1C + i*4) is 6.
// State 4 draws +0x54 or +0x50 (by +0x64), state 3 draws +0x58 or +0x48 (by +0x60), any other state draws the
// string listed at +0x3C + state*4. The colour comes from 0x69D7A0.. (the highlighted choice +0x2C gets the
// first colour of each pair); a state 4 choice is drawn with alpha 0x40 when +0x4 is set. Text goes out
// through 0x2172B0 at size 12.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BC758, DrawChoiceLabels_1BC758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0xD0);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t slots[8] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x30u), reg64(ctx, 31));
        g.stf(f.at(0xC0u), ctx->f[20]);
    }
    if (g.ld32(menu + 0x68u) != 0)
    {
        const uint32_t pos = f.at(0), colour = f.at(0x10u), packed = f.at(0x20u);
        for (uint32_t i = 0; i < 4; ++i)
        {
            const float step = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(i)), 15.0f);
            g.st64(pos, g.ld64(0x69D798u));
            g.stf(pos + 4u, FPU_ADD_S(g.ldf(pos + 4u), step));
            const uint64_t xy = g.ld64(pos);
            g.st64(packed, xy);
            setReg64(ctx, 4, xy);
            setReg(ctx, 5, 0x69D798u);
            setReg64(ctx, 6, xy);
            call(rdram, ctx, runtime, 0x1B37C0u, {});
            const uint64_t screen = reg64(ctx, 2);
            g.st32(colour, static_cast<uint32_t>(screen));
            g.st32(colour + 4u, static_cast<uint32_t>(screen >> 32));
            ctx->f[20] = g.ldf(pos);
            const uint32_t keepX = call(rdram, ctx, runtime, 0x1B22E8u, {});
            ctx->f[0] = FPU_SUB_S(ctx->f[20], keepX != 0 ? 0.0f : 20.0f); // f0 keeps it when the choice is skipped
            g.stf(pos, ctx->f[0]);
            const uint32_t stateAddr = menu + 0x1Cu + i * 4u;
            if (g.ld32(stateAddr) == 6)
                continue;
            const uint32_t state = g.ld32(stateAddr);
            const bool lit = g.ld32(menu + 0x2Cu) == i;
            ctx->f[12] = 12.0f;
            if (state == 4)
            {
                const uint32_t text = g.ld32(menu + 0x64u) != 0 ? g.ld32(menu + 0x54u) : g.ld32(menu + 0x50u);
                const uint32_t from = lit ? 0x69D7A0u : 0x69D7A8u;
                g.st32(colour, g.ld32(from));
                if (g.ld32(menu + 0x4u) != 0)
                    g.st8(colour + 3u, 0x40u);
                call(rdram, ctx, runtime, 0x2172B0u, {g.ld32(menu + 0x68u), text, pos, colour});
            }
            else if (state == 3)
            {
                const uint32_t text = g.ld32(menu + 0x60u) != 0 ? g.ld32(menu + 0x58u) : g.ld32(menu + 0x48u);
                const uint32_t from = lit ? 0x69D7C0u : 0x69D7C8u;
                const uint32_t c = g.ld32(from);
                g.st32(colour, c);
                setReg(ctx, 10, c); // t2 keeps the copied colour
                call(rdram, ctx, runtime, 0x2172B0u, {g.ld32(menu + 0x68u), text, pos, colour});
            }
            else
            {
                const uint32_t from = state == 2 ? (lit ? 0x69D7B0u : 0x69D7B8u) : (lit ? 0x69D7A0u : 0x69D7A8u);
                const uint32_t window = g.ld32(menu + 0x68u);
                const uint32_t c = g.ld32(from);
                g.st32(colour, c);
                setReg(ctx, 10, c);
                const uint32_t text = g.ld32(menu + 0x3Cu + g.ld32(stateAddr) * 4u);
                call(rdram, ctx, runtime, 0x2172B0u, {window, text, pos, colour});
            }
        }
    }
    setReg(ctx, 2, 0); // the last loop test leaves v0 = 0
    retVoid(ctx);
}
