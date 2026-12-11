// 0x2F3A30 CheckPath2F3A30 (a, b, path): 0x81010016 unless 0x2F2058(a, b, path) and 0x2F1D10(path) (no wildcards or control
// chars) both say yes; then 0 when 0x2F1CA0(path) (name length) is fine, else 0x8101005B
#include "decomp_d.h"

PS2X_DECOMP(0x2F3A30, CheckPath2F3A30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t path = arg(ctx, 2);
    if (jal(rdram, ctx, runtime, 0x2F2058u) == 0 || jal(rdram, ctx, runtime, 0x2F1D10u, {path}) == 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F1CA0u, {path});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x8101005Bu);
}
