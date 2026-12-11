// 0x181978 SifDmaSendAndWait_181978(dest, src, size): when size > 0, flushes the data cache (func_3215A0
// (0x3215A0)(0)), sends size bytes from src to the IOP's dest with sceSifSetDma (0x3216E0)(&{src, dest, size, 0},
// 1) and waits until sceSifDmaStat (0x3216C0)(id) is negative (done); returns size (0 when size <= 0)
#include "ps2x_decomp.h"

// PS2RECOMP-QUIRK: the "size > 0" (bgtz) and "stat >= 0" (bgez) tests look only at the low 32 bits of the register
// in PS2Recomp; the real EE tests all 64 bits.

PS2X_DECOMP(0x181978, SifDmaSendAndWait_181978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dest = arg(ctx, 0), src = arg(ctx, 1);
    const uint64_t size = reg64(ctx, 6);
    const Frame frame(ctx, 0x40);
    setReg(ctx, 2, dest);
    if (static_cast<int32_t>(size) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    // sceSifDmaData {data, addr, size, mode}
    g.st32(frame.at(0), src);
    g.st32(frame.at(4), dest);
    g.st32(frame.at(8), static_cast<uint32_t>(size));
    g.st32(frame.at(0xC), 0);
    call(rdram, ctx, runtime, 0x3215A0u, {0});
    call(rdram, ctx, runtime, 0x3216E0u, {frame.at(0), 1});
    const uint64_t id = reg64(ctx, 2);
    do
    {
        setReg64(ctx, 4, id);
        call(rdram, ctx, runtime, 0x3216C0u);
    } while (static_cast<int32_t>(reg(ctx, 2)) >= 0);
    setReg64(ctx, 2, size);
    retVoid(ctx);
}
