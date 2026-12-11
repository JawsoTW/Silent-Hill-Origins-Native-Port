// 0x1A1198 FreeModelSet_1A1198(set): frees (0x202350) the set's buffers and then the set itself (0x2022E0). For each
// of the +0 parts (0x98 bytes each at *(set +8)) it frees, in six passes, the buffers +0x80 .. +0x94 whose counts
// +0x68 .. +0x7C are above 0, then the part array; for each of the +4 groups (0x3C bytes at *(set +0xC)) the buffer
// +0x38 when +0x34 is above 0, then the group array. Quirk kept: with no parts the part array is not freed, and with
// no groups the group array is not freed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A1198, FreeModelSet_1A1198, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    Frame f(ctx, 0x40);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x30u, 0x20u, 0x10u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    auto freeIf = [&](uint32_t p)
    {
        if (p != 0)
            call(rdram, ctx, runtime, 0x202350u, {p});
    };
    if (static_cast<int32_t>(g.ld32(set)) > 0)
    {
        for (uint32_t pass = 0; pass < 6; ++pass)
        {
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(set)); ++i)
            {
                const uint32_t part = g.ld32(set + 8u) + static_cast<uint32_t>(i) * 0x98u;
                if (static_cast<int32_t>(g.ld32(part + 0x68u + pass * 4u)) > 0)
                    freeIf(g.ld32(part + 0x80u + pass * 4u));
            }
        }
        freeIf(g.ld32(set + 8u));
    }
    if (static_cast<int32_t>(g.ld32(set + 4u)) > 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(set + 4u)); ++i)
        {
            const uint32_t group = g.ld32(set + 0xCu) + static_cast<uint32_t>(i) * 0x3Cu;
            if (static_cast<int32_t>(g.ld32(group + 0x34u)) > 0)
                freeIf(g.ld32(group + 0x38u));
        }
        freeIf(g.ld32(set + 0xCu));
    }
    call(rdram, ctx, runtime, 0x2022E0u, {set});
    retVoid(ctx);
}
