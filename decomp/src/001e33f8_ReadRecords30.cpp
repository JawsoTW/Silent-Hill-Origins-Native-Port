// 0x1E33F8 ReadRecords30(stream, arr): for each of the count (+4, read again each step) 0x30-byte records at arr+0x10's
// base: reads its 0x2C bytes at +4 (0x249EA8(stream, rec+4, 0x2C)), then a 4-byte offset (0x249EF8(stream, &offset,
// 4), on the stack: 0x80-byte frame, return address at +0x10, s5..s0 at +0x20..+0x70) and makes its first word base +
// offset. Returns 0 as soon as a read fails, else arr (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E33F8, ReadRecords30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), arr64 = reg64(ctx, 5);
    const uint32_t arr = static_cast<uint32_t>(arr64);
    Frame f(ctx, 0x80);
    static const int kSaved[6] = {21, 20, 19, 18, 17, 16}; // s5 at +0x20 ... s0 at +0x70
    for (int i = 0; i < 6; ++i)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[kSaved[i]], 16);
        g.st64(f.at(0x20u + i * 0x10u), q[0]);
        g.st64(f.at(0x28u + i * 0x10u), q[1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t base = g.ld32(arr + 0x10u);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(arr + 4u)); ++i)
    {
        const uint32_t rec = base + static_cast<uint32_t>(i) * 0x30u;
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, rec + 4u);
        setReg(ctx, 6, 0x2Cu);
        call(rdram, ctx, runtime, 0x249EA8u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(0));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249EF8u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(rec, base + g.ld32(f.at(0)));
    }
    setReg64(ctx, 2, arr64);
    retVoid(ctx);
}
