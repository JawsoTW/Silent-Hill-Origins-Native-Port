// 0x2F6FC0 PickNewerSector (): clears the word at 0x686648 (the newest number), waits on the semaphore 0x7214C0, 0x321B90(0x7235C0, 0x7236BF)
// (cache range), then picks the newer of the two 0x80-byte copies at 0x7235C0 and 0x723640 by their first word (signed):
// the newest number goes to 0x686648; returns the copy chosen (the first copy, with +8 cleared, when neither is newer)
#include "decomp_d.h"

PS2X_DECOMP(0x2F6FC0, PickNewerSector, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t newest = 0x686648u, a = 0x7235C0u, b = 0x723640u;
    g.st32(newest, 0);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x7214C0u)});
    jal(rdram, ctx, runtime, 0x321B90u, {a, a + 0xFF});
    int32_t v = static_cast<int32_t>(g.ld32(a));
    if (static_cast<int32_t>(g.ld32(newest)) < v && static_cast<int32_t>(g.ld32(b)) < v)
    {
        g.st32(newest, static_cast<uint32_t>(v));
        ret(ctx, a);
        return;
    }
    v = static_cast<int32_t>(g.ld32(b));
    if (static_cast<int32_t>(g.ld32(newest)) < v && static_cast<int32_t>(g.ld32(a)) < v)
    {
        g.st32(newest, static_cast<uint32_t>(v));
        ret(ctx, b);
        return;
    }
    g.st32(a + 8, 0);
    ret(ctx, a);
}
