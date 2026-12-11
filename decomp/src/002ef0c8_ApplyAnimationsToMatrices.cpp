// 0x2EF0C8 ApplyAnimationsToMatrices(object): rebuilds the object's two matrices (its plugin data at object +
// gp-0x6F58: matrices +0 / +4, each reset to identity with flags +0xC |= 0x20003 when there) from up to eight
// animations (+8..+0x24). For each key of an animation (count +0x2C, size +0x24, keys from +0x54, the callback's
// data from +0x4C) the matrix it drives (the word at its class's +0x14 table + 0x20, only 0 or 1, and only when that
// matrix is there) gets the key's transform applied (MatrixTransform 0x24BE90(matrix, transform, 1)). The
// transform is made from the key on the stack by the animation's callback +0x3C, except for the two the game knows:
//   MakeMatrixFromRows 0x2F02F0: rows (+0, +4), (+8, +0xC), translation (+0x10, +0x14), the rest 0, flags cleared
//     (ClearFlags20003 0x24B650);
//   AngleTransformToMatrix 0x2F0598: rows (+4, +0xC), (0, +8) and translation (+0x10, +0x14), moved by the
//     vector at 0x6AFFB8 (MatrixTranslate 0x24BCD0), turned by +0 * gp-0x7CFC degrees about the axis at 0x6AFFD8
//     (copied to the frame; MatrixRotate 0x24B8C8) and moved back by 0x6AFFC8.
// A key whose matrix is skipped does not move the key / data pointers on (as the game does). Then SetState5Slot
// 0x2811C8(object, matrix 0, matrix 1). Returns object.
// 0x110-byte frame: the transform +0, the axis +0x40, the axis address +0x54, object +0x50, the slot list +0x58,
// the next slot +0x5C, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0, f20 +0x100.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2EF0C8, ApplyAnimationsToMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = reg(ctx, 4);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    g.st32(sp + 0x50u, object);
    const int slotOf[9] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0..s7, fp
    const uint32_t data = g.ld32(sp + 0x50u) + g.ld32(reg(ctx, 28) - 0x6F58u); // fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x60u, ra);
    g.stf(sp + 0x100u, ctx->f[20]);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); };

    // both matrices back to identity
    if (const uint32_t m = g.ld32(data); m != 0)
    {
        const uint32_t flags = g.ld32(m + 0xCu);
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        g.st32(m + 0xCu, flags | 0x20003u);
        g.stf(m, 1.0f);
        for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.st32(m + zero, 0);
    }
    if (const uint32_t m = g.ld32(data + 4u); m != 0)
    {
        const uint32_t flags = g.ld32(m + 0xCu);
        g.stf(m, 1.0f);
        g.st32(m + 0x30u, 0);
        g.st32(m + 0xCu, flags | 0x20003u);
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.st32(m + zero, 0);
    }
    setReg(ctx, 4, 0x20003);
    setReg(ctx, 5, data + 8u);
    g.st32(sp + 0x58u, data + 8u);

    const uint32_t transform = sp, axis = sp + 0x40u;
    for (uint32_t k = 0; k < 8;)
    {
        const uint32_t animation = g.ld32(g.ld32(sp + 0x58u) + k * 4u); // s1
        g.st32(sp + 0x5Cu, ++k);
        if (animation == 0)
            continue;
        const uint32_t which = g.ld32(g.ld32(animation) + 0x14u) + 0x20u; // s3
        const uint32_t keySize = g.ld32(animation + 0x24u);              // s7
        const uint32_t make = g.ld32(animation + 0x3Cu);                  // s4
        if (static_cast<int32_t>(g.ld32(animation + 0x2Cu)) <= 0)
            continue;
        setReg(ctx, 5, axis);
        const float degrees = g.ldf(reg(ctx, 28) - 0x7CFCu); // f20
        ctx->f[20] = degrees;
        g.st32(sp + 0x54u, axis);
        uint32_t key = animation + 0x54u, userData = animation + 0x4Cu; // s0, s6
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(animation + 0x2Cu)); ++i)
        {
            const uint32_t index = g.ld32(which + static_cast<uint32_t>(i) * 4u);
            if (index >= 2u)
                continue;
            const uint32_t matrix = g.ld32(data + index * 4u); // s2
            if (matrix == 0)
                continue;
            setReg(ctx, 6, 0x2F02F0u);
            if (make == 0x2F02F0u)
            {
                g.stf(transform, g.ldf(key));
                g.st32(transform + 0x8u, 0);
                g.stf(transform + 0x4u, g.ldf(key + 4u));
                g.stf(transform + 0x10u, g.ldf(key + 8u));
                g.st32(transform + 0x18u, 0);
                g.stf(transform + 0x14u, g.ldf(key + 0xCu));
                g.st32(transform + 0x20u, 0);
                g.st32(transform + 0x24u, 0);
                g.st32(transform + 0x28u, 0);
                g.stf(transform + 0x30u, g.ldf(key + 0x10u));
                g.st32(transform + 0x38u, 0);
                g.stf(transform + 0x34u, g.ldf(key + 0x14u));
                setReg(ctx, 4, transform);
                fn(0x24B650u);
            }
            else if (make == 0x2F0598u)
            {
                const uint32_t axisFrom = 0x6AFFD8u;
                uint8_t bytes[8];
                for (uint32_t b = 0; b < 8; ++b)
                    bytes[b] = static_cast<uint8_t>(g.ld8(axisFrom + b));
                const uint32_t z = g.ld32(axisFrom + 8u);
                for (uint32_t b = 0; b < 8; ++b)
                    g.st8(axis + b, bytes[b]);
                g.st32(axis + 8u, z);
                setReg(ctx, 5, z);
                g.stf(transform, g.ldf(key + 4u));
                g.st32(transform + 0x8u, 0);
                g.stf(transform + 0x4u, g.ldf(key + 0xCu));
                g.st32(transform + 0x10u, 0);
                g.st32(transform + 0x18u, 0);
                g.stf(transform + 0x14u, g.ldf(key + 8u));
                g.st32(transform + 0x20u, 0);
                g.st32(transform + 0x24u, 0);
                g.st32(transform + 0x28u, 0);
                g.stf(transform + 0x30u, g.ldf(key + 0x10u));
                g.st32(transform + 0x38u, 0);
                g.stf(transform + 0x34u, g.ldf(key + 0x14u));
                setReg(ctx, 4, transform);
                fn(0x24B650u);
                setReg(ctx, 4, transform);
                setReg(ctx, 5, 0x6AFFB8u);
                setReg(ctx, 6, 2);
                fn(0x24BCD0u);
                setReg(ctx, 4, transform);
                setReg(ctx, 5, g.ld32(sp + 0x54u));
                setReg(ctx, 6, 2);
                ctx->f[12] = mul_s(g.ldf(key), ctx->f[20]);
                fn(0x24B8C8u);
                setReg(ctx, 4, transform);
                setReg(ctx, 5, 0x6AFFC8u);
                setReg(ctx, 6, 2);
                fn(0x24BCD0u);
            }
            else
            {
                setReg(ctx, 4, transform);
                setReg(ctx, 5, userData);
                fn(make);
            }
            setReg(ctx, 4, matrix);
            setReg(ctx, 5, transform);
            setReg(ctx, 6, 1);
            fn(0x24BE90u);
            key += keySize;
            userData += keySize;
        }
    }
    setReg(ctx, 6, g.ld32(data + 4u));
    setReg(ctx, 5, g.ld32(data));
    setReg(ctx, 4, g.ld32(sp + 0x50u));
    fn(0x2811C8u);
    ctx->f[20] = g.ldf(sp + 0x100u);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, g.ld32(sp + 0x50u));
    retVoid(ctx);
}
