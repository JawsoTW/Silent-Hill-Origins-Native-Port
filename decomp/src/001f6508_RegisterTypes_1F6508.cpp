// 0x1F6508 RegisterTypes(): registers 18 type descriptors with 0x265118, one at a time through a record on the
// stack: {descriptor, parent id, id, kind, 0}. Kind 1 is a base type, kind 2 one derived from the parent id.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6508, RegisterTypes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const int saves[4][2] = {{17, 0x50}, {19, 0x30}, {16, 0x60}, {18, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));

    struct TypeRecord { uint32_t descriptor, parent, id, kind; };
    static const TypeRecord types[] = {
        {0x5D2E40u, 0u, 0x1100Bu, 1u},       {0x5D2EC8u, 0u, 0x1100Cu, 1u},
        {0x5D2F50u, 0x1100Bu, 0x1100Du, 2u}, {0x5D2F68u, 0x1100Cu, 0x1100Eu, 2u},
        {0x5D2F80u, 0x1100Bu, 0x1100Fu, 2u}, {0x5D2F98u, 0x1100Cu, 0x11010u, 2u},
        {0x5C1478u, 0u, 0x1001Du, 1u},       {0x5C1500u, 0x1001Du, 0x1001Eu, 2u},
        {0x5C5B80u, 0u, 0x10019u, 1u},       {0x5C5C08u, 0x10019u, 0x1001Au, 2u},
        {0x5D2FD0u, 0u, 0x11001u, 1u},       {0x5D3058u, 0x11001u, 0x11002u, 2u},
        {0x5DC950u, 0u, 0x11011u, 1u},       {0x5DC9D8u, 0u, 0x11012u, 1u},
        {0x5DCA60u, 0x11011u, 0x11013u, 2u}, {0x5DCA78u, 0x11012u, 0x11014u, 2u},
        {0x5C9F40u, 0u, 3u, 2u},             {0x33E9A0u, 0u, 0x1101u, 1u},
    };
    const uint32_t record = frame.at(0);
    for (const TypeRecord &t : types)
    {
        g.st32(record, t.descriptor);
        g.st32(record + 4u, t.parent);
        g.st32(record + 8u, t.id);
        g.st32(record + 0xCu, t.kind);
        g.st32(record + 0x10u, 0u);
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x265118u, {});
    }
    retVoid(ctx);
}
