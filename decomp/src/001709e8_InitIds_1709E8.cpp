// 0x1709E8 InitIds_1709E8(): func_1FE690 (0x1FE690)(id, name, 0x695288) for the ids 0x6BF738, 0x6BF740, 0x6BF748 and
// 0x6BF750 with the names 0x695278, 0x695290, 0x6952A0 and 0x6952B0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1709E8, InitIds_1709E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    static const uint32_t kIds[4][2] = {
        {0x6BF738u, 0x695278u}, {0x6BF740u, 0x695290u}, {0x6BF748u, 0x6952A0u}, {0x6BF750u, 0x6952B0u}};
    for (const auto &entry : kIds)
        call(rdram, ctx, runtime, 0x1FE690u, {entry[0], entry[1], 0x695288u});
    retVoid(ctx);
}
