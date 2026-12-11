// 0x2B91D8 AddContactRow (solver, contact): appends a contact row for the current body (+0xF8) into the solver's 4-wide arrays: slot k = +0x108
// + the body's row count (table +0xB8); nine floats of the contact (+0x40..+0x60) go to lane k & 3 of block k >> 2 of the
// arrays at +0x28, +0x1C, +0x64, +0x10, +0x34, +0x40, +0x4C, +0x58, +0x88; its four 12-byte vectors (+0, +0x10, +0x20, +0x30)
// into the 64-byte record of that lane (block k >> 2 of 256 bytes at +0), with the body's pair of ids (+0xAC, 8 bytes per
// body) and the body index beside them; +0x68 into the word array at +0x94. Returns the body's new row count
#include "decomp_d.h"

PS2X_DECOMP(0x2B91D8, AddContactRow, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), c = arg(ctx, 1);
    const uint32_t body = g.ld32(s + 0xF8);
    const uint32_t k = g.ld32(s + 0x108) + g.ld32(g.ld32(s + 0xB8) + body * 4);
    const uint32_t block = static_cast<uint32_t>(static_cast<int32_t>(k) >> 2), lane = k & 3;
    const uint32_t off = block * 16 + lane * 4;
    const uint32_t firstArrays[] = {0x28, 0x1C, 0x64, 0x10, 0x34}; // for contact +0x40, +0x44, ... +0x50
    for (uint32_t i = 0; i < 5; ++i)
        g.st32(g.ld32(s + firstArrays[i]) + off, g.ld32(c + 0x40 + i * 4));
    const uint32_t lastArray = g.ld32(s + 0x88);
    const uint32_t pair = g.ld32(s + 0xAC) + body * 8;
    const uint32_t idA = g.ld32(pair), idB = g.ld32(pair + 4);
    const uint32_t moreArrays[] = {0x40, 0x4C, 0x58}; // for +0x54, +0x58, +0x5C
    for (uint32_t i = 0; i < 3; ++i)
        g.st32(g.ld32(s + moreArrays[i]) + off, g.ld32(c + 0x54 + i * 4));
    const uint32_t last = g.ld32(c + 0x60);
    std::memcpy(&ctx->f[0], &last, 4); // (f0 carries the last float)
    g.st32(lastArray + off, last);
    const uint32_t rec = block * 256 + lane * 64;
    const auto copy12 = [&](uint32_t at) {
        const uint32_t to = g.ld32(s) + rec + at;
        g.stu64(to, g.ldu64(c + at));
        g.st32(to + 8, g.ld32(c + at + 8));
    };
    copy12(0);
    copy12(0x10);
    g.st32(g.ld32(s) + rec + 0xC, idA);
    g.st32(g.ld32(s) + rec + 0x1C, g.ld32(s + 0xF8));
    copy12(0x20);
    copy12(0x30);
    const uint32_t words = g.ld32(s + 0x94), counts = g.ld32(s + 0xB8);
    g.st32(g.ld32(s) + rec + 0x2C, idB);
    g.st32(g.ld32(s) + rec + 0x3C, g.ld32(s + 0xF8));
    g.st32(words + (block * 4 + lane) * 4, g.ld32(c + 0x68));
    const uint32_t count = counts + g.ld32(s + 0xF8) * 4;
    g.st32(count, g.ld32(count) + 1);
    ret(ctx, g.ld32(count));
}
