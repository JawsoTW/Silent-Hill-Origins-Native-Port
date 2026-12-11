// 0x249250 SlotArrayGrow249250(array) (engine heap bookkeeping): hands out the next 8-byte slot of an array (+0xC
// data, +0x10 capacity, +0x14 used). A full array grows by 0x20 slots (RwRealloc, engine globals + 0x110, hint
// 0x1030409); when it moved, each used slot's owner (slot +4) gets its back pointer (+0xC) updated. A failed realloc
// reports error 0x80000013 with the byte count (0x24A120 / 0x24A068), takes the capacity back and gives NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x249250, SlotArrayGrow249250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2 (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1 (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0 (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t array = arg(ctx, 0), used = g.ld32(array + 0x14u);
    uint32_t data = g.ld32(array + 0xCu);
    if (!(used < g.ld32(array + 0x10u)))
    {
        const uint32_t capacity = g.ld32(array + 0x10u) + 0x20u;
        g.st32(array + 0x10u, capacity);
        const uint32_t old = data;
        data = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {old, capacity << 3, 0x1030409u});
        if (data == 0)
        {
            const uint32_t error = frame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(array + 0x10u) << 3}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            const uint32_t back = g.ld32(array + 0x10u) - 0x20u;
            setReg(ctx, 3, back);
            g.st32(array + 0x10u, back);
            return ret(ctx, 0);
        }
        setReg(ctx, 2, g.ld32(array + 0xCu));
        if (data != g.ld32(array + 0xCu) && used != 0)
        {
            uint32_t slot = data;
            for (uint32_t i = used; i != 0; --i, slot += 8u)
            {
                const uint32_t owner = g.ld32(slot + 4u);
                setReg(ctx, 2, owner);
                g.st32(owner + 0xCu, slot);
            }
            setReg(ctx, 3, slot);
        }
        g.st32(array + 0xCu, data);
    }
    if (data == 0)
        return ret(ctx, 0);
    const uint32_t n = g.ld32(array + 0x14u);
    setReg(ctx, 3, n << 3);
    g.st32(array + 0x14u, n + 1u);
    return ret(ctx, data + (n << 3));
}
