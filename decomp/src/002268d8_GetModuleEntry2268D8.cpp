// 0x2268D8 GetModuleEntry2268D8(id) (looks up id in the table at 0x5C0400: 0x24E248(0x5C0400, id), the id passed
// on as all 64 bits). Returns what that returns. The two sw words after its jr (0x226900 / 0x226908) are never run.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2268D8, GetModuleEntry2268D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0x5C0400u);
    call(rdram, ctx, runtime, 0x24E248u);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
