// Hand-written game functions 0x328710 to 0x329F08 (10 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x328710 WaitEventFlag_328710
//   0x328720 DispatchByMode
//   0x328760 InitTlb
//   0x328AE0 __divdi3
//   0x3291D0 fixdfdi
//   0x329230 fixsfdi
//   0x329270 fixunsdfdi
//   0x329360 __moddi3
//   0x3299C8 __umoddi3
//   0x329F08 Jump1FA6E0With689134

// ===== 0x328710 WaitEventFlag_328710 (was 00328710_WaitEventFlag_328710.cpp) =====
// 0x328710 WaitEventFlag: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x56: WaitEventFlag(id, bits, mode, result): reserved call 86 (RFU086).
// addiu v1, zero, 0x56; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00328710 {
PS2X_DECOMP(0x328710, WaitEventFlag_328710, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x328710u, 0x56);
}
} // namespace fn_00328710

// ===== 0x328720 DispatchByMode (was 00328720_DispatchByMode.cpp) =====
// 0x328720 DispatchByMode (): when 0x321780() returns 0x2000000, returns 0x328760(); else returns 0x321790() (registers passed through)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00328720 {
PS2X_DECOMP(0x328720, DispatchByMode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x321780u);
    const uint32_t next = reg64(ctx, 2) == 0x2000000u ? 0x328760u : 0x321790u;
    (static_cast<void>(jal(rdram, ctx, runtime, next)), retVoid(ctx));
}
} // namespace fn_00328720

// ===== 0x328760 InitTlb (was 00328760_InitTlb.cpp) =====
// 0x328760 InitTlb(): sets up the TLB from the table at 0x688BE8 {fixed count, wired count, extra count, wired total
// +0xC, the three entry lists +0x10 / +0x14 / +0x18, 16 bytes each {page mask, hi, lo0, lo1}}. It prints the index
// ranges (0x323B70, format 0x6B2AA8), clears Wired, writes the fixed entries then the wired ones from index 0 on
// (PutTlbEntry 0x328710(index, entry...)), sets Wired to their count (also kept at +0xC), then the extra entries; each
// list that would pass entry 48 prints an error (0x6B2AE0 / 0x6B2AF8 / 0x6B2B10) and exits (0x327310(1)). The rest up
// to 48 are filled with unused entries (hi 0xE0000000 + index * 0x2000, the rest 0). Returns the last index * 0x2000.
#include "ps2x_decomp.h"
namespace fn_00328760 {
PS2X_DECOMP(0x328760, InitTlb, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    constexpr uint32_t kTable = 0x688BE8u;
    constexpr uint32_t kEntries = 48;
    auto setWired = [&](uint32_t n) {
        ctx->cop0_wired = n & 0x3Fu; // mtc0 Wired; sync.p
        ctx->cop0_random = 47;
    };
    {
        const uint32_t fixed = g.ld32(kTable), wired = g.ld32(kTable + 4u), extra = g.ld32(kTable + 8u);
        const uint32_t wiredEnd = fixed + wired;
        call(rdram, ctx, runtime, 0x323B70u, {0x6B2AA8u, fixed - 1, fixed, wiredEnd - 1, wiredEnd, wiredEnd + extra - 1});
    }
    setWired(0);
    uint32_t index = 0;
    // writes one list of entries from index on, up to end (an error and exit when end is past 48)
    auto putList = [&](uint32_t end, uint32_t error, uint32_t listSlot) {
        if (!(static_cast<int32_t>(end) < static_cast<int32_t>(kEntries + 1)))
        {
            call(rdram, ctx, runtime, 0x323B70u, {error});
            call(rdram, ctx, runtime, 0x327310u, {1u}); // exit(1)
        }
        uint32_t entry = g.ld32(kTable + listSlot);
        for (; static_cast<int32_t>(index) < static_cast<int32_t>(end); ++index, entry += 0x10u)
            call(rdram, ctx, runtime, 0x328710u,
                 {index, g.ld32(entry), g.ld32(entry + 4u), g.ld32(entry + 8u), g.ld32(entry + 0xCu)});
    };
    putList(g.ld32(kTable), 0x6B2AE0u, 0x10u);
    putList(index + g.ld32(kTable + 4u), 0x6B2AF8u, 0x14u);
    g.st32(kTable + 0xCu, index);
    setWired(index);
    if (static_cast<int32_t>(g.ld32(kTable + 8u)) > 0)
        putList(index + g.ld32(kTable + 8u), 0x6B2B10u, 0x18u);
    const uint32_t last = index << 13;
    uint32_t hi = 0xE0000000u + last;
    for (uint32_t i = index; static_cast<int32_t>(i) < static_cast<int32_t>(kEntries); ++i, hi += 0x2000u)
        call(rdram, ctx, runtime, 0x328710u, {i, 0u, hi, 0u, 0u});
    ret(ctx, last);
}
} // namespace fn_00328760

// ===== 0x328AE0 __divdi3 (was 00328ae0___divdi3.cpp) =====
// 0x328AE0 __divdi3 (a, b as 64-bit registers): libgcc's signed 64-bit divide (both made positive, the unsigned long divide in
// 32-bit halves with divu and the __clz_tab table at 0x6B..., the sign put back); the 64-bit quotient in v0, rounded toward zero (the most
// negative number over -1 stays itself); a 0 divisor reaches the divide-by-zero trap (break 7), then
// the value libgcc's code goes on to compute
#include "decomp_d.h"
namespace fn_00328ae0 {
PS2X_DECOMP(0x328AE0, __divdi3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const int64_t a = static_cast<int64_t>(reg64(ctx, 4)), b = static_cast<int64_t>(reg64(ctx, 5));
    const uint64_t ua = a < 0 ? 0 - static_cast<uint64_t>(a) : static_cast<uint64_t>(a);
    const uint64_t ub = b < 0 ? 0 - static_cast<uint64_t>(b) : static_cast<uint64_t>(b);
    // a 0 divisor: libgcc divides 1 by 0 on purpose (break 7 first; then divu by 0 gives 0xFFFFFFFF, as PS2Recomp has it) and
    // goes on dividing by 0xFFFFFFFF: one high quotient word, then __udiv_qrnnd_c of (high + 1, low)
    // PS2RECOMP-QUIRK: on the PS2 the break traps; PS2Recomp's handleBreak returns and the game keeps going with this value.
    const auto byZero = [&](uint64_t n, uint32_t &rem) -> uint64_t {
        runtime->handleBreak(rdram, ctx);
        const uint32_t d = 0xFFFFFFFFu, dh = d >> 16, dl = d & 0xFFFF;
        const uint32_t n1 = static_cast<uint32_t>(n >> 32) - d, n0 = static_cast<uint32_t>(n);
        uint32_t q1 = n1 / dh, r1 = n1 % dh;
        uint32_t m = q1 * dl;
        r1 = r1 << 16 | n0 >> 16;
        if (r1 < m)
        {
            q1--, r1 += d;
            if (r1 >= d && r1 < m)
                q1--, r1 += d;
        }
        r1 -= m;
        uint32_t q0 = r1 / dh, r0 = r1 % dh;
        m = q0 * dl;
        r0 = r0 << 16 | (n0 & 0xFFFF);
        if (r0 < m)
        {
            q0--, r0 += d;
            if (r0 >= d && r0 < m)
                q0--, r0 += d;
        }
        r0 -= m;
        rem = r0;
        return 1ull << 32 | (q1 << 16 | q0);
    };
    uint32_t rem;
    uint64_t q = ub != 0 ? ua / ub : byZero(ua, rem);
    if ((a < 0) != (b < 0))
        q = 0 - q;
    ps2x_decomp::setReg64(ctx, 2, q);
    retVoid(ctx);
}
} // namespace fn_00328ae0

// ===== 0x3291D0 fixdfdi (was 003291d0_fixdfdi.cpp) =====
// 0x3291D0 fixdfdi (double a): libgcc's __fixdfdi: a < 0 (0x1F7BF0(a, 0) < 0): -__fixunsdfdi(0 - a) (0x1F7660 = __subdf3,
// 0x329270 = __fixunsdfdi), else __fixunsdfdi(a). 64-bit registers all through
#include "decomp_d.h"
namespace fn_003291d0 {
PS2X_DECOMP(0x3291D0, fixdfdi, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t a = reg64(ctx, 4);
    setReg64(ctx, 5, 0);
    jal(rdram, ctx, runtime, 0x1F7BF0u);
    if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
    {
        setReg64(ctx, 4, a);
        jal(rdram, ctx, runtime, 0x329270u);
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, 0);
    setReg64(ctx, 5, a);
    jal(rdram, ctx, runtime, 0x1F7660u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x329270u);
    setReg64(ctx, 2, 0 - reg64(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_003291d0

// ===== 0x329230 fixsfdi (was 00329230_fixsfdi.cpp) =====
// 0x329230 fixsfdi (x f12): libgcc __fixsfdi: for x < 0 returns -__fixunssfdi(-x) (0x1F69B0), else __fixunssfdi(x); 64-bit v0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00329230 {
PS2X_DECOMP(0x329230, fixsfdi, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0);
    if (lt_s(x, 0.0f))
    {
        ctx->f[12] = neg_s(x);
        jal(rdram, ctx, runtime, 0x1F69B0u);
        setReg64(ctx, 2, 0 - reg64(ctx, 2));
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x1F69B0u);
    retVoid(ctx);
}
} // namespace fn_00329230

// ===== 0x329270 fixunsdfdi (was 00329270_fixunsdfdi.cpp) =====
// 0x329270 fixunsdfdi (double a): libgcc's __fixunsdfdi: 0 for a < 0 (0x1F7BF0 = __cmpdf2); hi = (unsigned)(a * 2^-32) << 32
// (__muldf3 0x1F76C8, __fixunsdfsi 0x1F7D90); r = a - (double)hi (__floatdidf 0x1F6AA8, halved then doubled with
// __adddf3 0x1F7608 when its top bit is set, __subdf3 0x1F7660); returns hi + (unsigned)r, or hi - (unsigned)-r for a
// negative r. 64-bit registers all through. Matches PS2Recomp, whose bltz looks at only the low 32 bits of hi (the
// real EE tests all 64, so a >= 2^63 would take the halving path there)
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_00329270 {
PS2X_DECOMP(0x329270, fixunsdfdi, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t a = reg64(ctx, 4);
    setReg64(ctx, 5, 0);
    jal(rdram, ctx, runtime, 0x1F7BF0u);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, 0x3DF0000000000000ull);
    jal(rdram, ctx, runtime, 0x1F76C8u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x1F7D90u);
    const uint64_t hi = reg64(ctx, 2) << 32;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) the game's bltz on the 64-bit hi; PS2Recomp tests only its low 32 bits (always 0 here), so the
    // halving path never runs. The real EE tests all 64 bits: for a >= 2^63 it halves, converts and doubles instead.
    if (br64(hi) < 0)
    {
        setReg64(ctx, 4, (hi & 1u) | (hi >> 1));
        jal(rdram, ctx, runtime, 0x1F6AA8u);
        const uint64_t d = reg64(ctx, 2);
        setReg64(ctx, 4, d);
        setReg64(ctx, 5, d);
        jal(rdram, ctx, runtime, 0x1F7608u);
    }
    else
    {
        setReg64(ctx, 4, hi);
        jal(rdram, ctx, runtime, 0x1F6AA8u);
    }
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, a);
    jal(rdram, ctx, runtime, 0x1F7660u);
    const uint64_t rem = reg64(ctx, 2);
    setReg64(ctx, 4, rem);
    setReg64(ctx, 5, 0);
    jal(rdram, ctx, runtime, 0x1F7BF0u);
    uint64_t r;
    if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
    {
        setReg64(ctx, 4, rem);
        jal(rdram, ctx, runtime, 0x1F7D90u);
        r = hi + (reg64(ctx, 2) & 0xFFFFFFFFull);
    }
    else
    {
        setReg64(ctx, 4, 0);
        setReg64(ctx, 5, rem);
        jal(rdram, ctx, runtime, 0x1F7660u);
        setReg64(ctx, 4, reg64(ctx, 2));
        jal(rdram, ctx, runtime, 0x1F7D90u);
        r = hi - (reg64(ctx, 2) & 0xFFFFFFFFull);
    }
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
} // namespace fn_00329270

// ===== 0x329360 __moddi3 (was 00329360___moddi3.cpp) =====
// 0x329360 __moddi3 (a, b as 64-bit registers): libgcc's signed 64-bit remainder (both made positive, the unsigned long divide in
// 32-bit halves, the sign of a put back); the 64-bit remainder in v0; a 0 divisor reaches the divide-by-zero trap (break 7), then
// the value libgcc's code goes on to compute
#include "decomp_d.h"
namespace fn_00329360 {
PS2X_DECOMP(0x329360, __moddi3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const int64_t a = static_cast<int64_t>(reg64(ctx, 4)), b = static_cast<int64_t>(reg64(ctx, 5));
    const uint64_t ua = a < 0 ? 0 - static_cast<uint64_t>(a) : static_cast<uint64_t>(a);
    const uint64_t ub = b < 0 ? 0 - static_cast<uint64_t>(b) : static_cast<uint64_t>(b);
    // a 0 divisor: libgcc divides 1 by 0 on purpose (break 7 first; then divu by 0 gives 0xFFFFFFFF, as PS2Recomp has it) and
    // goes on dividing by 0xFFFFFFFF: one high quotient word, then __udiv_qrnnd_c of (high + 1, low)
    // PS2RECOMP-QUIRK: on the PS2 the break traps; PS2Recomp's handleBreak returns and the game keeps going with this value.
    const auto byZero = [&](uint64_t n, uint32_t &rem) -> uint64_t {
        runtime->handleBreak(rdram, ctx);
        const uint32_t d = 0xFFFFFFFFu, dh = d >> 16, dl = d & 0xFFFF;
        const uint32_t n1 = static_cast<uint32_t>(n >> 32) - d, n0 = static_cast<uint32_t>(n);
        uint32_t q1 = n1 / dh, r1 = n1 % dh;
        uint32_t m = q1 * dl;
        r1 = r1 << 16 | n0 >> 16;
        if (r1 < m)
        {
            q1--, r1 += d;
            if (r1 >= d && r1 < m)
                q1--, r1 += d;
        }
        r1 -= m;
        uint32_t q0 = r1 / dh, r0 = r1 % dh;
        m = q0 * dl;
        r0 = r0 << 16 | (n0 & 0xFFFF);
        if (r0 < m)
        {
            q0--, r0 += d;
            if (r0 >= d && r0 < m)
                q0--, r0 += d;
        }
        r0 -= m;
        rem = r0;
        return 1ull << 32 | (q1 << 16 | q0);
    };
    uint32_t rem = 0;
    uint64_t r = ub != 0 ? ua % ub : (byZero(ua, rem), rem);
    if (a < 0)
        r = 0 - r;
    ps2x_decomp::setReg64(ctx, 2, r);
    retVoid(ctx);
}
} // namespace fn_00329360

// ===== 0x3299C8 __umoddi3 (was 003299c8___umoddi3.cpp) =====
// 0x3299C8 __umoddi3 (a, b as 64-bit registers): libgcc's unsigned 64-bit remainder (the long divide in 32-bit halves with divu
// and __clz_tab); the 64-bit remainder in v0; a 0 divisor reaches the divide-by-zero trap (break 7), then
// the value libgcc's code goes on to compute
#include "decomp_d.h"
namespace fn_003299c8 {
PS2X_DECOMP(0x3299C8, __umoddi3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    // a 0 divisor: libgcc divides 1 by 0 on purpose (break 7 first; then divu by 0 gives 0xFFFFFFFF, as PS2Recomp has it) and
    // goes on dividing by 0xFFFFFFFF: one high quotient word, then __udiv_qrnnd_c of (high + 1, low)
    // PS2RECOMP-QUIRK: on the PS2 the break traps; PS2Recomp's handleBreak returns and the game keeps going with this value.
    const auto byZero = [&](uint64_t n, uint32_t &rem) -> uint64_t {
        runtime->handleBreak(rdram, ctx);
        const uint32_t d = 0xFFFFFFFFu, dh = d >> 16, dl = d & 0xFFFF;
        const uint32_t n1 = static_cast<uint32_t>(n >> 32) - d, n0 = static_cast<uint32_t>(n);
        uint32_t q1 = n1 / dh, r1 = n1 % dh;
        uint32_t m = q1 * dl;
        r1 = r1 << 16 | n0 >> 16;
        if (r1 < m)
        {
            q1--, r1 += d;
            if (r1 >= d && r1 < m)
                q1--, r1 += d;
        }
        r1 -= m;
        uint32_t q0 = r1 / dh, r0 = r1 % dh;
        m = q0 * dl;
        r0 = r0 << 16 | (n0 & 0xFFFF);
        if (r0 < m)
        {
            q0--, r0 += d;
            if (r0 >= d && r0 < m)
                q0--, r0 += d;
        }
        r0 -= m;
        rem = r0;
        return 1ull << 32 | (q1 << 16 | q0);
    };
    uint32_t rem = 0;
    ps2x_decomp::setReg64(ctx, 2, b != 0 ? a % b : (byZero(a, rem), rem));
    retVoid(ctx);
}
} // namespace fn_003299c8

// ===== 0x329F08 Jump1FA6E0With689134 (was 00329f08_Jump1FA6E0With689134.cpp) =====
// 0x329F08 Jump1FA6E0With689134 (): tail jump to 0x1FA6E0 with a0 = 0x689134 and a1 = 0x730FB0
#include "decomp_d.h"
namespace fn_00329f08 {
PS2X_DECOMP(0x329F08, Jump1FA6E0With689134, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 4, 0x689134u);
    setReg(ctx, 5, 0x730FB0u);
    tailJump(ctx, 0x1FA6E0u);
}
} // namespace fn_00329f08
