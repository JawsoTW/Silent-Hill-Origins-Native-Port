// 0x181830 SendRing_181830(a, aSize, b, extra, src, count, src2, count2): DMA-sends (SifDmaSendAndWait_181978
// 0x181978, each (to, from, bytes)) the two source pieces src[0..count) and src2[0..count2) into the ring of two
// destination pieces a[0..aSize) and b[...), first trimming the pieces so their total fits aSize + extra (the second
// piece shrinks first). Splits the copy where the first destination piece ends. Returns count + count2 after trimming.
// All sums are 32-bit as the game does them; the compares use the whole registers.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181830, SendRing_181830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const auto sx = [](int64_t v) { return static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(v))); };
    const int64_t a = static_cast<int64_t>(reg64(ctx, 4)), aSize = static_cast<int64_t>(reg64(ctx, 5)),
                  b = static_cast<int64_t>(reg64(ctx, 6)), extra = static_cast<int64_t>(reg64(ctx, 7)),
                  src = static_cast<int64_t>(reg64(ctx, 8)), src2 = static_cast<int64_t>(reg64(ctx, 10));
    int64_t count = static_cast<int64_t>(reg64(ctx, 9)), count2 = static_cast<int64_t>(reg64(ctx, 11));
    const Frame frame(ctx, 0x90);
    const auto send = [&](int64_t to, int64_t from, int64_t bytes) {
        setReg64(ctx, 4, static_cast<uint64_t>(to));
        setReg64(ctx, 5, static_cast<uint64_t>(from));
        setReg64(ctx, 6, static_cast<uint64_t>(bytes));
        call(rdram, ctx, runtime, 0x181978u);
    };
    // trim the pieces to the room
    const int64_t room = sx(aSize + extra);
    int64_t total = sx(count + count2);
    if (room < total)
    {
        const int64_t over = sx(total - room);
        if (over < count2)
            count2 = sx(count2 - over);
        else
        {
            count = sx(count - sx(over - count2));
            count2 = 0;
        }
    }
    const int64_t firstRest = sx(aSize - count);
    if (!(count < aSize))
    {
        // the first piece fills the first destination piece and runs on into b
        send(a, src, aSize);
        send(b, sx(src + aSize), sx(count - aSize));
        send(sx(sx(b + count) - aSize), src2, count2);
    }
    else if (!(count2 < firstRest))
    {
        // the second piece fills the rest of a and runs on into b
        send(a, src, count);
        send(sx(a + count), src2, firstRest);
        send(b, sx(sx(src2 + aSize) - count), sx(count2 - firstRest));
    }
    else
    {
        send(a, src, count);
        send(sx(a + count), src2, count2);
    }
    setReg64(ctx, 2, static_cast<uint64_t>(sx(count + count2)));
    retVoid(ctx);
}
