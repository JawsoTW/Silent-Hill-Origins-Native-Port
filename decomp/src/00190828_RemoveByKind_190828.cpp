// 0x190828 RemoveByKind_190828(table, ref): removes *ref from the table with the remover for its kind (+0x50): 0
// RemoveEntry_190998 (0x190998), 1 func_190A68 (0x190A68), 2 func_190B58 (0x190B58), 3 RemoveEntry_190C50
// (0x190C50), 4 RemoveEntry_190D20 (0x190D20), 5 RemoveEntry_1908C8 (0x1908C8), each as remover(table, ref).
// Other kinds return 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190828, RemoveByKind_190828, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t table = reg64(ctx, 4);
    const Frame frame(ctx, 0x10);
    const uint32_t kind = g.ld32(g.ld32(arg(ctx, 1)) + 0x50);
    static const uint32_t kRemovers[] = {0x190998u, 0x190A68u, 0x190B58u, 0x190C50u, 0x190D20u, 0x1908C8u};
    setReg64(ctx, 7, table);
    if (kind >= 6)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, kRemovers[kind]);
    retVoid(ctx);
}
