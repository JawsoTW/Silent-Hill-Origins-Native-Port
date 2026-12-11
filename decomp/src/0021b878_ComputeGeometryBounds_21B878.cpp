// 0x21B878 ComputeGeometryBounds(info, geometry): bounds of a geometry's vertices (morph target +0x5C, vertices at
// +0x14, count geometry +0x14), worked out with the geometry locked (0x256620, mode 2) and unlocked after
// (0x256670): info +4 min, +0x10 max, +0x1C centre (half way), +0x28 radius (the farthest vertex from the centre,
// Vec3Length). With a skin (0x282E70): for every vertex and each of its 4 weights in turn, up to the first that is
// not above 0, the vertex is put through that weight's bone matrix (index byte j of the vertex's word, matrices
// 0x40 each, 0x24EBA8) and each bone (8-byte slots on the stack: farthest length, use count) keeps its farthest
// length and counts the use. Bones whose matrix fails 0x2B4740 are dropped; info +0x2C gets the number of bones in
// use and +0x30 a block (0x202490, kind 2, cleared) of {bone index, farthest length} for them.
// As in the game a bone index byte of 64 or more lands past the 64 slots, further up the stack frame.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x21B878, ComputeGeometryBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t geometry = arg(ctx, 1);
    const Frame frame(ctx, 0x320);
    const int saves[9][2] = {{18, 0x2E0}, {19, 0x2D0}, {16, 0x300}, {17, 0x2F0}, {20, 0x2C0},
                             {21, 0x2B0}, {22, 0x2A0}, {23, 0x290}, {30, 0x280}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x270), reg64(ctx, 31));
    g.stf(frame.at(0x310), ctx->f[20]);

    // locals in the frame, as the game keeps them
    const uint32_t minV = frame.at(0), maxV = frame.at(0x10), size = frame.at(0x20), centre = frame.at(0x30);
    const uint32_t tmp = frame.at(0x40), slots = frame.at(0x50);
    const uint32_t infoAt = frame.at(0x250), countAt = frame.at(0x254), bonesAt = frame.at(0x258);
    const uint32_t weightsAt = frame.at(0x25C), indicesAt = frame.at(0x260), vertsAt = frame.at(0x264);
    g.st32(infoAt, arg(ctx, 0));
    g.st32(countAt, g.ld32(geometry + 0x14u));
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };

    const uint32_t morph = g.ld32(geometry + 0x5Cu);
    const uint32_t verts = g.ld32(morph + 0x14u);
    copy12(maxV, verts);
    copy12(minV, maxV);
    setReg(ctx, 4, geometry);
    setReg(ctx, 5, 2u);
    setReg(ctx, 6, g.ld32(maxV + 8u));
    call(rdram, ctx, runtime, 0x256620u, {}); // RpGeometryLock(geometry, 2)

    // PS2RECOMP-QUIRK: float math and compares (sub.s / mul.s / add.s / c.lt.s) round to nearest IEEE here; the EE
    // FPU chops and has no NaN / Inf / denormals
    const int32_t count = static_cast<int32_t>(g.ld32(countAt));
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t v = verts + static_cast<uint32_t>(i) * 12u;
        for (uint32_t k = 0; k < 12u; k += 4u)
            if (lt_s(g.ldf(maxV + k), g.ldf(v + k)))
                g.stf(maxV + k, g.ldf(v + k));
        for (uint32_t k = 0; k < 12u; k += 4u)
            if (lt_s(g.ldf(v + k), g.ldf(minV + k)))
                g.stf(minV + k, g.ldf(v + k));
    }
    const float half = 0.5f;
    for (uint32_t k = 0; k < 12u; k += 4u)
        g.stf(size + k, sub_s(g.ldf(maxV + k), g.ldf(minV + k)));
    for (uint32_t k = 0; k < 12u; k += 4u)
        g.stf(centre + k, add_s(g.ldf(minV + k), mul_s(g.ldf(size + k), half)));

    float radius = 0.0f;
    const int32_t count2 = static_cast<int32_t>(g.ld32(countAt));
    for (int32_t i = 0; i < count2; ++i)
    {
        const uint32_t v = verts + static_cast<uint32_t>(i) * 12u;
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(tmp + k, sub_s(g.ldf(v + k), g.ldf(centre + k)));
        setReg(ctx, 4, tmp);
        call(rdram, ctx, runtime, 0x24EAA0u, {}); // Vec3Length
        if (lt_s(radius, ctx->f[0]))
            radius = ctx->f[0];
    }
    setReg(ctx, 4, geometry);
    call(rdram, ctx, runtime, 0x256670u, {}); // RpGeometryUnlock

    const uint32_t info = g.ld32(infoAt);
    copy12(info + 4u, minV);
    copy12(info + 0x10u, maxV);
    copy12(info + 0x1Cu, centre);
    g.stf(info + 0x28u, radius);
    setReg(ctx, 4, geometry);
    setReg(ctx, 5, info);
    setReg64(ctx, 6, g.ldu64(centre)); // the last copy's words
    setReg(ctx, 7, g.ld32(centre + 8u));
    call(rdram, ctx, runtime, 0x282E70u, {}); // the skin
    const uint32_t skin = static_cast<uint32_t>(reg64(ctx, 2));
    if (skin == 0)
        return ret(ctx, 0u);

    const auto field = [&](uint32_t fn) {
        setReg(ctx, 4, skin);
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    g.st32(bonesAt, field(0x282F10u)); // bone matrices
    const int32_t bones = static_cast<int32_t>(field(0x282EF8u));
    setReg(ctx, 4, slots);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x200u);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(slots, 0, 64 slots)
    g.st32(weightsAt, field(0x282F00u));
    g.st32(indicesAt, field(0x282F08u));
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, g.ld32(countAt));
    g.st32(vertsAt, g.ld32(morph + 0x14u));

    if (static_cast<int32_t>(g.ld32(countAt)) > 0)
    {
        const float zero = 0.0f;
        setReg(ctx, 7, g.ld32(weightsAt));
        int32_t i = 0;
        do
        {
            const uint32_t weights = g.ld32(weightsAt) + static_cast<uint32_t>(i) * 16u;
            const uint32_t index = g.ld32(indicesAt) + static_cast<uint32_t>(i) * 4u;
            setReg(ctx, 6, 0xCu);
            const uint32_t vertexOffset = static_cast<uint32_t>(i) * 12u;
            ctx->lo = sext(vertexOffset); // mult
            ctx->hi = 0;
            for (uint32_t j = 0; j < 4u; ++j)
            {
                if (j != 1u)
                    setReg(ctx, 4, 2u);
                if (j >= 2u)
                    setReg(ctx, 5, 3u);
                const float weight = g.ldf(weights + 4u * j);
                if (!lt_s(zero, weight))
                    break; // the first weight that is not above 0 ends this vertex
                const uint32_t bone = g.ld32(index) >> (j * 8u) & 0xFFu;
                setReg(ctx, 4, tmp);
                setReg(ctx, 5, g.ld32(vertsAt) + vertexOffset);
                setReg(ctx, 6, g.ld32(bonesAt) + (bone << 6));
                setReg(ctx, 7, g.ld32(bonesAt));
                call(rdram, ctx, runtime, 0x24EBA8u, {}); // transform the vertex by the bone's matrix
                setReg(ctx, 4, tmp);
                call(rdram, ctx, runtime, 0x24EAA0u, {}); // Vec3Length
                const float length = ctx->f[0];
                const uint32_t slot = slots + bone * 8u;
                g.st32(slot + 4u, g.ld32(slot + 4u) + 1u);
                if (lt_s(g.ldf(slot), length))
                    g.stf(slot, length);
            }
            ++i;
            setReg(ctx, 4, static_cast<uint32_t>(i));
            setReg(ctx, 7, g.ld32(weightsAt));
        } while (i < static_cast<int32_t>(g.ld32(countAt)));
    }

    // drop bones whose matrix fails the check, count the rest
    uint32_t used = 0;
    setReg(ctx, 6, 0u);
    if (bones > 0)
    {
        uint32_t matrix = g.ld32(bonesAt);
        for (int32_t b = 0; b < bones; ++b, matrix += 0x40u)
        {
            const uint32_t slot = slots + static_cast<uint32_t>(b) * 8u;
            if (static_cast<int32_t>(g.ld32(slot + 4u)) <= 0)
                continue;
            setReg(ctx, 4, matrix);
            call(rdram, ctx, runtime, 0x2B4740u, {});
            if (reg64(ctx, 2) == 0)
                g.st32(slot + 4u, 0u);
        }
        for (int32_t b = 0; b < bones; ++b)
            used += static_cast<int32_t>(g.ld32(slots + static_cast<uint32_t>(b) * 8u + 4u)) > 0 ? 1u : 0u;
    }
    g.st32(g.ld32(infoAt) + 0x2Cu, used);
    setReg(ctx, 4, used * 8u);
    setReg(ctx, 5, 2u);
    setReg(ctx, 6, used);
    setReg(ctx, 7, g.ld32(infoAt));
    call(rdram, ctx, runtime, 0x202490u, {});
    const uint32_t list = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(g.ld32(infoAt) + 0x30u, list);
    setReg(ctx, 4, list);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, used * 8u);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset
    if (bones <= 0)
        return retVoid(ctx);
    uint32_t k = 0;
    for (int32_t b = 0; b < bones; ++b)
    {
        const uint32_t slot = slots + static_cast<uint32_t>(b) * 8u;
        if (static_cast<int32_t>(g.ld32(slot + 4u)) <= 0)
            continue;
        g.st32(g.ld32(g.ld32(infoAt) + 0x30u) + k * 8u, static_cast<uint32_t>(b));
        ctx->f[0] = g.ldf(slot);
        g.stf(g.ld32(g.ld32(infoAt) + 0x30u) + k * 8u + 4u, ctx->f[0]);
        ++k;
    }
    ret(ctx, 0u);
}
