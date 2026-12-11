// 0x2580C8 MaterialListDeinitialize(matList) (RenderWare, _rpMaterialListDeinitialize): if the list has a
// materials array (+0), destroys each of its count (+4) materials (0x257D20 RpMaterialDestroy), clearing each slot,
// frees the array (memoryFuncs rwfree) and clears materials. Count and space (+8) are zeroed either way. Returns matList.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2580C8, MaterialListDeinitialize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t matList = reg64(ctx, 4);
    const uint32_t list = static_cast<uint32_t>(matList);
    const uint32_t materials = g.ld32(list);
    if (materials != 0)
    {
        int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
        setReg(ctx, 2, count);
        for (uint32_t slot = materials; count > 0; slot += 4u, --count)
        {
            call(rdram, ctx, runtime, 0x257D20u, {g.ld32(slot)});
            g.st32(slot, 0);
        }
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {materials});
        g.st32(list, 0);
    }
    g.st32(list + 4u, 0);
    g.st32(list + 8u, 0);
    setReg64(ctx, 2, matList);
    ctx->pc = reg(ctx, 31);
}
