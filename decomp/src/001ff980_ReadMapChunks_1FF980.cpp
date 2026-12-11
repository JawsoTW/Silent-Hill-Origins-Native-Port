// 0x1FF980 ReadMapChunks(stream): reads chunks until the stream ends (StreamAtEnd). The chunk handler map at
// 0x702C98 is set up on first use (guard 0x702CB8; InitMapHeader, destructor 0x1FF908 registered with atexit). For
// each chunk its header goes in map+0xC (ReadChunkHeaderInfo); a pending ref at 0x702D10 that is not the empty ref
// 0x701A70 and is live is notified (NotifyAndRelease on a {ref, 0} pair); the chunk's handler is looked up
// (MapFind(&found, map, header)): found, its +0x14 callback(header, stream) reads it, else the chunk is skipped
// (StreamSkip24D880(stream, size +0x10)). Then 0x203F88(stream, 0) and FindAndClear8_203F88(stream). Returns the
// first of those.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF980, ReadMapChunks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    constexpr uint32_t kMap = 0x702C98u, kGuard = 0x702CB8u, kPending = 0x702D10u, kEmptyRef = 0x701A70u;
    const Frame frame(ctx, 0x80);
    const uint32_t pair = frame.at(0), found = frame.at(0), end = frame.at(0x10);

    if (g.ld32(kGuard) == 0)
    {
        call(rdram, ctx, runtime, 0x2000B0u, {kMap}); // InitMapHeader
        g.st32(kGuard, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1FF908u}); // atexit
    }
    const uint32_t header = kMap + 0xCu;
    while (call(rdram, ctx, runtime, 0x206068u, {stream}) == 0) // StreamAtEnd
    {
        call(rdram, ctx, runtime, 0x249F48u, {stream, header}); // ReadChunkHeaderInfo
        const uint32_t pending = g.ld32(kPending);
        if (pending != g.ld32(kEmptyRef) && g.ld32(pending) != 0)
        {
            g.st32(pair, pending);
            g.st32(pair + 4u, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {pair}); // NotifyAndRelease
        }
        call(rdram, ctx, runtime, 0x1FFB50u, {found, kMap, header}); // MapFind
        const uint32_t mapEnd = g.ld32(kMap);
        const uint32_t handler = g.ld32(found);
        g.st32(end, mapEnd);
        if (handler != mapEnd)
        {
            const uint32_t fn = g.ld32(handler + 0x14u);
            setReg(ctx, 2, fn);
            setReg(ctx, 3, handler);
            call(rdram, ctx, runtime, fn, {header, stream});
        }
        else
            call(rdram, ctx, runtime, 0x24D880u, {stream, g.ld32(kMap + 0x10u)}); // StreamSkip24D880
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x203F88u, {stream, 0u});
    call(rdram, ctx, runtime, 0x204C98u, {stream}); // FindAndClear8_203F88
    ret(ctx, result);
}
