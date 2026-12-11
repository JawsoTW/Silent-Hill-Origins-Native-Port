// 0x205E08 FileExists(name, path, tryFile, tryTable): when the word at 0x5C0288 is set or tryFile is, tries to
// open (0x2731A0 "rb") path, or, without a path, "<base><name>" built in a 0x100-byte stack buffer (0x313F10 =
// sprintf "%s%s", base = word 0x5C028C); an open file is closed (0x273290) and counts. Otherwise, with tryTable,
// looks name up with 0x204FC8(0x2056C8(), name, 0). Returns 1 when found, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205E08, FileExists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // the tests and the pass-through arguments use the whole 64-bit registers, as the game's daddu / beqz do
    const uint64_t name = reg64(ctx, 4), path = reg64(ctx, 5), tryFile = reg64(ctx, 6), tryTable = reg64(ctx, 7);
    constexpr uint32_t kModeRb = 0x6A3EB0u;
    Frame frame(ctx, 0x140);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x130)), &ctx->r[16], 16); // s0
    std::memcpy(mem(rdram, frame.at(0x110)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x100), reg64(ctx, 31));
    setReg64(ctx, 4, path); // the prologue moves path into a0 already (0x2056C8 sees it there when no file is tried)
    uint32_t found = 0;
    if (g.ld32(0x5C0288u) != 0 || tryFile != 0)
    {
        uint32_t file;
        if (path != 0)
        {
            setReg(ctx, 5, kModeRb);
            file = call(rdram, ctx, runtime, 0x2731A0u, {});
        }
        else
        {
            const uint32_t built = frame.at(0x0);
            setReg64(ctx, 7, name);
            call(rdram, ctx, runtime, 0x313F10u, {built, 0x6A3EA8u /* "%s%s" */, g.ld32(0x5C028Cu)});
            file = call(rdram, ctx, runtime, 0x2731A0u, {built, kModeRb});
        }
        setReg64(ctx, 4, reg64(ctx, 2)); // the branch's delay slot moves the result into a0 either way
        if (file != 0)
        {
            call(rdram, ctx, runtime, 0x273290u, {file});
            found = 1;
        }
    }
    if (found == 0 && tryTable != 0)
    {
        const uint32_t table = call(rdram, ctx, runtime, 0x2056C8u, {});
        setReg(ctx, 4, table);
        setReg64(ctx, 5, name);
        setReg(ctx, 6, 0);
        found = call(rdram, ctx, runtime, 0x204FC8u, {}) != 0 ? 1u : 0u;
    }
    // the epilogue reloads what the prologue saved
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x120)), 16);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x130)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x110)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x100)));
    ret(ctx, found);
}
