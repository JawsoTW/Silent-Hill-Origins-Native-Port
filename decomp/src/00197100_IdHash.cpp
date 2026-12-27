// 0x197100 IdHash(name, maxLength): the game's hash of a name (menu elements, ids), case-blind (bit 0x20 of each
// character dropped), of at most maxLength characters. Same as ps2xIdHash in the PC menus (0220), which has no limit.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version

PS2X_DECOMP(0x197100, IdHash, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoIdHash9903(&sg, arg(ctx, 0), arg(ctx, 1)));
    }
    const Guest g{rdram, ctx, runtime};
    uint32_t name = arg(ctx, 0), left = arg(ctx, 1);
    uint32_t h = 0;
    for (; left != 0; --left, ++name)
    {
        const uint8_t c = g.ld8(name);
        if (c == 0)
            break;
        const int32_t folded = static_cast<int8_t>(c & 0xDFu); // a signed char, as the game's compiler had it
        h = (h * 7u) ^ static_cast<uint32_t>(folded) ^ (h >> 29);
    }
    ret(ctx, h);
}
