// sho patch 0310 (second decomp thread): float helpers for hand-written functions. Each is the very macro the
// recompiled code uses for that EE FPU instruction (ps2_runtime_macros.h), so the results are bit for bit the same.
// PS2RECOMP-QUIRK: these macros (base patch 0001, old 0127) work the result out on the host and round it to the
// nearest float. The real EE FPU always rounds toward zero (chops), so add / sub / mul / div / sqrt / rsqrt results can
// be one unit in the last place bigger in size on the PC. Every function using these is marked and listed in
// RECOMP_QUIRKS.md; switching these helpers to chopping is the one change once the tests no longer use PS2Recomp.
#pragma once
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <algorithm>
#include <bit>

// The names end in _s (the EE instruction's) so they never meet <cmath> overloads or Windows' min / max macros.
namespace ps2x_decomp_fpu
{
    inline float fbits(uint32_t bits) { return std::bit_cast<float>(bits); } // a float constant from its bits
    inline float add_s(float a, float b) { return FPU_ADD_S(a, b); }            // add.s
    inline float sub_s(float a, float b) { return FPU_SUB_S(a, b); }            // sub.s
    inline float mul_s(float a, float b) { return FPU_MUL_S(a, b); }            // mul.s
    inline float div_s(float a, float b) { return FPU_DIV_S(a, b); }            // div.s
    inline float sqrt_s(float a) { return FPU_SQRT_S(a); }                      // sqrt.s
    inline float rsqrt_s(float a, float b) { return FPU_RSQRT_S(a, b); }        // rsqrt.s: a / sqrt(b)
    inline float neg_s(float a) { return FPU_NEG_S(a); }                        // neg.s
    inline float abs_s(float a) { return FPU_ABS_S(a); }                        // abs.s
    inline float max_s(float a, float b) { return FPU_MAX_S(a, b); }            // max.s
    inline float min_s(float a, float b) { return FPU_MIN_S(a, b); }            // min.s
    inline bool lt_s(float a, float b) { return FPU_C_LT_S(a, b); }             // c.lt.s
    inline bool le_s(float a, float b) { return FPU_C_LE_S(a, b); }             // c.le.s
    inline bool eq_s(float a, float b) { return FPU_C_EQ_S(a, b); }             // c.eq.s
    // cvt.w.s as the recompiler emits it since sho patch 0127 (not FPU_CVT_W_S): truncates toward zero, and
    // exponents of 2^31 and up give INT32_MAX / INT32_MIN (the EE has no Inf/NaN)
    inline int32_t cvtws(float a)
    {
        const uint32_t bits = std::bit_cast<uint32_t>(a);
        return ((bits >> 23) & 0xFFu) >= 158u ? ((bits >> 31) ? static_cast<int32_t>(0x80000000u) : 0x7FFFFFFF)
                                              : static_cast<int32_t>(a);
    }
    inline float cvtsw(int32_t a) { return FPU_CVT_S_W(a); }                  // cvt.s.w
}
