// 0x2023C0 OperatorNewTagged_2023C0(size, tag): operator new(size, tag). Small blocks (up to 64 bytes) come from the small pool *0x5C0270
// (0x202AB0) and up to 1 KB from the medium pool *0x5C0274 (0x202D80) when those exist; else, or when the pool is
// full, malloc (0x3151C8) of the size plus the header size 0x2020E8() (after 0x201F90). A failure is reported to
// 0x313C28("...", size, 1, tag) and returns 0.
#include "ps2x_decomp.h"

extern "C" void ps2xAlloc12401Game(uint32_t size, uint32_t ra, int from); // port 12401 (native/ps2x_allocs_12401.c): counted, log only

PS2X_DECOMP(0x2023C0, OperatorNewTagged_2023C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t size = arg(ctx, 0);
    const uint32_t tag = arg(ctx, 1);
    const uint32_t ra12401 = reg(ctx, 31); // port 12401: the game function that asked
    constexpr uint32_t kSmallPool = 0x5C0270u, kMediumPool = 0x5C0274u;
    if (const uint32_t pool = g.ld32(kSmallPool); pool != 0 && size < 0x41u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202AB0u, {pool, size}))
            return ps2xAlloc12401Game(size, ra12401, 0), ret(ctx, block);
    const uint32_t medium = g.ld32(kMediumPool);
    setReg(ctx, 4, medium); // a0 (the calls below see it)
    if (medium != 0 && size < 0x401u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202D80u, {medium, size}))
            return ps2xAlloc12401Game(size, ra12401, 1), ret(ctx, block);
    call(rdram, ctx, runtime, 0x201F90u);
    const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u);
    if (const uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {size + header})) // malloc
        return ps2xAlloc12401Game(size, ra12401, 2), ret(ctx, block);
    ps2xAlloc12401Game(size, ra12401, 3); // port 12401
    call(rdram, ctx, runtime, 0x313C28u, {0x6A3C18u, size, 1u, tag}); // report the failure
    ret(ctx, 0);
}
