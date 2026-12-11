// 0x24CE90 ResourcesAllocateEntry24CE90(owner, ownerRef, size, destroyNotify) (RenderWare
// _rwResourcesAllocateResEntry): takes size + 0x18 bytes from the resource arena's free list (module +0xC,
// 0x24EEC0) for an entry {next, prev, size, owner, ownerRef, destroyNotify} linked in at the head of the used list
// (module +0x24); the arena's used size (+4) grows by size and *ownerRef (when given) points at the entry. When the
// arena is full the oldest entry of the list at +0x20 is freed (0x24CD58), else (that list empty) the oldest at
// +0x24, its size added to +8; with both empty, *ownerRef = 0, error 0xC with the size and 0. The module is the
// engine + the word at 0x6B4198, but the retries read its offset through the gp alias (gp-0x6ED8), as the game does.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x24CE90, ResourcesAllocateEntry24CE90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t owner = arg(ctx, 0), ownerRef = arg(ctx, 1), size = arg(ctx, 2), destroyNotify = arg(ctx, 3);
    const uint32_t engine = rw_engine::kGlobals;
    const uint32_t gpOffset = reg(ctx, 28) - 0x6ED8u;
    auto module = [&] { return engine + g.ld32(0x6B4198u); };

    uint32_t offset = g.ld32(0x6B4198u);
    for (;;)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x24EEC0u, {g.ld32(engine + offset + 0xCu), size + 0x18u});
        if (entry != 0)
        {
            const uint32_t head = g.ld32(module() + 0x24u);
            g.st32(entry, g.ld32(head));
            g.st32(entry + 4u, g.ld32(module() + 0x24u));
            g.st32(g.ld32(g.ld32(module() + 0x24u)) + 4u, entry);
            g.st32(g.ld32(module() + 0x24u), entry);
            g.st32(entry + 0xCu, owner);
            g.st32(entry + 0x14u, destroyNotify);
            g.st32(entry + 8u, size);
            g.st32(entry + 0x10u, ownerRef);
            const uint32_t m = module();
            g.st32(m + 4u, g.ld32(m + 4u) + size);
            if (ownerRef != 0)
                g.st32(ownerRef, entry);
            return ret(ctx, entry);
        }
        offset = g.ld32(gpOffset);
        const uint32_t m = engine + offset;
        const uint32_t list = g.ld32(m + 0x20u), oldest = g.ld32(list + 4u);
        if (oldest != list)
        {
            setReg(ctx, 6, m);
            call(rdram, ctx, runtime, 0x24CD58u, {oldest, 0}); // a1: the NULL entry
            continue;
        }
        const uint32_t used = g.ld32(m + 0x24u), last = g.ld32(used + 4u);
        if (last == used)
            break;
        g.st32(m + 8u, g.ld32(m + 8u) + g.ld32(last + 8u));
        setReg(ctx, 6, m);
        call(rdram, ctx, runtime, 0x24CD58u, {last, last});
    }
    if (ownerRef != 0)
        g.st32(ownerRef, 0);
    const uint32_t error = frame.at(0);
    g.st32(error, 1);
    g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0xC, size}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
