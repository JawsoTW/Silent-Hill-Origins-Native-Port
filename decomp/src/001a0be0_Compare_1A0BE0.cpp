// 0x1A0BE0 Compare_1A0BE0(_, x, hi, y, op t0): compares y with x (64-bit, signed) by the two-character operator
// at t0: "<=" y <= x, ">" y > x, "<" y < x, ">=" y >= x, "==", "!=", and "<>" x <= y <= hi; any other gives 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0BE0, Compare_1A0BE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t x = static_cast<int64_t>(reg64(ctx, 5)), hi = static_cast<int64_t>(reg64(ctx, 6));
    const int64_t y = static_cast<int64_t>(reg64(ctx, 7));
    const uint32_t op = g.ld16(reg(ctx, 8));
    setReg(ctx, 3, op);
    uint32_t r = 0;
    switch (op)
    {
    case 0x3D3C: r = x < y ? 0u : 1u; break;  // "<="
    case 0x3E: r = x < y ? 1u : 0u; break;    // ">"
    case 0x3C: r = y < x ? 1u : 0u; break;    // "<"
    case 0x3D3E: r = y < x ? 0u : 1u; break;  // ">="
    case 0x3D3D: r = x == y ? 1u : 0u; break; // "=="
    case 0x3D21: r = x != y ? 1u : 0u; break; // "!="
    case 0x3E3C:                              // "<>": a range
        r = (y < x || hi < y) ? 0u : 1u;
        setReg(ctx, 5, r);
        break;
    default: break;
    }
    ret(ctx, r);
}
