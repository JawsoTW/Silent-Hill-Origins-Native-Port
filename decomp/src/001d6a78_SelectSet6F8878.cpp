// 0x1D6A78 SelectSet6F8878(): releases the handles in the words at 0x6F8860 and 0x6CBDE8 (when one is not the empty
// handle in the word at 0x701A70 and its first word is set: 0x1FF460(&{handle, 0}) on the stack; 0x30-byte frame,
// return address at +0x10, s0 at +0x20), copies the words at 0x6F8878, +8, +0x10 to 0x6F88B8, 0x6F88C0, 0x6F88C8, sets
// the word at 0x339CE0 to 1 and the word at 0x339CE8 to 0. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6A78, SelectSet6F8878, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 16, 0x700000u);
    // Releases one handle unless it is the empty handle or already released; v0 ends as `after` (delay slot).
    const auto release = [&](uint32_t handleAddr, uint32_t after)
    {
        const uint32_t empty = g.ld32(0x701A70u);
        const uint32_t handle = g.ld32(handleAddr);
        setReg(ctx, 3, empty);
        setReg(ctx, 4, handle);
        if (handle == empty)
            return;
        const uint32_t first = g.ld32(handle);
        setReg(ctx, 2, after);
        if (first == 0)
            return;
        g.st32(f.at(0), handle);
        g.st32(f.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    };
    setReg(ctx, 2, 0x700000u);
    release(0x6F8860u, 0x6D0000u);
    setReg(ctx, 2, 0x6D0000u);
    release(0x6CBDE8u, 0x700000u);
    g.st32(0x6F88B8u, g.ld32(0x6F8878u));
    g.st32(0x6F88C0u, g.ld32(0x6F8878u + 8));
    g.st32(0x6F88C8u, g.ld32(0x6F8878u + 0x10));
    g.st32(0x339CE0u, 1);
    g.st32(0x339CE8u, 0);
    std::memcpy(&ctx->r[16], s0, 16);
    setReg(ctx, 3, 0x340000u);
    ret(ctx, 1u);
}
