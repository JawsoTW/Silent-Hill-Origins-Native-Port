// 0x2480A8 Im2DRenderPrimitive2480A8(primType, vertices, count) (RenderWare RwIm2DRenderPrimitive, PS2 driver):
// with the Im2D module (engine + the word at 0x6B4188) open (+0x4C), fills its draw record at +0x54 {+0x20 the
// pipeline, +0x24 type, +0x28 vertices, +0x2C count}: lines (1) keep an even count, triangle lists (3) a multiple of
// 3 (C division, toward zero); the pipeline is the module's +0x10 / +0x14 / +4 / +0xC / +8 for types 1..5; another
// type reports error 0x25 and runs with a NULL pipeline. Then 0x249038(pipeline, record, 0) executes it: 1 when it
// ran, else 0. A closed module reports error 0x23 and gives 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x2480A8, Im2DRenderPrimitive2480A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t type = arg(ctx, 0), vertices = arg(ctx, 1);
    const int32_t count = static_cast<int32_t>(arg(ctx, 2));
    const uint32_t engine = rw_engine::kGlobals, error = frame.at(0);
    auto module = [&] { return engine + g.ld32(0x6B4188u); };
    // registers the game leaves for the callees (the fakes hash a0-t3)
    setReg(ctx, 7, static_cast<uint32_t>(count));
    setReg(ctx, 8, g.ld32(0x6B4188u));
    setReg(ctx, 9, engine);
    setReg(ctx, 10, 0x730000u);

    auto report = [&](uint32_t code)
    {
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    if (g.ld32(module() + 0x4Cu) == 0)
    {
        report(0x23);
        return ret(ctx, 0);
    }
    const uint32_t record = module() + 0x54u;
    g.st32(record + 0x28u, vertices);
    g.st32(record + 0x20u, 0);
    g.st32(record + 0x24u, type);
    g.st32(record + 0x2Cu, static_cast<uint32_t>(count));
    switch (type)
    {
    case 1: // line list
        g.st32(record + 0x20u, g.ld32(module() + 0x10u));
        g.st32(record + 0x2Cu, static_cast<uint32_t>(count / 2 * 2));
        break;
    case 2:
        g.st32(record + 0x20u, g.ld32(module() + 0x14u));
        break;
    case 3: // triangle list
        g.st32(record + 0x20u, g.ld32(module() + 4u));
        g.st32(record + 0x2Cu, static_cast<uint32_t>(count - count % 3));
        break;
    case 4:
        g.st32(record + 0x20u, g.ld32(module() + 0xCu));
        break;
    case 5:
        g.st32(record + 0x20u, g.ld32(module() + 8u));
        break;
    default:
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x25, type}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        break;
    }
    return ret(ctx, call(rdram, ctx, runtime, 0x249038u, {g.ld32(record + 0x20u), record, 0}) != 0 ? 1u : 0u);
}
