// 0x1B91B8 LoadPicture_1B91B8(obj): the name prefix (+0x2A8) + 2-digit number (+0x264) ("%s%.2d" 0x69CE30) in a
// cleared 0x80-byte stack buffer is looked up as a "jpg" file (FindFile_1F3040(name, path, "jpg" 0x69CE38, 0), the
// path in a second cleared buffer). The old raster +0x2A4 is destroyed (RwRasterDestroy) and cleared; a file found
// becomes the new one (0x1B4390(file, 1)). Then the child +0x270 gets its method at vtable +0xD8/+0xDC (this
// adjusted by the halfword at +0xD8) with the raster.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B91B8, LoadPicture_1B91B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x130); // name at +0, path at +0x80
    const uint32_t obj = arg(ctx, 0), name = frame.at(0), path = frame.at(0x80u);
    // the game's saves (s0 +0x120, s1 +0x110, ra +0x100): callees further down may read this stack again
    std::memcpy(mem(rdram, frame.at(0x120u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x110u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x100u)), &ctx->r[31], 8);
    setReg(ctx, 17, obj);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0u, 0x80u});
    call(rdram, ctx, runtime, 0x313F10u, {name, 0x69CE30u, g.ld32(obj + 0x2A8u), g.ld32(obj + 0x264u)});
    setReg(ctx, 16, path);
    call(rdram, ctx, runtime, 0x3124F4u, {path, 0u, 0x80u});
    const uint32_t file = call(rdram, ctx, runtime, 0x1F3040u, {name, path, 0x69CE38u, 0u});
    setReg(ctx, 16, file);
    if (const uint32_t old = g.ld32(obj + 0x2A4u))
    {
        call(rdram, ctx, runtime, 0x228388u, {old});
        g.st32(obj + 0x2A4u, 0);
    }
    if (file != 0)
        g.st32(obj + 0x2A4u, call(rdram, ctx, runtime, 0x1B4390u, {file, 1u}));
    const uint32_t child = g.ld32(obj + 0x270u), vt = g.ld32(child + 0x258u);
    setReg(ctx, 6, child);
    call(rdram, ctx, runtime, g.ld32(vt + 0xDCu),
         {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xD8u))), g.ld32(obj + 0x2A4u)});
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x120u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x110u)), 16);
    retVoid(ctx);
}
