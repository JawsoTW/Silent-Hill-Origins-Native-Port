// 0x178EC8 LinkWorldSector_178EC8(self): makes sure self has its world sector (+0xC8): the child named 0x696540
// of the clump +8 (its +0x18), or, when there is none, one built from scratch (a 0x34-byte parts object,
// CreateParts_219978, Start25CBC8_219AC0(parts, +0x44, 0), BuildWorldSector_218A40, then the parts object is
// destroyed). Then it fills the clump's first object's (+8 -> +0) link block: +0x6C = +0x44, +0x70 = self+0x48,
// +0x74/+0x78 = +0xC0/+0xC4, +0x80 = the sector, +0x84 = 1 when it was built here. Returns the sector.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178EC8, LinkWorldSector_178EC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x30}, {19, 0x10}, {16, 0x40}, {18, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 17, selfReg);
    uint32_t built = 0;
    setReg(ctx, 19, 0u);
    const uint32_t clump = g.ld32(self + 8u);
    setReg(ctx, 4, clump);
    const uint32_t target = g.ld32(clump);
    setReg(ctx, 18, target);
    setReg(ctx, 2, g.ld32(self + 0xC8u));
    if (g.ld32(self + 0xC8u) == 0)
    {
        setReg(ctx, 5, 0x696540u);
        call(rdram, ctx, runtime, 0x203DD0u, {}); // FindChildByName(clump, 0x696540)
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t child = static_cast<uint32_t>(reg64(ctx, 2));
            setReg(ctx, 2, g.ld32(child + 0x18u));
            g.st32(self + 0xC8u, g.ld32(child + 0x18u));
        }
        setReg(ctx, 2, g.ld32(self + 0xC8u));
        if (g.ld32(self + 0xC8u) == 0)
        {
            setReg(ctx, 5, 2u);
            setReg(ctx, 4, 0x34u);
            call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x34 bytes from pool 2
            built = 1;
            setReg(ctx, 19, 1u);
            setReg64(ctx, 4, reg64(ctx, 2));
            call(rdram, ctx, runtime, 0x219978u, {}); // CreateParts_219978(block)
            const uint64_t parts = reg64(ctx, 2);
            setReg64(ctx, 16, parts);
            setReg(ctx, 5, g.ld32(self + 0x44u));
            setReg(ctx, 6, 0u);
            setReg64(ctx, 4, parts);
            call(rdram, ctx, runtime, 0x219AF0u, {}); // Start25CBC8_219AC0(parts, +0x44, 0)
            setReg64(ctx, 4, parts);
            call(rdram, ctx, runtime, 0x218A40u, {}); // BuildWorldSector_218A40(parts)
            g.st32(self + 0xC8u, static_cast<uint32_t>(reg64(ctx, 2)));
            if (parts != 0)
            {
                setReg64(ctx, 4, parts);
                setReg(ctx, 5, 3u);
                call(rdram, ctx, runtime, 0x219A30u, {}); // Dtor_219A30(parts, 3)
            }
        }
    }
    setReg(ctx, 2, g.ld32(self + 0x44u));
    setReg(ctx, 3, self + 0x48u);
    setReg(ctx, 4, g.ld32(self + 0xC0u));
    setReg(ctx, 5, g.ld32(self + 0xC4u));
    const uint32_t a = g.ld32(self + 0x44u), b = g.ld32(self + 0xC0u), c = g.ld32(self + 0xC4u);
    g.st32(target + 0x6Cu, a);
    g.st32(target + 0x70u, self + 0x48u);
    g.st32(target + 0x74u, b);
    g.st32(target + 0x78u, c);
    const uint32_t sector = g.ld32(self + 0xC8u);
    setReg(ctx, 2, sector);
    g.st32(target + 0x84u, built);
    g.st32(target + 0x80u, sector);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
