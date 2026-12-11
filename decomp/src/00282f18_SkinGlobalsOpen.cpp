// 0x282F18 SkinGlobalsOpen(instance): opens the skin plugin's globals at 0x67E6E0 (the entry point lies four
// instructions early, in the previous function's tail: they only set v0). On the first open (+0x20 open count 0):
// picks the platform flags (1, 3 when 0x2257D8(0x120) is not -1, | 4 when 0x2257D8(0x12E) is not -1) for 0x283998,
// creates a free list (0x24C338(0x48, gp[-0x77B4], 4, gp[-0x77B0], 0x706358, 0x40116)) at +0x18, and allocates
// (RwEngineInstance malloc 0x7310D0) 0x400F cleared bytes at +0x10, +0xC = them 16-aligned. The open count grows by
// one either way; returns the instance.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x282F18, SkinGlobalsOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t instance = arg(ctx, 0);
    constexpr uint32_t kGlobals = 0x67E6E0u, kMalloc = 0x7310D0u;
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x20, 17}, {0x10, 18}, {0x30, 16}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    setReg(ctx, 17, kGlobals);
    setReg(ctx, 18, instance);

    if (g.ld32(kGlobals + 0x20u) == 0)
    {
        setReg(ctx, 16, 1);
        uint32_t flags = call(rdram, ctx, runtime, 0x2257D8u, {0x120}) != 0xFFFFFFFFu ? 3u : 1u;
        setReg(ctx, 16, flags);
        if (call(rdram, ctx, runtime, 0x2257D8u, {0x12E}) != 0xFFFFFFFFu)
            flags |= 4u;
        call(rdram, ctx, runtime, 0x283998u, {flags});
        const uint32_t gp = reg(ctx, 28);
        const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                                   {0x48, g.ld32(gp - 0x77B4u), 4, g.ld32(gp - 0x77B0u), 0x706358u, 0x40116u});
        const uint32_t malloc = g.ld32(kMalloc);
        g.st32(kGlobals + 0x18u, list);
        setReg(ctx, 6, malloc); // the jalr goes through a2
        const uint32_t memory = call(rdram, ctx, runtime, malloc, {0x400F, 0x40116u});
        g.st32(kGlobals + 0x10u, memory);
        call(rdram, ctx, runtime, 0x3124F4u, {memory, 0, 0x400F}); // memset
        g.st32(kGlobals + 0xCu, (g.ld32(kGlobals + 0x10u) + 0xFu) & 0xFFFFFFF0u);
    }
    g.st32(kGlobals + 0x20u, g.ld32(kGlobals + 0x20u) + 1u);
    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x0, 31, false);
    return ret(ctx, instance);
}

// port 5547: the game's own entry is 0x282F28, the constructor RegisterPlugin116 hands over (0x282F18's four
// instructions only set v0, which this function sets itself). The census (5546b) found the game going in at
// 0x282F28, which had no hand-written function: recompiled code ran.
PS2X_DECOMP(0x282F28, SkinGlobalsOpen_282F28, ps2x_decomp::Calls)
{
    ps2xDecomp_SkinGlobalsOpen(rdram, ctx, runtime);
}
