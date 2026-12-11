// 0x151CF8 RunState_151CF8(obj): runs the handler for the kind of obj's state (the word at 0x338500 + 12 * obj->+8):
// 0 Call1F31D0_151F50 (0x151F50), 1 SelectEntryAndRefresh_152148 (0x152148), 2 Call180F38_152280 (0x152280), 3
// DoNothing_152218 (0x152218), each as handler(obj); 4 does nothing. v0 for 4 and for unknown kinds is what the game
// leaves there (its jump table address 0x6924B0, or 0x690000).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151CF8, RunState_151CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x10);
    const uint32_t kind = g.ld32(0x338500u + g.ld32(obj + 8) * 12);
    static const uint32_t kHandlers[] = {0x151F50u, 0x152148u, 0x152280u, 0x152218u};
    if (kind >= 5)
        return ret(ctx, 0x690000u);
    if (kind == 4)
        return ret(ctx, 0x6924B0u);
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, objWhole);
    call(rdram, ctx, runtime, kHandlers[kind]);
    retVoid(ctx);
}
