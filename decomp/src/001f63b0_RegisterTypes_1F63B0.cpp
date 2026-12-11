// 0x1F63B0 RegisterTypes(): registers seven types with AddToGlobalList5C1424_265118, each from a 0x14-byte record on
// the stack {+0 name, +4 parent id, +8 id, +0xC kind, +0x10 0}: 0x1001 (0x5C9EA0) with its children 0x1002 / 0x1003,
// then 4 and 5 with their children 6 / 7. Returns what the last registration answers.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F63B0, RegisterTypes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);

    struct Type { uint32_t name, parent, id, kind; };
    static const Type kTypes[7] = {
        {0x5C9EA0u, 0u, 0x1001u, 1u},     {0x5C9F28u, 0x1001u, 0x1002u, 2u}, {0x5C9F40u, 0x1001u, 0x1003u, 2u},
        {0x5D2C90u, 0u, 4u, 1u},           {0x5D2D18u, 0u, 5u, 1u},           {0x5D2DA0u, 4u, 6u, 2u},
        {0x5D2DB8u, 5u, 7u, 2u},
    };
    const uint32_t record = frame.at(0);
    uint32_t result = 0;
    for (int k = 0; k < 7; ++k)
    {
        g.st32(record, kTypes[k].name);
        g.st32(record + 4u, kTypes[k].parent);
        g.st32(record + 8u, kTypes[k].id);
        g.st32(record + 0xCu, kTypes[k].kind);
        g.st32(record + 0x10u, 0u);
        if (k == 0)
        {
            std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
            std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
            st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
        }
        result = call(rdram, ctx, runtime, 0x265118u, {record}); // AddToGlobalList5C1424_265118
    }
    ret(ctx, result);
}
