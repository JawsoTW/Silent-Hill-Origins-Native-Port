// 0x24F218 InstallStringFuncs(): fills the function pointer table in the current record (0x730FC8 + 0xC4..0x107)
// with the string routines (newlib's strlen 0x312AE0, strcpy 0x3129C8, strncpy 0x312FA8, strncat 0x312C28, strcmp
// 0x31287C, strncmp 0x312DE0 and others, plus 0x24F0B0..0x24F168 of this file), in the original's order. Returns 1.
// (The original also saves and restores s0-s3 around it; they end as they were.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F218, InstallStringFuncs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static const uint32_t kTable[][2] = {
        {0xF4, 0x312AE0}, {0xF8, 0x24F120}, {0xFC, 0x24F168}, {0x100, 0x3174E8}, {0x104, 0x313F98},
        {0xC4, 0x313F10}, {0xC8, 0x314DA0}, {0xCC, 0x3129C8}, {0xD0, 0x312FA8}, {0xD4, 0x3125AC},
        {0xD8, 0x312C28}, {0xDC, 0x24F1E8}, {0xE0, 0x24F1B0}, {0xE4, 0x317470}, {0xE8, 0x31287C},
        {0xEC, 0x312DE0}, {0xF0, 0x24F0B0}};
    for (const auto &e : kTable)
        g.st32(0x730FC8u + e[0], e[1]);
    ret(ctx, 1);
}
