// 0x1D8A10 LoadStage_1D8A10(?, name, mode, pos, arg, slot): loads a stage (name 0x339DB0 when none): 0x1D8EF8(),
// the pools 0x225DD0(0x100, 3) / 0x254F28(0x200, 1) / 0x257B48(0x200, 1), then the steps 0x225C98(name, 0,
// mode), 0x1D88E0(), 0x225B80(&slot), 0x1D8BB8(pos, pos+4, +8, +0xC, arg), 0x225A70(), the sound bank
// 0x24A378(*0x6862A0, 0x3C, *0x686294) and 0x1D9358(), 0x2734F0(-1), 0x1F6168(), 0x1D89A0() and finally
// 0x1D78B0(pos+0, pos+4, arg). A failed step undoes the later stages (0x2259E8, 0x225B20, 0x225C50); 0x167350()
// and 0x140D98() always end it. Returns 1 when all steps passed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8A10, LoadStage_1D8A10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t named = reg64(ctx, 5);
    const uint32_t mode = arg(ctx, 2), pos = arg(ctx, 3), extra = arg(ctx, 4), slot = arg(ctx, 5);
    const uint32_t name = named == 0 ? 0x339DB0u : arg(ctx, 1);
    Frame f(ctx, 0x80);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x225B80 sees next to the slot
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t offs[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
    }
    uint32_t loaded = 0;
    call(rdram, ctx, runtime, 0x1D8EF8u, {});
    call(rdram, ctx, runtime, 0x225DD0u, {0x100u, 3});
    call(rdram, ctx, runtime, 0x254F28u, {0x200u, 1});
    call(rdram, ctx, runtime, 0x257B48u, {0x200u, 1});
    if (named == 0)
        setReg(ctx, 4, name);
    if (call(rdram, ctx, runtime, 0x225C98u, {name, 0, mode}) != 0)
    {
        int undo = 2; // 2: undo from 0x225C50 only, 1: from 0x225B20 on
        if (call(rdram, ctx, runtime, 0x1D88E0u, {}) != 0)
        {
            g.st32(f.at(0), slot);
            const bool slotOk = call(rdram, ctx, runtime, 0x225B80u, {f.at(0)}) != 0;
            setReg(ctx, 4, pos);
            if (slotOk && call(rdram, ctx, runtime, 0x1D8BB8u, {pos, pos + 4u, g.ld32(pos + 8u), g.ld32(pos + 0xCu), extra}) != 0 &&
                call(rdram, ctx, runtime, 0x225A70u, {}) != 0)
            {
                const uint32_t bank = 0x686290u;
                call(rdram, ctx, runtime, 0x24A378u, {g.ld32(bank + 0x10u), 0x3Cu, g.ld32(bank + 4u)});
                g.st32(g.ld32(bank + 0x10u) + 4u, 0);
                call(rdram, ctx, runtime, 0x1D9358u, {});
                undo = 1;
                if (call(rdram, ctx, runtime, 0x2734F0u, {0xFFFFFFFFu}) != 0 && call(rdram, ctx, runtime, 0x1F6168u, {}) != 0)
                {
                    const bool ready = call(rdram, ctx, runtime, 0x1D89A0u, {}) != 0;
                    setReg(ctx, 6, extra);
                    if (ready)
                    {
                        call(rdram, ctx, runtime, 0x1D78B0u, {g.ld32(pos), g.ld32(pos + 4u), extra});
                        loaded = 1;
                    }
                    else
                        call(rdram, ctx, runtime, 0x2259E8u, {});
                }
            }
        }
        if (loaded == 0 && undo == 1)
            call(rdram, ctx, runtime, 0x225B20u, {});
        if (loaded == 0)
            call(rdram, ctx, runtime, 0x225C50u, {});
    }
    call(rdram, ctx, runtime, 0x167350u, {});
    call(rdram, ctx, runtime, 0x140D98u, {});
    ret(ctx, loaded);
}
