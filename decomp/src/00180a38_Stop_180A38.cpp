// 0x180A38 Stop_180A38(obj): does nothing while obj+8 is 0. Otherwise clears obj+0x20 with
// SetGlobal338A10_182B98 (0x182B98)(0) when set, stores obj+0x1C's word at (0x33830C)+0x1A0 and calls
// SetFlag_339DA4 (0x1D8890)(it), Shutdown_182468 (0x182468)(obj+8's word) and clears obj+8; for a set obj+0x14
// Run2E8E00Mode46 (0x2EB9A8)(1), ClearBit24AndNotify (0x2EBA88)(1) and clears it; for a set obj+0x10
// SetFieldCOnce (0x10E398) and Open_10E340 (0x10E340) on the word 0x3382F0 and clears it; clears a set 0x3389F8 with
// SetMode_339D94 (0x1D82C8)(0); then ClearIfZero_339CEC (0x1D75D8), SetField2C (0x17BB88)(the word 0x33870C, 1),
// SetFlag339D90 (0x1D81A0)(0, 0), and releases the refs 0x6CBCD8 and 0x6BFA68 when live (not the empty ref and with
// a set first word) through NotifyAndRelease (0x1FF460)({ref, 0}).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180A38, Stop_180A38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 8) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0x20) != 0)
    {
        g.st32(obj + 0x20, 0);
        call(rdram, ctx, runtime, 0x182B98u, {0});
    }
    const uint32_t mode = g.ld32(obj + 0x1C);
    g.st32(g.ld32(0x33830Cu) + 0x1A0, mode);
    call(rdram, ctx, runtime, 0x1D8890u, {mode});
    call(rdram, ctx, runtime, 0x182468u, {g.ld32(obj + 8)});
    const uint32_t playing = g.ld32(obj + 0x14);
    g.st32(obj + 8, 0);
    if (playing != 0)
    {
        call(rdram, ctx, runtime, 0x2EB9A8u, {1});
        call(rdram, ctx, runtime, 0x2EBA88u, {1});
        g.st32(obj + 0x14, 0);
    }
    if (g.ld32(obj + 0x10) != 0)
    {
        call(rdram, ctx, runtime, 0x10E398u, {g.ld32(0x3382F0u)});
        call(rdram, ctx, runtime, 0x10E340u, {g.ld32(0x3382F0u)});
        g.st32(obj + 0x10, 0);
    }
    if (g.ld32(0x3389F8u) != 0)
    {
        g.st32(0x3389F8u, 0);
        call(rdram, ctx, runtime, 0x1D82C8u, {0});
    }
    call(rdram, ctx, runtime, 0x1D75D8u);
    call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 1});
    call(rdram, ctx, runtime, 0x1D81A0u, {0, 0});
    const uint32_t box = frame.at(0);
    constexpr uint32_t kEmptyRef = 0x701A70u;
    const uint32_t first = g.ld32(0x6CBCD8u);
    setReg(ctx, 2, g.ld32(kEmptyRef));
    if (first != g.ld32(kEmptyRef))
    {
        setReg(ctx, 2, g.ld32(first));
        if (g.ld32(first) != 0)
        {
            g.st32(box, first);
            g.st32(box + 4, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {box});
        }
    }
    setReg(ctx, 2, 0x6C0000u);
    const uint32_t second = g.ld32(0x6BFA68u);
    if (second == g.ld32(kEmptyRef))
        return ret(ctx, 0x6C0000u);
    if (g.ld32(second) == 0)
        return ret(ctx, 0u);
    g.st32(box, second);
    g.st32(box + 4, 0);
    call(rdram, ctx, runtime, 0x1FF460u, {box});
    retVoid(ctx);
}
