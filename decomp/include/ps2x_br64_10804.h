// port 10804: 64-BIT BRANCH TESTS AS THE EE DOES THEM (12-19: "make sure our functions are PC equivalents of the
// PS2 ones"). bltz / bgez / blez / bgtz on the EE test the whole 64-bit register. PS2Recomp tested only the low 32 bits
// (GPR_S32), and the hand-written functions copied that so the old tests matched (RECOMP_QUIRKS.md: "the spots to switch
// to the real PS2 behaviour" once PS2Recomp is gone, which it is). br64(v) gives the register as the EE sees it; used
// only where the value really is 64 bits wide (64-bit stream positions, libgcc's unsigned conversions, the soft-float
// fraction difference, printf's %lld value, strtod's digits, the JPEG library's 64-bit sizes, the frame timer's ticks).
// For any value that is a sign-extended 32-bit number (every one the game meets in practice) the result is the same.
// PS2X_10804_OFF=1: the low 32 bits, as before.
#pragma once
#include <cstdint>
#include <cstdlib>

namespace ps2x_decomp
{
inline bool br64On10804()
{
    static const bool on = [] { const char *e = std::getenv("PS2X_10804_OFF"); return !(e && e[0] == '1'); }();
    return on;
}
inline int64_t br64(uint64_t v)
{
    return br64On10804() ? static_cast<int64_t>(v) : static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(v)));
}
inline int64_t br64(int64_t v) { return br64(static_cast<uint64_t>(v)); }
} // namespace ps2x_decomp
