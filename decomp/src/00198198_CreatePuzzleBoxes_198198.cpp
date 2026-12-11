// 0x198198 CreatePuzzleBoxes(self, owner, layout, a, b, c, pos): builds the two collision boxes of a puzzle piece
// around owner's bounds (+0x50 / +0x5C, grown by 0.5): the outer one at self+0x10 (InitTimer2B2F18, SetPair28 40,
// AddCounts2D9000 10 10, AddCounts2D6F48 40 40, SetSizeC 0, SetField1C / SetField20 20, CreateObject20 with 1.0 into
// self+0) with an 8 x 8 bit grid (CreateBitGrid, self+8), and the inner one at self+0x8C (the same without the
// 2D9000 / field 20 steps, into self+4) with a 6 x 6 grid (self+0xC). The grids get the piece's fixed outline
// (bits row * width + column) and are attached (GetField0, Call2B7D08Self). Then self keeps the 0x78-byte layout
// (+0x110), a and b (+0x188 / +0x18C), owner (+0x108), a new value pair (CreateWithTwoValues (owner, 0), +0x10C,
// SetHalf5A 1) set up with c (0x198B00), added to the outer box's table (TableAdd2AD8B0), and the position pos
// (SetPosition4C on the box, and a copy at +0x190). Answers self; leaves the registers and lo / hi as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x198198, CreatePuzzleBoxes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t self64 = reg64(ctx, 4), owner64 = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), owner = arg(ctx, 1), layout = arg(ctx, 2), pos = arg(ctx, 6);
    const uint64_t valueA = reg64(ctx, 7), valueB = reg64(ctx, 8), valueC = reg64(ctx, 9), pos64 = reg64(ctx, 10);
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const auto saveArea = [&](int r) { return frame.at(r == 31 ? 0x20u : r == 30 ? 0x30u : 0xB0u - static_cast<uint32_t>(r - 16) * 0x10u); };
    for (int r : {19, 16, 17, 18, 20, 21, 22, 23, 30})
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    g.stf(frame.at(0xC0), ctx->f[20]);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    reload();

    // PS2RECOMP-QUIRK: add.s / sub.s with host float rules
    const uint32_t outer = self + 0x10u, inner = self + 0x8Cu, low = sp, high = sp + 0x10u;
    g.stu64(high, g.ldu64(owner + 0x5Cu));
    g.st32(high + 8u, g.ld32(owner + 0x64u));
    g.stu64(low, g.ldu64(owner + 0x50u));
    g.st32(low + 8u, g.ld32(owner + 0x58u));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(high + c * 4u, sub_s(g.ldf(high + c * 4u), 0.5f));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(low + c * 4u, add_s(g.ldf(low + c * 4u), 0.5f));
    const auto step = [&](uint32_t fn, uint32_t box, int args, uint64_t x = 0, uint64_t y = 0) {
        a0 = sext(box);
        if (args > 1)
            a1 = x;
        if (args > 2)
            a2 = y;
        callAt(fn);
    };
    const auto makeBox = [&](uint32_t box, bool full, uint32_t objectAt, uint32_t gridAt, uint32_t size) {
        step(0x2B2F18u, box, 1); // InitTimer2B2F18
        step(0x2B3000u, box, 2, 0x28u); // SetPair28
        if (full)
            step(0x2D9000u, box, 3, 0xAu, 0xAu); // AddCounts2D9000
        step(0x2D6F48u, box, 3, 0x28u, 0x28u); // AddCounts2D6F48
        step(0x2B2FB8u, box, 2, 0u); // SetSizeC
        step(0x2B2F98u, box, 2, 0x14u); // SetField1C_RetObj
        if (full)
            step(0x2B2FA8u, box, 2, 0x14u); // SetField20_RetObj
        ctx->f[12] = 1.0f;
        a1 = sext(sp);
        a0 = sext(box);
        const uint64_t object = callAt(0x2AD628u); // CreateObject20
        a0 = size;
        a1 = size;
        g.st32(self + objectAt, static_cast<uint32_t>(object));
        const uint64_t grid = callAt(0x2B49A8u); // CreateBitGrid
        g.st32(self + gridAt, static_cast<uint32_t>(grid));
    };
    makeBox(outer, true, 0u, 8u, 8u);
    makeBox(inner, false, 4u, 0xCu, 6u);

    // one bit of a grid: bit row * width + column; the word's address and byte offset land where the game has them
    const auto setBit = [&](uint32_t gridAt, uint32_t row, uint32_t col, uint64_t *addrReg, uint64_t *offReg) {
        const uint32_t grid = g.ld32(self + gridAt);
        const uint32_t index = g.ld32(grid + 4u) * row + col;
        const uint32_t off = (index >> 5) << 2, word = grid + 0xCu + off;
        if (offReg)
            *offReg = off;
        if (addrReg)
            *addrReg = sext(word);
        g.st32(word, g.ld32(word) | 1u << (index & 31u));
        return 1u << (index & 31u);
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
    };
    const auto width = [&](uint32_t gridAt) { return g.ld32(g.ld32(self + gridAt) + 4u); };
    t2 = 6;
    t1 = 1;
    t0 = 2;
    setBit(8u, 4, 4, &a1, &a0);
    setBit(8u, 4, 5, &a0, &a1);
    setBit(8u, 5, 4, &a1, &a0);
    setBit(8u, 3, 5, &a2, &a0);
    a3 = setBit(8u, 5, 3, &a0, nullptr);
    for (uint32_t k = 2; k < 8; ++k) // the outline's left and bottom sides
    {
        mult(width(8u), 6u);
        setBit(8u, 6, k, &a1, &a0);
        mult(k, width(8u));
        t0 = k + 1u;
        a1 = k + 1u < 8u ? 1 : 0;
        setBit(8u, k, 6, &a2, &a0);
    }
    t0 = 1;
    for (uint32_t k = 1; k < 8; ++k)
    {
        setBit(8u, 7, k, &a1, &a0);
        mult(k, width(8u));
        a3 = k + 1u;
        a1 = k + 1u < 8u ? 1 : 0;
        setBit(8u, k, 7, &a2, &a0);
    }
    a0 = sext(g.ld32(self));
    a0 = callAt(0x2AD8A8u); // GetField0
    a1 = sext(g.ld32(self + 8u));
    callAt(0x2AD5E8u); // Call2B7D08Self

    a3 = 1;
    const struct { uint32_t row, col; int addr, off; } bits[14] = {
        {2, 2, 1, 0}, {2, 3, 0, 1}, {3, 2, 1, 0}, {3, 3, 2, 0}, {4, 4, 0, 1}, {4, 5, 1, 0}, {5, 4, 2, 0},
        {5, 5, 1, 0}, {3, 5, 2, 0}, {5, 3, 1, 0}, {1, 4, 0, 1}, {1, 5, 1, 0}, {4, 1, 0, 1}, {5, 1, 1, 0}};
    for (const auto &b : bits)
        setBit(0xCu, b.row, b.col, &r[b.addr], &r[b.off]);
    a3 = setBit(0xCu, 1, 1, nullptr, &a0);
    a0 = sext(g.ld32(self + 4u));
    a0 = callAt(0x2AD8A8u); // GetField0
    a1 = sext(g.ld32(self + 0xCu));
    callAt(0x2AD5E8u);

    // the layout, copied in 8-byte groups as the game loads and stores them
    const auto copyGroup = [&](uint32_t from, uint32_t n) {
        uint64_t v[4];
        for (uint32_t k = 0; k < n; ++k)
            v[k] = g.ldu64(layout + from + k * 8u);
        for (uint32_t k = 0; k < n; ++k)
            g.stu64(self + 0x110u + from + k * 8u, v[k]);
        return v[n - 1];
    };
    copyGroup(0x00u, 4);
    copyGroup(0x20u, 1);
    copyGroup(0x28u, 4);
    copyGroup(0x48u, 1);
    a3 = g.ldu64(layout + 0x58u);
    t3 = g.ldu64(layout + 0x60u);
    copyGroup(0x50u, 4);
    a2 = copyGroup(0x70u, 1);
    a0 = owner64;
    a1 = 0;
    g.st32(self + 0x188u, static_cast<uint32_t>(valueA));
    g.st32(self + 0x18Cu, static_cast<uint32_t>(valueB));
    g.st32(self + 0x108u, owner);
    const uint64_t pair = callAt(0x2AB570u); // CreateWithTwoValues
    a0 = pair;
    g.st32(self + 0x10Cu, static_cast<uint32_t>(pair));
    a1 = 1;
    callAt(0x2A9C70u); // SetHalf5A
    a1 = sext(g.ld32(self + 0x10Cu));
    a2 = valueC;
    a0 = self64;
    callAt(0x198B00u); // CallSetFloat4CThenSetTreeFloat50_198B00
    a1 = sext(g.ld32(self + 0x10Cu));
    a2 = 0;
    a0 = sext(g.ld32(self));
    callAt(0x2AD8B0u); // TableAdd2AD8B0
    a0 = sext(g.ld32(self));
    a0 = callAt(0x2AD8A0u); // GetField4_2AD8A0
    a1 = pos64;
    callAt(0x2B2C20u); // SetPosition4C
    g.stu64(self + 0x190u, g.ldu64(pos));
    g.st32(self + 0x198u, g.ld32(pos + 8u));

    for (int r : {19, 16, 17, 18, 20, 21, 22, 23, 30})
        std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
    ctx->f[20] = g.ldf(frame.at(0xC0));
    setReg64(ctx, 2, self64);
    retVoid(ctx);
}
