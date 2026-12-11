// 0x27E1F0 CreateVertexArrays27E1F0(owner, count) (RenderWare plugin constructor): a 12-byte block (RwMalloc, hint
// 0x30122) goes in the owner's plugin slot (offset gp-0x7810), cleared, {count, array, array + count*64}; the array
// is count*0x44 bytes, cleared. Returns owner, or NULL when either allocation fails (the block is freed again but
// the slot keeps pointing at it, as in the game).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x27E1F0, CreateVertexArrays27E1F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    const uint32_t owner = arg(ctx, 0), count = arg(ctx, 1), gl = rw_engine::kGlobals;
    const uint32_t slot = owner + g.ld32(reg(ctx, 28) - 0x7810u);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {0xC, 0x30122u});
    g.st32(slot, block);
    if (block == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0xC});
    g.st32(block, count);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(count)) * 0x44;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    setReg(ctx, 3, 0x44);
    const uint32_t array = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {bytes, 0x30122u});
    setReg(ctx, 6, bytes); // the branch's delay slot
    if (array == 0)
    {
        call(rdram, ctx, runtime, g.ld32(gl + 0x10Cu), {block});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {array, 0, bytes});
    g.st32(block + 4u, array);
    g.st32(block + 8u, array + (count << 6));
    return ret(ctx, owner);
}
