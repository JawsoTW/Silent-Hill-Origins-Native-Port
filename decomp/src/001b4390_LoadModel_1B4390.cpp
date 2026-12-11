// 0x1B4390 LoadModel_1B4390(pack, name): finds the file 0x205110(pack, 0, name); when there is one its data
// 0x206A58(file) becomes a model 0x2286C0(data+4, data+8, 0x20, 0x504) that is set up (0x2287C8(model, 0, 1),
// 0x228198(model, data), 0x2282C0(model)); the file is closed (0x24D9A8(file, 0)) and the data freed (0x226E58).
// Returns the model, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4390, LoadModel_1B4390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pack = arg(ctx, 0), name = arg(ctx, 1);
    const uint32_t file = call(rdram, ctx, runtime, 0x205110u, {pack, 0, name});
    if (file == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t data = call(rdram, ctx, runtime, 0x206A58u, {file});
    const uint32_t model = call(rdram, ctx, runtime, 0x2286C0u, {g.ld32(data + 4u), g.ld32(data + 8u), 0x20u, 0x504u});
    call(rdram, ctx, runtime, 0x2287C8u, {model, 0, 1});
    call(rdram, ctx, runtime, 0x228198u, {model, data});
    call(rdram, ctx, runtime, 0x2282C0u, {model});
    call(rdram, ctx, runtime, 0x24D9A8u, {file, 0});
    call(rdram, ctx, runtime, 0x226E58u, {data});
    ret(ctx, model);
}
