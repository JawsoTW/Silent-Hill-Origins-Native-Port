// 0x2E3580 InitSoundPools (): makes the three block pools at 0x708310 (0x5C-byte blocks), 0x708338 (0x18) and 0x708360 (8), each 8 per
// chunk, alignment 0x40, flags 0x40809, with 0x2E09C0, then the root group 0x2E3C58(0, 0, 0x708388, 0, 0, 0x40809) at
// gp-0x6F98, named with 0x2E3E48(root, 0x6840B8, 0) and marked (+0x46 = 1); gp-0x73B8 is set while it runs and
// gp-0x73BC once the pools exist; on a failure the pools made so far are freed (0x2E0B40) and 0 returned, else 1
#include "decomp_d.h"

PS2X_DECOMP(0x2E3580, InitSoundPools, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = 0x6BB070u;
    const uint32_t pool1 = 0x708310u, pool2 = 0x708338u, pool3 = 0x708360u;
    g.st32(gp - 0x6F94u, 0);
    g.st32(gp - 0x73B8u, 1);
    int made = 0;
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x5C, 8, 0x40, 0, pool1, 0x40809});
    if (reg64(ctx, 2) != 0)
    {
        made = 1;
        jal(rdram, ctx, runtime, 0x2E09C0u, {0x18, 8, 0x40, 0, pool2, 0x40809});
        if (reg64(ctx, 2) != 0)
        {
            made = 2;
            jal(rdram, ctx, runtime, 0x2E09C0u, {8, 8, 0x40, 0, pool3, 0x40809});
            if (reg64(ctx, 2) != 0)
            {
                made = 3;
                g.st32(gp - 0x73BCu, 1);
                jal(rdram, ctx, runtime, 0x2E3C58u, {0, 0, 0x708388u, 0, 0, 0x40809});
                const uint64_t root = reg64(ctx, 2);
                g.st32(gp - 0x6F98u, static_cast<uint32_t>(root));
                if (root != 0)
                {
                    setReg64(ctx, 4, root);
                    setReg(ctx, 5, 0x6840B8u);
                    setReg(ctx, 6, 0);
                    jal(rdram, ctx, runtime, 0x2E3E48u);
                    g.st16(g.ld32(gp - 0x6F98u) + 0x46, 1);
                    g.st32(gp - 0x73B8u, 0);
                    ret(ctx, 1);
                    return;
                }
            }
        }
    }
    if (made >= 3)
    {
        setReg(ctx, 4, pool3);
        jal(rdram, ctx, runtime, 0x2E0B40u);
    }
    if (made >= 2)
    {
        setReg(ctx, 4, pool2);
        jal(rdram, ctx, runtime, 0x2E0B40u);
    }
    if (made >= 1)
    {
        setReg(ctx, 4, pool1);
        jal(rdram, ctx, runtime, 0x2E0B40u);
    }
    g.st32(gp - 0x73B8u, 0);
    g.st32(gp - 0x73BCu, 0);
    ret(ctx, 0);
}
