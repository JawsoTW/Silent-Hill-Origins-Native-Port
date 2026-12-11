// 0x167018 Destroy_167018(obj, flags): Apply_167260 (0x167260)(obj, 0), destroys the atomic +0x20 (RpAtomicSetFrame
// 0x255FC0 with 0, RpAtomicDestroy 0x2554D0) and its frame +0x2C (RwFrameDestroy 0x226348), func_2557E0 (0x2557E0) on
// +0x24 when set, frees its slot +0x1C in the table 0x338678 (unless 8), destroys the camera +0x28
// (RwObjectHasFrameSetFrame 0x22B5A8 with 0, RwCameraDestroy 0x225210) and its frame +0x34, the texture +0x5C
// (RwTextureDestroy 0x22ADD0), the world +0x60 (UnlinkOwner34 (0x25E898)(world, light), RpWorldDestroy 0x25C730) and
// the light +0x64 (RpLightDestroy 0x2577D0), takes obj out of the list 0x338670 (next +0x6C; rebuilt in reverse order
// without it) and with flags bit 0 deletes it (OperatorDelete 0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x167018, Destroy_167018, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x167260u, {obj, 0});
    call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj + 0x20), 0});
    call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj + 0x20)});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x2C)});
    if (const uint32_t lists = g.ld32(obj + 0x24); lists != 0)
        call(rdram, ctx, runtime, 0x2557E0u, {lists});
    const uint32_t slot = g.ld32(obj + 0x1C);
    setReg(ctx, 2, 0x340000u);
    if (slot != 8)
    {
        setReg(ctx, 2, 0x338678u);
        g.st32(0x338678u + slot * 4, 0);
    }
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x28), 0});
    call(rdram, ctx, runtime, 0x225210u, {g.ld32(obj + 0x28)});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x34)});
    const uint32_t texture = g.ld32(obj + 0x5C);
    g.st32(obj + 0x28, 0);
    if (texture != 0)
        call(rdram, ctx, runtime, 0x22ADD0u, {texture});
    if (const uint32_t world = g.ld32(obj + 0x60); world != 0)
    {
        call(rdram, ctx, runtime, 0x25E898u, {world, g.ld32(obj + 0x64)});
        call(rdram, ctx, runtime, 0x25C730u, {g.ld32(obj + 0x60)});
    }
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x64)});
    uint32_t left = 0x340000u; // v0 as the game leaves it
    uint32_t node = g.ld32(0x338670u);
    g.st32(0x338670u, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0x6C);
        if (node != obj)
        {
            left = g.ld32(0x338670u);
            g.st32(node + 0x6C, left);
            g.st32(0x338670u, node);
        }
        node = next;
    }
    setReg(ctx, 2, left);
    setReg(ctx, 5, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
