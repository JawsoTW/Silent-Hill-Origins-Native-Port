// 0x2498C8 GetRasterFormatInfo2498C8(info): fills a 0x2C-byte format description. When the engine's mode
// (engine+0x124) is 3 it copies the engine's own one (engine + [gp-0x6EE0] + 4). Otherwise only that same engine
// block may be passed, and it gets the defaults 7, 2, 5, 6, 0, 1, 1, 2, then the word at 0x6B3598 at +0x20 and
// +0x28 with 0 at +0x24. Any other pointer reports error 0x80000018, NULL reports 0x80000016; both give NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2498C8, GetRasterFormatInfo2498C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t info = arg(ctx, 0);
    uint32_t error = 0x80000016u;
    if (info != 0)
    {
        const uint32_t engine = rw_engine::kGlobals;
        const uint32_t own = g.ld32(reg(ctx, 28) - 0x6EE0u) + engine;
        if (g.ld32(engine + 0x124u) == 3)
        {
            for (uint32_t i = 0; i < 0x28u; i += 8)
                g.stu64(info + i, g.ldu64(own + 4u + i));
            g.st32(info + 0x28u, g.ld32(own + 0x2Cu));
            return ret(ctx, info);
        }
        if (info == own + 4u)
        {
            const uint32_t word = g.ldu32(0x6B3598u);
            g.stu32(frame.at(0), word);
            g.st32(info + 0x00u, 7);
            g.st32(info + 0x08u, 5);
            g.st32(info + 0x0Cu, 6);
            g.st32(info + 0x18u, 1);
            g.st32(info + 0x1Cu, 2);
            g.st32(info + 0x04u, 2);
            g.st32(info + 0x10u, 0);
            g.st32(info + 0x14u, 1);
            g.stu32(info + 0x20u, word);
            g.st32(info + 0x24u, 0);
            g.stu32(info + 0x28u, word);
            return ret(ctx, info);
        }
        error = 0x80000018u;
        setReg(ctx, 5, 0x6B0000u); // the game's a1 here: the delay slot already began the 0x6B3598 address
    }
    g.st32(frame.at(0), 1);
    const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {error});
    g.st32(frame.at(4), code);
    call(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
    return ret(ctx, 0);
}
