// 0x205950 FindOrLoadPackage(name): returns the package already in the table (0x205870(0x2056C8(), name)).
// Otherwise makes a 0x2C-byte one (0x2023C0, constructor 0x205728, vtable 0x6A3F18 at +0x28), builds the file
// path in a 0x100-byte stack buffer (0x205D98(name, path)), opens it (0x24DAB8(2, 1, path)) and loads it with
// 0x204E10(package, name, stream). When nothing got loaded (+0x20 still 0) the package deletes itself (virtual
// deleting destructor, vtable entry +8 {int16 delta, function at +0xC}, with 3). Returns the last result: the
// found package, +0x20, or the destructor's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205950, FindOrLoadPackage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    Frame frame(ctx, 0x130);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x110)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[16], 16); // s0
    st<uint64_t>(rdram, frame.at(0x100), reg64(ctx, 31));
    const uint32_t table = call(rdram, ctx, runtime, 0x2056C8u, {});
    if (call(rdram, ctx, runtime, 0x205870u, {table, name}) != 0)
    {
        retVoid(ctx); // v0 holds the package
        return;
    }
    const uint32_t package = call(rdram, ctx, runtime, 0x2023C0u, {0x2Cu, 2u});
    call(rdram, ctx, runtime, 0x205728u, {package});
    const uint32_t path = frame.at(0x0);
    g.st32(package + 0x28u, 0x6A3F18u);
    call(rdram, ctx, runtime, 0x205D98u, {name, path});
    const uint32_t stream = call(rdram, ctx, runtime, 0x24DAB8u, {2u, 1u, path});
    call(rdram, ctx, runtime, 0x204E10u, {package, name, stream});
    if (package != 0)
    {
        const uint32_t loaded = g.ld32(package + 0x20u);
        if (loaded != 0)
        {
            ret(ctx, loaded);
            return;
        }
        const uint32_t vtable = g.ld32(package + 0x28u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x8u));
        call(rdram, ctx, runtime, g.ld32(vtable + 0xCu), {package + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u});
    }
    retVoid(ctx);
}
