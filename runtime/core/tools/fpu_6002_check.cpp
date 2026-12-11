// port 6002 check: ps2_fadd / ps2_fsub / ps2_vadd / ps2_vsub with 6002 on must give the same bits as 4846 (6002 off)
// in the game thread's round-toward-zero. Build (from core):
//   awk 'NR>=A && NR<B' include/ps2_runtime_macros.h | sed 's/inline const bool g_ps2Fpu6002Off/inline bool g_ps2Fpu6002Off/' > frag.h
//   (A = the "#if defined(_MSC_VER)" line before PS2_FLOAT_NOINLINE, B = "// PS2 VU (Vector Unit) operations")
//   g++ -std=c++20 -O2 -msse2 -I. tools/fpu_6002_check.cpp -o fpu_6002_check && ./fpu_6002_check
#include <cstdint>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <bit>
#include <cfenv>
#include <random>
#include <immintrin.h>
#include "frag.h"

static uint64_t g_n = 0, g_bad = 0;
static void check1(uint32_t a, uint32_t b)
{
    const float fa = std::bit_cast<float>(a), fb = std::bit_cast<float>(b);
    g_ps2Fpu6002Off = true;
    const uint32_t refAdd = std::bit_cast<uint32_t>(ps2_fadd(fa, fb)), refSub = std::bit_cast<uint32_t>(ps2_fsub(fa, fb));
    g_ps2Fpu6002Off = false;
    const uint32_t newAdd = std::bit_cast<uint32_t>(ps2_fadd(fa, fb)), newSub = std::bit_cast<uint32_t>(ps2_fsub(fa, fb));
    const uint32_t bitsAdd = ps2_bits_add(a, b), bitsSub = ps2_bits_add(a, b ^ 0x80000000u);
    g_n += 2;
    if (newAdd != refAdd || newAdd != bitsAdd || newSub != refSub || newSub != bitsSub)
    {
        if (++g_bad < 20)
            std::printf("MISMATCH %08X %08X: add new %08X ref %08X bits %08X  sub new %08X ref %08X bits %08X\n",
                        a, b, newAdd, refAdd, bitsAdd, newSub, refSub, bitsSub);
    }
}
static void check4(const uint32_t *a, const uint32_t *b)
{
    __m128 va, vb;
    std::memcpy(&va, a, 16);
    std::memcpy(&vb, b, 16);
    alignas(16) uint32_t r0[4], r1[4], s0[4], s1[4];
    g_ps2Fpu6002Off = true;
    _mm_store_ps((float *)r0, ps2_vadd(va, vb));
    _mm_store_ps((float *)s0, ps2_vsub(va, vb));
    g_ps2Fpu6002Off = false;
    _mm_store_ps((float *)r1, ps2_vadd(va, vb));
    _mm_store_ps((float *)s1, ps2_vsub(va, vb));
    g_n += 8;
    if (std::memcmp(r0, r1, 16) || std::memcmp(s0, s1, 16))
    {
        if (++g_bad < 20)
            std::printf("VMISMATCH %08X %08X %08X %08X / %08X %08X %08X %08X\n", a[0], a[1], a[2], a[3], b[0], b[1], b[2], b[3]);
    }
}

int main()
{
    std::fesetround(FE_TOWARDZERO);
    std::mt19937_64 rng(6002);
    auto rnd = [&] { return static_cast<uint32_t>(rng()); };
    auto make = [&](uint32_t sign, uint32_t exp, uint32_t man) { return sign | (exp << 23) | (man & 0x7FFFFFu); };
    // every exponent gap, random mantissas (half with low bits cleared so the cut is exact), every sign mix
    for (int ea = 0; ea < 256; ++ea)
        for (int gap = 0; gap <= 30; ++gap)
            for (int k = 0; k < 200; ++k)
            {
                const int eb = ea - gap;
                if (eb < 0) break;
                uint32_t ma = rnd(), mb = rnd();
                if (k & 1) mb &= ~((1u << (rnd() % 24)) - 1u);
                if (k & 2) ma &= ~((1u << (rnd() % 24)) - 1u);
                if ((k & 12) == 4) mb = ma;                    // cancellation to zero
                if ((k & 12) == 8) mb = ma ^ (1u << (rnd() % 8)); // cancellation to tiny
                const uint32_t sa = (k & 16) ? 0x80000000u : 0u, sb = (k & 32) ? 0x80000000u : 0u;
                check1(make(sa, ea, ma), make(sb, eb, mb));
                check1(make(sb, eb, mb), make(sa, ea, ma));
            }
    // plain random bit patterns, and vectors mixing lanes of every kind
    for (int i = 0; i < 20000000; ++i)
        check1(rnd(), rnd());
    for (int i = 0; i < 5000000; ++i)
    {
        uint32_t a[4], b[4];
        for (int l = 0; l < 4; ++l)
        {
            const uint32_t ea = 100 + rnd() % 60, gap = rnd() % 28;
            uint32_t mb = rnd();
            if (rnd() & 1) mb &= ~((1u << (rnd() % 24)) - 1u);
            a[l] = make(rnd() & 0x80000000u, ea, rnd());
            b[l] = make(rnd() & 0x80000000u, ea - gap, mb);
            if (rnd() % 8 == 0) std::swap(a[l], b[l]);
            if (rnd() % 50 == 0) b[l] = rnd();
            if (rnd() % 50 == 0) b[l] = a[l] ^ 0x80000000u;
        }
        check4(a, b);
    }
    std::printf("%llu results compared, %llu different\n", (unsigned long long)g_n, (unsigned long long)g_bad);
    return g_bad ? 1 : 0;
}
