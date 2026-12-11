// 0x182ED0 ReadAsync_182ED0(buffer, bytes): with the reader at the word 0x6C3BC0 set: returns func_296F60
// (0x296F60)(bytes >> 11, buffer, 0, &status) << 11 (sectors to bytes). Otherwise the stream 0x6C3BF0 is used: the
// first call starts the read (func_325E20 (0x325E20)(stream, buffer, bytes), busy flag at the word 0x338A18 = 1),
// every call polls it (func_326090 (0x326090)(stream, 1, &status)); returns bytes and clears the flag once status
// is 0, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182ED0, ReadAsync_182ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t buffer = reg64(ctx, 4), bytes = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    if (g.ld32(0x6C3BC0u) != 0)
    {
        setReg64(ctx, 5, buffer);
        setReg(ctx, 4, static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(bytes)) >> 11));
        setReg(ctx, 6, 0);
        setReg(ctx, 7, frame.at(0));
        call(rdram, ctx, runtime, 0x296F60u);
        return ret(ctx, reg(ctx, 2) << 11);
    }
    const uint32_t kBusy = 0x338A18u;
    if (g.ld32(kBusy) == 0)
    {
        setReg(ctx, 4, g.ld32(0x6C3BF0u));
        setReg64(ctx, 5, buffer);
        setReg64(ctx, 6, bytes);
        call(rdram, ctx, runtime, 0x325E20u);
        g.st32(kBusy, 1);
    }
    call(rdram, ctx, runtime, 0x326090u, {g.ld32(0x6C3BF0u), 1, frame.at(4)});
    if (g.ld32(frame.at(4)) != 0)
        return ret(ctx, 0);
    g.st32(kBusy, 0);
    setReg64(ctx, 2, bytes);
    retVoid(ctx);
}
