// 0x151B50 Destruct_151B50(obj, flags): puts back the vtable 0x692470 (+4), leaves the lists 0x6F8918, 0x6F8880,
// 0x6F8898 and 0x6BFA68 (ReleaseRef (0x1FEC30)(obj, list)), clears +0x24 of the named object FindByName_702CE0
// (0x204530)(0x6923D8) if there is one, resets the state at 0x6B4120 (ResetState1C (0x1EFC08)), calls func_1B0930
// (0x1B0930)(the object at 0x339168, 0, 0, 1, 1), func_204108 (0x204108)(0), func_1FD0E0 (0x1FD0E0)(0) and
// func_2012A0 (0x2012A0)(), and ends in func_1FF188 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151B50, Destruct_151B50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 4, 0x692470u);
    for (const uint32_t list : {0x6F8918u, 0x6F8880u, 0x6F8898u, 0x6BFA68u})
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, list);
        call(rdram, ctx, runtime, 0x1FEC30u);
    }
    call(rdram, ctx, runtime, 0x204530u, {0x6923D8u});
    if (reg64(ctx, 2) != 0)
        g.st32(reg(ctx, 2) + 0x24, 0);
    call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
    call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0, 0, 1, 1});
    call(rdram, ctx, runtime, 0x204108u, {0});
    call(rdram, ctx, runtime, 0x1FD0E0u, {0});
    call(rdram, ctx, runtime, 0x2012A0u);
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
