// 0x297258 DmaChannelStop297258(chcr): waits for the channel's STR bit (0x100 in *chcr) to clear: 0x1000000 reads,
// then each further try prints the timeout message at 0x6AD778 (0x323AF0) and stops the channel by force
// (0x297748). Returns 0 (the STR bit it last read).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297258, DmaChannelStop297258, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const int kSave[3] = {16, 17, 18};
    static const uint32_t kAt[3] = {0x00, 0x10, 0x20};
    for (int i = 0; i < 3; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    const uint32_t chcr = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg64(ctx, 18, sext(0x6B0000u)); // the game keeps the message's page in s2
    int32_t tries = 0x1000000;
    uint32_t str = g.ld32(chcr) & 0x100u;
    if (str != 0)
    {
        tries--;
        do
        {
            setReg64(ctx, 17, sext(static_cast<uint32_t>(tries)));
            if (tries < 0) // the first 0x1000000 tries only read the bit again
            {
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD778u});
                call(rdram, ctx, runtime, 0x297748u, {chcr});
            }
            str = g.ld32(chcr) & 0x100u;
            tries--;
        } while (str != 0);
    }
    setReg64(ctx, 2, str);
    for (int i = 0; i < 3; ++i)
        setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x30)));
    ctx->pc = reg(ctx, 31);
}
