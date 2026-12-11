// 0x326D80 LoadModuleNamed (name): 0 (with the message 0x6B2A60 printed, 0x323AF0) when the prefix 0x6B2A50 plus the name would not fit the
// 0x50 bytes (strlen(name) + 11 above 0x50); else 0x324390(0), 0x324530(), builds prefix + name on the stack (a 0x80-byte
// frame) and returns 0x326BD8(path, 0)
#include "decomp_d.h"

PS2X_DECOMP(0x326D80, LoadModuleNamed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t name = arg(ctx, 0);
    uint32_t end = name;
    while (static_cast<int8_t>(g.ld8(end)) != 0)
        ++end;
    if (!(end - (name - 0xB) < 0x51))
    {
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B2A60u, name});
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x324390u, {0u});
    jal(rdram, ctx, runtime, 0x324530u);
    const uint32_t path = frame.at(0);
    uint32_t to = path;
    for (uint32_t from = 0x6B2A50u; static_cast<int8_t>(g.ld8(from)) != 0; ++from)
        g.st8(to++, g.ld8(from));
    for (uint32_t from = name; g.ld8(from) != 0; ++from)
        g.st8(to++, g.ld8(from));
    g.st8(to, 0);
    jal(rdram, ctx, runtime, 0x326BD8u, {path, 0u});
    retVoid(ctx);
}
