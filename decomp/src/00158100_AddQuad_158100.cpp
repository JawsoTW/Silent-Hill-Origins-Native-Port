// 0x158100 AddQuad_158100(ring, basis, width, height, alpha): adds a camera-facing quad to a ring of quads. The basis
// holds right (+0), up (+0x10), forward (+0x20) and position (+0x30). The centre is the position pushed 0.01 along up.
// The quad (0x50 bytes, slot ring+0 of the buffer from GetField8_1590C0(ring+4)) gets its four corners centre+F-R,
// centre+F+R, centre-F+R, centre-F-R (R = right * width, F = forward * height), uv words 0, 0, 1.0, 1.0, a grey
// colour of alpha * 255 with full alpha (+0x40..+0x43) and the up vector as its normal (+0x44). The ring's 32-byte
// entry (+8) keeps ((width + height) / 2) squared, the alpha and the centre. The slot then advances and wraps to 0 at
// GetField4_1590C8(ring+4). Returns that count.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x158100, AddQuad_158100, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = arg(ctx, 0), basis = arg(ctx, 1);
    const float width = farg(ctx, 0), height = farg(ctx, 1), alpha = farg(ctx, 2);
    const Frame frame(ctx, 0xB0);
    struct Vec { float x, y, z; };
    const auto load = [&](uint32_t at) { return Vec{g.ldf(at), g.ldf(at + 4), g.ldf(at + 8)}; };
    const auto store = [&](uint32_t at, const Vec &v) { g.stf(at, v.x); g.stf(at + 4, v.y); g.stf(at + 8, v.z); };
    const auto scale = [](const Vec &v, float s) { return Vec{mul_s(v.x, s), mul_s(v.y, s), mul_s(v.z, s)}; };
    const auto plus = [](const Vec &a, const Vec &b) { return Vec{add_s(a.x, b.x), add_s(a.y, b.y), add_s(a.z, b.z)}; };
    const auto minus = [](const Vec &a, const Vec &b) { return Vec{sub_s(a.x, b.x), sub_s(a.y, b.y), sub_s(a.z, b.z)}; };

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / cvt.w.s go through the recompiler's FPU helpers.
    const Vec centre = plus(load(basis + 0x30), scale(load(basis + 0x10), fbits(0x3C23D70Au)));
    const uint32_t buffer = call(rdram, ctx, runtime, 0x1590C0u, {g.ld32(ring + 4)}); // GetField8_1590C0
    const int64_t offset = int64_t(int32_t(g.ld32(ring))) * 0x50;
    ctx->lo = sext(uint32_t(offset));
    ctx->hi = sext(uint32_t(uint64_t(offset) >> 32));
    const uint32_t quad = buffer + uint32_t(offset);

    const Vec right = scale(load(basis), width);
    const Vec forward = scale(load(basis + 0x20), height);
    store(quad + 0x00, minus(plus(centre, forward), right));
    store(quad + 0x0C, plus(plus(centre, forward), right));
    store(quad + 0x18, plus(minus(centre, forward), right));
    store(quad + 0x24, minus(minus(centre, forward), right));
    g.st32(quad + 0x3C, 0x3F800000u);
    g.st32(quad + 0x30, 0);
    const uint32_t grey = uint32_t(cvtws(mul_s(alpha, fbits(0x437F0000u)))) & 0xFF;
    g.st32(quad + 0x34, 0);
    g.st32(quad + 0x38, 0x3F800000u);
    g.stu64(quad + 0x44, g.ldu64(basis + 0x10));
    g.st32(quad + 0x4C, g.ld32(basis + 0x18));
    g.st8(quad + 0x43, 0xFF);
    g.st8(quad + 0x42, uint8_t(grey));
    g.st8(quad + 0x40, uint8_t(grey));
    g.st8(quad + 0x41, uint8_t(grey));

    const float half = mul_s(add_s(width, height), fbits(0x3F000000u));
    const uint32_t entry = g.ld32(ring + 8) + (g.ld32(ring) << 5);
    g.stf(entry + 4, alpha);
    g.stf(entry + 0, mul_s(half, half));
    store(entry + 0x10, centre);

    g.st32(ring, g.ld32(ring) + 1);
    const uint32_t count = call(rdram, ctx, runtime, 0x1590C8u, {g.ld32(ring + 4)}); // GetField4_1590C8
    if (!(int32_t(g.ld32(ring)) < int32_t(count)))
        g.st32(ring, 0);
    ret(ctx, count);
}
