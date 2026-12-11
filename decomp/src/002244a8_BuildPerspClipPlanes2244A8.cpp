// 0x2244A8 BuildPerspClipPlanes2244A8(camera) (RenderWare's camera frustum build for a perspective camera): the 8
// frustum corners at camera +0x124 (near quad then far quad, 12 bytes each) are made in camera space from the view
// offset (+0x68 / +0x6C), view window (+0x78 / +0x7C) and the near / far distances (+0x80 / +0x84), then moved into
// world space by the frame's matrix (0x24EBE8(corners, corners, 8, frame +0x50)). The 6 planes at +0x94 (normal,
// distance, three "normal component is not negative" bytes; 0x14 each) follow: near = the frame's at vector (+0x70)
// through far corner 0... far its negation through corner 0; left / top from cross products of corner edges,
// normalised (1 / length when the length is positive, else the length itself scales them); right / bottom are their
// negations through the far corner 3 (+0x24).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x2244A8, BuildPerspClipPlanes2244A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    static const uint32_t kAt[4] = {0x60, 0x50, 0x40, 0x30}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    g.stf(frame.at(0x70), ctx->f[20]);
    float *f = ctx->f;
    const uint32_t sp = frame.at(0);
    const uint32_t cam = reg(ctx, 4);
    const uint32_t c = cam + 0x124u; // the corners
    const uint32_t p = cam + 0x94u;  // the planes
    // a plane's three sign bytes: 1 where the stored normal component's sign bit is clear
    auto signs = [&](uint32_t normal, uint32_t to)
    {
        for (uint32_t k = 0; k < 3; ++k)
            g.st8(to + k, static_cast<uint8_t>((static_cast<int32_t>(g.ld32(normal + 4u * k)) >> 31) + 1));
    };

    // the corners in camera space
    f[20] = 1.0f;
    f[1] = g.ldf(cam + 0x80u); // near
    f[2] = g.ldf(cam + 0x78u);
    f[9] = sub_s(f[20], f[1]);
    f[3] = g.ldf(cam + 0x68u);
    f[2] = neg_s(f[2]);
    f[5] = g.ldf(cam + 0x6Cu);
    f[0] = g.ldf(cam + 0x84u); // far
    f[4] = neg_s(f[3]);
    const uint32_t frameObj = g.ld32(cam + 4u);
    f[10] = g.ldf(cam + 0x7Cu);
    f[11] = mul_s(f[9], f[2]);
    g.stf(cam + 0x150u, f[1]);
    f[8] = sub_s(f[20], f[0]);
    g.stf(cam + 0x144u, f[1]);
    g.stf(cam + 0x138u, f[1]);
    f[7] = add_s(f[4], f[11]);
    g.stf(c + 8u, f[1]);
    f[6] = add_s(f[3], f[11]);
    g.stf(cam + 0x180u, f[0]);
    f[11] = mul_s(f[8], f[2]);
    g.stf(cam + 0x174u, f[0]);
    f[1] = neg_s(f[5]);
    g.stf(cam + 0x168u, f[0]);
    g.stf(c + 0x38u, f[0]);
    f[4] = add_s(f[4], f[11]);
    f[3] = add_s(f[3], f[11]);
    g.stf(cam + 0x124u, f[6]);
    g.stf(cam + 0x148u, f[6]);
    f[11] = mul_s(f[9], f[10]);
    g.stf(cam + 0x13Cu, f[7]);
    g.stf(c + 0xCu, f[7]);
    g.stf(cam + 0x178u, f[3]);
    f[2] = add_s(f[1], f[11]);
    g.stf(c + 0x30u, f[3]);
    f[0] = add_s(f[5], f[11]);
    g.stf(cam + 0x16Cu, f[4]);
    f[11] = mul_s(f[8], f[10]);
    g.stf(c + 0x3Cu, f[4]);
    g.stf(cam + 0x134u, f[0]);
    g.stf(c + 4u, f[0]);
    f[5] = add_s(f[5], f[11]);
    g.stf(cam + 0x14Cu, f[2]);
    f[1] = add_s(f[1], f[11]);
    g.stf(c + 0x1Cu, f[2]);
    g.stf(cam + 0x164u, f[5]);
    g.stf(c + 0x34u, f[5]);
    g.stf(cam + 0x17Cu, f[1]);
    g.stf(c + 0x4Cu, f[1]);
    call(rdram, ctx, runtime, 0x24EBE8u, {c, c, 8u, frameObj + 0x50u}); // into world space

    // near: the frame's at vector, through far corner 0
    for (uint32_t b = 0; b < 12; ++b)
        g.st8(p + b, g.ld8(frameObj + 0x70u + b));
    f[2] = g.ldf(p);
    f[0] = mul_s(g.ldf(c + 0x30u), f[2]);
    f[4] = g.ldf(p + 4u);
    f[1] = mul_s(g.ldf(c + 0x34u), f[4]);
    f[2] = g.ldf(p + 8u);
    f[3] = mul_s(g.ldf(c + 0x38u), f[2]);
    f[0] = add_s(f[0], f[1]);
    f[0] = add_s(f[0], f[3]);
    g.stf(p + 0xCu, f[0]);
    g.st8(p + 0x11u, static_cast<uint8_t>((static_cast<int32_t>(g.ld32(p + 4u)) >> 31) + 1));
    g.st8(p + 0x12u, static_cast<uint8_t>((static_cast<int32_t>(g.ld32(p + 8u)) >> 31) + 1));
    g.st8(p + 0x10u, static_cast<uint8_t>((static_cast<int32_t>(g.ld32(p)) >> 31) + 1));
    // far: the negation, through near corner 0
    f[0] = neg_s(g.ldf(p));
    f[4] = neg_s(f[4]);
    f[2] = neg_s(f[2]);
    g.stf(p + 0x14u, f[0]);
    g.stf(p + 0x18u, f[4]);
    g.stf(p + 0x1Cu, f[2]);
    f[1] = mul_s(g.ldf(cam + 0x124u), f[0]);
    f[3] = mul_s(g.ldf(c + 4u), f[4]);
    f[5] = mul_s(g.ldf(c + 8u), f[2]);
    f[1] = add_s(f[1], f[3]);
    f[1] = add_s(f[1], f[5]);
    signs(p + 0x14u, p + 0x24u);
    g.stf(p + 0x20u, f[1]);

    // left: (corner 1 - far corner 1) x (far corner 2 - far corner 1), normalised
    f[2] = g.ldf(c + 0x3Cu);
    f[8] = g.ldf(c + 0x40u);
    f[1] = g.ldf(c + 0x44u);
    f[7] = sub_s(g.ldf(c + 0xCu), f[2]);
    f[6] = sub_s(g.ldf(c + 0x10u), f[8]);
    f[5] = sub_s(g.ldf(c + 0x14u), f[1]);
    g.stf(sp + 0u, f[7]);
    g.stf(sp + 4u, f[6]);
    g.stf(sp + 8u, f[5]);
    f[0] = sub_s(g.ldf(c + 0x48u), f[2]);
    f[4] = sub_s(g.ldf(c + 0x4Cu), f[8]);
    f[3] = sub_s(g.ldf(c + 0x50u), f[1]);
    g.stf(sp + 0x10u, f[0]);
    g.stf(sp + 0x14u, f[4]);
    g.stf(sp + 0x18u, f[3]);
    f[1] = mul_s(f[6], f[3]);
    f[6] = mul_s(f[6], f[0]);
    f[2] = mul_s(f[7], f[4]);
    f[0] = mul_s(f[5], f[0]);
    f[7] = mul_s(f[7], f[3]);
    f[5] = mul_s(f[5], f[4]);
    f[2] = sub_s(f[2], f[6]);
    f[0] = sub_s(f[0], f[7]);
    f[1] = sub_s(f[1], f[5]);
    g.stf(p + 0x30u, f[2]);
    g.stf(p + 0x2Cu, f[0]);
    g.stf(p + 0x28u, f[1]);
    f[1] = mul_s(f[1], f[1]);
    f[0] = mul_s(f[0], f[0]);
    f[2] = mul_s(f[2], f[2]);
    f[1] = add_s(f[1], f[0]);
    f[1] = add_s(f[1], f[2]);
    f[8] = sqrt_s(f[1]);
    f[0] = 0.0f;
    const bool leftPositive = setCC(ctx, lt_s(f[0], f[8]));
    f[0] = g.ldf(p + 0x28u);
    if (leftPositive)
        f[8] = div_s(f[20], f[8]);
    f[1] = g.ldf(p + 0x2Cu);
    f[2] = g.ldf(p + 0x30u);
    f[0] = mul_s(f[0], f[8]);
    f[1] = mul_s(f[1], f[8]);
    f[2] = mul_s(f[2], f[8]);
    g.stf(p + 0x28u, f[0]);
    g.stf(p + 0x2Cu, f[1]);
    g.stf(p + 0x30u, f[2]);
    f[3] = mul_s(g.ldf(c + 0xCu), f[0]);
    f[4] = mul_s(g.ldf(c + 0x10u), f[1]);
    f[5] = mul_s(g.ldf(c + 0x14u), f[2]);
    f[3] = add_s(f[3], f[4]);
    f[3] = add_s(f[3], f[5]);
    signs(p + 0x28u, p + 0x38u);
    g.stf(p + 0x34u, f[3]);

    // top: (far corner 0 - far corner 1) x (corner 1 - far corner 1), normalised
    f[2] = sub_s(g.ldf(c + 0x30u), g.ldf(c + 0x3Cu));
    f[4] = sub_s(g.ldf(c + 0x34u), g.ldf(c + 0x40u));
    f[3] = sub_s(g.ldf(c + 0x38u), g.ldf(c + 0x44u));
    g.stf(sp + 0x10u, f[2]);
    g.stf(sp + 0x14u, f[4]);
    g.stf(sp + 0x18u, f[3]);
    f[1] = g.ldf(sp + 8u);
    f[0] = g.ldf(sp + 0u);
    f[6] = mul_s(f[2], f[1]);
    f[1] = mul_s(f[4], f[1]);
    f[5] = g.ldf(sp + 4u);
    f[4] = mul_s(f[4], f[0]);
    f[0] = mul_s(f[3], f[0]);
    f[2] = mul_s(f[2], f[5]);
    f[3] = mul_s(f[3], f[5]);
    f[0] = sub_s(f[0], f[6]);
    f[2] = sub_s(f[2], f[4]);
    f[1] = sub_s(f[1], f[3]);
    g.stf(p + 0x40u, f[0]);
    g.stf(p + 0x44u, f[2]);
    g.stf(p + 0x3Cu, f[1]);
    f[1] = mul_s(f[1], f[1]);
    f[0] = mul_s(f[0], f[0]);
    f[2] = mul_s(f[2], f[2]);
    f[1] = add_s(f[1], f[0]);
    f[1] = add_s(f[1], f[2]);
    f[8] = sqrt_s(f[1]);
    f[0] = 0.0f;
    const bool topPositive = setCC(ctx, lt_s(f[0], f[8]));
    f[4] = g.ldf(p + 0x3Cu);
    if (topPositive)
    {
        f[0] = 1.0f;
        f[8] = div_s(f[0], f[8]);
    }
    f[5] = g.ldf(p + 0x40u);
    f[6] = g.ldf(p + 0x44u);
    f[4] = mul_s(f[4], f[8]);
    f[5] = mul_s(f[5], f[8]);
    f[6] = mul_s(f[6], f[8]);
    g.stf(p + 0x3Cu, f[4]);
    g.stf(p + 0x40u, f[5]);
    g.stf(p + 0x44u, f[6]);
    f[1] = mul_s(g.ldf(c + 0xCu), f[4]);
    f[0] = mul_s(g.ldf(c + 0x10u), f[5]);
    f[2] = mul_s(g.ldf(c + 0x14u), f[6]);
    f[1] = add_s(f[1], f[0]);
    f[1] = add_s(f[1], f[2]);
    signs(p + 0x3Cu, p + 0x4Cu);
    g.stf(p + 0x48u, f[1]);

    // right: the left plane negated, through corner 3 (+0x24)
    f[0] = neg_s(g.ldf(p + 0x28u));
    f[1] = neg_s(g.ldf(p + 0x2Cu));
    f[2] = neg_s(g.ldf(p + 0x30u));
    g.stf(p + 0x50u, f[0]);
    g.stf(p + 0x54u, f[1]);
    g.stf(p + 0x58u, f[2]);
    f[3] = mul_s(g.ldf(c + 0x24u), f[0]);
    f[7] = mul_s(g.ldf(c + 0x28u), f[1]);
    f[8] = mul_s(g.ldf(c + 0x2Cu), f[2]);
    f[3] = add_s(f[3], f[7]);
    f[3] = add_s(f[3], f[8]);
    signs(p + 0x50u, p + 0x60u);
    g.stf(p + 0x5Cu, f[3]);
    // bottom: the top plane negated, through corner 3
    f[4] = neg_s(f[4]);
    f[5] = neg_s(f[5]);
    g.stf(p + 0x64u, f[4]);
    f[6] = neg_s(f[6]);
    g.stf(p + 0x68u, f[5]);
    g.stf(p + 0x6Cu, f[6]);
    f[0] = mul_s(g.ldf(c + 0x24u), f[4]);
    f[1] = mul_s(g.ldf(c + 0x28u), f[5]);
    f[2] = mul_s(g.ldf(c + 0x2Cu), f[6]);
    f[0] = add_s(f[0], f[1]);
    f[0] = add_s(f[0], f[2]);
    signs(p + 0x64u, p + 0x74u);
    g.stf(p + 0x70u, f[0]);

    setReg64(ctx, 2, sext(static_cast<uint32_t>((static_cast<int32_t>(g.ld32(p + 0x6Cu)) >> 31) + 1)));
    for (int i = 0; i < 4; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    f[20] = g.ldf(frame.at(0x70));
    ctx->pc = reg(ctx, 31);
}
