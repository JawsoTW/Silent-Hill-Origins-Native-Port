// 0x1104F8 Destruct_1104F8(obj, flags): the CAudioUI destructor. Puts back its vtables (+0x48 = 0x68A6B0, +0x3C
// = 0x68A6C8, +0x34 = 0x68A6E8); when it is the current one (0x338304) it stops listening for its 33 messages
// (ReleaseRef_1FEC30 (0x1FEC30) on +0x38, refs 0x6B4390..0x6B4490), clears the refs (ClearRef_1FEB08 (0x1FEB08)) and
// 0x338304. Then destroys its sound player (+0x44, Destroy_10F158 (0x10F158)) and the base (Destroy_13C210
// (0x13C210))
// with flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1104F8, Destruct_1104F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t kFirstRef = 0x6B4390u, kRefs = 33;
    g.st32(obj + 0x48, 0x68A6B0u);
    g.st32(obj + 0x3C, 0x68A6C8u);
    g.st32(obj + 0x34, 0x68A6E8u);
    setReg(ctx, 6, 0x68A6E8u); // a2: left from the vtable store
    g.st32(frame.at(0), flags);
    if (g.ld32(0x338304u) == obj)
    {
        for (uint32_t k = 0; k < kRefs; ++k)
            call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, kFirstRef + 8 * k});
        for (uint32_t k = 0; k < kRefs; ++k)
            call(rdram, ctx, runtime, 0x1FEB08u, {kFirstRef + 8 * k});
        g.st32(0x338304u, 0);
    }
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x44, 0});
    call(rdram, ctx, runtime, 0x13C210u, {obj, g.ld32(frame.at(0))});
    retVoid(ctx);
}
