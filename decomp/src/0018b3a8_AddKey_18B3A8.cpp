// 0x18B3A8 AddKey_18B3A8(obj, key): when the key is not yet in the list at obj+0x38 {count, head +4, tail +8; node
// {key, next +4, prev +8}}: SyncName_18B700 (0x18B700)(obj), a new 12-byte node (func_202160 (0x202160)(0xC)) for it
// goes at the tail, the count goes up and func_18AA80 (0x18AA80)(obj, key->+0x44, 1) runs. Returns the node found,
// or what func_18AA80 returns. The key is also left in a word on the stack.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18B3A8, AddKey_18B3A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), key = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    const uint32_t word = frame.at(0);
    g.st32(word, static_cast<uint32_t>(key));
    for (uint32_t node = g.ld32(obj + 0x3C); node != 0; node = g.ld32(node + 4))
        if (sext(g.ld32(node)) == key)
            return ret(ctx, node);
    call(rdram, ctx, runtime, 0x18B700u);
    const uint32_t list = obj + 0x38, value = g.ld32(word);
    call(rdram, ctx, runtime, 0x202160u, {0xC});
    const uint32_t node = reg(ctx, 2);
    g.st32(node, value);
    g.st32(node + 4, 0);
    g.st32(node + 8, g.ld32(list + 8));
    if (const uint32_t tail = g.ld32(list + 8); tail != 0)
        g.st32(tail + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    g.st32(obj + 0x38, g.ld32(obj + 0x38) + 1);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(g.ld32(word) + 0x44));
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x18AA80u);
    retVoid(ctx);
}
