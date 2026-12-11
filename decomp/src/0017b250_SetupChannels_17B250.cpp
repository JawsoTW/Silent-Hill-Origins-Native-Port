// 0x17B250 SetupChannels_17B250(obj, extra): func_179B20 (0x179B20)(obj, channel, data, 0, 0, 0) for channels 5 and
// 6, channel 0xB with the data 0x696EA8 when extra is set, then channel 0x11
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B250, SetupChannels_17B250, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4), extra = reg64(ctx, 5);
    auto setChannel = [&](uint32_t channel, uint32_t data) {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, channel);
        setReg(ctx, 6, data);
        setReg(ctx, 7, 0);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        call(rdram, ctx, runtime, 0x179B20u);
    };
    setChannel(5, 0);
    setChannel(6, 0);
    if (extra != 0)
        setChannel(0xB, 0x696EA8u);
    setChannel(0x11, 0);
    retVoid(ctx);
}
