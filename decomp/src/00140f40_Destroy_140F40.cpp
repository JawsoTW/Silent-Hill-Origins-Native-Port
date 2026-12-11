// 0x140F40 Destroy_140F40(obj, flags): a destructor: first a busy wait of obj->+0 empty loop turns (kept
// as in the game: it only burns time), then frees obj->+8 (func_2022E0 (0x2022E0)), clears slot obj->+4 of the table
// at 0x338448, func_17BAD0 (0x17BAD0)(the player object at *0x33870C, obj->+0x44), func_22B5A8 (0x22B5A8)(obj->+0x44,
// 0), func_226348 (0x226348)(obj->+0x48), func_2577D0 (0x2577D0)(obj->+0x44), and frees obj when flags & 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140F40, Destroy_140F40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    // the game's busy wait, kept as it is: obj->+0 turns of an empty loop (5 nops each);
    // volatile so the compiler keeps it
    const int32_t turns = static_cast<int32_t>(g.ld32(obj));
    for (volatile int32_t i = 0; i < turns; i = i + 1)
    {
    }
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 8)});
    g.st32(0x338448u + g.ld32(obj + 4) * 4, 0);
    call(rdram, ctx, runtime, 0x17BAD0u, {g.ld32(0x33870Cu), g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x44), 0});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x48)});
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x44)});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
