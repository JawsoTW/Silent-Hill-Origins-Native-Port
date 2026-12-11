// 0x1C5728 SyncSwitches_1C5728(obj): for each of the five switches (0x44 bytes from +0x28C): an active one (+0x28C
// set) runs its event *(+0x29C) with 0x190758(*0x338B2C, event) when +0x294 is set and sets the flag *(0x3398A0 +
// index * 4) of the record *0x339898 (0x1F48D0, 0x1F4F58(.., record, 1), 0x1F4BB8(.., flag, 1)). An inactive one
// reads that flag (0x1F4F58(.., record, 0), 0x1F4D20(.., flag, &value)); unless +0x294 is set, a set flag runs
// 0x18DBA8(*0x338B2C, +0x2A0, event, 0, 0) and clears it again (0x1F4BB8(.., flag, 0)). Returns 0. The function
// list runs this entry on into the next functions; only this first function is written here.
// each handle lookup is followed by `daddu a0, v0` in its branch delay slot, so a0 keeps the result
// writes the switch's flag in the save record (1F48D0 -> record handle -> flag); a0 left as given
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C5728, SyncSwitches_1C5728, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0xB0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t offs[9] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7, fp
        for (uint32_t k = 0; k < 9; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t scene = 0x338B2Cu, recordPtr = 0x339898u, flags = 0x3398A0u;
    auto keepV0InA0 = [&]() { setReg64(ctx, 4, reg64(ctx, 2)); };
    auto writeFlag = [&](uint32_t flag, uint32_t value, bool a0IsScene)
    {
        const uint32_t record = g.ld32(recordPtr);
        const uint32_t handle = a0IsScene ? call(rdram, ctx, runtime, 0x1F48D0u, {g.ld32(scene)}) : call(rdram, ctx, runtime, 0x1F48D0u, {});
        keepV0InA0();
        if (handle == 0)
            return;
        const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {handle, record, 1});
        keepV0InA0();
        if (entry != 0)
            call(rdram, ctx, runtime, 0x1F4BB8u, {entry, flag, value});
    };
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t sw = obj + i * 0x44u;
        const uint32_t flag = g.ld32(flags + i * 4u);
        if (g.ld32(sw + 0x28Cu) != 0)
        {
            bool calledEvent = false;
            if (g.ld32(sw + 0x294u) != 0)
            {
                call(rdram, ctx, runtime, 0x190758u, {g.ld32(scene), g.ld32(sw + 0x29Cu)});
                calledEvent = true;
            }
            writeFlag(flag, 1, !calledEvent);
            continue;
        }
        g.st32(f.at(0), 0);
        const uint32_t record = g.ld32(recordPtr);
        const uint32_t handle = call(rdram, ctx, runtime, 0x1F48D0u, {});
        keepV0InA0();
        if (handle != 0)
        {
            const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {handle, record, 0});
            keepV0InA0();
            if (entry != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {entry, flag, f.at(0)});
        }
        if (g.ld32(sw + 0x294u) != 0 || g.ld32(f.at(0)) == 0)
            continue;
        call(rdram, ctx, runtime, 0x18DBA8u, {g.ld32(scene), g.ld32(sw + 0x2A0u), g.ld32(sw + 0x29Cu), 0, 0});
        const uint32_t record2 = g.ld32(recordPtr);
        const uint32_t handle2 = call(rdram, ctx, runtime, 0x1F48D0u, {});
        keepV0InA0();
        if (handle2 == 0)
            continue;
        const uint32_t entry2 = call(rdram, ctx, runtime, 0x1F4F58u, {handle2, record2, 1});
        keepV0InA0();
        if (entry2 != 0)
            call(rdram, ctx, runtime, 0x1F4BB8u, {entry2, flag, 0});
    }
    ret(ctx, 0);
}
