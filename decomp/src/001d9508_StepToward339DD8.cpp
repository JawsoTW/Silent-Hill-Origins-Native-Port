// 0x1D9508 StepToward339DD8(target, step): moves the value at 0x339DD8 one step toward target without passing it
// (target compared as the whole register), then 0x2EAD20(word 0x6F8A64, 0x339DD8). Returns 1 once it equals target.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9508, StepToward339DD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t target = static_cast<int64_t>(reg64(ctx, 4));
    const uint32_t step = arg(ctx, 1);
    const auto sx = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };
    bool checkUp = true;
    const uint32_t cur = g.ld32(0x339DD8u);
    if (target < sx(cur))
    {
        const uint32_t down = cur - step;
        g.st32(0x339DD8u, down);
        if (sx(down) < target)
            g.st32(0x339DD8u, static_cast<uint32_t>(target));
        else
            checkUp = false;
    }
    if (checkUp)
    {
        const uint32_t now = g.ld32(0x339DD8u);
        if (sx(now) < target)
        {
            const uint32_t up = now + step;
            g.st32(0x339DD8u, up);
            if (!(sx(up) < target))
                g.st32(0x339DD8u, static_cast<uint32_t>(target));
        }
    }
    call(rdram, ctx, runtime, 0x2EAD20u, {g.ld32(0x6F8A64u), 0x339DD8u});
    ret(ctx, sx(g.ld32(0x339DD8u)) == target ? 1u : 0u);
}
