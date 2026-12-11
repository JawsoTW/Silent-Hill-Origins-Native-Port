// 0x157550 AddBasisSlot_157550(owner, pos, dir): fills the next of the owner's four 0x50-byte slots (index
// owner+0x850, slots from owner+0x710): releases what it held (ReleaseField4_15D170), sets its object to entry 7 of
// the table 0x338658 (GetTable338658Entry44 0x1620A8, SetWordNonZero 0x15D078), starts its list with the name at
// *(*0x33870C + 0xC) (StartList_15D088 (slot, name, 0, 1)), stores pos at slot+0x40, then builds an orthonormal
// basis from dir: forward = dir normalised (Dot3 0x1190B0, sqrt), side = up (0, 1, 0) x forward normalised, up' =
// forward x side; side / up' / forward go to slot+0x10 / +0x20 / +0x30, each matrix flagged with ClearFlags20003
// (0x24B650). Advances the index (back to 0 after 3) and returns whether it was below 4.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x157550, AddBasisSlot_157550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t pos = arg(ctx, 1);
    const uint32_t dir = arg(ctx, 2);
    const Frame frame(ctx, 0xA0);
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const float one = fbits(0x3F800000u);

    const uint32_t slot = owner + mult(g.ld32(owner + 0x850), 0x50) + 0x710;
    if (g.ld32(slot + 4) != 0)
        call(rdram, ctx, runtime, 0x15D170u, {slot});
    const uint32_t object = call(rdram, ctx, runtime, 0x1620A8u, {7});
    call(rdram, ctx, runtime, 0x15D078u, {slot, object});
    call(rdram, ctx, runtime, 0x15D088u, {slot, g.ld32(g.ld32(0x33870Cu) + 0xC), 0, 1});
    g.st64(slot + 0x40, g.ldu64(pos)); // 12 bytes, ldl / ldr then sdl / sdr
    g.st32(slot + 0x48, g.ld32(pos + 8));
    call(rdram, ctx, runtime, 0x24B650u, {slot + 0x10});

    const uint32_t side = frame.at(0), up = frame.at(0x10), forward = frame.at(0x20);
    g.stf(side, one);
    g.st32(side + 4, 0);
    g.st32(side + 8, 0);
    g.st32(up, 0);
    g.stf(up + 4, one);
    g.st32(up + 8, 0);
    const uint64_t dirLow = g.ldu64(dir);
    const uint32_t dirZ = g.ld32(dir + 8);
    g.st64(forward, dirLow);
    g.st32(forward + 8, dirZ);
    setReg64(ctx, 6, dirLow); // the copy's registers, which Dot3 still sees
    setReg(ctx, 7, dirZ);

    // scales a vector on the stack to unit length (left as it is when its length is not above 0)
    // PS2RECOMP-QUIRK: sqrt.s / div.s / mul.s / sub.s go through the recompiler's FPU helpers.
    const auto normalise = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = sqrt_s(ctx->f[0]);
        const float scale = lt_s(0.0f, length) ? div_s(one, length) : length;
        g.stf(v, mul_s(g.ldf(v), scale));
        g.stf(v + 4, mul_s(g.ldf(v + 4), scale));
        g.stf(v + 8, mul_s(g.ldf(v + 8), scale));
    };
    normalise(forward);
    {
        const float fx = g.ldf(forward), fy = g.ldf(forward + 4), fz = g.ldf(forward + 8);
        const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        g.stf(side + 8, sub_s(mul_s(ux, fy), mul_s(uy, fx)));
        g.stf(side + 4, sub_s(mul_s(uz, fx), mul_s(ux, fz)));
        g.stf(side, sub_s(mul_s(uy, fz), mul_s(uz, fy)));
    }
    normalise(side);
    {
        const float fx = g.ldf(forward), fy = g.ldf(forward + 4), fz = g.ldf(forward + 8);
        const float sx = g.ldf(side), sy = g.ldf(side + 4), sz = g.ldf(side + 8);
        g.stf(up, sub_s(mul_s(fy, sz), mul_s(fz, sy)));
        g.stf(up + 8, sub_s(mul_s(fx, sy), mul_s(fy, sx)));
        g.stf(up + 4, sub_s(mul_s(fz, sx), mul_s(fx, sz)));
    }
    g.st64(slot + 0x20, g.ldu64(up));
    g.st32(slot + 0x28, g.ld32(up + 8));
    g.st64(slot + 0x30, g.ldu64(forward));
    g.st32(slot + 0x38, g.ld32(forward + 8));
    const uint64_t sideLow = g.ldu64(side);
    const uint32_t sideZ = g.ld32(side + 8);
    g.st64(slot + 0x10, sideLow);
    g.st32(slot + 0x18, sideZ);
    setReg(ctx, 5, g.ld32(up + 8)); // the copies' registers, which ClearFlags20003 still sees
    setReg64(ctx, 6, sideLow);
    setReg(ctx, 7, sideZ);
    call(rdram, ctx, runtime, 0x24B650u, {slot + 0x10});

    const uint32_t next = g.ld32(owner + 0x850) + 1;
    g.st32(owner + 0x850, next);
    const bool inRange = int32_t(next) < 4;
    if (!inRange)
        g.st32(owner + 0x850, 0);
    ret(ctx, inRange ? 1 : 0);
}
