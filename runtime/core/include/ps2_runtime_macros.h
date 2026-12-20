#ifndef PS2_RUNTIME_MACROS_H
#define PS2_RUNTIME_MACROS_H
#include <cstdint>
#include <cmath>
#include <cstring>
#include <bit>
#include <cstdlib> // port 4701: getenv
#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(USE_SSE2NEON)
#include "sse2neon.h"
#else
#include <immintrin.h> // For SSE/AVX intrinsics
#endif

// sho patch 0102: the recompiled game code includes ps2_guest.h first (the header firewall); everything else gets
// the whole runtime as before
#ifndef PS2X_GUEST_TU
#include "ps2_runtime.h"
#endif

static inline int32_t Ps2ExtractEpi32(__m128i v, int index)
{
    switch (index & 3)
    {
    case 0:
        return _mm_extract_epi32(v, 0);
    case 1:
        return _mm_extract_epi32(v, 1);
    case 2:
        return _mm_extract_epi32(v, 2);
    default:
        return _mm_extract_epi32(v, 3);
    }
}

static inline int64_t Ps2ExtractEpi64(__m128i v, int index)
{
    if ((index & 1) == 0)
    {
        return _mm_cvtsi128_si64(v);
    }
    else
    {
        return _mm_extract_epi64(v, 1);
    }
}

static inline uint32_t ps2_clz32(uint32_t x)
{
    return static_cast<uint32_t>(std::countl_zero(x));
}

static inline uint64_t Ps2HiLoToU64(uint64_t hi, uint64_t lo)
{
    return ((hi & 0xFFFFFFFFull) << 32) | (lo & 0xFFFFFFFFull);
}

static inline uint64_t Ps2SignExt32ToU64(uint32_t v)
{
    return (uint64_t)(int64_t)(int32_t)v;
}

// PLZCW: Count leading bits that match the sign bit, minus 1.
// For positive values: count leading zeros minus 1 (excludes sign bit).
// For negative values: count leading ones minus 1 (excludes sign bit).
// Special cases: 0x00000000 -> 31, 0xFFFFFFFF -> 31.
static inline uint32_t ps2_plzcw32(uint32_t x)
{
    if (x == 0 || x == 0xFFFFFFFF)
        return 31;
    if (x & 0x80000000u)
        x = ~x; // If sign bit set, invert to count leading ones as zeros
    return static_cast<uint32_t>(std::countl_zero(x)) - 1;
}

#define PS2_BLENDV_PS(a, b, mask) _mm_blendv_ps((a), (b), (mask))
#define PS2_MIN_EPI32(a, b) _mm_min_epi32((a), (b))
#define PS2_MAX_EPI32(a, b) _mm_max_epi32((a), (b))
#define PS2_SHUFFLE_EPI8(v, mask) _mm_shuffle_epi8((v), (mask))

#define PS2_EXTRACT_EPI32(v, i) Ps2ExtractEpi32((v), (i))
#define PS2_EXTRACT_EPI64(v, i) Ps2ExtractEpi64((v), (i))

#define PS2_EXTRACT_EPI32_0(v) Ps2ExtractEpi32((v), 0)
#define PS2_EXTRACT_EPI32_1(v) Ps2ExtractEpi32((v), 1)
#define PS2_EXTRACT_EPI32_2(v) Ps2ExtractEpi32((v), 2)
#define PS2_EXTRACT_EPI32_3(v) Ps2ExtractEpi32((v), 3)

#define PS2_EXTRACT_EPI64_0(v) Ps2ExtractEpi64((v), 0)
#define PS2_EXTRACT_EPI64_1(v) Ps2ExtractEpi64((v), 1)

// Basic MIPS arithmetic operations
#define ADD32(a, b) ((uint32_t)((a) + (b)))
#define ADD32_OV(rs, rt, result32, overflow)              \
    do                                                    \
    {                                                     \
        int32_t _a = (int32_t)(rs);                       \
        int32_t _b = (int32_t)(rt);                       \
        int32_t _r = _a + _b;                             \
        overflow = (((_a ^ _b) >= 0) && ((_a ^ _r) < 0)); \
        result32 = (uint32_t)_r;                          \
    } while (0);
#define SUB32(a, b) ((uint32_t)((a) - (b)))
#define SUB32_OV(rs, rt, result32, overflow)             \
    do                                                   \
    {                                                    \
        int32_t _a = (int32_t)(rs);                      \
        int32_t _b = (int32_t)(rt);                      \
        int32_t _r = _a - _b;                            \
        overflow = (((_a ^ _b) < 0) && ((_a ^ _r) < 0)); \
        result32 = (uint32_t)_r;                         \
    } while (0);
#define MUL32(a, b) ((uint32_t)((a) * (b)))
#define DIV32(a, b) ((uint32_t)((a) / (b)))
#define AND32(a, b) ((uint32_t)((a) & (b)))
#define OR32(a, b) ((uint32_t)((a) | (b)))
#define XOR32(a, b) ((uint32_t)((a) ^ (b)))
#define NOR32(a, b) ((uint32_t)(~((a) | (b))))
#define SLL32(a, b) ((uint32_t)((a) << (b)))
#define SRL32(a, b) ((uint32_t)((a) >> (b)))
#define SRA32(a, b) ((uint32_t)((int32_t)(a) >> (b)))
#define SLT32(a, b) ((uint32_t)((int32_t)(a) < (int32_t)(b) ? 1 : 0))
#define SLTU32(a, b) ((uint32_t)((a) < (b) ? 1 : 0))

// PS2-specific 128-bit MMI operations
#define PS2_PEXTLW(a, b) _mm_unpacklo_epi32((__m128i)(b), (__m128i)(a))
#define PS2_PEXTUW(a, b) _mm_unpackhi_epi32((__m128i)(b), (__m128i)(a))
#define PS2_PEXTLH(a, b) _mm_unpacklo_epi16((__m128i)(b), (__m128i)(a))
#define PS2_PEXTUH(a, b) _mm_unpackhi_epi16((__m128i)(b), (__m128i)(a))
#define PS2_PEXTLB(a, b) _mm_unpacklo_epi8((__m128i)(b), (__m128i)(a))
#define PS2_PEXTUB(a, b) _mm_unpackhi_epi8((__m128i)(b), (__m128i)(a))
#define PS2_PADDW(a, b) _mm_add_epi32((__m128i)(a), (__m128i)(b))
#define PS2_PSUBW(a, b) _mm_sub_epi32((__m128i)(a), (__m128i)(b))
#define PS2_PMAXW(a, b) PS2_MAX_EPI32((__m128i)(a), (__m128i)(b))
#define PS2_PMINW(a, b) PS2_MIN_EPI32((__m128i)(a), (__m128i)(b))
#define PS2_PADDH(a, b) _mm_add_epi16((__m128i)(a), (__m128i)(b))
#define PS2_PSUBH(a, b) _mm_sub_epi16((__m128i)(a), (__m128i)(b))
#define PS2_PMAXH(a, b) _mm_max_epi16((__m128i)(a), (__m128i)(b))
#define PS2_PMINH(a, b) _mm_min_epi16((__m128i)(a), (__m128i)(b))
#define PS2_PADDB(a, b) _mm_add_epi8((__m128i)(a), (__m128i)(b))
#define PS2_PSUBB(a, b) _mm_sub_epi8((__m128i)(a), (__m128i)(b))
#define PS2_PAND(a, b) _mm_and_si128((__m128i)(a), (__m128i)(b))
#define PS2_POR(a, b) _mm_or_si128((__m128i)(a), (__m128i)(b))
#define PS2_PXOR(a, b) _mm_xor_si128((__m128i)(a), (__m128i)(b))
#define PS2_PNOR(a, b) _mm_xor_si128(_mm_or_si128((__m128i)(a), (__m128i)(b)), _mm_set1_epi32(0xFFFFFFFF))

// PS2 float semantics (EE FPU and VU0 macro mode). The PS2 format has no Inf, NaN or denormals:
//   - exponent 255 is an ordinary exponent, so 0x7F800000 is 2^128 and the largest value is 0x7FFFFFFF;
//   - exponent 0 is zero whatever the mantissa holds;
//   - a result of 2^129 or more saturates to +-0x7FFFFFFF, one below 2^-126 becomes +-0;
//   - x/0 gives +-0x7FFFFFFF.
// A host float cannot hold the exponent-255 values, so anything that touches them is computed in double.
// That path is rare and kept out of line; the inline part is the host operation and a range check.
// One case is left to the host: ADD.S/SUB.S/MUL.S and the vector operations do not look for an operand with
// exponent 0 and a non-zero mantissa, so it takes part with its tiny host value instead of as zero.
// Checked against the hardware results in ps2autotests (tests/cpu/ee_fpu).
#if defined(_MSC_VER)
#define PS2_FLOAT_NOINLINE __declspec(noinline)
#else
#define PS2_FLOAT_NOINLINE __attribute__((noinline))
#endif

constexpr uint32_t PS2_FLOAT_MAX_BITS = 0x7FFFFFFFu;
constexpr uint32_t PS2_FLOAT_EXP_MASK = 0x7F800000u;
constexpr uint32_t PS2_FLOAT_SIGN_MASK = 0x80000000u;

// True when a host float operation cannot be trusted with x: exponent 255, or exponent 0 with a mantissa.
inline bool ps2_fspecial(float x)
{
    const uint32_t t = std::bit_cast<uint32_t>(x) & 0x7FFFFFFFu;
    return t != 0u && (t - 0x00800000u) >= 0x7F000000u;
}

inline double ps2_to_double(float x)
{
    uint32_t b = std::bit_cast<uint32_t>(x);
    const uint32_t exponent = b & PS2_FLOAT_EXP_MASK;
    if (exponent == 0u)
        return static_cast<double>(std::bit_cast<float>(b & PS2_FLOAT_SIGN_MASK));
    if (exponent == PS2_FLOAT_EXP_MASK)
        return static_cast<double>(std::bit_cast<float>(b - 0x00800000u)) * 2.0;
    return static_cast<double>(x);
}

inline float ps2_from_double(double d)
{
    const double magnitude = std::fabs(d);
    const uint32_t sign = std::signbit(d) ? PS2_FLOAT_SIGN_MASK : 0u;
    if (magnitude >= 0x1p129)
        return std::bit_cast<float>(sign | PS2_FLOAT_MAX_BITS);
    if (magnitude < 0x1p-126)
        return std::bit_cast<float>(sign);
    if (magnitude >= 0x1p128)
    {
        // Convert one exponent lower, then put the exponent back as 255.
        const uint32_t b = std::bit_cast<uint32_t>(static_cast<float>(d * 0.5));
        if ((b & PS2_FLOAT_EXP_MASK) == PS2_FLOAT_EXP_MASK)
            return std::bit_cast<float>(sign | PS2_FLOAT_MAX_BITS);
        return std::bit_cast<float>(b + 0x00800000u);
    }
    // A value that rounds up to 2^128 comes out as the host's Inf pattern, which is 2^128 on the PS2.
    return static_cast<float>(d);
}

PS2_FLOAT_NOINLINE inline float ps2_fadd_slow(float a, float b)
{
    // Zero operands and results end up here too; the host result is right for them.
    const float r = a + b;
    if (!(ps2_fspecial(a) | ps2_fspecial(b) | ps2_fspecial(r)))
        return r;
    return ps2_from_double(ps2_to_double(a) + ps2_to_double(b));
}

PS2_FLOAT_NOINLINE inline float ps2_fsub_slow(float a, float b)
{
    // Zero operands and results end up here too; the host result is right for them.
    const float r = a - b;
    if (!(ps2_fspecial(a) | ps2_fspecial(b) | ps2_fspecial(r)))
        return r;
    return ps2_from_double(ps2_to_double(a) - ps2_to_double(b));
}

PS2_FLOAT_NOINLINE inline float ps2_fmul_slow(float a, float b)
{
    // Zero operands and results end up here too; the host result is right for them.
    const float r = a * b;
    if (!(ps2_fspecial(a) | ps2_fspecial(b) | ps2_fspecial(r)))
        return r;
    return ps2_from_double(ps2_to_double(a) * ps2_to_double(b));
}

// A zero divisor gives +-max with the sign of fs xor ft.
PS2_FLOAT_NOINLINE inline float ps2_fdiv_slow(float a, float b)
{
    const uint32_t ua = std::bit_cast<uint32_t>(a);
    const uint32_t ub = std::bit_cast<uint32_t>(b);
    if ((ub & PS2_FLOAT_EXP_MASK) == 0u)
        return std::bit_cast<float>(((ua ^ ub) & PS2_FLOAT_SIGN_MASK) | PS2_FLOAT_MAX_BITS);
    const float r = a / b;
    if (!(ps2_fspecial(a) | ps2_fspecial(b) | ps2_fspecial(r)))
        return r;
    return ps2_from_double(ps2_to_double(a) / ps2_to_double(b));
}

// sqrt(|ft|); the result is never negative, sqrt(-0) is +0.
PS2_FLOAT_NOINLINE inline float ps2_fsqrt_slow(float a)
{
    if ((std::bit_cast<uint32_t>(a) & PS2_FLOAT_EXP_MASK) == 0u)
        return 0.0f;
    return ps2_from_double(std::sqrt(std::fabs(ps2_to_double(a))));
}

// fs / sqrt(|ft|). The sign of ft is ignored everywhere, so a zero ft gives +-max with the sign of fs alone.
PS2_FLOAT_NOINLINE inline float ps2_frsqrt_slow(float a, float b)
{
    if ((std::bit_cast<uint32_t>(b) & PS2_FLOAT_EXP_MASK) == 0u)
        return std::bit_cast<float>((std::bit_cast<uint32_t>(a) & PS2_FLOAT_SIGN_MASK) | PS2_FLOAT_MAX_BITS);
    // The root is rounded to a float before the division, as on the hardware.
    const float root = ps2_from_double(std::sqrt(std::fabs(ps2_to_double(b))));
    return ps2_from_double(ps2_to_double(a) / static_cast<double>(root));
}

// True when a, b and the host result r are all normal numbers, so r is also the PS2 result.
inline bool ps2_fall_normal(float a, float b, float r)
{
    // Doubling drops the sign; adding one exponent step wraps exponent 255 round to 0 next to exponent 0.
    const uint32_t sa = std::bit_cast<uint32_t>(a) * 2u + 0x01000000u;
    const uint32_t sb = std::bit_cast<uint32_t>(b) * 2u + 0x01000000u;
    const uint32_t sr = std::bit_cast<uint32_t>(r) * 2u + 0x01000000u;
    uint32_t lowest = sa < sb ? sa : sb;
    lowest = lowest < sr ? lowest : sr;
    return lowest >= 0x02000000u;
}

// The same test on the result alone. An exponent-255 operand always leaves exponent 255 in the host result
// of an addition, subtraction or multiplication (Inf or NaN), so this finds those operands as well.
inline bool ps2_fnormal(float r)
{
    return (std::bit_cast<uint32_t>(r) * 2u + 0x01000000u) >= 0x02000000u;
}

inline float ps2_old_fadd(float a, float b)
{
    const float r = a + b;
    return ps2_fnormal(r) ? r : ps2_fadd_slow(a, b);
}

inline float ps2_old_fsub(float a, float b)
{
    const float r = a - b;
    return ps2_fnormal(r) ? r : ps2_fsub_slow(a, b);
}

inline float ps2_old_fmul(float a, float b)
{
    const float r = a * b;
    return ps2_fnormal(r) ? r : ps2_fmul_slow(a, b);
}

inline float ps2_old_fdiv(float a, float b)
{
    const float r = a / b;
    return ps2_fall_normal(a, b, r) ? r : ps2_fdiv_slow(a, b);
}

inline float ps2_old_fsqrt(float a)
{
    const float r = std::sqrt(a);
    return ps2_fall_normal(a, a, r) ? r : ps2_fsqrt_slow(a);
}

inline float ps2_old_frsqrt(float a, float b)
{
    const float r = a / std::sqrt(b);
    return ps2_fall_normal(a, b, r) ? r : ps2_frsqrt_slow(a, b);
}

// sho patch 4845b/4846: the EE FPU's own arithmetic, from the real PS2 test (11-27, ps2-hwtest-5000:
// FINDINGS_1127.md, 2,863 FPU results). Exponent 0 is zero (inputs and results); exponent 255 is an ordinary big
// number (0x7F800000 = 2^128); a result of 2^129 or more is +-0x7FFFFFFF, below 2^-126 +-0.
// - ADD / SUB: the smaller operand is cut to one bit below the larger one's last bit, then the sum is chopped.
//   With equal signs that is the host's chop (the game thread runs toward zero, 4700); with different signs it is
//   done here in integers.
// - MUL: the exact product chopped (the host's, 4700). The PS2's multiplier is sometimes 1 lower still (13 of 164
//   cases); not copied.
// - DIV, SQRT: rounded to NEAREST, not chopped. RSQRT = a / sqrt(b), both rounded to nearest.
// PS2X_4846_OFF=1: the old (0127 / 4700) way.
inline const bool g_ps2Fpu4846Off = [] { const char *e = std::getenv("PS2X_4846_OFF"); return e && e[0] == '1'; }();

constexpr uint32_t ps2_fexp(uint32_t x) { return (x >> 23) & 0xFFu; }
constexpr uint32_t ps2_fman(uint32_t x) { return (x & 0x7FFFFFu) | 0x800000u; }
constexpr uint32_t ps2_fpack(uint32_t sign, int32_t e, uint32_t m24)
{
    return e > 255 ? (sign | 0x7FFFFFFFu) : e < 1 ? sign : (sign | (static_cast<uint32_t>(e) << 23) | (m24 & 0x7FFFFFu));
}

inline uint32_t ps2_bits_add(uint32_t a, uint32_t b)
{
    uint32_t ea = ps2_fexp(a), eb = ps2_fexp(b);
    if (ea == 0u)
        return eb == 0u ? (a & b & 0x80000000u) : b;
    if (eb == 0u)
        return a;
    if ((a & 0x7FFFFFFFu) < (b & 0x7FFFFFFFu))
    {
        const uint32_t t = a; a = b; b = t;
        const uint32_t te = ea; ea = eb; eb = te;
    }
    const uint32_t sign = a & 0x80000000u;
    const uint32_t d = ea - eb;
    const uint64_t big = static_cast<uint64_t>(ps2_fman(a)) << 1;                     // the last bit is 2 here
    const uint64_t small = d > 26u ? 0u : (static_cast<uint64_t>(ps2_fman(b)) << 1) >> d; // cut one bit below it
    uint64_t r = ((a ^ b) & 0x80000000u) ? big - small : big + small;
    if (r == 0u)
        return 0u;
    // r's top bit to bit 24 (it is at 25 after a carry, lower after a cancellation)
    const int shift = 39 - std::countl_zero(r); // 64 - 25
    r = shift > 0 ? r >> shift : r << -shift;
    return ps2_fpack(sign, static_cast<int32_t>(ea) + shift, static_cast<uint32_t>(r >> 1));
}

inline uint32_t ps2_bits_mul(uint32_t a, uint32_t b)
{
    const uint32_t sign = (a ^ b) & 0x80000000u;
    const uint32_t ea = ps2_fexp(a), eb = ps2_fexp(b);
    if (ea == 0u || eb == 0u)
        return sign;
    uint64_t p = static_cast<uint64_t>(ps2_fman(a)) * ps2_fman(b);
    int32_t e = static_cast<int32_t>(ea) + static_cast<int32_t>(eb) - 127;
    if (p >= (1ull << 47)) { p >>= 24; ++e; } else p >>= 23;
    return ps2_fpack(sign, e, static_cast<uint32_t>(p));
}

inline uint32_t ps2_bits_div(uint32_t a, uint32_t b)
{
    const uint32_t sign = (a ^ b) & 0x80000000u;
    const uint32_t ea = ps2_fexp(a), eb = ps2_fexp(b);
    if (eb == 0u)
        return sign | 0x7FFFFFFFu;
    if (ea == 0u)
        return sign;
    uint64_t ma = ps2_fman(a);
    const uint64_t mb = ps2_fman(b);
    int32_t e = static_cast<int32_t>(ea) - static_cast<int32_t>(eb) + 127;
    if (ma < mb) { ma <<= 1; --e; }
    const uint64_t num = ma << 24;
    const uint64_t q = num / mb;                       // 25 bits: the mantissa and one more
    uint64_t m = q >> 1;
    if ((q & 1u) && ((num % mb) != 0u || (m & 1u)))   // to nearest (a tie cannot happen)
        ++m;
    if (m >= (1ull << 24)) { m >>= 1; ++e; }
    return ps2_fpack(sign, e, static_cast<uint32_t>(m));
}

inline uint32_t ps2_bits_sqrt(uint32_t a) // sqrt(|a|)
{
    const uint32_t ea = ps2_fexp(a);
    if (ea == 0u)
        return 0u;
    uint64_t m = ps2_fman(a);
    int32_t ue = static_cast<int32_t>(ea) - 127;
    if (ue & 1) { m <<= 1; --ue; }
    const uint64_t x = m << 25;                          // its root has 25 bits
    uint64_t r = static_cast<uint64_t>(std::sqrt(static_cast<double>(x)));
    while (r * r > x) --r;
    while ((r + 1u) * (r + 1u) <= x) ++r;
    uint64_t mm = r >> 1;
    int32_t e = ue / 2 + 127;
    if ((r & 1u) && (r * r != x || (mm & 1u)))
        ++mm;
    if (mm >= (1ull << 24)) { mm >>= 1; ++e; }
    return ps2_fpack(0u, e, static_cast<uint32_t>(mm));
}

// true when x has exponent 1..254 and the host can work with it as it is
inline bool ps2_fordinary(uint32_t x)
{
    return ((x & 0x7FFFFFFFu) - 0x00800000u) < 0x7F000000u;
}

// port 6002: SUBTRACTIONS ON THE HOST WHEN THE PS2'S CUT LOSES NOTHING. 4846 sent every add / sub whose signs differ
// (a subtraction: about half of them) through ps2_bits_add, done in integers, and a VU0 macro VADD / VSUB / VMADD /
// VMSUB with one such lane did all four lanes one at a time that way (RenderWare's matrix and vector maths: most of
// them). The PS2 cuts the smaller operand to one bit below the larger one's last bit, then chops the sum. When the
// bits it cuts are all 0 (the exponents differ by 0 or 1, or the smaller one's lowest d - 1 mantissa bits are 0), the
// cut changes nothing and the PS2's result is the exact difference chopped: what the host gives in the game thread's
// round-toward-zero (4700), as for the same-sign adds already. Those go to the host's add; the rest as before. The
// same bits in every case (checked against ps2_bits_add: every exponent gap 0..30 with random mantissas, cancellations
// to tiny and zero results, near-overflow results; tools/fpu_6002_check.cpp). PS2X_6002_OFF=1: as 4846.
inline const bool g_ps2Fpu6002Off = [] { const char *e = std::getenv("PS2X_6002_OFF"); return e && e[0] == '1'; }();

// a and b's magnitudes (both ordinary): true when the PS2's cut of the smaller one drops no 1 bit
inline bool ps2_fcut_exact6002(uint32_t a, uint32_t b)
{
    const uint32_t xa = a & 0x7FFFFFFFu, xb = b & 0x7FFFFFFFu;
    const uint32_t small = xa < xb ? xa : xb, big = xa < xb ? xb : xa;
    const uint32_t d = (big >> 23) - (small >> 23);
    if (d <= 1u)
        return true;
    if (d > 24u)
        return false;
    return (((small & 0x7FFFFFu) | 0x800000u) & ((1u << (d - 1u)) - 1u)) == 0u;
}

// the same for 4 lanes: a bit set (movemask order) for each lane whose cut would drop a 1 bit
inline int ps2_vcut_inexact6002(__m128 a, __m128 b)
{
    const __m128i absMask = _mm_set1_epi32(0x7FFFFFFF);
    const __m128i xa = _mm_and_si128(_mm_castps_si128(a), absMask), xb = _mm_and_si128(_mm_castps_si128(b), absMask);
    const __m128i aSmaller = _mm_cmpgt_epi32(xb, xa);
    const __m128i small = _mm_or_si128(_mm_and_si128(aSmaller, xa), _mm_andnot_si128(aSmaller, xb));
    const __m128i big = _mm_or_si128(_mm_and_si128(aSmaller, xb), _mm_andnot_si128(aSmaller, xa));
    const __m128i d = _mm_sub_epi32(_mm_srli_epi32(big, 23), _mm_srli_epi32(small, 23)); // 0..253
    // k = d - 1 kept in 0..23; 2^k made as a float's bits, then as an integer (exact for these)
    __m128i k = _mm_sub_epi32(d, _mm_set1_epi32(1));
    k = _mm_andnot_si128(_mm_cmpgt_epi32(_mm_setzero_si128(), k), k);
    const __m128i over = _mm_cmpgt_epi32(k, _mm_set1_epi32(23));
    k = _mm_or_si128(_mm_and_si128(over, _mm_set1_epi32(23)), _mm_andnot_si128(over, k));
    const __m128i pow2 = _mm_cvttps_epi32(_mm_castsi128_ps(_mm_add_epi32(_mm_slli_epi32(k, 23), _mm_set1_epi32(127 << 23))));
    const __m128i cutBits = _mm_and_si128(_mm_or_si128(_mm_and_si128(small, _mm_set1_epi32(0x7FFFFF)), _mm_set1_epi32(0x800000)),
                                          _mm_sub_epi32(pow2, _mm_set1_epi32(1)));
    const __m128i lost = _mm_or_si128(_mm_cmpgt_epi32(d, _mm_set1_epi32(24)),
                                      _mm_andnot_si128(_mm_cmpeq_epi32(cutBits, _mm_setzero_si128()), _mm_set1_epi32(-1)));
    return _mm_movemask_ps(_mm_castsi128_ps(lost));
}

inline float ps2_fadd(float a, float b)
{
    if (g_ps2Fpu4846Off)
        return ps2_old_fadd(a, b);
    const uint32_t ua = std::bit_cast<uint32_t>(a), ub = std::bit_cast<uint32_t>(b);
    if (ps2_fordinary(ua) && ps2_fordinary(ub) &&
        (((ua ^ ub) & 0x80000000u) == 0u || (!g_ps2Fpu6002Off && ps2_fcut_exact6002(ua, ub)))) // (port 6002: or a cut that loses nothing)
    {
        const float r = a + b;
        const uint32_t ur = std::bit_cast<uint32_t>(r);
        if (ps2_fordinary(ur) && (ur & 0x7FFFFFFFu) != 0x7F7FFFFFu) // (toward zero, an overflow stops at 0x7F7FFFFF)
            return r;
    }
    return std::bit_cast<float>(ps2_bits_add(ua, ub));
}

inline float ps2_fsub(float a, float b)
{
    if (g_ps2Fpu4846Off)
        return ps2_old_fsub(a, b);
    return ps2_fadd(a, std::bit_cast<float>(std::bit_cast<uint32_t>(b) ^ 0x80000000u));
}

inline float ps2_fmul(float a, float b)
{
    if (g_ps2Fpu4846Off)
        return ps2_old_fmul(a, b);
    const uint32_t ua = std::bit_cast<uint32_t>(a), ub = std::bit_cast<uint32_t>(b);
    if (ps2_fordinary(ua) && ps2_fordinary(ub))
    {
        const float r = a * b;
        const uint32_t ur = std::bit_cast<uint32_t>(r);
        if (ps2_fordinary(ur) && (ur & 0x7FFFFFFFu) != 0x7F7FFFFFu)
            return r;
    }
    return std::bit_cast<float>(ps2_bits_mul(ua, ub));
}

inline float ps2_fdiv(float a, float b)
{
    if (g_ps2Fpu4846Off)
        return ps2_old_fdiv(a, b);
    return std::bit_cast<float>(ps2_bits_div(std::bit_cast<uint32_t>(a), std::bit_cast<uint32_t>(b)));
}

inline float ps2_fsqrt(float a)
{
    if (g_ps2Fpu4846Off)
        return ps2_old_fsqrt(a);
    return std::bit_cast<float>(ps2_bits_sqrt(std::bit_cast<uint32_t>(a)));
}

inline float ps2_frsqrt(float a, float b)
{
    if (g_ps2Fpu4846Off)
        return ps2_old_frsqrt(a, b);
    return std::bit_cast<float>(ps2_bits_div(std::bit_cast<uint32_t>(a), ps2_bits_sqrt(std::bit_cast<uint32_t>(b))));
}

// sho patch 0127 (from PS2Recomp-Fixer / upstream PR #321): MAX.S and MIN.S order PS2 floats as sign-magnitude
// numbers. The EE has no NaN or Inf: an exponent-255 pattern (what ps2_fdiv returns for x / 0) is the largest
// magnitude, and any exponent-0 pattern is zero (the FPU flushes denormals).
inline int32_t ps2_fkey(float a)
{
    const uint32_t bits = std::bit_cast<uint32_t>(a);
    if ((bits & PS2_FLOAT_EXP_MASK) == 0u)
        return 0;
    const int32_t magnitude = static_cast<int32_t>(bits & ~PS2_FLOAT_SIGN_MASK);
    return (bits & PS2_FLOAT_SIGN_MASK) ? -magnitude : magnitude;
}

// The selected operand, an exponent-0 pattern flushed to a signed zero (PCSX2 MAX_S/MIN_S). A tie keeps the first.
inline float ps2_fflush(float a)
{
    const uint32_t bits = std::bit_cast<uint32_t>(a);
    return (bits & PS2_FLOAT_EXP_MASK) == 0u ? std::bit_cast<float>(bits & PS2_FLOAT_SIGN_MASK) : a;
}

// port 4846 (real PS2 test 11-27, 578 of 578 cases): MAX.S / MIN.S order the raw patterns as sign-magnitude
// numbers, exponent-0 patterns included (-0 below +0, 0x00000001 above +0), and give back the chosen operand's
// bits as they are. PS2X_4846_OFF=1: as 0127 (exponent 0 as zero, flushed).
inline int64_t ps2_fkey_raw(float a)
{
    const uint32_t bits = std::bit_cast<uint32_t>(a);
    const int64_t magnitude = static_cast<int64_t>(bits & ~PS2_FLOAT_SIGN_MASK);
    return (bits & PS2_FLOAT_SIGN_MASK) ? -magnitude - 1 : magnitude;
}

inline float ps2_fmax(float a, float b)
{
    if (!g_ps2Fpu4846Off)
        return ps2_fkey_raw(a) < ps2_fkey_raw(b) ? b : a;
    return ps2_fflush(ps2_fkey(a) < ps2_fkey(b) ? b : a);
}

inline float ps2_fmin(float a, float b)
{
    if (!g_ps2Fpu4846Off)
        return ps2_fkey_raw(b) < ps2_fkey_raw(a) ? b : a;
    return ps2_fflush(ps2_fkey(b) < ps2_fkey(a) ? b : a);
}

// sho patch 0127: VU MAX/MINI compare the raw lanes as integers, the larger magnitude winning among two negative
// values (PCSX2 VUops.cpp fp_max/fp_min). Exponent-255 lanes are numbers here too; nothing is flushed.
inline __m128 ps2_vu_max_ps(__m128 a, __m128 b)
{
    const __m128i ai = _mm_castps_si128(a);
    const __m128i bi = _mm_castps_si128(b);
    const __m128i bothNegative = _mm_srai_epi32(_mm_and_si128(ai, bi), 31);
    return _mm_castsi128_ps(_mm_blendv_epi8(_mm_max_epi32(ai, bi), _mm_min_epi32(ai, bi), bothNegative));
}

inline __m128 ps2_vu_min_ps(__m128 a, __m128 b)
{
    const __m128i ai = _mm_castps_si128(a);
    const __m128i bi = _mm_castps_si128(b);
    const __m128i bothNegative = _mm_srai_epi32(_mm_and_si128(ai, bi), 31);
    return _mm_castsi128_ps(_mm_blendv_epi8(_mm_min_epi32(ai, bi), _mm_max_epi32(ai, bi), bothNegative));
}

enum class Ps2VecOp
{
    Add,
    Sub,
    Mul
};

// Lane by lane through the scalar helpers; only reached when a result lane has exponent 255.
PS2_FLOAT_NOINLINE inline __m128 ps2_vslow(__m128 a, __m128 b, Ps2VecOp op)
{
    alignas(16) float la[4], lb[4], lr[4];
    _mm_store_ps(la, a);
    _mm_store_ps(lb, b);
    for (int i = 0; i < 4; ++i)
    {
        switch (op)
        {
        case Ps2VecOp::Add:
            lr[i] = ps2_fadd_slow(la[i], lb[i]);
            break;
        case Ps2VecOp::Sub:
            lr[i] = ps2_fsub_slow(la[i], lb[i]);
            break;
        default:
            lr[i] = ps2_fmul_slow(la[i], lb[i]);
            break;
        }
    }
    return _mm_load_ps(lr);
}

// r is the host result of a op b. As in ps2_fnormal, testing r alone finds every lane that needs the double
// path. Results with exponent 0 are flushed to +-0.
inline __m128 ps2_vfinish(__m128 a, __m128 b, __m128 r, Ps2VecOp op)
{
    const __m128i expMask = _mm_set1_epi32(0x7F800000);
    const __m128i rexp = _mm_and_si128(_mm_castps_si128(r), expMask);
    if (_mm_movemask_epi8(_mm_cmpeq_epi32(rexp, expMask)) != 0)
        return ps2_vslow(a, b, op);
    const __m128i flush = _mm_and_si128(_mm_cmpeq_epi32(rexp, _mm_setzero_si128()), _mm_set1_epi32(0x7FFFFFFF));
    return _mm_castsi128_ps(_mm_andnot_si128(flush, _mm_castps_si128(r)));
}

// port 4846: lanes the host cannot do the PS2's way (see ps2_fadd): a non-ordinary number in or out (exponent 0 or
// 255, or an overflow stopped at 0x7F7FFFFF by the chop), and for add / sub a lane whose signs differ.
inline int ps2_vbad_lanes(__m128 x, bool result)
{
    const __m128i t = _mm_sub_epi32(_mm_and_si128(_mm_castps_si128(x), _mm_set1_epi32(0x7FFFFFFF)), _mm_set1_epi32(0x00800000));
    const __m128i bad = _mm_or_si128(_mm_cmpgt_epi32(_mm_setzero_si128(), t),
                                     _mm_cmpgt_epi32(t, _mm_set1_epi32(result ? 0x7EFFFFFE : 0x7EFFFFFF)));
    return _mm_movemask_ps(_mm_castsi128_ps(bad));
}

PS2_FLOAT_NOINLINE inline __m128 ps2_vlanes(__m128 a, __m128 b, Ps2VecOp op)
{
    alignas(16) float la[4], lb[4], lr[4];
    _mm_store_ps(la, a);
    _mm_store_ps(lb, b);
    for (int i = 0; i < 4; ++i)
        lr[i] = op == Ps2VecOp::Add ? ps2_fadd(la[i], lb[i]) : op == Ps2VecOp::Sub ? ps2_fsub(la[i], lb[i]) : ps2_fmul(la[i], lb[i]);
    return _mm_load_ps(lr);
}

inline __m128 ps2_vadd(__m128 a, __m128 b)
{
    const __m128 r = _mm_add_ps(a, b);
    if (g_ps2Fpu4846Off)
        return ps2_vfinish(a, b, r, Ps2VecOp::Add);
    const int differ = _mm_movemask_ps(_mm_xor_ps(a, b));
    const int bad = ps2_vbad_lanes(a, false) | ps2_vbad_lanes(b, false) | ps2_vbad_lanes(r, true);
    if ((differ | bad) == 0)
        return r;
    if (bad == 0 && !g_ps2Fpu6002Off && (ps2_vcut_inexact6002(a, b) & differ) == 0) // port 6002: the subtracting lanes exact
        return r;
    return ps2_vlanes(a, b, Ps2VecOp::Add);
}

inline __m128 ps2_vsub(__m128 a, __m128 b)
{
    const __m128 r = _mm_sub_ps(a, b);
    if (g_ps2Fpu4846Off)
        return ps2_vfinish(a, b, r, Ps2VecOp::Sub);
    const int differ = _mm_movemask_ps(_mm_xor_ps(a, b)) ^ 0xF; // (the lanes that subtract)
    const int bad = ps2_vbad_lanes(a, false) | ps2_vbad_lanes(b, false) | ps2_vbad_lanes(r, true);
    if ((differ | bad) == 0)
        return r;
    if (bad == 0 && !g_ps2Fpu6002Off && (ps2_vcut_inexact6002(a, b) & differ) == 0) // port 6002: the subtracting lanes exact
        return r;
    return ps2_vlanes(a, b, Ps2VecOp::Sub);
}

inline __m128 ps2_vmul(__m128 a, __m128 b)
{
    const __m128 r = _mm_mul_ps(a, b);
    if (g_ps2Fpu4846Off)
        return ps2_vfinish(a, b, r, Ps2VecOp::Mul);
    if ((ps2_vbad_lanes(a, false) | ps2_vbad_lanes(b, false) | ps2_vbad_lanes(r, true)) == 0)
        return r;
    return ps2_vlanes(a, b, Ps2VecOp::Mul);
}

// PS2 VU (Vector Unit) operations
#define PS2_VADD(a, b) ps2_vadd((__m128)(a), (__m128)(b))
#define PS2_VSUB(a, b) ps2_vsub((__m128)(a), (__m128)(b))
#define PS2_VMUL(a, b) ps2_vmul((__m128)(a), (__m128)(b))
#define PS2_VDIV(a, b) _mm_div_ps((__m128)(a), (__m128)(b))
#define PS2_VMULQ(a, q) _mm_mul_ps((__m128)(a), _mm_set1_ps(q))
#define PS2_VBLEND(a, b, mask) PS2_BLENDV_PS((__m128)(a), (__m128)(b), (__m128)(mask))

// Memory access helpers - Hybrid Fast/Slow Path
// Fast path: Direct RDRAM access (masked).
// Slow path: Full runtime->Load/Store

static inline bool Ps2FastRangeIsContiguous(uint32_t offset, uint32_t bytes)
{
    return offset <= (g_ps2xRamBytes9711 - bytes); // port 9711
}

static inline uint8_t Ps2FastRead8(const uint8_t *rdram, uint32_t addr)
{
    return rdram[ps2xRamOff9711(addr)];
}

static inline uint16_t Ps2FastRead16(const uint8_t *rdram, uint32_t addr)
{
    const uint32_t offset = ps2xRamOff9711(addr); // port 9711
    if (!Ps2FastRangeIsContiguous(offset, sizeof(uint16_t)))
    {
        uint8_t wrapped[sizeof(uint16_t)];
        for (uint32_t i = 0; i < sizeof(uint16_t); ++i)
        {
            wrapped[i] = rdram[ps2xRamOff9711(offset + i)];
        }
        uint16_t value;
        std::memcpy(&value, wrapped, sizeof(value));
        return value;
    }

    uint16_t value;
    std::memcpy(&value, rdram + offset, sizeof(value));
    return value;
}

static inline uint32_t Ps2FastRead32(const uint8_t *rdram, uint32_t addr)
{
    const uint32_t offset = ps2xRamOff9711(addr); // port 9711
    if (!Ps2FastRangeIsContiguous(offset, sizeof(uint32_t)))
    {
        uint8_t wrapped[sizeof(uint32_t)];
        for (uint32_t i = 0; i < sizeof(uint32_t); ++i)
        {
            wrapped[i] = rdram[ps2xRamOff9711(offset + i)];
        }
        uint32_t value;
        std::memcpy(&value, wrapped, sizeof(value));
        return value;
    }

    uint32_t value;
    std::memcpy(&value, rdram + offset, sizeof(value));
    return value;
}

static inline uint64_t Ps2FastRead64(const uint8_t *rdram, uint32_t addr)
{
    const uint32_t offset = ps2xRamOff9711(addr); // port 9711
    if (!Ps2FastRangeIsContiguous(offset, sizeof(uint64_t)))
    {
        uint8_t wrapped[sizeof(uint64_t)];
        for (uint32_t i = 0; i < sizeof(uint64_t); ++i)
        {
            wrapped[i] = rdram[ps2xRamOff9711(offset + i)];
        }
        uint64_t value;
        std::memcpy(&value, wrapped, sizeof(value));
        return value;
    }

    uint64_t value;
    std::memcpy(&value, rdram + offset, sizeof(value));
    return value;
}

static inline __m128i Ps2FastRead128(const uint8_t *rdram, uint32_t addr)
{
    const uint32_t offset = ps2xRamOff9711(addr); // port 9711
    if (!Ps2FastRangeIsContiguous(offset, sizeof(__m128i)))
    {
        alignas(16) uint8_t wrapped[sizeof(__m128i)];
        for (uint32_t i = 0; i < sizeof(__m128i); ++i)
        {
            wrapped[i] = rdram[ps2xRamOff9711(offset + i)];
        }
        __m128i value;
        std::memcpy(&value, wrapped, sizeof(value));
        return value;
    }

    __m128i value;
    std::memcpy(&value, rdram + offset, sizeof(value));
    return value;
}

static inline void Ps2FastWrite8(uint8_t *rdram, uint32_t addr, uint8_t value)
{
    rdram[ps2xRamOff9711(addr)] = value;
}

static inline void Ps2FastWrite16(uint8_t *rdram, uint32_t addr, uint16_t value)
{
    const uint32_t offset = ps2xRamOff9711(addr); // port 9711
    if (!Ps2FastRangeIsContiguous(offset, sizeof(uint16_t)))
    {
        uint8_t wrapped[sizeof(uint16_t)];
        std::memcpy(wrapped, &value, sizeof(value));
        for (uint32_t i = 0; i < sizeof(uint16_t); ++i)
        {
            rdram[ps2xRamOff9711(offset + i)] = wrapped[i];
        }
        return;
    }
    std::memcpy(rdram + offset, &value, sizeof(value));
}

static inline void Ps2FastWrite32(uint8_t *rdram, uint32_t addr, uint32_t value)
{
    const uint32_t offset = ps2xRamOff9711(addr); // port 9711
    if (!Ps2FastRangeIsContiguous(offset, sizeof(uint32_t)))
    {
        uint8_t wrapped[sizeof(uint32_t)];
        std::memcpy(wrapped, &value, sizeof(value));
        for (uint32_t i = 0; i < sizeof(uint32_t); ++i)
        {
            rdram[ps2xRamOff9711(offset + i)] = wrapped[i];
        }
        return;
    }
    std::memcpy(rdram + offset, &value, sizeof(value));
}

static inline void Ps2FastWrite64(uint8_t *rdram, uint32_t addr, uint64_t value)
{
    const uint32_t offset = ps2xRamOff9711(addr); // port 9711
    if (!Ps2FastRangeIsContiguous(offset, sizeof(uint64_t)))
    {
        uint8_t wrapped[sizeof(uint64_t)];
        std::memcpy(wrapped, &value, sizeof(value));
        for (uint32_t i = 0; i < sizeof(uint64_t); ++i)
        {
            rdram[ps2xRamOff9711(offset + i)] = wrapped[i];
        }
        return;
    }
    std::memcpy(rdram + offset, &value, sizeof(value));
}

static inline void Ps2FastWrite128(uint8_t *rdram, uint32_t addr, __m128i value)
{
    const uint32_t offset = ps2xRamOff9711(addr); // port 9711
    if (!Ps2FastRangeIsContiguous(offset, sizeof(__m128i)))
    {
        alignas(16) uint8_t wrapped[sizeof(__m128i)];
        std::memcpy(wrapped, &value, sizeof(value));
        for (uint32_t i = 0; i < sizeof(__m128i); ++i)
        {
            rdram[ps2xRamOff9711(offset + i)] = wrapped[i];
        }
        return;
    }
    std::memcpy(rdram + offset, &value, sizeof(value));
}

#define FAST_READ8(addr) Ps2FastRead8(rdram, (uint32_t)(addr))
#define FAST_READ16(addr) Ps2FastRead16(rdram, (uint32_t)(addr))
#define FAST_READ32(addr) Ps2FastRead32(rdram, (uint32_t)(addr))
#define FAST_READ64(addr) Ps2FastRead64(rdram, (uint32_t)(addr))
#define FAST_READ128(addr) Ps2FastRead128(rdram, (uint32_t)(addr))

#define FAST_WRITE8(addr, val) Ps2FastWrite8(rdram, (uint32_t)(addr), (uint8_t)(val))
#define FAST_WRITE16(addr, val) Ps2FastWrite16(rdram, (uint32_t)(addr), (uint16_t)(val))
#define FAST_WRITE32(addr, val) Ps2FastWrite32(rdram, (uint32_t)(addr), (uint32_t)(val))
#define FAST_WRITE64(addr, val) Ps2FastWrite64(rdram, (uint32_t)(addr), (uint64_t)(val))
#define FAST_WRITE128(addr, val) Ps2FastWrite128(rdram, (uint32_t)(addr), (val))

#define READ8(addr) ([&]() -> uint8_t {                       \
    uint32_t _addr = (uint32_t)(addr);                        \
    return PS2Runtime::isSpecialAddress(_addr)                \
        ? runtime->Load8(rdram, ctx, _addr)                   \
        : FAST_READ8(_addr); }())

#define READ16(addr) ([&]() -> uint16_t {                     \
    uint32_t _addr = (uint32_t)(addr);                        \
    return PS2Runtime::isSpecialAddress(_addr)                \
        ? runtime->Load16(rdram, ctx, _addr)                  \
        : FAST_READ16(_addr); }())

#define READ32(addr) ([&]() -> uint32_t {                     \
    uint32_t _addr = (uint32_t)(addr);                        \
    return PS2Runtime::isSpecialAddress(_addr)                \
        ? runtime->Load32(rdram, ctx, _addr)                  \
        : FAST_READ32(_addr); }())

#define READ64(addr) ([&]() -> uint64_t {                     \
    uint32_t _addr = (uint32_t)(addr);                        \
    return PS2Runtime::isSpecialAddress(_addr)                \
        ? runtime->Load64(rdram, ctx, _addr)                  \
        : FAST_READ64(_addr); }())

#define READ128(addr) ([&]() -> __m128i {                     \
    uint32_t _addr = (uint32_t)(addr);                        \
    return PS2Runtime::isSpecialAddress(_addr)                \
        ? runtime->Load128(rdram, ctx, _addr)                 \
        : FAST_READ128(_addr); }())

#define WRITE8(addr, val)                                                            \
    do                                                                               \
    {                                                                                \
        uint32_t _addr = (addr);                                                     \
        if (PS2Runtime::isSpecialAddress(_addr))                                     \
            runtime->Store8(rdram, ctx, _addr, (val));                               \
        else                                                                         \
        {                                                                            \
            ps2TraceGuestWrite(rdram, _addr, 1u, (uint8_t)(val), 0u, "WRITE8", ctx); \
            FAST_WRITE8(_addr, (val));                                               \
        }                                                                            \
    } while (0)

#define WRITE16(addr, val)                                                             \
    do                                                                                 \
    {                                                                                  \
        uint32_t _addr = (addr);                                                       \
        if (PS2Runtime::isSpecialAddress(_addr))                                       \
            runtime->Store16(rdram, ctx, _addr, (val));                                \
        else                                                                           \
        {                                                                              \
            ps2TraceGuestWrite(rdram, _addr, 2u, (uint16_t)(val), 0u, "WRITE16", ctx); \
            FAST_WRITE16(_addr, (val));                                                \
        }                                                                              \
    } while (0)

#define WRITE32(addr, val)                                                             \
    do                                                                                 \
    {                                                                                  \
        uint32_t _addr = (addr);                                                       \
        if (PS2Runtime::isSpecialAddress(_addr))                                       \
            runtime->Store32(rdram, ctx, _addr, (val));                                \
        else                                                                           \
        {                                                                              \
            ps2TraceGuestWrite(rdram, _addr, 4u, (uint32_t)(val), 0u, "WRITE32", ctx); \
            FAST_WRITE32(_addr, (val));                                                \
        }                                                                              \
    } while (0)

#define WRITE64(addr, val)                                                             \
    do                                                                                 \
    {                                                                                  \
        uint32_t _addr = (addr);                                                       \
        if (PS2Runtime::isSpecialAddress(_addr))                                       \
            runtime->Store64(rdram, ctx, _addr, (val));                                \
        else                                                                           \
        {                                                                              \
            ps2TraceGuestWrite(rdram, _addr, 8u, (uint64_t)(val), 0u, "WRITE64", ctx); \
            FAST_WRITE64(_addr, (val));                                                \
        }                                                                              \
    } while (0)

#define WRITE128(addr, val)                                                          \
    do                                                                               \
    {                                                                                \
        uint32_t _addr = (addr);                                                     \
        __m128i _value = (val);                                                      \
        if (PS2Runtime::isSpecialAddress(_addr))                                     \
            runtime->Store128(rdram, ctx, _addr, _value);                            \
        else                                                                         \
        {                                                                            \
            const uint64_t _lo = static_cast<uint64_t>(PS2_EXTRACT_EPI64_0(_value)); \
            const uint64_t _hi = static_cast<uint64_t>(PS2_EXTRACT_EPI64_1(_value)); \
            ps2TraceGuestWrite(rdram, _addr, 16u, _lo, _hi, "WRITE128", ctx);        \
            FAST_WRITE128(_addr, _value);                                            \
        }                                                                            \
    } while (0)

// Packed Compare Greater Than (PCGT)
#define PS2_PCGTW(a, b) _mm_cmpgt_epi32((__m128i)(a), (__m128i)(b))
#define PS2_PCGTH(a, b) _mm_cmpgt_epi16((__m128i)(a), (__m128i)(b))
#define PS2_PCGTB(a, b) _mm_cmpgt_epi8((__m128i)(a), (__m128i)(b))

// Packed Add with Signed Saturation Word (PADDSW)
inline __m128i ps2_paddsw(__m128i a, __m128i b)
{

    __m128i sum = _mm_add_epi32(a, b);
    // Check for over/underflow. Clamp to either INT32_MIN/INT32_MAX.
    __m128i overflow = _mm_and_si128(_mm_xor_si128(a, sum),
                                     _mm_xor_si128(b, sum));
    // Extract input sign.
    overflow = _mm_srai_epi32(overflow, 31);
    __m128i input_sign = _mm_srai_epi32(a, 31);
    // Select saturation value based on overflow sign.
    #if defined(__SSE4_1__)
    __m128i sat = _mm_blendv_epi8(
        _mm_set1_epi32(INT32_MAX),
        _mm_set1_epi32(INT32_MIN),
        input_sign);
    return _mm_blendv_epi8(sum, sat, overflow);
    #else
    __m128i sat = _mm_or_si128(_mm_and_si128(input_sign, _mm_set1_epi32(INT32_MIN)),
                               _mm_andnot_si128(input_sign, _mm_set1_epi32(INT32_MAX)));
    return _mm_or_si128(_mm_and_si128(overflow, sat),
                        _mm_andnot_si128(overflow, sum));
    #endif
}
#define PS2_PADDSW(a, b) ps2_paddsw((__m128i)(a), (__m128i)(b))

// Packed Subtract with Signed Saturation Word (PSUBSW)
inline __m128i ps2_psubsw(__m128i a, __m128i b)
{
    __m128i diff = _mm_sub_epi32(a, b);
    // Check for over/underflow. Clamp to either INT32_MIN/INT32_MAX.
    __m128i overflow = _mm_and_si128(_mm_xor_si128(a, b),
                                     _mm_xor_si128(a, diff));
    // Extract input sign.
    overflow = _mm_srai_epi32(overflow, 31);
    __m128i input_sign = _mm_srai_epi32(a, 31);
    // Select saturation value based on overflow sign.
    #if defined(__SSE4_1__)
    __m128i sat = _mm_blendv_epi8(
        _mm_set1_epi32(INT32_MAX),
        _mm_set1_epi32(INT32_MIN),
        input_sign);
    return _mm_blendv_epi8(diff, sat, overflow);
    #else
    __m128i sat = _mm_or_si128(_mm_and_si128(input_sign, _mm_set1_epi32(INT32_MIN)),
                               _mm_andnot_si128(input_sign, _mm_set1_epi32(INT32_MAX)));
    return _mm_or_si128(_mm_and_si128(overflow, sat),
                        _mm_andnot_si128(overflow, diff));
    #endif

}
#define PS2_PSUBSW(a, b) ps2_psubsw((__m128i)(a), (__m128i)(b))

// Packed Compare Equal (PCEQ)
#define PS2_PCEQW(a, b) _mm_cmpeq_epi32((__m128i)(a), (__m128i)(b))
#define PS2_PCEQH(a, b) _mm_cmpeq_epi16((__m128i)(a), (__m128i)(b))
#define PS2_PCEQB(a, b) _mm_cmpeq_epi8((__m128i)(a), (__m128i)(b))

// Packed Absolute (PABS)
#define PS2_PABSW(a) _mm_abs_epi32((__m128i)(a))
#define PS2_PABSH(a) _mm_abs_epi16((__m128i)(a))
#define PS2_PABSB(a) _mm_abs_epi8((__m128i)(a))

// Packed Pack (PPAC) - Packs larger elements into smaller ones
inline __m128i ps2_paddu32(__m128i a, __m128i b)
{
    __m128i sum = _mm_add_epi32(a, b);
    __m128i overflow = _mm_cmpgt_epi32(_mm_xor_si128(a, _mm_set1_epi32(INT32_MIN)),
                                       _mm_xor_si128(sum, _mm_set1_epi32(INT32_MIN)));
    return _mm_or_si128(sum, overflow); // overflow lanes become all-1s
}
inline __m128i ps2_psubu32(__m128i a, __m128i b)
{
    __m128i diff = _mm_sub_epi32(a, b);
    // Underflow if a < b (unsigned). Clamp to 0.
    __m128i underflow = _mm_cmpgt_epi32(_mm_xor_si128(b, _mm_set1_epi32(INT32_MIN)),
                                        _mm_xor_si128(a, _mm_set1_epi32(INT32_MIN)));
    return _mm_andnot_si128(underflow, diff); // underflow lanes become 0
}

inline __m128i ps2_ppacw(__m128i rs, __m128i rt)
{
    // rs = [rs3 rs2 rs1 rs0], rt = [rt3 rt2 rt1 rt0]
    return _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(rt), _mm_castsi128_ps(rs), _MM_SHUFFLE(2, 0, 2, 0)));
}
#define PS2_PPACW(a, b) ps2_ppacw((__m128i)(a), (__m128i)(b))

inline __m128i ps2_ppach(__m128i rs, __m128i rt)
{
    const __m128i mask = _mm_setr_epi8(
        0, 1, 4, 5, 8, 9, 12, 13,  // from rt: halfwords 0,2,4,6
        0, 1, 4, 5, 8, 9, 12, 13); // from rs: halfwords 0,2,4,6
    __m128i lo = _mm_shuffle_epi8(rt, mask);
    __m128i hi = _mm_shuffle_epi8(rs, mask);
    return _mm_unpacklo_epi64(lo, hi);
}
#define PS2_PPACH(a, b) ps2_ppach((__m128i)(a), (__m128i)(b))

inline __m128i ps2_ppacb(__m128i rs, __m128i rt)
{
    const __m128i mask = _mm_setr_epi8(
        0, 2, 4, 6, 8, 10, 12, 14,  // from rt: bytes 0,2,4,6,8,10,12,14
        0, 2, 4, 6, 8, 10, 12, 14); // from rs
    __m128i lo = _mm_shuffle_epi8(rt, mask);
    __m128i hi = _mm_shuffle_epi8(rs, mask);
    return _mm_unpacklo_epi64(lo, hi);
}
#define PS2_PPACB(a, b) ps2_ppacb((__m128i)(a), (__m128i)(b))

// Packed Interleave (PINT)
#define PS2_PINTH(a, b) _mm_unpacklo_epi16(_mm_shuffle_epi32((__m128i)(b), _MM_SHUFFLE(3, 2, 1, 0)), _mm_shuffle_epi32((__m128i)(a), _MM_SHUFFLE(3, 2, 1, 0)))
#define PS2_PINTEH(a, b) _mm_unpackhi_epi16(_mm_shuffle_epi32((__m128i)(b), _MM_SHUFFLE(3, 2, 1, 0)), _mm_shuffle_epi32((__m128i)(a), _MM_SHUFFLE(3, 2, 1, 0)))

// Packed Multiply-Add (PMADD)
#define PS2_PMADDW(a, b) _mm_add_epi32(_mm_mullo_epi32(_mm_shuffle_epi32((__m128i)(a), _MM_SHUFFLE(1, 0, 3, 2)), _mm_shuffle_epi32((__m128i)(b), _MM_SHUFFLE(1, 0, 3, 2))), _mm_mullo_epi32(_mm_shuffle_epi32((__m128i)(a), _MM_SHUFFLE(3, 2, 1, 0)), _mm_shuffle_epi32((__m128i)(b), _MM_SHUFFLE(3, 2, 1, 0))))

// Packed Variable Shifts
#define PS2_PSLLVW(a, b) _mm_custom_sllv_epi32((__m128i)(a), (__m128i)(b))
#define PS2_PSRLVW(a, b) _mm_custom_srlv_epi32((__m128i)(a), (__m128i)(b))
#define PS2_PSRAVW(a, b) _mm_custom_srav_epi32((__m128i)(a), (__m128i)(b))

inline __m128i _mm_custom_sllv_epi32(__m128i a, __m128i count)
{
    alignas(16) int32_t a_arr[4];
    alignas(16) int32_t count_arr[4];
    alignas(16) int32_t result[4];

    std::memcpy(a_arr, &a, sizeof(a));
    std::memcpy(count_arr, &count, sizeof(count));

    for (int i = 0; i < 4; i++)
    {
        result[i] = a_arr[i] << (count_arr[i] & 0x1F);
    }

    __m128i out;
    std::memcpy(&out, result, sizeof(out));
    return out;
}

inline __m128i _mm_custom_srlv_epi32(__m128i a, __m128i count)
{
    int32_t a_arr[4], count_arr[4], result[4];
    _mm_storeu_si128((__m128i *)a_arr, a);
    _mm_storeu_si128((__m128i *)count_arr, count);
    for (int i = 0; i < 4; i++)
    {
        result[i] = (uint32_t)a_arr[i] >> (count_arr[i] & 0x1F);
    }
    return _mm_loadu_si128((__m128i *)result);
}

inline __m128i _mm_custom_srav_epi32(__m128i a, __m128i count)
{
    int32_t a_arr[4], count_arr[4], result[4];
    _mm_storeu_si128((__m128i *)a_arr, a);
    _mm_storeu_si128((__m128i *)count_arr, count);
    for (int i = 0; i < 4; i++)
    {
        result[i] = a_arr[i] >> (count_arr[i] & 0x1F);
    }
    return _mm_loadu_si128((__m128i *)result);
}

// PMFHL function implementations
inline __m128i ps2_u64_to_epi64_pair(uint64_t value)
{
    return _mm_set1_epi64x(static_cast<long long>(value));
}

#define PS2_PMFHL_LW(hi, lo) _mm_unpacklo_epi64(ps2_u64_to_epi64_pair(lo), ps2_u64_to_epi64_pair(hi))
#define PS2_PMFHL_UW(hi, lo) _mm_unpackhi_epi64(ps2_u64_to_epi64_pair(lo), ps2_u64_to_epi64_pair(hi))
#define PS2_PMFHL_SLW(hi, lo) _mm_packs_epi32(ps2_u64_to_epi64_pair(lo), ps2_u64_to_epi64_pair(hi))
#define PS2_PMFHL_LH(hi, lo) _mm_shuffle_epi32(_mm_packs_epi32(ps2_u64_to_epi64_pair(lo), ps2_u64_to_epi64_pair(hi)), _MM_SHUFFLE(3, 1, 2, 0))
#define PS2_PMFHL_SH(hi, lo) _mm_shufflehi_epi16(_mm_shufflelo_epi16(_mm_packs_epi32(ps2_u64_to_epi64_pair(lo), ps2_u64_to_epi64_pair(hi)), _MM_SHUFFLE(3, 1, 2, 0)), _MM_SHUFFLE(3, 1, 2, 0))

// FPU (COP1) operations
#define FPU_SET_ACC(ctx, res) (ctx->f_acc = res)
#define FPU_ADD_S(a, b) ps2_fadd((float)(a), (float)(b))
#define FPU_SUB_S(a, b) ps2_fsub((float)(a), (float)(b))
#define FPU_MUL_S(a, b) ps2_fmul((float)(a), (float)(b))
#define FPU_DIV_S(a, b) ps2_fdiv((float)(a), (float)(b))
#define FPU_RSQRT_S(a, b) ps2_frsqrt((float)(a), (float)(b))
#define FPU_SQRT_S(a) ps2_fsqrt((float)(a))
#define FPU_ABS_S(a) fabsf((float)(a))
#define FPU_MOV_S(a) ((float)(a))
#define FPU_NEG_S(a) (-(float)(a))
#define FPU_ROUND_L_S(a) ((int64_t)roundf((float)(a)))
#define FPU_TRUNC_L_S(a) ((int64_t)(float)(a))
#define FPU_CEIL_L_S(a) ((int64_t)ceilf((float)(a)))
#define FPU_FLOOR_L_S(a) ((int64_t)floorf((float)(a)))
#define FPU_ROUND_W_S(a) ((int32_t)nearbyintf((float)(a)))
#define FPU_TRUNC_W_S(a) ((int32_t)(float)(a))
#define FPU_CEIL_W_S(a) ((int32_t)ceilf((float)(a)))
#define FPU_FLOOR_W_S(a) ((int32_t)floorf((float)(a)))
#define FPU_CVT_S_W(a) ((float)(int32_t)(a))
#define FPU_CVT_S_L(a) ((float)(int64_t)(a))
// port 4846: CVT.W.S chops (the game thread's rounding) and a positive number too big for 32 bits gives
// 0x7FFFFFFF on the PS2 (the PC gives 0x80000000 for both signs). PS2X_4846_OFF=1: as before.
inline int32_t ps2_cvt_w_s(float a)
{
    const int32_t r = static_cast<int32_t>(nearbyintf(a));
    if (r == INT32_MIN && !g_ps2Fpu4846Off && !(std::bit_cast<uint32_t>(a) & PS2_FLOAT_SIGN_MASK))
        return INT32_MAX;
    return r;
}
#define FPU_CVT_W_S(a) ps2_cvt_w_s((float)(a))
#define FPU_CVT_L_S(a) ((int64_t)(float)(a))
// port 4701: FPU compares as the EE does them. The EE has no NaN, Inf or denormals: an exponent-255 pattern is
// the largest number of its sign (all of them alike; x / 0 gives 0x7FFFFFFF, a NaN to the PC, see ps2_fdiv) and an
// exponent-0 pattern is zero. The PC's IEEE compares said "false" for every compare with such a NaN (so after a
// divide by zero "1.0 < t" was false where the PS2 says true) and kept a denormal apart from 0. Only these special
// patterns take the slow path; ordinary numbers compare exactly as before. There is no "unordered" on the EE, so
// c.un / c.ngle are always false and the u / n forms are their ordered ones. PS2X_4701_OFF=1: IEEE rules again.
inline bool ps2_fcmp_off()
{
    static const bool off = [] { const char *e = std::getenv("PS2X_4701_OFF"); return e && e[0] == '1'; }();
    return off;
}
inline int32_t ps2_fcmpkey(float a)
{
    const uint32_t bits = std::bit_cast<uint32_t>(a);
    const uint32_t exponent = bits & PS2_FLOAT_EXP_MASK;
    if (exponent == 0u)
        return 0;
    // port 4846 (real PS2 test 11-27): exponent 255 is an ordinary number too, compared by all its bits
    // (0x7F800000 < 0x7FFFFFFF); 4701 had all of them equal. PS2X_4846_OFF=1: as 4701.
    const int32_t magnitude = static_cast<int32_t>(exponent == PS2_FLOAT_EXP_MASK && g_ps2Fpu4846Off ? PS2_FLOAT_EXP_MASK : (bits & ~PS2_FLOAT_SIGN_MASK));
    return (bits & PS2_FLOAT_SIGN_MASK) ? -magnitude : magnitude;
}
inline bool ps2_fclt(float a, float b)
{
    if (!(ps2_fspecial(a) | ps2_fspecial(b)) || ps2_fcmp_off())
        return a < b;
    return ps2_fcmpkey(a) < ps2_fcmpkey(b);
}
inline bool ps2_fcle(float a, float b)
{
    if (!(ps2_fspecial(a) | ps2_fspecial(b)) || ps2_fcmp_off())
        return a <= b;
    return ps2_fcmpkey(a) <= ps2_fcmpkey(b);
}
inline bool ps2_fceq(float a, float b)
{
    if (!(ps2_fspecial(a) | ps2_fspecial(b)) || ps2_fcmp_off())
        return a == b;
    return ps2_fcmpkey(a) == ps2_fcmpkey(b);
}
#define FPU_C_F_S(a, b) (0)
#define FPU_C_UN_S(a, b) (0)
#define FPU_C_EQ_S(a, b) ps2_fceq((float)(a), (float)(b))
#define FPU_C_UEQ_S(a, b) ps2_fceq((float)(a), (float)(b))
#define FPU_C_OLT_S(a, b) ps2_fclt((float)(a), (float)(b))
#define FPU_C_ULT_S(a, b) ps2_fclt((float)(a), (float)(b))
#define FPU_C_OLE_S(a, b) ps2_fcle((float)(a), (float)(b))
#define FPU_C_ULE_S(a, b) ps2_fcle((float)(a), (float)(b))
#define FPU_C_SF_S(a, b) (0)
#define FPU_C_NGLE_S(a, b) (0)
#define FPU_C_SEQ_S(a, b) ps2_fceq((float)(a), (float)(b))
#define FPU_C_NGL_S(a, b) ps2_fceq((float)(a), (float)(b))
#define FPU_C_LT_S(a, b) ps2_fclt((float)(a), (float)(b))
#define FPU_C_NGE_S(a, b) ps2_fclt((float)(a), (float)(b))
#define FPU_C_LE_S(a, b) ps2_fcle((float)(a), (float)(b))
#define FPU_C_NGT_S(a, b) ps2_fcle((float)(a), (float)(b))
#define FPU_MAX_S(a, b) ps2_fmax((float)(a), (float)(b)) // sho patch 0127
#define FPU_MIN_S(a, b) ps2_fmin((float)(a), (float)(b))

// QFSRV: Quadword Funnel Shift Right Variable
// Concatenates rs || rt (256 bits) and right-shifts by SA bits, taking lower 128 bits.
inline __m128i ps2_qfsrv(__m128i rs, __m128i rt, uint32_t sa)
{
    if (sa == 0)
        return rt;
    if (sa >= 128)
    {
        if (sa >= 256)
            return _mm_setzero_si128();
        uint32_t shift = sa - 128;
        if (shift == 0)
            return rs;
        // Shift rs right by (sa-128) bits
        uint32_t byteShift = shift / 8;
        uint32_t bitShift = shift % 8;
        // Byte shift rs right
        alignas(16) uint8_t buf[16] = {};
        alignas(16) uint8_t src[16];
        _mm_store_si128((__m128i *)src, rs);
        for (uint32_t i = 0; i + byteShift < 16; i++)
            buf[i] = src[i + byteShift];
        __m128i result = _mm_load_si128((__m128i *)buf);
        if (bitShift > 0)
            result = _mm_or_si128(_mm_srli_epi64(result, bitShift),
                                  _mm_slli_epi64(_mm_bsrli_si128(result, 8), 64 - bitShift));
        return result;
    }
    // sa is 1..127: result = (rs || rt) >> sa, lower 128 bits
    uint32_t byteShift = sa / 8;
    uint32_t bitShift = sa % 8;
    alignas(16) uint8_t combined[32];
    _mm_store_si128((__m128i *)(combined), rt);      // low 128 bits
    _mm_store_si128((__m128i *)(combined + 16), rs); // high 128 bits
    // Shift right by byteShift bytes
    alignas(16) uint8_t shifted[16];
    for (uint32_t i = 0; i < 16; i++)
        shifted[i] = (i + byteShift < 32) ? combined[i + byteShift] : 0;
    __m128i result = _mm_load_si128((__m128i *)shifted);
    if (bitShift > 0)
    {
        uint8_t extra = (byteShift + 16 < 32) ? combined[byteShift + 16] : 0;
        __m128i hi_byte = _mm_insert_epi8(_mm_setzero_si128(), extra, 15);
        alignas(16) uint8_t src32[32];
        for (uint32_t i = 0; i < 32; i++)
            src32[i] = combined[i];
        uint64_t lo0, lo1, hi0, hi1;
        std::memcpy(&lo0, src32, 8);
        std::memcpy(&lo1, src32 + 8, 8);
        std::memcpy(&hi0, src32 + 16, 8);
        std::memcpy(&hi1, src32 + 24, 8);
        // 256-bit right shift by sa bits
        uint64_t r0, r1;
        if (sa < 64)
        {
            r0 = (lo0 >> sa) | (lo1 << (64 - sa));
            r1 = (lo1 >> sa) | (hi0 << (64 - sa));
        }
        else if (sa < 128)
        {
            uint32_t s = sa - 64;
            if (s == 0)
            {
                r0 = lo1;
                r1 = hi0;
            }
            else
            {
                r0 = (lo1 >> s) | (hi0 << (64 - s));
                r1 = (hi0 >> s) | (hi1 << (64 - s));
            }
        }
        else
        {
            r0 = 0;
            r1 = 0; // handled above
        }
        result = _mm_set_epi64x((long long)r1, (long long)r0);
    }
    return result;
}
#define PS2_QFSRV(rs, rt, sa) ps2_qfsrv((__m128i)(rs), (__m128i)(rt), (uint32_t)(sa))

// sho patch 0127 (from PS2Recomp-Fixer / upstream PR #292): VU0 macro-mode MAC flags for the fields in dest (dest
// bit 3 = x ... bit 0 = w): zero in bits 0-3, sign in bits 4-7, x in the high bit of each nibble; overflow/underflow
// are not modelled. An exponent-0 lane counts as zero (the VU has no denormals). Status keeps Z/S (bits 0-1) and
// their sticky copies (bits 6-7).
inline void ps2_vu0_set_mac(R5900Context *ctx, __m128 result, uint32_t dest)
{
    static constexpr uint8_t kReverse4[16] = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};
    const __m128i bits = _mm_castps_si128(result);
    const __m128i exponent = _mm_and_si128(bits, _mm_set1_epi32(0x7F800000));
    const int zero = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(exponent, _mm_setzero_si128())));
    const int sign = _mm_movemask_ps(result);
    const uint32_t mac = (static_cast<uint32_t>(kReverse4[zero]) | (static_cast<uint32_t>(kReverse4[sign]) << 4)) &
                         (dest | (dest << 4));
    ctx->vu0_mac_flags = mac;
    const uint16_t zs = static_cast<uint16_t>(((mac & 0x0Fu) ? 0x1u : 0u) | ((mac & 0xF0u) ? 0x2u : 0u));
    ctx->vu0_status = static_cast<uint16_t>((ctx->vu0_status & ~0x3u) | zs | (zs << 6));
}
#define PS2_VU0_SET_MAC(ctx_ptr, result, dest) ps2_vu0_set_mac((ctx_ptr), (result), (dest))
#define PS2_PCPYLD(rs, rt) _mm_unpacklo_epi64(rt, rs)
#define PS2_PEXEH(rs) _mm_shufflelo_epi16(_mm_shufflehi_epi16(rs, _MM_SHUFFLE(2, 3, 0, 1)), _MM_SHUFFLE(2, 3, 0, 1))
#define PS2_PEXEW(rs) _mm_shuffle_epi32(rs, _MM_SHUFFLE(2, 3, 0, 1))
#define PS2_PROT3W(rs) _mm_shuffle_epi32(rs, _MM_SHUFFLE(0, 3, 2, 1))

// Additional VU0 operations
#define PS2_VSQRT(x) sqrtf(x)
#define PS2_VRSQRT(x) (1.0f / sqrtf(x))

#define GPR_U32(ctx_ptr, reg_idx) ((reg_idx == 0) ? 0U : static_cast<uint32_t>(PS2_EXTRACT_EPI32_0(ctx_ptr->r[reg_idx])))
#define GPR_S32(ctx_ptr, reg_idx) ((reg_idx == 0) ? 0 : PS2_EXTRACT_EPI32_0(ctx_ptr->r[reg_idx]))
#define GPR_U64(ctx_ptr, reg_idx) ((reg_idx == 0) ? 0ULL : static_cast<uint64_t>(PS2_EXTRACT_EPI64_0(ctx_ptr->r[reg_idx])))
#define GPR_S64(ctx_ptr, reg_idx) ((reg_idx == 0) ? 0LL : PS2_EXTRACT_EPI64_0(ctx_ptr->r[reg_idx]))
#define GPR_VEC(ctx_ptr, reg_idx) ((reg_idx == 0) ? _mm_setzero_si128() : ctx_ptr->r[reg_idx])

static inline void Ps2SetGprLow64(R5900Context *ctx, int reg, __m128i new_low)
{
    if (reg != 0)
    {
        ctx->r[reg] = _mm_castpd_si128(_mm_move_sd(_mm_castsi128_pd(ctx->r[reg]), _mm_castsi128_pd(new_low)));
    }
}

#define SET_GPR_U32(ctx_ptr, reg_idx, val)                                \
    do                                                                    \
    {                                                                     \
        if ((reg_idx) != 0)                                               \
        {                                                                 \
            __m128i _newVal = _mm_cvtsi64_si128((int64_t)(int32_t)(val)); \
                                                                          \
            Ps2SetGprLow64(ctx_ptr, reg_idx, _newVal);                    \
        }                                                                 \
    } while (0)


#define SET_GPR_ZE32(ctx_ptr, reg_idx, val)                               \
    do                                                                    \
    {                                                                     \
        if ((reg_idx) != 0)                                               \
        {                                                                 \
            __m128i _newVal = _mm_cvtsi64_si128((int64_t)(uint32_t)(val)); \
            Ps2SetGprLow64(ctx_ptr, reg_idx, _newVal);                    \
        }                                                                 \
    } while (0)

#define SET_GPR_S32(ctx_ptr, reg_idx, val)                                \
    do                                                                    \
    {                                                                     \
        if ((reg_idx) != 0)                                               \
        {                                                                 \
            __m128i _newVal = _mm_cvtsi64_si128((int64_t)(int32_t)(val)); \
            Ps2SetGprLow64(ctx_ptr, reg_idx, _newVal);                    \
        }                                                                 \
    } while (0)

#define SET_GPR_U64(ctx_ptr, reg_idx, val)                       \
    do                                                           \
    {                                                            \
        if ((reg_idx) != 0)                                      \
        {                                                        \
            __m128i _newVal = _mm_cvtsi64_si128((int64_t)(val)); \
            Ps2SetGprLow64(ctx_ptr, reg_idx, _newVal);           \
        }                                                        \
    } while (0)

#define SET_GPR_S64(ctx_ptr, reg_idx, val) SET_GPR_U64(ctx_ptr, reg_idx, val)

#define SET_GPR_VEC(ctx_ptr, reg_idx, val) \
    do                                     \
    {                                      \
        if (reg_idx != 0)                  \
            ctx_ptr->r[reg_idx] = (val);   \
    } while (0)

#endif // PS2_RUNTIME_MACROS_H
