// 0x1D9CE0 CreateBlockHeap6F8CB4(): heap = 0x2023C0(0x18, 2), 0x200A98(heap, 0), heap+0x14 = 0x6A1AC8; adds two
// 0x14-byte handlers with 0x200B78(heap, handler, slot): one from 0x2023C0(0x14, 2) (+0x10 = 0x6A1B50, also kept in
// the word at 0x339E10) as slot 0 and one from 0x202160(0x14) (+0x10 = 0x6A1AF8) as slot 1, both with +0..+0xC
// cleared; then the word at 0x6F8CB4 = heap. 0x40-byte frame: return address at +0, s2..s0 at +0x10..+0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9CE0, CreateBlockHeap6F8CB4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 17, 0x340000u);
    setReg(ctx, 18, 0x700000u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x18u, 2u});
    const uint64_t heap64 = reg64(ctx, 2);
    const uint32_t heap = static_cast<uint32_t>(heap64);
    setReg64(ctx, 16, heap64);
    setReg64(ctx, 4, heap64);
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x200A98u);
    g.st32(heap + 0x14u, 0x6A1AC8u);
    setReg(ctx, 3, 0x6A1AC8u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x14u, 2u});
    // Fills one new handler (table at +0x10, +0..+0xC cleared) and adds it to the heap in the given slot.
    const auto addHandler = [&](uint32_t table, uint32_t slot, bool keep)
    {
        const uint64_t h64 = reg64(ctx, 2);
        const uint32_t h = static_cast<uint32_t>(h64);
        g.st32(h + 0x10u, table);
        if (keep)
            g.st32(0x339E10u, h);
        for (uint32_t off = 0; off < 0x10u; off += 4)
            g.st32(h + off, 0);
        setReg(ctx, 3, table);
        setReg64(ctx, 4, heap64);
        setReg64(ctx, 5, h64);
        setReg(ctx, 6, slot);
        call(rdram, ctx, runtime, 0x200B78u);
    };
    addHandler(0x6A1B50u, 0, true);
    call(rdram, ctx, runtime, 0x202160u, {0x14u});
    addHandler(0x6A1AF8u, 1, false);
    g.st32(0x6F8CB4u, heap);
    std::memcpy(&ctx->r[16], s, 48);
    retVoid(ctx);
}
