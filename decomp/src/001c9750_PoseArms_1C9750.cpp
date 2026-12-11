// 0x1C9750 PoseArms_1C9750(obj): for each of the four arm parts k = 1..4 it first resets the body frame (+0x2B4's
// matrix at +0x10) to identity and updates it (0x2264B8), then poses the part (frames at +0x2C4 + k*0x28, each frame's matrix at
// *(frame+4) + 0x10): identity, and when the part is attached (+0x2D0) it copies the joint 0x174398(+0x268, +0x2CC)
// times the base frame (0x24B670) and turns it by the angles +0x2E0 / +0x2E4 / +0x310 + (k-1)*0x28 about the axes
// at 0x69F950 / 0x69F960 / 0x69F970 (0x24B8C8); otherwise it turns by -90 and the third angle, offsets by the
// k-th 12-byte entry at 0x69F9C4 (0x24BCD0) and translates by the vector at 0x69F828 (0x24BA90). Each part's frame
// is then updated (0x2264B8).
// The function list runs this entry on into the next functions; only this first function is written here.
// Identity rotation with zero translation; the flags word +0xC gets 0x20003, +0x1C / +0x2C / +0x3C are left alone.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C9750, PoseArms_1C9750, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x100);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x60u), q[16]);
        g.st64(f.at(0x68u), q[17]);
        g.st64(f.at(0x50u), reg64(ctx, 31));
        g.stf(f.at(0xF8u), ctx->f[21]);
        g.stf(f.at(0xF0u), ctx->f[20]);
    }
    auto setIdentity = [&](uint32_t m)
    {
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        g.stf(m + 0x00u, 1.0f);
        g.stf(m + 0x10u, 0.0f);
        const uint32_t flags = g.ld32(m + 0xCu);
        g.stf(m + 0x8u, 0.0f);
        g.st32(m + 0xCu, flags | 0x20003u);
        for (const uint32_t off : {0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.stf(m + off, 0.0f);
    };
    const uint32_t baseSlot = f.at(0x40u);
    g.st32(baseSlot, g.ld32(g.ld32(obj + 0x2C4u) + 4u) + 0x10u);
    const uint32_t product = f.at(0);
    for (uint32_t k = 1; k < 5; ++k)
    {
        setIdentity(g.ld32(obj + 0x2B4u) + 0x10u); // the body frame is reset and updated every round
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x2B4u)});
        const uint32_t part = obj + k * 0x28u;
        const uint32_t frame = g.ld32(g.ld32(part + 0x2C4u) + 4u);
        const uint32_t matrix = frame + 0x10u;
        const uint32_t thirdAngle = obj + 0x310u + (k - 1) * 0x28u;
        setIdentity(matrix);
        if (g.ld32(part + 0x2D0u) != 0)
        {
            const uint32_t joint = call(rdram, ctx, runtime, 0x174398u, {g.ld32(obj + 0x268u), g.ld32(part + 0x2CCu)});
            call(rdram, ctx, runtime, 0x24B670u, {product, joint + 0x10u, g.ld32(baseSlot)});
            for (uint32_t w = 0; w < 0x40u; w += 4)
                g.st32(frame + 0x10u + w, g.ld32(product + w));
            ctx->f[12] = g.ldf(part + 0x2E0u);
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F950u, 1});
            ctx->f[12] = g.ldf(part + 0x2E4u);
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F960u, 1, 0x6A0000u}); // a3 keeps the address's upper half
            ctx->f[12] = g.ldf(thirdAngle);
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F970u, 1});
        }
        else
        {
            ctx->f[12] = -90.0f;
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F950u, 1});
            ctx->f[12] = g.ldf(thirdAngle);
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F970u, 1});
            call(rdram, ctx, runtime, 0x24BCD0u, {matrix, 0x69F9C4u + k * 0xCu, 2});
            const uint32_t offset = f.at(0);
            const uint64_t xy = g.ld64(0x69F828u);
            const uint32_t z = g.ld32(0x69F830u);
            g.st64(offset, xy);
            g.st32(offset + 8u, z);
            setReg64(ctx, 7, xy); // a3 / t0 keep the copied words
            setReg(ctx, 8, z);
            call(rdram, ctx, runtime, 0x24BA90u, {matrix, offset, 1});
        }
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    }
    setReg(ctx, 2, 0); // v0 keeps the loop's last "k < 5" test
    retVoid(ctx);
}
