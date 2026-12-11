// 0x1D2600 OpenMessage_1D2600(name, arg, extra): plays the open sound *0x6B4428 (0x1FF460(&{sound, 0}) unless null
// *0x701A70 or empty), takes a handle 0x1F48D0() and a 128 KB buffer 0x202490(0x20000, 2) (stops when either is 0),
// bumps counter 5 by extra for a moment (0x17E428 / 0x17E440 / 0x17E530), makes the message box *0x339B5C once
// (0x1D5C00(0x2023C0(0xA0, 2))), clears *0x339B60, gets a new entry from it (method at vtable *(+8) +0xA0), copies
// name into it (0x3129C8), +0x24 = the bumped count, +0x20 = counter 7, loads the file 0x1F5520(handle, buffer,
// 0x20000), keeps arg in *0x339B78, restores counter 5, plays sound *0x6F86C8, frees the old buffer *0x339B70 and
// keeps the new one (*0x339B6C = *0x339B70 = buffer, *0x339B74 = 0x20000, callback *0x339B68 = 0x1D3270), sets the
// box's +4 = 8 and calls its method at +0x40 (box, buffer, 0x20000).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2600, OpenMessage_1D2600, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), argument = arg(ctx, 1), extra = arg(ctx, 2);
    Frame f(ctx, 0xB0);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t offs[8] = {0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0xA0u), ctx->f[20]);
    }
    const uint32_t sound = f.at(0);
    auto play = [&](uint32_t which)
    {
        if (which == g.ld32(0x701A70u) || g.ld32(which) == 0)
            return;
        g.st32(sound, which);
        g.st32(sound + 4u, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {sound});
    };
    {
        const uint32_t open = g.ld32(0x6B4428u);
        setReg(ctx, 7, open);
        if (open != g.ld32(0x701A70u))
            setReg(ctx, 4, sound); // the game's delay-slot a0 = sp, kept when the sound is empty
        play(open);
    }
    const uint32_t handle = call(rdram, ctx, runtime, 0x1F48D0u, {});
    if (handle == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t buffer = call(rdram, ctx, runtime, 0x202490u, {0x20000u, 2u});
    if (buffer == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x17E428u, {5});
    const int32_t before = cvtWS(ctx->f[0]);
    const uint32_t bumped = static_cast<uint32_t>(before) + extra;
    const float restore = static_cast<float>(before);
    ctx->f[12] = static_cast<float>(static_cast<int32_t>(bumped));
    call(rdram, ctx, runtime, 0x17E440u, {5});
    call(rdram, ctx, runtime, 0x17E530u, {});
    ctx->f[12] = restore;
    call(rdram, ctx, runtime, 0x17E440u, {5});
    const uint32_t boxAt = 0x339B5Cu;
    if (g.ld32(boxAt) == 0)
    {
        const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0xA0u, 2u});
        g.st32(boxAt, call(rdram, ctx, runtime, 0x1D5C00u, {mem}));
    }
    uint32_t box = g.ld32(boxAt);
    g.st32(0x339B60u, 0);
    uint32_t vtable = g.ld32(box + 8u);
    const uint32_t entry = call(rdram, ctx, runtime, g.ld32(vtable + 0xA4u),
                                {box + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0xA0u)))), box});
    call(rdram, ctx, runtime, 0x3129C8u, {entry, name});
    call(rdram, ctx, runtime, 0x17E428u, {7});
    g.st16(entry + 0x24u, static_cast<uint16_t>(bumped));
    g.stf(entry + 0x20u, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1F5520u, {handle, buffer, 0x20000u});
    g.st32(0x339B78u, argument);
    ctx->f[12] = restore;
    call(rdram, ctx, runtime, 0x17E440u, {5});
    call(rdram, ctx, runtime, 0x17E530u, {});
    {
        const uint32_t which = g.ld32(0x6F86C8u);
        play(which);
    }
    if (const uint32_t oldBuffer = g.ld32(0x339B70u); oldBuffer != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {oldBuffer});
    g.st32(0x339B68u, 0x1D3270u);
    g.st32(0x339B6Cu, buffer);
    g.st32(0x339B74u, 0x20000u);
    g.st32(0x339B70u, buffer);
    g.st32(g.ld32(boxAt) + 4u, 8);
    box = g.ld32(boxAt);
    vtable = g.ld32(box + 8u);
    setReg(ctx, 8, 8);
    setReg(ctx, 9, g.ld32(boxAt));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x44u),
         {box + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x40u)))), buffer, 0x20000u, box});
    retVoid(ctx);
}
