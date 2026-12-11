// 0x1F5248 SetValueBuffer(value, text, size): sizes value's buffer (+0x18, capacity +0x1C) for its type (+0x14, a
// switch with jump table 0x6A2840): type 0 needs 0 bytes, 1-3 and 5 need 4, 4 and 6 need 8, 7 needs strlen(text) + 1
// (0x312AE0; without text the capacity becomes -1 and 0 is needed), 8 needs size, other types the capacity. A
// buffer too small is freed (0x2022E0) and a new one of that size made (0x202490(size, 2), none for 0), the capacity
// set to it; then text, if any, is copied in (0x1D7F70 = memcpy, capacity bytes). v0 is what the game leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F5248, SetValueBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), text = arg(ctx, 1), size = arg(ctx, 2);
    uint32_t needed = g.ld32(value + 0x1Cu);
    switch (g.ld32(value + 0x14u))
    {
    case 0:
        needed = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 5:
        needed = 4;
        break;
    case 4:
    case 6:
        needed = 8;
        break;
    case 7:
        needed = 0;
        if (text != 0)
            needed = call(rdram, ctx, runtime, 0x312AE0u, {text}) + 1u;
        else
            g.st32(value + 0x1Cu, 0xFFFFFFFFu);
        break;
    case 8:
        needed = size;
        break;
    default:
        break;
    }
    if (static_cast<int32_t>(g.ld32(value + 0x1Cu)) < static_cast<int32_t>(needed))
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(value + 0x18u)});
        g.st32(value + 0x18u, 0);
        if (needed != 0)
            g.st32(value + 0x18u, call(rdram, ctx, runtime, 0x202490u, {needed, 2u}));
        g.st32(value + 0x1Cu, needed);
    }
    else
        setReg(ctx, 2, 0); // the game's compare result
    const uint32_t buffer = g.ld32(value + 0x18u);
    if (buffer != 0 && text != 0)
    {
        setReg(ctx, 4, buffer);
        setReg(ctx, 5, text);
        setReg(ctx, 6, g.ld32(value + 0x1Cu));
        call(rdram, ctx, runtime, 0x1D7F70u, {});
    }
    retVoid(ctx);
}
