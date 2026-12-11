// 0x2F7638 ReadSlotDirectory2 (i): as ReadSlotDirectory (slot i of the 0x24-byte table at 0x7214C8, handle at +4): 0 when 0x2F8550(handle) says 3;
// else clears the words at 0x721558 and 0x721554, memset(0x7235C0, 0, 0x100), 0x321B90(0x7235C0, 0x7236BF) (cache range),
// the word at 0x68664C = 12, then 0x2F8668(handle, that word, &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1;
// returns whether the +8 of the copy 0x2F6FC0 picks is set
#include "decomp_d.h"

PS2X_DECOMP(0x2F7638, ReadSlotDirectory2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t handleAt = arg(ctx, 0) * 0x24u + 0x7214C8u + 4;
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
    jal(rdram, ctx, runtime, 0x321B90u, {0x7235C0u, 0x7235C0u + 0xFF});
    g.st32(0x68664Cu, 12);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), 0x721540u});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    ret(ctx, g.ld32(copy + 8) != 0 ? 1u : 0u);
}
