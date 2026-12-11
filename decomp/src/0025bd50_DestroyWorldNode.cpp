// 0x25BD50 DestroyWorldNode(node): frees a world tree node by its kind (+0).
//  -2: handed to the free hook at 0x7310D4.
//  -1 (a sector): 0x24CD58(+0x34) when set; each entry of the two lists +0x38 (0x25D378) and +0x40 (0x25D308)
//      (the next link is read before each call); 0x24E5F8(0x5C1280, node); the blocks +8, +0xC, +0x30, +4 and the
//      eight +0x10..+0x2C freed with the engine's free (the word at 0x730FC8+0x10C) and cleared; +0x78 with
//      0x258990 and cleared; then the node itself with the engine's free.
//  else (a split): both children +8 / +0xC destroyed (each cleared after, +8 even when there was none), then the
//      node with the hook at 0x7310D4.
// 0x70-byte frame: ra +0, s5..s0 +0x10..+0x60.
#include "ps2x_decomp.h"

static void destroyWorldNode(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4);
    const uint32_t node = static_cast<uint32_t>(node64);
    Frame f(ctx, 0x70);
    uint64_t s[12]; // s0-s5
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(0x60u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x68u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg64(ctx, 17, node64);
    const uint32_t engine = 0x730FC8u;
    const auto engineFree = [&](uint32_t block) {
        setReg(ctx, 4, block);
        call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu));
    };
    const int32_t kind = static_cast<int32_t>(g.ld32(node));
    if (kind == -2)
    {
        setReg(ctx, 4, node);
        call(rdram, ctx, runtime, g.ld32(0x7310D4u));
    }
    else if (kind == -1)
    {
        if (const uint32_t p = g.ld32(node + 0x34u))
        {
            setReg(ctx, 4, p);
            call(rdram, ctx, runtime, 0x24CD58u);
        }
        // the two lists: each entry's next link is read before the entry is handed on
        const uint32_t list1 = node + 0x38u, list2 = node + 0x40u;
        for (uint32_t e = g.ld32(list1); e != list1;)
        {
            setReg(ctx, 4, e);
            e = g.ld32(e);
            call(rdram, ctx, runtime, 0x25D378u);
        }
        for (uint32_t e = g.ld32(list2); e != list2;)
        {
            setReg(ctx, 4, e);
            e = g.ld32(e);
            call(rdram, ctx, runtime, 0x25D308u);
        }
        setReg(ctx, 4, 0x5C1280u);
        setReg64(ctx, 5, node64);
        call(rdram, ctx, runtime, 0x24E5F8u);
        for (const uint32_t field : {0x8u, 0xCu, 0x30u, 0x4u})
            if (const uint32_t p = g.ld32(node + field))
            {
                engineFree(p);
                g.st32(node + field, 0);
            }
        for (uint32_t k = 0; k < 8; ++k)
            if (const uint32_t p = g.ld32(node + 0x10u + k * 4u))
            {
                engineFree(p);
                g.st32(node + 0x10u + k * 4u, 0);
            }
        if (const uint32_t p = g.ld32(node + 0x78u))
        {
            setReg(ctx, 4, p);
            call(rdram, ctx, runtime, 0x258990u);
            g.st32(node + 0x78u, 0);
        }
        engineFree(node);
    }
    else
    {
        if (const uint32_t left = g.ld32(node + 8u))
        {
            setReg(ctx, 4, left);
            setReg(ctx, 31, 0x25BF0Cu);
            destroyWorldNode(rdram, ctx, runtime);
        }
        const uint32_t right = g.ld32(node + 0xCu);
        g.st32(node + 8u, 0);
        if (right != 0)
        {
            setReg(ctx, 4, right);
            setReg(ctx, 31, 0x25BF20u);
            destroyWorldNode(rdram, ctx, runtime);
        }
        g.st32(node + 0xCu, 0);
        setReg(ctx, 4, node);
        call(rdram, ctx, runtime, g.ld32(0x7310D4u));
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}

PS2X_DECOMP(0x25BD50, DestroyWorldNode, ps2x_decomp::Calls)
{
    destroyWorldNode(rdram, ctx, runtime);
}
