// 0x2277E8 FindNamedEntry(path, out): appends each candidate name to the end of path (RW stdFunc +0xCC on
// path + strlen(path)) and tests the result with 0x273488(path). Candidates come from the list at the engine
// globals offset *0x6B3E90 (+0x21C, linked by +0x30): first the entry itself, then its +0x14 name. The first hit
// goes to *out and returns NULL; when nothing matches it returns path.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2277E8, FindNamedEntry2277E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t path = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t end = path + call(rdram, ctx, runtime, g.ld32(rw_engine::kStrlen));
    for (uint32_t entry = g.ld32(g.ld32(0x6B3E90u) + rw_engine::kGlobals + 0x21Cu); entry != 0;
         entry = g.ld32(entry + 0x30u)) {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xCCu), {end, entry});
        if (call(rdram, ctx, runtime, 0x273488u, {path}) != 0) {
            g.st32(out, entry);
            return ret(ctx, 0);
        }
        const uint32_t name = entry + 0x14u;
        call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xCCu), {end, name});
        if (call(rdram, ctx, runtime, 0x273488u, {path}) != 0) {
            g.st32(out, name);
            return ret(ctx, 0);
        }
    }
    return ret(ctx, path);
}
