// 0x114E10 Construct_114E10(cam, parent): the base constructor func_111890 (0x111890)(cam, parent, 1), the
// vtables 0x68AD50 / 0x68AD30, func_196978 (0x196978)(+0xA8) and func_1191B0 (0x1191B0)(cam, 0). With a setting block
// for parent (func_1FE2A8 (0x1FE2A8), func_2018F0 (0x2018F0)(.., &name, 0, 0)) the name is compared (the string
// compare
// at *0x7310B0) with "0x68AC60" (mode 1: func_1969E8 (0x1969E8)(+0xA8, parent), func_115010 (0x115010)) and
// "0x68AC70"
// (mode 2, +0x22C = block +0x18); in mode 0 func_119248 (0x119248). Then the default view settings. Returns cam.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x114E10, Construct_114E10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), parent = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t name = frame.at(0);
    call(rdram, ctx, runtime, 0x111890u, {cam, parent, 1});
    g.st32(cam + 0x34, 0x68AD50u);
    g.st32(cam + 0x3C, 0x68AD30u);
    call(rdram, ctx, runtime, 0x196978u, {cam + 0xA8});
    ctx->f[12] = 0.0f;
    g.st32(cam + 0x1E4, 0);
    g.st32(cam + 0x208, 0);
    call(rdram, ctx, runtime, 0x1191B0u, {cam});
    g.st32(cam + 0x20C, 1);
    g.st32(cam + 0x2B4, 0);
    const uint32_t settings = call(rdram, ctx, runtime, 0x1FE2A8u, {parent});
    setReg(ctx, 5, name); // a1: set in the branch's delay slot
    const uint32_t block = settings != 0 ? call(rdram, ctx, runtime, 0x2018F0u, {settings, name, 0, 0}) : 0;
    if (block != 0)
    {
        const uint32_t strcmp = 0x73108Cu + 0x24;
        if (call(rdram, ctx, runtime, g.ld32(strcmp), {0x68AC60u, g.ld32(name)}) == 0)
        {
            g.st32(cam + 0x1E4, 1);
            call(rdram, ctx, runtime, 0x1969E8u, {cam + 0xA8, parent});
            call(rdram, ctx, runtime, 0x115010u, {cam});
        }
        if (call(rdram, ctx, runtime, g.ld32(strcmp), {0x68AC70u, g.ld32(name)}) == 0)
        {
            g.st32(cam + 0x1E4, 2);
            g.st32(cam + 0x22C, g.ld32(block + 0x18));
        }
    }
    if (g.ld32(cam + 0x1E4) == 0)
        call(rdram, ctx, runtime, 0x119248u, {cam});
    ctx->f[8] = 1.0f;
    ctx->f[9] = 1.5f;
    ctx->f[0] = 10.0f;
    ctx->f[1] = 20.0f;
    ctx->f[2] = 15.0f;
    ctx->f[3] = 0.5f;
    ctx->f[4] = 0.75f;
    ctx->f[5] = 4.0f;
    ctx->f[6] = asFloat(0x3E860A92u); // 15 degrees in radians
    ctx->f[7] = 36.0f;
    g.stf(cam + 0x1D0, ctx->f[0]);
    g.stf(cam + 0x1D4, ctx->f[1]);
    g.stf(cam + 0x1D8, ctx->f[2]);
    g.stf(cam + 0x9C, ctx->f[8]);
    g.stf(cam + 0xA4, ctx->f[3]);
    g.stf(cam + 0x290, ctx->f[4]);
    g.stf(cam + 0x29C, ctx->f[5]);
    g.stf(cam + 0x2AC, ctx->f[9]);
    g.stf(cam + 0x2A8, ctx->f[6]);
    g.st32(cam + 0x2B0, 1);
    g.stf(cam + 0x2BC, ctx->f[7]);
    g.st32(cam + 0xF8, 0);
    g.st32(cam + 0xFC, 0);
    g.stf(cam + 0x100, ctx->f[8]);
    g.st32(cam + 0x10C, 0);
    g.st32(cam + 0x1DC, 0);
    g.st32(cam + 0x1E0, 0);
    g.st32(cam + 0xA0, 1);
    for (uint32_t at = 0x280; at < 0x290; at += 4)
        g.st32(cam + at, 0);
    g.stf(cam + 0x2A0, ctx->f[9]);
    g.st32(cam + 0x2A4, 1);
    g.st32(cam + 0x2B8, 0);
    setReg(ctx, 3, 1);
    ret(ctx, cam);
}
