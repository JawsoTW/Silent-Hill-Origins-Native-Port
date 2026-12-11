// 0x1FAD20 ClassDcast(this, desired, isPublic, objptr, sub, subptr): the old g++ runtime's
// __class_type_info::dcast. The same type (SameNamePtr 0x1FABB0) is objptr itself. Otherwise each base (+0xC of
// them at +8, 8 bytes each: type, then flags with the access in bits 30-31, virtual in bit 29 and the offset
// below) that is public when isPublic asks for it is searched through its type's dcast (vtable +4, slot +0x10 /
// +0x14) at objptr + offset (through a pointer for a virtual base). The first match is kept; a different second
// match is ambiguous (0) unless sub's position decides between them (desired's own dcast of sub against each).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAD20, ClassDcast, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), desired = arg(ctx, 1), isPublic = arg(ctx, 2), objptr = arg(ctx, 3);
    const uint32_t sub = arg(ctx, 4), subptr = arg(ctx, 5);
    const Frame frame(ctx, 0xB0);
    const int saves[10][2] = {{20, 0x50}, {18, 0x30}, {30, 0x90}, {23, 0x80}, {21, 0x60},
                              {31, 0xA0}, {22, 0x70}, {19, 0x40}, {17, 0x20}, {16, 0x10}};
    for (const auto &sv : saves)
        st<uint64_t>(rdram, frame.at(static_cast<uint32_t>(sv[1])), reg64(ctx, sv[0]));
    g.st32(frame.at(0), objptr);

    if (call(rdram, ctx, runtime, 0x1FABB0u, {self, desired}) != 0) // SameNamePtr
        return ret(ctx, g.ld32(frame.at(0)));
    // a type's dcast through its vtable (+4): this adjusted by the slot's +0x10, the function at +0x14
    const auto dcast = [&](uint32_t type, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1) {
        const uint32_t vt = g.ld32(type + 4u);
        const uint32_t adj = type + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))));
        return call(rdram, ctx, runtime, g.ld32(vt + 0x14u), {adj, a1, a2, a3, t0, t1});
    };
    uint32_t count = g.ld32(self + 0xCu);
    uint32_t match = 0;
    g.st32(frame.at(4), 0u);
    if (count == 0)
        return ret(ctx, 0u);
    for (uint32_t off = 0;; off += 8u)
    {
        const uint32_t base = g.ld32(self + 8u) + off;
        bool next = isPublic != 0 && (g.ld32(base + 4u) >> 30) != 1u; // not public
        if (!next)
        {
            const uint32_t flags = g.ld32(base + 4u);
            uint32_t p = g.ld32(frame.at(0)) + (flags & 0x1FFFFFFFu);
            if ((flags >> 29) & 1u) // virtual
                p = g.ld32(p);
            const uint32_t type = g.ld32(base);
            setReg(ctx, 10, type);
            const uint32_t found = dcast(type, desired, isPublic, p, sub, subptr);
            next = true;
            if (found != 0 && found != match)
            {
                if (match == 0)
                    match = found;
                else
                {
                    if (sub == 0)
                        return ret(ctx, 0u);
                    const uint32_t a = dcast(desired, sub, 1u, match, 0u, 0u);
                    const uint32_t b = dcast(desired, sub, 1u, found, 0u, 0u);
                    if (a == b)
                        return ret(ctx, 0u);
                    if (a != subptr)
                    {
                        match = found;
                        if (b != subptr)
                            return ret(ctx, 0u);
                    }
                }
            }
            count = g.ld32(self + 0xCu);
        }
        const uint32_t i = g.ld32(frame.at(4)) + 1u;
        g.st32(frame.at(4), i);
        if (!(i < count))
            break;
    }
    ret(ctx, match);
}
