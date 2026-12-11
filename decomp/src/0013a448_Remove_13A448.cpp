// 0x13A448 Remove_13A448(obj, key): with key set, the first of the obj->+0x44 entries of 12 bytes at +0x48
// whose +0 is key is removed: its object +4 detached (func_25E668 (0x25E668)(func_25E7D8 (0x25E7D8)(it), it) when
// both are set) and released (func_2557E0 (0x2557E0)), the last entry moved into its place and cleared (memset
// 0x3124F4), and the count lowered
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13A448, Remove_13A448, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    if (key == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x44));
    setReg(ctx, 2, static_cast<uint32_t>(count));
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = obj + 0x48 + static_cast<uint32_t>(i) * 12;
        if (g.ld32(entry) != key)
        {
            setReg(ctx, 2, i + 1 < count ? 1u : 0u);
            continue;
        }
        const uint32_t item = g.ld32(entry + 4);
        if (item != 0)
        {
            const uint32_t owner = call(rdram, ctx, runtime, 0x25E7D8u, {item});
            if (owner != 0)
                call(rdram, ctx, runtime, 0x25E668u, {owner, item});
        }
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(entry + 4)});
        const uint32_t last = g.ld32(obj + 0x44) * 12 + obj;
        g.stu64(entry, g.ldu64(last + 0x3C));
        g.st32(entry + 8, g.ld32(last + 0x44));
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(obj + 0x44) * 12 + obj + 0x3C, 0, 12});
        g.st32(obj + 0x44, g.ld32(obj + 0x44) - 1);
        break;
    }
    retVoid(ctx);
}
