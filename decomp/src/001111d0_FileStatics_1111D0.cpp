// 0x1111D0 FileStatics_1111D0(init, priority): the CAudioUI file's static objects; only for priority 0xFFFF
// (else v0 = 0xFFFF). With init: clears the 33 message refs at 0x6B4390..0x6B4490 (ClearRef_1FEF98 (0x1FEF98)),
// interns
// "CAudioUI" into 0x6B4498 (InternString_1FC9A8 (0x1FC9A8)) and registers its factory 0x1115E0 (size 0xC8) in the
// named
// set at 0x6B44A0 (NewNodeAndInsert_1FE1A8 (0x1FE1A8)). Without: destroys the set (DestroyNamedSet_1FD730 (0x1FD730))
// and the refs in reverse order (DeletingDtor_1FEFB0 (0x1FEFB0), flag 2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1111D0, FileStatics_1111D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0), priority = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    if (priority != 0xFFFF)
    {
        ret(ctx, 0xFFFF);
        return;
    }
    const uint32_t kFirstRef = 0x6B4390u, kLastRef = 0x6B4490u, kSet = 0x6B44A0u;
    const uint32_t kName = 0x68A730u; // "CAudioUI"
    if (init != 0)
    {
        for (uint32_t ref = kFirstRef; ref <= kLastRef; ref += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
        g.st32(0x6B4498u, call(rdram, ctx, runtime, 0x1FC9A8u, {kName}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {kSet, kName, 0x1115E0u, 0xC8});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {kSet, 2});
        for (uint32_t ref = kLastRef; ref >= kFirstRef; ref -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
