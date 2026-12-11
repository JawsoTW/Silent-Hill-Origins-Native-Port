// 0x24FF28 HAnimPluginRead24FF28(stream, length, object, offset, size): the HAnim plugin's stream read callback
// (the reverse of 0x24FDC0). Reads (0x249EF8 RwStreamReadInt32, 4 bytes each) the version, which must be 0x100,
// the extension's id (object + the plugin offset at 0x6B41A0) and the node count. With nodes it also reads the
// flags and the key size and builds a hierarchy (0x24 bytes from the free list at 0x6B41A4 through memoryFuncs
// freeListAlloc, hint 0x3011E, cleared with 0x3124F4 memset even when the alloc failed):
//   +0x20 0x276380 CreateElementArray(nodes, key size), +0x14 object, +0x00 flags, +0x18 itself, +0x04 nodes,
//   +0x08 / +0x0C the 16-aligned matrix array and its malloc block (nodes * 64 + 15; both 0 with flags bit 1),
//   +0x10 the node info (nodes * 16, malloc), each read as id / index / flags with +0xC cleared.
// The hierarchy goes to the extension's +4 (also when the alloc failed); not on a node read failure.
// Returns stream, or 0 if a read fails or the version is wrong.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x24FF28, HAnimPluginRead24FF28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    const uint32_t sp = frame.at(0);
    static const uint32_t kSave[6] = {0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    constexpr uint32_t kHint = 0x3011Eu;
    const uint64_t stream = reg64(ctx, 4), object = reg64(ctx, 6);
    const uint32_t ext = static_cast<uint32_t>(object) + g.ld32(0x6B41A0u);
    setReg64(ctx, 16, object);
    setReg64(ctx, 19, stream);
    setReg(ctx, 20, ext);
    auto readInt32 = [&](uint32_t addr) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, addr);
        setReg(ctx, 6, 4);
        return call(rdram, ctx, runtime, 0x249EF8u, {}) != 0;
    };
    auto finish = [&](uint64_t result) {
        for (int i = 0; i < 6; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };

    const bool gotVersion = readInt32(sp);
    setReg(ctx, 3, g.ld32(sp + 0x0u));
    if (!gotVersion || g.ld32(sp + 0x0u) != 0x100u)
        return finish(0);
    if (!readInt32(ext) || !readInt32(sp + 0x4u))
        return finish(0);
    setReg64(ctx, 4, stream);
    if (static_cast<int32_t>(g.ld32(sp + 0x4u)) <= 0)
        return finish(stream);
    if (!readInt32(sp + 0x8u) || !readInt32(sp + 0xCu))
        return finish(0);

    // the hierarchy
    const uint32_t nodes = g.ld32(sp + 0x4u), flags = g.ld32(sp + 0x8u);
    setReg(ctx, 21, 0x730000u);
    setReg(ctx, 18, rw_engine::kGlobals);
    setReg(ctx, 4, g.ld32(0x6B41A4u));
    setReg(ctx, 5, kHint);
    const uint32_t freeListAlloc = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, freeListAlloc);
    call(rdram, ctx, runtime, freeListAlloc, {});
    const uint64_t hier64 = reg64(ctx, 2);
    const uint32_t hier = static_cast<uint32_t>(hier64);
    setReg64(ctx, 17, hier64);
    setReg64(ctx, 4, hier64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x24);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(hier, 0, 0x24), NULL or not
    if (hier64 == 0)
    {
        setReg(ctx, 4, nodes);
        g.st32(ext + 0x4u, hier);
        return finish(stream);
    }
    setReg(ctx, 4, nodes);
    setReg(ctx, 5, g.ld32(sp + 0xCu));
    g.st32(hier + 0x20u, call(rdram, ctx, runtime, 0x276380u, {}));
    g.st32(hier + 0x14u, static_cast<uint32_t>(object));
    g.st32(hier + 0x00u, flags);
    g.st32(hier + 0x18u, hier);
    g.st32(hier + 0x04u, nodes);
    const uint32_t mallocFn = g.ld32(rw_engine::kMalloc);
    if ((flags & 2u) != 0)
    {
        g.st32(hier + 0x8u, 0);
        g.st32(hier + 0xCu, 0);
    }
    else
    {
        // the matrix array, 16-aligned inside its malloc block
        setReg(ctx, 4, (nodes << 6) | 0xFu);
        setReg(ctx, 5, kHint);
        setReg(ctx, 2, mallocFn);
        const uint32_t block = call(rdram, ctx, runtime, mallocFn, {});
        g.st32(hier + 0xCu, block);
        g.st32(hier + 0x8u, (block + 0xFu) & ~0xFu);
    }
    setReg(ctx, 4, g.ld32(sp + 0x4u) << 4);
    setReg(ctx, 5, kHint);
    setReg(ctx, 3, rw_engine::kGlobals);
    const uint32_t malloc2 = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 2, malloc2);
    call(rdram, ctx, runtime, malloc2, {});
    const uint64_t info64 = reg64(ctx, 2);
    uint32_t info = static_cast<uint32_t>(info64);
    setReg64(ctx, 16, info64);
    setReg(ctx, 18, 0);
    g.st32(hier + 0x10u, info);
    setReg(ctx, 3, g.ld32(hier + 0x4u));
    // the node info: id, index, flags
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(hier + 0x4u));)
    {
        if (!readInt32(info) || !readInt32(info + 0x4u))
            return finish(0);
        const bool ok = readInt32(info + 0x8u);
        setReg(ctx, 18, ++i);
        if (!ok)
            return finish(0);
        g.st32(info + 0xCu, 0);
        info += 0x10u;
        setReg(ctx, 16, info);
    }
    g.st32(ext + 0x4u, hier);
    finish(stream);
}
