// 0x1FC738 ReadTaggedChunk(stream, owner): walks the stream's chunk records from the start (SetWord_RetObj(&at,
// stream); record {+0 size, +4 tag, ...}; at += size) until the one tagged 0x40000000, whose 16 bytes at +8 are kept
// (copied to the stack twice; ReturnZero_204D00 gets the copy). Then a second reader (SetWord_RetObj(&at2, stream))
// finds the object (0x1FCE48(at2 + 8, stream)); when there is one it is registered (0x204AD8(owner, object, stream,
// copy)). Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC738, ReadTaggedChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), owner = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t copy = frame.at(0), found = frame.at(0x10), at = frame.at(0x20), at2 = frame.at(0x24);

    call(rdram, ctx, runtime, 0x1FC6F0u, {at, stream}); // SetWord_RetObj
    bool done = false;
    while (!done)
    {
        const uint32_t record = g.ld32(at);
        if (g.ld32(record + 4u) == 0x40000000u)
        {
            g.stu64(found, g.ldu64(record + 8u));
            g.stu64(found + 8u, g.ldu64(record + 0x10u));
            done = true;
        }
        const uint32_t now = g.ld32(at);
        g.st32(at, now + g.ld32(now));
    }
    g.stu64(copy, g.ldu64(found));
    g.stu64(copy + 8u, g.ldu64(found + 8u));
    setReg64(ctx, 5, g.ldu64(found + 8u));
    call(rdram, ctx, runtime, 0x204D00u, {copy}); // ReturnZero_204D00
    call(rdram, ctx, runtime, 0x1FC6F0u, {at2, stream}); // SetWord_RetObj
    const uint32_t object = call(rdram, ctx, runtime, 0x1FCE48u, {g.ld32(at2) + 8u, stream});
    if (object != 0)
        call(rdram, ctx, runtime, 0x204AD8u, {owner, object, stream, copy});
    ret(ctx, object);
}
