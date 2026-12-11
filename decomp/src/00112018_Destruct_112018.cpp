// 0x112018 Destruct_112018(obj, x): the destructor body: the vtable 0x68AAF0 (+4) goes back in, 0x6B44C8 and
// 0x6B44D0 are taken off the listener list obj (func_1FEC30 (0x1FEC30)), the file's ids are freed with func_1FEB08
// (0x1FEB08), eight more listeners are taken off, then the base destructor func_1FF188 (0x1FF188)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x112018, Destruct_112018, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 4, 0x68AAF0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6B44C8u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6B44D0u});
    const uint32_t freed[] = {0x6B44C8u, 0x6B44D0u, 0x6B4500u, 0x6B4508u, 0x6B44E8u, 0x6B44F0u, 0x6B44F8u, 0x6B4510u};
    for (const uint32_t id : freed)
        call(rdram, ctx, runtime, 0x1FEB08u, {id});
    const uint32_t listeners[] = {0x6BF880u, 0x6BF8D0u, 0x6F8988u, 0x6F8990u,
                                   0x6F8980u, 0x6F8978u, 0x6B4510u, 0x6F86C8u};
    for (const uint32_t id : listeners)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, id});
    call(rdram, ctx, runtime, 0x1FF188u, {obj, x});
    retVoid(ctx);
}
