// 0x1AA390 AddTrack_1AA390(obj, kind): kind 0 makes a 0x20-byte track (vtable 0x69B380, owner obj at +8), kind 2 a
// 0xE0-byte one (vtable 0x69B600, kind at +0, +0x40 and +0x90 with the words after them cleared) (0x2023C0(size,
// 2)); it gets method 0x14 (vtable at +0x18) and is appended to obj's list at +0x1C (count at +0xE4). Returns it, or 0
// for other kinds.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA390, AddTrack_1AA390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), kind = arg(ctx, 1);
    const uint64_t kind64 = reg64(ctx, 5);
    uint32_t t = 0;
    if (kind64 == 0)
    {
        t = call(rdram, ctx, runtime, 0x2023C0u, {0x20u, 2});
        setReg(ctx, 3, 0x69B380u);
        g.st32(t, 0);
        g.st32(t + 0x18u, 0x69B380u);
        g.st32(t + 8u, obj);
        g.st32(t + 0x10u, 0);
        g.st32(t + 0xCu, 0);
        g.st32(t + 0x14u, 0);
        g.st16(t + 0x1Cu, 0);
    }
    else if (kind64 == 2)
    {
        t = call(rdram, ctx, runtime, 0x2023C0u, {0xE0u, 2});
        g.st32(t, kind);
        g.st32(t + 8u, 0);
        g.st32(t + 0x18u, 0x69B600u);
        g.st32(t + 0x10u, 0);
        g.st32(t + 0xCu, 0);
        g.st32(t + 0x14u, 0);
        g.st32(t + 0x40u, kind);
        g.st32(t + 0x48u, 0);
        g.st32(t + 0x44u, 0);
        g.st32(t + 0x90u, kind);
        g.st32(t + 0x98u, 0);
        g.st32(t + 0x94u, 0);
        g.st32(t + 0x1Cu, 0);
        setReg(ctx, 4, t + 0x40u);
        setReg(ctx, 3, t + 0x90u);
    }
    else
    {
        setReg(ctx, 2, 2);
        setReg(ctx, 4, 0xE0u);
    }
    if (t == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t vt = g.ld32(t + 0x18u);
    const uint32_t fn = g.ld32(vt + 0x14u);
    setReg(ctx, 2, vt);
    setReg(ctx, 5, fn);
    call(rdram, ctx, runtime, fn,
         {t + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))))});
    const uint32_t n = g.ld32(obj + 0xE4u);
    g.st32(obj + (n << 2) + 0x1Cu, t);
    setReg(ctx, 3, n + 1u);
    g.st32(obj + 0xE4u, n + 1u);
    ret(ctx, t);
}
