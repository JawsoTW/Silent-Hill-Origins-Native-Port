#ifndef PS2X_DECOMP_D_H
#define PS2X_DECOMP_D_H
// sho patch 0500 (fourth decomp thread): small helpers for hand-written functions that call other game functions
// or divide, so they behave exactly like the recompiled ones. Only included by src/decomp/*.cpp files.
#include "ps2x_decomp.h"

namespace ps2x_decomp_d
{
    using namespace ps2x_decomp;

    // the EE's div / divu as PS2Recomp does them: lo = quotient (sign-extended), hi = remainder; by zero:
    // lo = -1 (or 1 for a negative dividend with div), hi = the dividend. Also sets ctx->lo / ctx->hi.
    inline uint32_t divLo(R5900Context *ctx, uint32_t a, uint32_t b)
    {
        const int32_t n = static_cast<int32_t>(a), d = static_cast<int32_t>(b);
        int64_t lo, hi;
        if (d == 0) { lo = n < 0 ? 1 : -1; hi = n; }
        else if (d == -1 && n == INT32_MIN) { lo = INT32_MIN; hi = 0; }
        else { lo = n / d; hi = n % d; }
        ctx->lo = static_cast<uint64_t>(lo);
        ctx->hi = static_cast<uint64_t>(hi);
        return static_cast<uint32_t>(lo);
    }
    inline uint32_t divuLo(R5900Context *ctx, uint32_t a, uint32_t b)
    {
        if (b == 0)
        {
            ctx->lo = 0xFFFFFFFFFFFFFFFFull;
            ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)));
            return 0xFFFFFFFFu;
        }
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a / b)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a % b)));
        return a / b;
    }
    // the game's "break 7" after a division by zero (the recompiled code raises the same breakpoint exception)
    inline void divZeroBreak(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) { runtime->handleBreak(rdram, ctx); }

    // a jal from hand-written code: ps2x_decomp::call (args in a0.., returns v0), but the caller's s0-s7 gp sp fp ra
    // come back whole (all 128 bits, as the game's own sq/lq or sd/ld save and restore them; call() alone puts back
    // only their low 32 bits, sign-extended)
    inline uint32_t jal(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t fn,
                        std::initializer_list<uint32_t> args = {})
    {
        static const int kKept[] = {16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31};
        uint8_t saved[12][16];
        for (int i = 0; i < 12; ++i)
            std::memcpy(saved[i], &ctx->r[kKept[i]], 16);
        const uint32_t v0 = call(rdram, ctx, runtime, fn, args);
        for (int i = 0; i < 12; ++i)
            std::memcpy(&ctx->r[kKept[i]], saved[i], 16);
        return v0;
    }

    // a tail jump ("j func" at the end of the game function): the callee returns straight to our caller. As in the
    // recompiled code, pc is left at the callee and the dispatcher runs it (so it may also wait / yield).
    inline void tailJump(R5900Context *ctx, uint32_t fn) { ctx->pc = fn; }
}
#endif
