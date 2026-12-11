// 0x2DCE48 StartSoundGroups (): empties the group list at gp-0x6FE0 and sets gp-0x7428; makes the 0x24-byte pool 0x708018 (0x2E09C0(0x24,
// 8, 0x40, 0, t0 = pool, t1 = 0x40808)), then the root group 0x2DCF70(0x707FF0) goes to gp-0x741C and gp-0x7420 and gets
// 0x2DD108(root, 0x6AF0E0, 0x6B3C58); 1 when it all worked, else the pool is freed (0x2E0B40) and the three words cleared
#include "decomp_d.h"

PS2X_DECOMP(0x2DCE48, StartSoundGroups, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = 0x6BB070u - 0x6FE0u, pool = 0x708018u;
    g.st32(0x6BB070u - 0x6FDCu, list);
    g.st32(list, list);
    g.st32(0x6BB070u - 0x7428u, 1);
    setReg(ctx, 8, pool);
    setReg(ctx, 9, 0x40808u);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x24u, 8u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {
        g.st32(0x6BB070u - 0x7420u, 0);
        g.st32(0x6BB070u - 0x741Cu, 0);
        g.st32(0x6BB070u - 0x7428u, 0);
        ret(ctx, 0);
        return;
    }
    const uint32_t root = jal(rdram, ctx, runtime, 0x2DCF70u, {0x707FF0u});
    g.st32(0x6BB070u - 0x741Cu, root);
    g.st32(0x6BB070u - 0x7420u, root);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, 0x6AF0E0u);
        setReg(ctx, 6, 0x6B3C58u);
        jal(rdram, ctx, runtime, 0x2DD108u);
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E0B40u, {pool});
    g.st32(0x6BB070u - 0x7420u, 0);
    g.st32(0x6BB070u - 0x741Cu, 0);
    g.st32(0x6BB070u - 0x7428u, 0);
    ret(ctx, 0);
}
