// 0x25EFF8 CreateGsPacketBuffer(): chain = 0x249108(); marks it (+0x2C = 1), then builds it with 0x304878(chain),
// 0x304B30(that, 0, 0x25EFE8(), 0) and 0x304360(that). Returns the chain when every step worked. If 0x249108 fails it
// only reports error {2, 0x24A120(0x80000006, 0x6AB7C0)} (0x24A068) and returns 0; if a later step fails it also
// destroys the chain (0x249198) first.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EFF8, CreateGsPacketBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t chain = call(rdram, ctx, runtime, 0x249108u);
    const uint64_t chainv = reg64(ctx, 2);
    if (chainv != 0)
    {
        g.st32(chain + 0x2C, 1);
        setReg(ctx, 2, 1);
        const uint32_t a = call(rdram, ctx, runtime, 0x304878u, {chain});
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t size = call(rdram, ctx, runtime, 0x25EFE8u);
            const uint32_t b = call(rdram, ctx, runtime, 0x304B30u, {a, 0, size, 0});
            if (reg64(ctx, 2) != 0)
            {
                call(rdram, ctx, runtime, 0x304360u, {b});
                if (reg64(ctx, 2) != 0)
                {
                    setReg64(ctx, 2, chainv);
                    ctx->pc = reg(ctx, 31);
                    return;
                }
            }
        }
        call(rdram, ctx, runtime, 0x249198u, {chain});
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 2);
    setReg(ctx, 2, 2);
    g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x80000006u, 0x6AB7C0u}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ret(ctx, 0);
}
