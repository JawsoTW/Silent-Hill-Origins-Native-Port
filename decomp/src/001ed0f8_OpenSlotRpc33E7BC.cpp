// 0x1ED0F8 OpenSlotRpc33E7BC(obj, list): nothing when list is 0. When obj's slot id (obj + word at 0x33E7BC) is >= 0,
// slot+4 = h = 0x1EC378(id, obj, list+4, list+0) and, when h is set, 0x1DCE38(obj); when no h came back and the id
// is >= 0, obj's draw function (+0x48) = 0x1DCE30. A set h is added to list's table (+8, 8-byte records {obj, h},
// count +0xC). Returns obj (whole register). 0x50-byte frame: return address at +0, s3..s0 at +0x10..+0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ED0F8, OpenSlotRpc33E7BC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64), list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0x50);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], 64);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    g.st64(f.at(0x10), s[6]);
    g.st64(f.at(0x18), s[7]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, list64);
    if (list64 != 0)
    {
        setReg(ctx, 18, 0x340000u);
        setReg(ctx, 19, 0);
        uint64_t h = 0;
        const uint32_t id = g.ld32(obj + g.ld32(0x33E7BCu));
        setReg(ctx, 4, id);
        setReg(ctx, 6, g.ld32(list + 4u));
        setReg(ctx, 7, g.ld32(list));
        if (static_cast<int32_t>(id) >= 0)
        {
            setReg64(ctx, 5, obj64);
            call(rdram, ctx, runtime, 0x1EC378u);
            h = reg64(ctx, 2);
            setReg64(ctx, 19, h);
            g.st32(obj + g.ld32(0x33E7BCu) + 4u, static_cast<uint32_t>(h));
        }
        if (h != 0)
        {
            setReg64(ctx, 4, obj64);
            call(rdram, ctx, runtime, 0x1DCE38u);
            const uint32_t table = g.ld32(list + 8u);
            g.st32((g.ld32(list + 0xCu) << 3) + table + 4u, static_cast<uint32_t>(h));
            g.st32((g.ld32(list + 0xCu) << 3) + g.ld32(list + 8u), obj);
            const uint32_t n = g.ld32(list + 0xCu) + 1u;
            setReg(ctx, 3, (g.ld32(list + 0xCu) << 3) + g.ld32(list + 8u));
            g.st32(list + 0xCu, n);
        }
        else
        {
            const uint32_t slotId = g.ld32(obj + g.ld32(0x33E7BCu));
            setReg(ctx, 3, slotId);
            if (static_cast<int32_t>(slotId) >= 0)
                g.st32(obj + 0x48u, 0x1DCE30u);
        }
    }
    std::memcpy(&ctx->r[16], s, 64);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
