// 0x1EBD48 DestroyByType_1EBD48(obj): releases obj+4 and obj+8 with 0x1E3A40 (and clears them), then by the type at
// obj+0 (a jump table at 0x6A1E00) frees its parts through the allocator from 0x24CB50() (its method +4):
// types 0-4: obj+0x14, obj+0x18 and the sub-object at obj+0x28 (its +0xC and +0x10 through 0x1EC538, its +0x1C, then
// itself), type 3 also obj+0x34; type 5: obj+0x30 and obj+0x34; types 6, 7: obj+0x14. Finally obj itself is freed.
// (Each pointer is read after the allocator call, as in the game.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EBD48, DestroyByType_1EBD48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTypeTable = 0x6A1E00u;
    const uint32_t obj = arg(ctx, 0);
    auto release = [&](uint32_t field) {
        const uint32_t p = g.ld32(obj + field);
        setReg(ctx, 4, p);
        if (p == 0)
            return;
        call(rdram, ctx, runtime, 0x1E3A40u);
        g.st32(obj + field, 0);
    };
    auto freeAt = [&](uint32_t at) { // frees the block whose address is at `at`
        call(rdram, ctx, runtime, 0x24CB50u);
        const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, g.ld32(at));
        call(rdram, ctx, runtime, fn);
    };
    auto freeSub = [&]() {
        const uint32_t sub = g.ld32(obj + 0x28u);
        if (sub == 0)
            return;
        for (uint32_t field : {0xCu, 0x10u})
        {
            const uint32_t p = g.ld32(sub + field);
            setReg(ctx, 4, p);
            if (p != 0)
                call(rdram, ctx, runtime, 0x1EC538u);
        }
        const uint32_t extra = g.ld32(sub + 0x1Cu);
        setReg(ctx, 2, extra);
        if (extra != 0)
            freeAt(sub + 0x1Cu);
        call(rdram, ctx, runtime, 0x24CB50u);
        const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, sub);
        call(rdram, ctx, runtime, fn);
    };
    release(4u);
    release(8u);
    const uint32_t type = g.ld32(obj);
    setReg(ctx, 2, 0x6A0000u);
    if (type < 8)
    {
        setReg(ctx, 4, g.ld32(kTypeTable + type * 4u));
        switch (type)
        {
        case 5:
            freeAt(obj + 0x30u);
            freeAt(obj + 0x34u);
            break;
        case 6:
        case 7:
            freeAt(obj + 0x14u);
            break;
        default: // 0-4
            freeAt(obj + 0x14u);
            freeAt(obj + 0x18u);
            freeSub();
            if (type == 3)
                freeAt(obj + 0x34u);
            break;
        }
    }
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
