// 0x191B50 SetupItem_191B50(item): places an item from its definition item+0xC8 unless the settings object 0x338B2C
// already has its name (HasName_190DF0 (0x190DF0)(settings, item+0xC0)). Kinds 2 / 3 are held (+0xEC = 1); the part
// CallIfField64_18C978 (def, held) goes to +0xD4; with a world (the scene *0x33870C, its +0xC, +0x5C -> +0xDC) the
// clump CallIfField68_18C9A8 (def) goes to +0xD8 and its atomics get the callback 0x192138 (RpClumpForAllAtomics).
// The two names def+0x50 / +0x54 are copied into new blocks +0xCC / +0xD0 (strlen hook 0x7310BC, func_202490,
// TerminateThenHook731098). +0x108 / +0x10C = kind is 4 / 0. The frame +0x80 is replaced by the part's
// (ReplaceField40_13C2A8 (item+0x40, part+4)) keeping its 0x40-byte matrix (saved on the stack, RwFrameSetIdentity,
// restored, LinkIntoList731084), item+0 = frame+0x10; then AddUnless188BD8 (0x188B10)(*0x338AC0, item),
// CallOnOwnerList_17BA40 (0x17BA40)(scene, part, scene+0xC) and, with a clump, its frame is reset and made a child of
// the item's (RwFrameAddChild) and the clump added to the world (WorldAddClump25E578). v0 = the last answer.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191B50, SetupItem_191B50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t strlenHook = 0x7310BCu;

    const uint32_t known = call(rdram, ctx, runtime, 0x190DF0u, {g.ld32(0x338B2Cu), g.ld32(item + 0xC0)});
    if (known != 0)
        return ret(ctx, known);
    const uint32_t def = g.ld32(item + 0xC8);
    if (def == 0)
        return ret(ctx, 0x340000u); // the lui left in v0
    const uint32_t kind = g.ld32(def + 0x44);
    const uint32_t scene = g.ld32(0x33870Cu);
    const uint32_t sceneInfo = g.ld32(scene + 0xC);
    const uint32_t held = kind == 2 || kind == 3 ? 1 : 0;
    g.st32(item + 0xEC, held);
    g.st32(item + 0xD4, call(rdram, ctx, runtime, 0x18C978u, {g.ld32(item + 0xC8), held}));
    const uint32_t world = g.ld32(sceneInfo + 0x5C);
    g.st32(item + 0xDC, world);
    if (world != 0)
    {
        const uint32_t clump = call(rdram, ctx, runtime, 0x18C9A8u, {g.ld32(item + 0xC8)});
        g.st32(item + 0xD8, clump);
        if (clump != 0)
            call(rdram, ctx, runtime, 0x255168u, {clump, 0x192138u, 0});
    }

    // copies a name into a new block
    const auto copyName = [&](uint32_t name, uint32_t field) {
        if (name == 0 || int8_t(g.ld8(name)) == 0)
            return;
        const uint32_t size = call(rdram, ctx, runtime, g.ld32(strlenHook), {name}) + 1;
        const uint32_t block = call(rdram, ctx, runtime, 0x202490u, {size, 2});
        g.st32(field, block);
        call(rdram, ctx, runtime, 0x206E68u, {block, name, size});
    };
    copyName(g.ld32(g.ld32(item + 0xC8) + 0x50), item + 0xCC);
    copyName(g.ld32(g.ld32(item + 0xC8) + 0x54), item + 0xD0);

    const uint32_t definition = g.ld32(item + 0xC8);
    const uint32_t holder = item + 0x40;
    const uint32_t part = g.ld32(item + 0xD4);
    g.st32(item + 0x108, g.ld32(definition + 0x44) == 4 ? 1 : 0);
    g.st32(item + 0x10C, g.ld32(definition + 0x44) == 0 ? 1 : 0);
    // the frame's matrix (+0x10, 0x40 bytes) saved on the stack, two halves of four doublewords
    const uint32_t saved = frame.at(0);
    uint64_t half[4];
    const uint32_t oldFrame = g.ld32(holder + 0x40);
    for (uint32_t h = 0; h < 0x40; h += 0x20)
    {
        for (uint32_t k = 0; k < 4; ++k)
            half[k] = g.ldu64(oldFrame + 0x10 + h + 8 * k);
        for (uint32_t k = 0; k < 4; ++k)
            g.stu64(saved + h + 8 * k, half[k]);
    }
    setReg64(ctx, 7, half[2]); // a3 / t0 still hold copied doublewords, a2 the part
    setReg64(ctx, 8, half[3]);
    setReg(ctx, 6, part);
    call(rdram, ctx, runtime, 0x13C2A8u, {holder, g.ld32(part + 4)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(holder + 0x40)}); // RwFrameSetIdentity
    const uint32_t newFrame = g.ld32(holder + 0x40);
    for (uint32_t h = 0; h < 0x40; h += 0x20)
    {
        for (uint32_t k = 0; k < 4; ++k)
            half[k] = g.ldu64(saved + h + 8 * k);
        for (uint32_t k = 0; k < 4; ++k)
            g.stu64(newFrame + 0x10 + h + 8 * k, half[k]);
    }
    setReg64(ctx, 5, half[2]); // a1 / a2 still hold copied doublewords
    setReg64(ctx, 6, half[3]);
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(holder + 0x40)});
    g.st32(item, g.ld32(holder + 0x40) + 0x10);
    call(rdram, ctx, runtime, 0x188B10u, {g.ld32(0x338AC0u), item});
    call(rdram, ctx, runtime, 0x17BA40u, {g.ld32(0x33870Cu), g.ld32(item + 0xD4), sceneInfo});
    const uint32_t clump = g.ld32(item + 0xD8);
    if (clump == 0)
        return ret(ctx, 0);
    const uint32_t clumpFrame = g.ld32(clump + 4);
    call(rdram, ctx, runtime, 0x226810u, {clumpFrame});
    call(rdram, ctx, runtime, 0x2265D0u, {g.ld32(holder + 0x40), clumpFrame}); // RwFrameAddChild
    (static_cast<void>(call(rdram, ctx, runtime, 0x25E578u, {g.ld32(item + 0xDC), g.ld32(item + 0xD8)})), retVoid(ctx));
}
