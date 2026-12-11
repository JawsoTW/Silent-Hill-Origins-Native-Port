// 0x1836F8 HandleMessage_1836F8(obj, msg): msg = {id, data}. Ids obj+0x60 / obj+0x68 are ignored. The id at
// 0x6CBCF0 with data->name equal to obj+0x8C (StrEqual 0x197160) starts the camera (Start_183E40 0x183E40); the id
// at 0x6CBD00 (when +0x9C is set) moves it (StepTowards (0x276498)(obj->+0xA0->+0x20, data) at the speed
// obj->+0xA4->+0xC, or SetField9CTo3 (0x183EF0) without data / data->+8); the id at 0x6F8880 steps it
// (StepCamera_183A90 (0x183A90)(obj, msg) with data->+8 as f12). v0 is what the game leaves there.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1836F8, HandleMessage_1836F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x60))
        return ret(ctx, id);
    if (id == g.ld32(obj + 0x68))
        return ret(ctx, 0x6D0000u);
    if (id == g.ld32(0x6CBCF0u))
    {
        // with no data this falls through to the next id check
        if (const uint32_t data = g.ld32(msg + 4); data != 0)
        {
            const uint32_t name = g.ld32(data);
            if (name == 0)
                return ret(ctx, 0x6D0000u);
            setReg(ctx, 4, name);
            setReg(ctx, 5, g.ld32(obj + 0x8C));
            if (call(rdram, ctx, runtime, 0x197160u) == 0)
                return retVoid(ctx);
            call(rdram, ctx, runtime, 0x183E40u, {obj});
            return retVoid(ctx);
        }
    }
    if (id == g.ld32(0x6CBD00u))
    {
        if (g.ld32(obj + 0x9C) == 0)
            return ret(ctx, 0u);
        const uint32_t data = g.ld32(msg + 4);
        setReg(ctx, 5, data);
        if (data == 0 || g.ld32(data + 8) == 0)
        {
            setReg(ctx, 2, data == 0 ? g.ld32(obj + 0x9C) : 0u);
            call(rdram, ctx, runtime, 0x183EF0u, {obj});
            return retVoid(ctx);
        }
        ctx->f[12] = g.ldf(g.ld32(obj + 0xA4) + 0xC);
        setReg(ctx, 3, g.ld32(obj + 0xA0));
        setReg(ctx, 2, g.ld32(obj + 0xA4));
        setReg(ctx, 4, g.ld32(g.ld32(obj + 0xA0) + 0x20));
        call(rdram, ctx, runtime, 0x276498u);
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    const uint32_t data = g.ld32(msg + 4);
    setReg(ctx, 2, data);
    ctx->f[12] = g.ldf(data + 8);
    setReg(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x183A90u);
    retVoid(ctx);
}
