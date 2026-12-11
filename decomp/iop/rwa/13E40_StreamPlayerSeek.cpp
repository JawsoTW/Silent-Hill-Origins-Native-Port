// rwa 0x13E40 StreamPlayerSeek(Object *o, const SeekRequest *r): moves the stream (at o+0x74). r = { target *t,
// stop first }; t = { block, kind (+4: 1, 2 or 3), position (+8), unit (+0xC: 1 = 1/1024 seconds, else bytes) }.
// When asked the stream is stopped first (fn_2C54). A time is turned into bytes (by the format's sample rate,
// rounded up to whole blocks). Kind 1 and 2 seek by block (fn_12A4 / fn_1268); kind 3 sets the stream's read
// address to the block's (data start + block * 32). Then the stream is refilled from there (fn_28D4) with the
// position in whole blocks times block samples times channels. v0 is fn_28D4's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamStop = 0x2C54, StreamSeekBlockA = 0x12A4, StreamSeekBlockB = 0x1268,
                          StreamRefill = 0x28D4;

IOP_DECOMP(rwa, 0x13E40, StreamPlayerSeek)
{
    const uint32_t o = arg(c, 0), r = arg(c, 1), st = o + 0x74;
    frame(c, 0x20);
    if (ld32(c, r + 4) != 0)
        call(c, mod(c, StreamStop), st, r);
    const uint32_t t = ld32(c, r + 0);
    const uint32_t data = ld32(c, st + 0x118), format = ld32(c, data + 0x18);
    uint32_t bytes;
    if (ld32(c, t + 0xC) == 1)
    {
        const uint32_t when = ld32(c, t + 8), rate = ld32(c, ld32(c, format + 0x14)), align = ld32(c, format + 0xC);
        const uint32_t n = (when >> 10) * rate + (((when & 0x3FF) * rate) >> 10);
        bytes = align * divu(n + align - 1, align);
    }
    else
        bytes = ld32(c, t + 8);
    const uint32_t samples = ld16(c, format + 0x1A) * ld8(c, ld32(c, format + 0x14) + 0xD);
    const uint32_t blocks = divu(bytes, ld32(c, format + 0xC));
    const uint32_t kind = ld32(c, t + 4);
    if (kind == 3)
        st32(c, st + 0x140, ld32(c, data + 0x10) + (ld32(c, t + 0) << 5));
    else if (kind == 2)
        call(c, mod(c, StreamSeekBlockB), st, ld32(c, t + 0));
    else if (kind == 1)
        call(c, mod(c, StreamSeekBlockA), st, ld32(c, t + 0));
    ret(c, call(c, mod(c, StreamRefill), st, 0, blocks * samples));
}
