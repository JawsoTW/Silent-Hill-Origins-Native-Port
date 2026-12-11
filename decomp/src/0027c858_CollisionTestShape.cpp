// 0x27C858 CollisionTestShape(object, shape, a2, a3): tests a shape against the object's collision (object[0x18]
// = its geometry, whose +0x18 count picks the tree tests below when 2 or more, else the plain ones), by the shape
// type at shape + 0x18 (any other type does nothing):
//   1 (line): the two points at shape + 0 go through the object's frame matrix (0x226528 RwFrameGetLTM(object[4]),
//     copied by 0x24B9F0, transformed by 0x24EBE8(out, shape, 2, matrix)), then 0x27BB90(geometry, object + 0x4C,
//     line, shape, a2, a3) or 0x27A030(geometry, line, shape, a2, a3).
//   3 (sphere): the centre goes through the matrix (count 1); the radius is shape[0xC] times the length of the
//     matrix's at row (+0x20 of the copy); then 0x27C1E0(geometry, object + 0x4C, sphere, shape, a2, a3) or
//     0x27B1F0(geometry, sphere, shape, a2, a3).
//   5 (atomic): the same with the 16-byte world bounding sphere of the atomic at shape + 0 (0x254CF0), its radius
//     at +0xC as the scale.
// Returns the object.
// PS2RECOMP-QUIRK: the row length uses mul.s / add.s / sqrt.s (f0-f2 left as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x27C858, CollisionTestShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x180);
    const uint32_t object = arg(ctx, 0), shape = arg(ctx, 1), a2 = arg(ctx, 2), a3 = arg(ctx, 3);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x160, 17}, {0x150, 18}, {0x130, 20}, {0x120, 21}, {0x170, 16}, {0x140, 19}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x110, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x110, 31, false);
        return ret(ctx, object);
    };
    setReg(ctx, 17, shape);
    setReg(ctx, 18, object);
    setReg(ctx, 20, a2);
    setReg(ctx, 21, a3);
    // the length of the matrix's at row, times scale
    auto rowLength = [&](uint32_t row, float scale) {
        float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2];
        f0 = ldf(row);
        f2 = ldf(row + 4u);
        f0 = mul_s(f0, f0);
        f1 = ldf(row + 8u);
        f2 = mul_s(f2, f2);
        f1 = mul_s(f1, f1);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f1);
        f0 = sqrt_s(f0);
        f1 = scale;
        f0 = mul_s(f0, f1);
        return f0;
    };

    const uint32_t type = g.ld32(shape + 0x18u);
    if (type == 1)
    {
        const uint32_t geometry = g.ld32(object + 0x18u);
        setReg(ctx, 16, geometry);
        const uint32_t matrix = stackFrame.at(0), line = stackFrame.at(0x40);
        call(rdram, ctx, runtime, 0x24B9F0u, {matrix, call(rdram, ctx, runtime, 0x226528u, {g.ld32(object + 4u)})});
        call(rdram, ctx, runtime, 0x24EBE8u, {line, shape, 2, matrix});
        if (static_cast<int32_t>(g.ld32(geometry + 0x18u)) >= 2)
            call(rdram, ctx, runtime, 0x27BB90u, {geometry, object + 0x4Cu, line, shape, a2, a3});
        else
            call(rdram, ctx, runtime, 0x27A030u, {geometry, line, shape, a2, a3});
        return finish();
    }
    if (type == 3)
    {
        const uint32_t geometry = g.ld32(object + 0x18u);
        setReg(ctx, 16, geometry);
        const uint32_t sphere = stackFrame.at(0x60), matrix = stackFrame.at(0x70);
        call(rdram, ctx, runtime, 0x24B9F0u, {matrix, call(rdram, ctx, runtime, 0x226528u, {g.ld32(object + 4u)})});
        call(rdram, ctx, runtime, 0x24EBE8u, {sphere, shape, 1, matrix});
        stf(sphere + 0xCu, rowLength(matrix + 0x20u, ldf(shape + 0xCu)));
        if (static_cast<int32_t>(g.ld32(geometry + 0x18u)) >= 2)
            call(rdram, ctx, runtime, 0x27C1E0u, {geometry, object + 0x4Cu, sphere, shape, a2, a3});
        else
            call(rdram, ctx, runtime, 0x27B1F0u, {geometry, sphere, shape, a2, a3});
        return finish();
    }
    if (type == 5)
    {
        const uint32_t bounds = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(shape)});
        const uint32_t geometry = g.ld32(object + 0x18u);
        setReg(ctx, 19, geometry);
        const uint32_t worldSphere = stackFrame.at(0xB0), sphere = stackFrame.at(0xC0), matrix = stackFrame.at(0xD0);
        uint64_t low = 0, high = 0; // ldl / ldr: unaligned 8-byte copies through v1 and a1
        for (uint32_t b = 0; b < 8u; ++b)
        {
            low |= static_cast<uint64_t>(g.ld8(bounds + b)) << (8u * b);
            high |= static_cast<uint64_t>(g.ld8(bounds + 8u + b)) << (8u * b);
        }
        for (uint32_t b = 0; b < 8u; ++b)
        {
            g.st8(worldSphere + b, static_cast<uint8_t>(low >> (8u * b)));
            g.st8(worldSphere + 8u + b, static_cast<uint8_t>(high >> (8u * b)));
        }
        std::memcpy(&ctx->r[3], &low, 8);
        std::memcpy(&ctx->r[5], &high, 8); // a1 still holds it when RwFrameGetLTM is called
        setReg(ctx, 16, worldSphere);
        call(rdram, ctx, runtime, 0x24B9F0u, {matrix, call(rdram, ctx, runtime, 0x226528u, {g.ld32(object + 4u)})});
        call(rdram, ctx, runtime, 0x24EBE8u, {sphere, worldSphere, 1, matrix});
        stf(sphere + 0xCu, rowLength(matrix + 0x20u, ldf(worldSphere + 0xCu)));
        if (static_cast<int32_t>(g.ld32(geometry + 0x18u)) >= 2)
            call(rdram, ctx, runtime, 0x27C1E0u, {geometry, object + 0x4Cu, sphere, shape, a2, a3});
        else
            call(rdram, ctx, runtime, 0x27B1F0u, {geometry, sphere, shape, a2, a3});
        return finish();
    }
    return finish();
}
