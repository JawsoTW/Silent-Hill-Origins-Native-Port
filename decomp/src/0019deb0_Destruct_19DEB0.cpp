// 0x19DEB0 Destruct_19DEB0(obj, flags): vtable +0x3C = 0x69AB58; takes its size obj->+0x24 off the counters
// obj->+0x38->+0xC and the word 0x5C0160; releases obj->+0x18 (func_1E2408 (0x1E2408), then FreeAndReturn1
// (0x276200)); then the base func_201658 (0x201658)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19DEB0, Destruct_19DEB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x69AB58u);
    const uint32_t owner = g.ld32(obj + 0x38);
    const uint32_t size = g.ld32(obj + 0x24);
    g.st32(owner + 0xC, g.ld32(owner + 0xC) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    const uint32_t value = g.ld32(obj + 0x18);
    setReg(ctx, 6, owner);
    setReg(ctx, 7, 0x5C0000u);
    call(rdram, ctx, runtime, 0x1E2408u, {value});
    call(rdram, ctx, runtime, 0x276200u, {value});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
