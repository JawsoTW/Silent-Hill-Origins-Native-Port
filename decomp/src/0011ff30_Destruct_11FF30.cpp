// 0x11FF30 Destruct_11FF30(obj, flags): the destructor. Puts back the class's vtables (+0x3C 0x68C1C0, +0x48
// 0x68C0A0, +0x84 0x68C060, +0x314 0x68C048, +0x34 0x68C1E0), unhooks +0x44 (ReleaseNode2894_1513F8 (0x1513F8) on the
// list
// at 0x3384FC), frees +0xF6C (Destroy_140F40 (0x140F40)), +0xF70 and +0xF74 (OperatorDelete_2022E0 (0x2022E0)),
// clears
// the shared references at 0x6B45F8 / 0x6B4600 / 0x6B4610 / 0x6B4618 / 0x6BF948 and its own at +0xBF0 / +0xBF8
// (ClearRef_1FEB08 (0x1FEB08)) and drops the message ids it listens to from its set +0x38 (ReleaseRef_1FEC30
// (0x1FEC30)),
// lets go of the blend table +0xC70 (SetHeld_125BE0 (0x125BE0), Free_104320 (0x104320)), Release_125CE0 (0x125CE0),
// frees
// +0xEAC (Destroy_167018 (0x167018)), CallIfBit0_106478 (0x106478)(+0xF84, 2), destroys the four slots +0xF00 ..
// +0xF2C
// from the last (Destroy_150158 (0x150158), each marked 0xDEADFACE), then the members (DeletingDtor_1FEFB0
// (0x1FEFB0),
// Destruct_19FD90 (0x19FD90), Destroy_10F158 (0x10F158)) and the base (Destruct_100340 (0x100340)(obj, flags)).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11FF30, Destruct_11FF30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    g.st32(obj + 0x3C, 0x68C1C0u);
    g.st32(obj + 0x48, 0x68C0A0u);
    g.st32(obj + 0x84, 0x68C060u);
    g.st32(obj + 0x314, 0x68C048u);
    g.st32(obj + 0x34, 0x68C1E0u);
    // a2 / a3 / t0: the vtable addresses, still in their registers
    setReg(ctx, 6, 0x68C060u);
    setReg(ctx, 7, 0x68C048u);
    setReg(ctx, 8, 0x68C1E0u);
    call(rdram, ctx, runtime, 0x1513F8u, {g.ld32(0x3384FCu), obj + 0x44});
    if (g.ld32(obj + 0xF6C) != 0)
    {
        call(rdram, ctx, runtime, 0x140F40u, {g.ld32(obj + 0xF6C), 3});
        g.st32(obj + 0xF6C, 0);
    }
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xF70)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xF74)});
    const uint32_t ids = obj + 0x38;
    auto clearRef = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEB08u, {ref}); };
    auto release = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FEC30u, {ids, id}); };
    clearRef(0x6B45F8u);
    clearRef(0x6B4600u);
    release(0x6B4610u);
    clearRef(0x6B4610u);
    release(0x6B4618u);
    clearRef(0x6B4618u);
    release(0x6F8880u);
    release(0x6BF880u);
    release(0x6BF888u);
    release(0x6BF948u);
    clearRef(obj + 0xBF0);
    clearRef(obj + 0xBF8);
    clearRef(0x6BF948u);
    release(0x6F86C8u);
    release(0x6F86D0u);
    if (g.ld32(obj + 0xC70) != 0)
    {
        call(rdram, ctx, runtime, 0x125BE0u, {obj, 0});
        if (g.ld32(obj + 0xC70) != 0)
            call(rdram, ctx, runtime, 0x104320u, {g.ld32(obj + 0xC70), 3});
        g.st32(obj + 0xC70, 0);
    }
    release(0x6CBCF0u);
    release(0x6CBCF8u);
    release(0x6CBD00u);
    call(rdram, ctx, runtime, 0x125CE0u, {obj});
    if (g.ld32(obj + 0xEAC) != 0)
    {
        call(rdram, ctx, runtime, 0x167018u, {g.ld32(obj + 0xEAC), 3});
        g.st32(obj + 0xEAC, 0);
    }
    call(rdram, ctx, runtime, 0x106478u, {obj + 0xF84, 2});
    for (uint32_t slot = obj + 0xF30; slot != obj + 0xF00;)
    {
        slot -= 0xC;
        const uint32_t item = g.ld32(slot + 8);
        setReg(ctx, 4, item);
        if (item != 0)
            call(rdram, ctx, runtime, 0x150158u, {item, 3});
        g.st32(slot + 8, 0xDEADFACEu);
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xBF8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xBF0, 2});
    call(rdram, ctx, runtime, 0x19FD90u, {obj + 0x320, 2});
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x310, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x100340u, {obj, flags})), retVoid(ctx));
}
