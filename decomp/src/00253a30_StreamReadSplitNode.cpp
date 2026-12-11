// 0x253A30 StreamReadSplitNode(stream, heap, ctxRec, flags): reads a world split node (chunk 1, version 0x35000..
// 0x37002, then 0x18 bytes) into a new 0x18-byte block from 0x2534F0(heap, 0x18): +0 = the first word, +4 = the
// plane value, +0x10 / +0x14 = the two values at +0x10 / +0x14 when flags has 0x40000000, else the plane value
// twice. Then each child (left +8, right +0xC): a leaf (its word in the read data nonzero: chunk 9, 0x253500) or
// another split (chunk 0xA, this function). A bad version reports error 0x80000004 (0x24A120, 0x24A068 with the
// {2, code} record at sp+0x20); a failed allocation reports 0x80000013. If a child fails, the left child is destroyed
// (0x25BC40 when bit 0 of ctxRec+3 is set, else 0x25BD50) and 0 is returned; else the node.
// 0xC0-byte frame: the read data +0, the error record +0x20, size +0x30, version +0x34, ra +0x40, s6..s0 +0x50..+0xB0.
#include "ps2x_decomp.h"

static void streamReadSplitNode(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t stream = reg64(ctx, 4), heap = reg64(ctx, 5), rec = reg64(ctx, 6), flags = reg64(ctx, 7);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[14]; // s0-s6
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x40u), ra);
    const uint64_t version = sp + 0x34u;
    setReg64(ctx, 18, stream);
    setReg64(ctx, 19, heap);
    setReg64(ctx, 21, rec);
    setReg64(ctx, 20, flags);
    setReg(ctx, 22, static_cast<uint32_t>(version));
    bool ok = true; // s0
    setReg(ctx, 16, 1);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    // the error report: {2, code} at sp+0x20
    const auto report = [&](uint32_t code) {
        g.st32(sp + 0x20u, 2);
        setReg(ctx, 4, code);
        call(rdram, ctx, runtime, 0x24A120u);
        g.st32(sp + 0x24u, reg(ctx, 2));
        setReg(ctx, 4, sp + 0x20u);
        call(rdram, ctx, runtime, 0x24A068u);
    };
    const auto versionOk = [&]() {
        const bool good = g.ld32(sp + 0x34u) - 0x35000u < 0x2003u;
        setReg(ctx, 3, good ? 1u : 0u);
        setReg(ctx, 2, 2);
        return good;
    };
    setReg(ctx, 5, 1);
    setReg(ctx, 6, sp + 0x30u);
    setReg(ctx, 7, static_cast<uint32_t>(version));
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg(ctx, 4, sp);
    if (!versionOk())
    {
        report(0x80000004u);
        return finish(0);
    }
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x18);
    call(rdram, ctx, runtime, 0x3124F4u); // memset(sp, 0, 0x18)
    setReg(ctx, 6, g.ld32(sp + 0x30u));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    call(rdram, ctx, runtime, 0x24D518u);
    const uint64_t size = sx(g.ld32(sp + 0x30u));
    setReg64(ctx, 3, size);
    if (reg64(ctx, 2) != size)
        return finish(0);
    setReg64(ctx, 4, heap);
    setReg(ctx, 5, 0x18);
    call(rdram, ctx, runtime, 0x2534F0u);
    const uint64_t node64 = reg64(ctx, 2);
    const uint32_t node = static_cast<uint32_t>(node64);
    setReg64(ctx, 17, node64);
    setReg(ctx, 3, g.ld32(sp));
    if (node64 == 0)
    {
        setReg(ctx, 2, 2);
        setReg(ctx, 5, 0x18);
        report(0x80000013u);
        return finish(0);
    }
    setReg64(ctx, 2, flags & 0x40000000u);
    g.st32(node, g.ld32(sp));
    ctx->f[0] = g.ldf(sp + 4u);
    g.stf(node + 4u, ctx->f[0]);
    if (flags & 0x40000000u)
    {
        ctx->f[0] = g.ldf(sp + 0x10u);
        g.stf(node + 0x10u, ctx->f[0]);
        ctx->f[1] = g.ldf(sp + 0x14u);
    }
    else
    {
        ctx->f[0] = g.ldf(sp + 4u);
        g.stf(node + 0x10u, ctx->f[0]);
        ctx->f[1] = g.ldf(sp + 4u);
    }
    g.stf(node + 0x14u, ctx->f[1]);
    // a child: a leaf (chunk 9) or a split (chunk 0xA); the version is checked again
    const auto child = [&](uint32_t field, bool leaf, uint32_t retAddr) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, leaf ? 9u : 0xAu);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, static_cast<uint32_t>(version));
        call(rdram, ctx, runtime, 0x249C28u);
        if (reg64(ctx, 2) == 0)
        {
            ok = false;
            setReg(ctx, 3, g.ld32(sp + 0x34u));
            return;
        }
        if (!versionOk())
        {
            report(0x80000004u);
            ok = false;
            setReg64(ctx, 4, stream);
            return;
        }
        setReg64(ctx, 4, stream);
        setReg64(ctx, 5, heap);
        setReg64(ctx, 6, rec);
        setReg64(ctx, 7, flags);
        if (leaf)
            call(rdram, ctx, runtime, 0x253500u);
        else
        {
            setReg(ctx, 31, retAddr);
            streamReadSplitNode(rdram, ctx, runtime);
        }
        const uint64_t got = reg64(ctx, 2);
        g.st32(node + field, static_cast<uint32_t>(got));
        if (got == 0)
            ok = false;
    };
    setReg64(ctx, 2, sx(g.ld32(sp + 8u)));
    setReg64(ctx, 4, stream);
    child(8u, g.ld32(sp + 8u) != 0, 0x253C50u);
    if (ok)
    {
        setReg64(ctx, 2, sx(g.ld32(sp + 0xCu)));
        setReg(ctx, 7, static_cast<uint32_t>(version));
        child(0xCu, g.ld32(sp + 0xCu) != 0, 0x253D50u);
    }
    if (ok)
        return finish(node64);
    // a child failed: destroy the left one
    const uint32_t left = g.ld32(node + 8u);
    setReg(ctx, 4, left);
    if (left != 0)
    {
        const uint32_t keep = g.ld8(static_cast<uint32_t>(rec) + 3u) & 1u;
        setReg(ctx, 2, keep);
        call(rdram, ctx, runtime, keep ? 0x25BC40u : 0x25BD50u);
        g.st32(node + 8u, 0);
    }
    finish(0);
}

PS2X_DECOMP(0x253A30, StreamReadSplitNode, ps2x_decomp::Calls)
{
    streamReadSplitNode(rdram, ctx, runtime);
}
