// 0x2559F8 StreamReadClump(stream): reads a clump (chunk 0x10 header via 0x249C28(stream, 1), version 0x35000..
// 0x37002, then 0xC bytes {atomics, lights, cameras} at sp+0x10): the clump from 0x255728(), its frame list (chunk
// 0xE, 0x222EF0(stream, list at sp+0); the clump's frame +4 = the list's first frame), the geometry list (chunk 0x1A,
// 0x254650(stream, list at sp+0x20)), then the atomics (chunk 0x14, 0x254918(stream, frames, geometries), added with
// 0x255888), the lights (chunk 1 + 4-byte frame index, chunk 0x12, 0x257658(stream)) and the cameras (chunk 1 +
// frame index, chunk 5, 0x303250(stream)), each light / camera put on its frame (0x22B5A8) and added (0x2558E0 /
// 0x255950). Last the plugin data 0x24DC20(0x5C11F8, stream, clump). Returns the clump, or 0: a bad version
// reports 0x80000004, any other failure 0x8000001A (the lists freed with 0x2545C0 / 0x222EA0 and the clump with
// 0x2557E0 when they exist); a missing first chunk reports 0x8000001A from the record at sp+0 instead.
// 0xE0-byte frame: the frame list +0, the counts +0x10, the geometry list +0x20, the error record +0x30, the chunk
// size / version +0x40 / +0x44, +0x48, the frame indices +0x4C / +0x50, ra +0x60, s6..s0 +0x70..+0xD0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2559F8, StreamReadClump, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0xE0);
    const uint32_t sp = f.at(0);
    uint64_t s[14]; // s0-s6
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x60u), ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto chunk = [&](uint32_t type, uint32_t size, uint32_t version) { // 0x249C28(stream, type, size, version)
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, type);
        setReg(ctx, 6, size);
        setReg(ctx, 7, version);
        return fn(0x249C28u) != 0;
    };
    const auto one = [&](uint32_t target, uint64_t a0) { setReg64(ctx, 4, a0); return fn(target); };
    // the error report from the record at sp+0x30 ({2, code})
    const auto report = [&](uint32_t code) {
        setReg(ctx, 4, code);
        fn(0x24A120u);
        g.st32(sp + 0x34u, reg(ctx, 2));
        setReg(ctx, 4, sp + 0x30u);
        fn(0x24A068u);
        finish(0);
    };
    const auto fail = [&](uint32_t code) {
        g.st32(sp + 0x30u, 2);
        report(code);
    };
    if (!chunk(1, sp + 0x40u, sp + 0x44u))
    {
        g.st32(sp, 2);
        setReg(ctx, 4, 0x8000001Au);
        fn(0x24A120u);
        setReg(ctx, 4, sp);
        g.st32(sp + 4u, reg(ctx, 2));
        fn(0x24A068u);
        return finish(0);
    }
    if (g.ld32(sp + 0x44u) - 0x35000u >= 0x2003u)
        return fail(0x80000004u);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp + 0x10u);
    setReg(ctx, 6, 0xC);
    if (fn(0x24D518u) != 0xC)
        return fail(0x8000001Au);
    const uint64_t clump64 = fn(0x255728u);
    const uint32_t clump = static_cast<uint32_t>(clump64);
    if (clump64 == 0)
        return finish(0);
    const auto dropClump = [&](uint32_t code) {
        one(0x2557E0u, clump64);
        fail(code);
    };
    // the frame list
    if (!chunk(0xE, 0, sp + 0x48u))
        return dropClump(0x8000001Au);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    if (fn(0x222EF0u) == 0)
        return dropClump(0x8000001Au);
    const uint32_t frames = g.ld32(sp);
    const uint32_t firstFrame = g.ld32(frames);
    g.st32(clump + 4u, firstFrame);
    if (!chunk(0x1A, 0, sp + 0x48u))
    {
        setReg(ctx, 5, sp + 0x20u); // (a delay slot)
        one(0x222EA0u, sp);
        return dropClump(0x8000001Au);
    }
    // the geometry list
    const uint32_t geometries = sp + 0x20u;
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, geometries);
    if (fn(0x254650u) == 0)
    {
        one(0x222EA0u, sp);
        return dropClump(0x8000001Au);
    }
    const auto dropAll = [&]() {
        one(0x2545C0u, geometries);
        one(0x222EA0u, sp);
        dropClump(0x8000001Au);
    };
    // the atomics
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(sp + 0x10u)); ++k)
    {
        if (!chunk(0x14, 0, sp + 0x44u))
        {
            setReg(ctx, 5, sp); // (a delay slot)
            return dropAll();
        }
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, sp);
        setReg(ctx, 6, geometries);
        const uint64_t atomic = fn(0x254918u);
        if (atomic == 0)
        {
            setReg64(ctx, 5, 0);
            return dropAll();
        }
        setReg64(ctx, 4, clump64);
        setReg64(ctx, 5, atomic);
        fn(0x255888u);
    }
    // the lights, then the cameras: chunk 1 with the frame index, then the object's chunk
    const auto objects = [&](uint32_t countAt, uint32_t indexAt, uint32_t type, uint32_t read, uint32_t add) {
        for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(countAt)); ++k)
        {
            bool ok = false; // s0
            if (chunk(1, 0, 0))
            {
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, indexAt);
                setReg(ctx, 6, 4);
                ok = fn(0x249EF8u) != 0;
            }
            setReg(ctx, 5, type); // (a delay slot: still there when the lists are freed)
            uint64_t object = 0;
            if (ok && chunk(type, 0, 0))
                object = one(read, stream);
            if (object == 0)
            {
                dropAll();
                return false;
            }
            setReg64(ctx, 4, object);
            setReg(ctx, 5, g.ld32(g.ld32(sp) + g.ld32(indexAt) * 4u));
            fn(0x22B5A8u);
            setReg64(ctx, 4, clump64);
            setReg64(ctx, 5, object);
            fn(add);
        }
        return true;
    };
    if (!objects(sp + 0x14u, sp + 0x4Cu, 0x12, 0x257658u, 0x2558E0u))
        return;
    if (!objects(sp + 0x18u, sp + 0x50u, 5, 0x303250u, 0x255950u))
        return;
    one(0x2545C0u, geometries);
    one(0x222EA0u, sp);
    setReg(ctx, 4, 0x5C11F8u);
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, clump64);
    if (fn(0x24DC20u) != 0)
        return finish(clump64);
    dropClump(0x8000001Au);
}
