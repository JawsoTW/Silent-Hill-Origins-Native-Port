// 0x2F7860 ReadSlotDirectoryA (i, out): as ReadSlotDirectory with request 10 (0x80-byte stack frame): 0 when 0x2F8550(handle) says 3; else clears the
// words at 0x721558 and 0x721554, memset(0x7235C0, 0, 0x100), the word at 0x68664C = 10, then 0x2F8668(handle, that word,
// &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1; with the copy 0x2F6FC0 picks: 0 when its +8 is 0, else the
// doubleword at its +0xC goes to *out (unaligned) and its +8 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x2F7860, ReadSlotDirectoryA, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t handleAt = arg(ctx, 0) * 0x24u + 0x7214C8u + 4, out = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(0x721540u + 0x18, 0);
    g.st32(frame.at(0), 0x2080);
    g.st32(0x721540u + 0x14, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    g.st32(0x68664Cu, 10);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), 0x721540u});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    if (g.ld32(copy + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.stu64(out, g.ldu64(copy + 0xC));
    ret(ctx, g.ld32(copy + 8));
}
