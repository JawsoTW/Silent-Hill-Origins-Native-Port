// 0x24CB60 HeapInit(heap, size): heap = {size, 0, 0, memory (+0xC), free list (+0x10), used list (+0x18), and the
// two list ends at +0x20/+0x24}. With a size it gets size bytes (RwMalloc, hint 0x4040B) and formats them
// (0x24EDA8(memory, size)); out of memory reports error {1, 0x24A120(0x80000013, size)}, a failed format RwFrees
// the memory and reports {1, 0x24A120(0xC, 0)}; both return NULL. Size 0 leaves memory NULL. Returns heap.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24CB60, HeapInit24CB60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t heap = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t error = stackFrame.at(0);
    const auto fail = [&](uint32_t code, uint32_t detail) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {code, detail});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    if (reg64(ctx, 5) == 0) {
        g.st32(heap + 0xCu, 0);
    } else {
        const uint32_t memory = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                     {size, 0x4040Bu});
        g.st32(heap + 0xCu, memory);
        if (memory == 0)
            return fail(0x80000013u, size);
        if (call(rdram, ctx, runtime, 0x24EDA8u, {memory, size}) == 0) {
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(heap + 0xCu)});
            return fail(0xC, 0);
        }
    }
    const uint32_t freeList = heap + 0x10u, usedList = heap + 0x18u;
    g.st32(heap + 0x24u, freeList);
    g.st32(heap + 0x20u, usedList);
    g.st32(heap, size);
    g.st32(heap + 0x10u, freeList);
    g.st32(heap + 0x14u, freeList);
    g.st32(heap + 0x18u, usedList);
    g.st32(heap + 0x1Cu, usedList);
    g.st32(heap + 4u, 0);
    g.st32(heap + 8u, 0);
    setReg(ctx, 3, freeList);
    return ret(ctx, heap);
}
