// Hand-written game functions 0x2392D0 to 0x2451C8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2392D0 CheckVideoMode2392D0
//   0x239628 StartVideo239628
//   0x23A358 DeviceSystem23A358
//   0x23A4B8 Address5C0E58
//   0x23A4C8 InitOnce22FD98
//   0x23A508 RestartDrawing23A508
//   0x23A588 LinkDrawBuffers23A588
//   0x23A6B8 DestroyRasterIfAny
//   0x23A6D8 CloseImageRasters
//   0x23A738 CreateWorkRaster23A738
//   0x23A890 CreateWorkRaster23A890
//   0x23A9F8 ResetGsPacketHeads23A9F8
//   0x23AAD0 GetWordGp7B68
//   0x23AAE0 BuildMipmapPacket23AAE0
//   0x23B248 MatrixMultiplyKeepW23B248
//   0x23B2C0 TransformPoint23B2C0
//   0x23B320 TransformPoints23B320
//   0x23B3B0 TransformVector23B3B0
//   0x23B408 TransformVectors23B408
//   0x23B490 CreateTwoContextRasters
//   0x23B508 DestroyTwoRasters
//   0x23B558 BeginClearContext23B558
//   0x23B848 DrawFlatSprite23B848
//   0x23B9D0 DrawTexturedSprite23B9D0
//   0x23BB70 EndClearContext23BB70
//   0x23BD00 RasterClearRect23BD00
//   0x23BF60 ClipRect
//   0x23C0A0 ClipBlitRects23C0A0
//   0x23C288 Call23BD00ForCurrentRaster
//   0x23C2D0 SetupRasterRecord23C2D0
//   0x23C688 RasterRenderBlendedToCamera23C688
//   0x23DFE8 RasterRenderScaledToCamera23DFE8
//   0x23F668 RasterRenderToCamera23F668
//   0x240620 SetCurrentRaster6B3F30
//   0x240658 PackPixelRgba240658
//   0x240750 UnpackPixelRgba240750
//   0x240838 RasterFormatFlags
//   0x2408B8 RasterCreateDesc2408B8
//   0x240A00 ImageSetFromRaster240A00
//   0x241448 PaletteToRaster241448
//   0x2416A0 UploadMipLevel2416A0
//   0x241780 CopyImageToRaster241780
//   0x2419D0 RasterSetFromImage2419D0
//   0x241E30 RasterSetImage241E30
//   0x241F40 BeginImageUpload241F40
//   0x242130 UploadVuConstants242130
//   0x242380 PacketAddHeader
//   0x2423F8 LimitedTransferA
//   0x242460 LimitedTransferB
//   0x2424C8 LimitedTransferC
//   0x242530 InitGsPackets242530
//   0x2428D0 UploadTwoMatrices2428D0
//   0x242A38 Call2428D0ForRange
//   0x242A90 DrawTriangle242A90
//   0x242C58 DrawTriangleFromList
//   0x242CB8 DrawVertexList242CB8
//   0x242EE0 DrawVertexListB242EE0
//   0x243108 DrawVertexStrip243108
//   0x243330 DrawTriangleList243330
//   0x2435C8 DrawTriangleStrip2435C8
//   0x243888 DrawTriangleFan243888
//   0x243B20 CallDrawHandler5C1130
//   0x243B90 DrawIndexedList243B90
//   0x243DD8 DrawIndexedStrip243DD8
//   0x244020 DrawIndexedTriangles244020
//   0x2442F0 DrawIndexedTriangleStrip2442F0
//   0x2445D8 DrawIndexedTriangleFan2445D8
//   0x2448A0 CallDrawHandler5C1150
//   0x244908 SetIm2DRenderFunctions
//   0x244958 DoNothing_244958
//   0x244960 SetupProjection
//   0x244D28 BuildImageUploadChain244D28
//   0x244ED8 NewPacketBuffer244ED8
//   0x244FC8 RasterBuildUploadPackets244FC8
//   0x2451C8 PacketImageTransfer2451C8

// ===== 0x2392D0 CheckVideoMode2392D0 (was 002392d0_CheckVideoMode2392D0.cpp) =====
// 0x2392D0 CheckVideoMode2392D0() (the PS2 video setup check): checks the display description at 0x703C90 and returns 1
// when it can be used, else 0. Fields: +0x00 / +0x04 width / height and +0x08 depth (16 or 32) of the first frame buffer,
// +0x18 / +0x1C / +0x20 the same for the second, +0x14 / +0x2C their pixel formats (0 = pick: 0x100 for 16-bit, 0x500
// for 32-bit, written back), +0x30 / +0x31 buffer counts (1 or 2 each), +0x32 the video mode (0 = pick from the
// height +0x1C: 0xE0 / 0x1C0 -> 2, 0x100 / 0x200 -> 3, 0x1E0 -> 0x50, written back; anything else fails; a mode given
// must be 2, 3 or 0x50), +0x33 a flag that also needs +0x30 (as a halfword) to be 0x202 and the second buffer to be no
// smaller than the first. Each buffer's size is its width rounded up to 64 times its height rounded up to 64 (16-bit)
// or 32 (32-bit), times 2 or 4 bytes; the depth buffer uses the first buffer's size with the depth at gp-0x7B34. Without
// the flag, count1 * size1 + count2 * size2 + depth must fit in 4 MB (0x400000), with it size1 * count1 + depth.
#include "ps2x_decomp.h"
namespace fn_002392d0 {
PS2X_DECOMP(0x2392D0, CheckVideoMode2392D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t d = 0x703C90u;
    auto fail = [&]() { ret(ctx, 0); };

    if (g.ld8(d + 0x32u) == 0) // pick the video mode from the second buffer's height
    {
        const uint32_t height = g.ld32(d + 0x1Cu);
        uint8_t mode;
        if (height == 0x1E0u)
            mode = 0x50;
        else if (height == 0x100u || height == 0x200u)
            mode = 3;
        else if (height == 0xE0u || height == 0x1C0u)
            mode = 2;
        else
            return fail();
        g.st8(d + 0x32u, mode);
    }
    const uint8_t mode = g.ld8(d + 0x32u);
    if (mode != 2 && mode != 0x50 && mode != 3)
        return fail();
    if (g.ld8(d + 0x33u) != 0 && g.ld16(d + 0x30u) != 0x202u)
        return fail();
    if (static_cast<uint8_t>(g.ld8(d + 0x30u) - 1u) >= 2u || static_cast<uint8_t>(g.ld8(d + 0x31u) - 1u) >= 2u)
        return fail();
    const uint32_t depth1 = g.ld32(d + 0x08u);
    if (depth1 != 0x10u && depth1 != 0x20u)
        return fail();
    const uint32_t depth2 = g.ld32(d + 0x20u);
    if (depth2 != 0x10u && depth2 != 0x20u)
        return fail();

    // bytes for a buffer: width rounded up to 64, height rounded up to 64 (16-bit) or 32 (32-bit), 2 or 4 per pixel
    auto bufferSize = [](uint32_t width, uint32_t height, uint32_t depth)
    {
        const uint32_t w = (width + 0x3Fu) & ~0x3Fu;
        const uint32_t h = depth == 0x10u ? (height + 0x3Fu) & ~0x3Fu : (height + 0x1Fu) & ~0x1Fu;
        return (w * h) << (depth == 0x10u ? 1 : 2);
    };
    const uint32_t size1 = bufferSize(g.ld32(d + 0x00u), g.ld32(d + 0x04u), g.ld32(d + 0x08u));
    const uint32_t size2 = bufferSize(g.ld32(d + 0x18u), g.ld32(d + 0x1Cu), g.ld32(d + 0x20u));
    const uint32_t sizeZ = bufferSize(g.ld32(d + 0x00u), g.ld32(d + 0x04u), g.ld32(reg(ctx, 28) - 0x7B34u));
    if (g.ld8(d + 0x33u) != 0 && size1 < size2)
        return fail();

    // pixel formats: 0 picks one for the depth; a given one must be 0x100 for 16-bit or 0x500 for 32-bit
    auto format = [&](uint32_t at, uint32_t depthAt) -> bool
    {
        const uint32_t psm = g.ld32(d + at);
        if (psm == 0)
        {
            g.st32(d + at, g.ld32(d + depthAt) == 0x10u ? 0x100u : 0x500u);
            return true;
        }
        const uint32_t depth = g.ld32(d + depthAt);
        if (depth == 0x10u && psm != 0x100u)
            return false;
        if (depth == 0x20u && psm != 0x500u)
            return false;
        return true;
    };
    if (!format(0x14u, 0x08u) || !format(0x2Cu, 0x20u))
        return fail();

    const uint32_t first = size1 * g.ld8(d + 0x30u);
    uint32_t total;
    if (g.ld8(d + 0x33u) == 0)
        total = size2 * g.ld8(d + 0x31u) + first + sizeZ;
    else
        total = first + sizeZ;
    if (total > 0x400000u)
        return fail();
    ret(ctx, 1);
}
} // namespace fn_002392d0

// ===== 0x239628 StartVideo239628 (was 00239628_StartVideo239628.cpp) =====
// 0x239628 StartVideo239628() (the sky driver's video start: GS reset, display and draw environments, DMA buffers):
//  1. A GIF packet at 0x703BC0 with 12 A+D register writes (PRMODECONT 1, FRAME_1 / 2 buffer width 1, XYOFFSET_1 0,
//     SCISSOR_1 (0..0x3FF), PRMODE 0x30000, TEST_1 / 2 (0x30000, Z test 6 always), FBA_1 1, DTHE 0...) is written
//     back from the data cache (0x321B90), then the paths are reset (0x24F928) and 0x294D28(0).
//  2. The video mode: unless the word at 0x6B3F18 is -1, entry 0x6B3F18 of the 24-byte table at 0x5C0478 is copied
//     to 0x703C90 and 0x703CA8. Interlaced field modes (+0x24 bit 0x100) halve the frame height (+0x1C), take the
//     frame width from gp - 0x7B30 (or store it there when that is 0) and set the field bytes +0x30 / +0x31 to 1;
//     the others get +0x30 / +0x31 = 2 and +0x33 = 1. +0x32 = 0. 0x2392D0 checks the mode (0: return 0), then it is
//     the current mode (gp - 0x7BD8) and the GS is reset (0x294450(0, interlace, mode byte +0x32, field / frame):
//     mode 0x50 -> (0, 0, 0x50, 1); else by +0x24 bits 4 -> (0, 1, mode, 1), 2 -> (0, 1, mode, 0),
//     0x100 -> (0, 1, mode, 1), none -> (0, 0, mode, 1)).
//  3. The GIF channel (0x297330(2)) is pointed at the packet (0x297680(channel, 0x703BC0, 13)) and the path waited
//     for (0x294DC0(1, 0) until 0); D_STAT (0x1000E010) = 4.
//  4. The display environment at 0x7350C0: two display buffers (0x294708 at +0 / +0x28, the frame size and format
//     from +0x18 / +0x1C / +0x20: 16-bit = PSMCT16S 0xA), the draw environments (0x294B40 at +0x60 / +0x1D0 and
//     0x2958A8 at +0xE0 / +0x250 from the output size +0 / +4 / +8, Z format 0x3A for a 16-bit Z (gp - 0x7B34) else
//     0x31, Z test 2), A+D GIF tags (16 registers) at +0x50 / +0x1C0, and the frame buffer pages (FBP, 9 bits):
//     each buffer is (width up to 64) * (height up to 32, or 64 for 16 bits) pixels, halved for 16 bits, in 2048-word
//     pages; with field byte +0x33 the draw buffers follow one display buffer (FBP of +0x38 / +0x60 / +0xE0), else
//     the second (+0x1D0 / +0x250) after the first (+0x38 when +0x31 is 2) and the first draw buffer (+0x60 / +0xE0)
//     after both when +0x30 is 2. The Z buffers (+0x70 / +0xF0 / +0x1E0 / +0x260) come next and gp - 0x7144 = the
//     end of video memory used (in words). With +0x24 bit 2 the environment is written back from the cache
//     (0x321B90), after (bit 0x200) setting up the second field's display: +0x330..+0x34F keep the DISPFB / DISPLAY
//     of both circuits, which then start one line down (DBY 1) one line shorter (DH - 1), PMODE gets both circuits
//     on and alpha 0x80.
//  5. The upload queue (0x2464B8(the word at 0x6B3F2C, 1 MB - it)), gp - 0x7BD4 = 1, gp - 0x7B2C = gp - 0x7BB4 = 0,
//     the VIF1 channel (0x297330(1)) gets the program at 0x689190 (0x297618), path wait, D_STAT = 2; the draw
//     environments' TEST registers (+0xD0 / +0x240) get the alpha test bits 0x140B, XYOFFSET_2 (+0x1F0) = XYOFFSET_1
//     (+0x80), the second field's display +0x350..+0x3BF copied from +0x0..+0x4F / +0x330..+0x34F, written back
//     from the cache;
//     gp - 0x7B4C = 1, 0x295A88(0x7350C0, 0) (puts the environment), path wait, D_STAT = 4, +0x3C0..+0x3CC = 0.
//  6. The DMA buffers (0x22FFD0; 0 = 0x2465B8 and return 0), then the cached draw state: gp - 0x7B40 / gp - 0x7B48
//     the XYOFFSET x / y (+0x80 bits 4 / 36, 12 bits, the bit 35 cleared), gp - 0x7BA8 / 7BB0 / 7BA0 / 7B98 =
//     FRAME_1 / ZBUF_1 / TEST_1 (+0x60 / +0x70 / +0xD0) / that XYOFFSET, gp - 0x6EF0 = 1, 0x2381E0; the byte gp - 0x6F3F = 0 without mode +0xC
//     bit 4, else the byte 0x6B4131 = 1 (the same byte in the game); interlaced field modes build the copy packets
//     (0x238C68(0x7350C0)); 0x6B3F20 = 1. Returns 0x22FFD0's result.
// The registers the faked cache write-backs see (a2-t3) are set as the game leaves them.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00239628 {
PS2X_DECOMP(0x239628, StartVideo239628, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame frame(ctx, 0xA0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10};
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[kSave[i]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[kSave[i]], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto ldi = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    // ldl / ldr + sdl / sdr: an 8-byte copy that need not be aligned
    auto copy8 = [&](uint32_t dst, uint32_t src) {
        uint8_t b[8];
        for (uint32_t i = 0; i < 8; ++i)
            b[i] = g.ld8(src + i);
        for (uint32_t i = 0; i < 8; ++i)
            g.st8(dst + i, b[i]);
    };
    auto ld8bytes = [&](uint32_t src) {
        uint64_t v = 0;
        for (uint32_t i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(g.ld8(src + i)) << (8 * i);
        return v;
    };
    auto argRegs = [&](uint64_t a2, uint64_t a3, uint64_t t0, uint64_t t1, uint64_t t2, uint64_t t3) {
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        setReg64(ctx, 9, t1);
        setReg64(ctx, 10, t2);
        setReg64(ctx, 11, t3);
    };
    const uint32_t flushCache = 0x321B90u, pathWait = 0x294DC0u;
    const uint32_t dStat = 0x1000E010u;
    const uint32_t packet = 0x703BC0u, mode = 0x703C90u, env = 0x7350C0u;

    // 1. the GS register packet
    g.st64(packet + 8u, (g.ld64(packet + 8u) & 0xFFFF000000000000ull) | 0xEEEEEEEEEEEEull); // 12 x A+D
    g.st64(packet, (g.ld64(packet) & ~0x7FFFull) | 0x8001u);                                   // NLOOP 1, EOP
    g.st16(packet + 2u, 0);
    g.st64(packet, (g.ld64(packet) & 0xFFFFFFFFull) | 0xC000000000000000ull);                  // NREG 12
    static const struct { uint32_t at; uint64_t v; } kRegs[] = {
        {0x18, 0x42}, {0x20, 0x100000}, {0x28, 0x4C}, {0x38, 0x1A}, {0x40, 0x3FF000003FF0000ull}, {0x48, 0x40},
        {0x50, 0x30000}, {0x58, 0x47}, {0x68, 0x18}, {0x70, 0x10A000100ull}, {0x78, 0x4E}, {0x80, 6}, {0xB8, 1},
        {0xC0, 0x3FFF3FFF}, {0xC8, 5}, {0x10, 0}, {0x30, 1}, {0x60, 0}, {0x88, 0}, {0x90, 0}, {0x98, 1}, {0xA0, 0},
        {0xA8, 5}, {0xB0, 0}};
    for (const auto &r : kRegs)
        g.st64(packet + r.at, r.v);
    argRegs(packet, 0x42, 0x100000, 0x4C, 0x1A, 0x700000);
    call(rdram, ctx, runtime, flushCache, {packet, packet + 0x14Fu});
    call(rdram, ctx, runtime, 0x24F928u, {});
    call(rdram, ctx, runtime, 0x294D28u, {0});

    // 2. the video mode
    const int32_t modeIndex = ldi(0x6B3F18u);
    if (modeIndex != -1)
    {
        const uint32_t entry = 0x5C0478u + static_cast<uint32_t>(modeIndex) * 0x18u;
        for (uint32_t o = 0; o < 0x18u; o += 8u)
            copy8(mode + o, entry + o);
        for (uint32_t o = 0; o < 0x18u; o += 8u)
            copy8(mode + 0x18u + o, entry + o);
        if (g.ld32(mode + 0x24u) & 0x100u) // field mode
        {
            const int32_t height = ldi(mode + 0x1Cu) >> 1;
            const uint32_t width = g.ld32(gp - 0x7B30u);
            g.st8(mode + 0x31u, 1);
            g.st32(mode + 0x1Cu, static_cast<uint32_t>(height));
            g.st8(mode + 0x30u, 1);
            if (width != 0)
                g.st32(mode + 0x18u, width);
            else
                g.st32(gp - 0x7B30u, g.ld32(mode + 0x18u));
            g.st8(mode + 0x33u, 0);
        }
        else
        {
            g.st8(mode + 0x33u, 1);
            g.st8(mode + 0x31u, 2);
            g.st8(mode + 0x30u, 2);
        }
        g.st8(mode + 0x32u, 0);
    }
    if (call(rdram, ctx, runtime, 0x2392D0u, {}) == 0)
        return finish(0);
    g.st32(gp - 0x7BD8u, mode);
    {
        const uint8_t videoMode = g.ld8(mode + 0x32u);
        uint32_t interlace, field;
        if (videoMode == 0x50u)
        {
            interlace = 0;
            field = 1;
        }
        else
        {
            const uint32_t bits = g.ld32(mode + 0x24u);
            if (bits & 4u)
            {
                interlace = 1;
                field = 1;
            }
            else if (bits & 2u)
            {
                interlace = 1;
                field = 0;
            }
            else
            {
                interlace = (bits & 0x100u) ? 1u : 0u;
                field = 1;
            }
        }
        call(rdram, ctx, runtime, 0x294450u, {0, interlace, g.ld8(mode + 0x32u), field});
    }

    // 3. send the packet down the GIF channel
    call(rdram, ctx, runtime, 0x297680u, {call(rdram, ctx, runtime, 0x297330u, {2}), packet, 0xD});
    while (call(rdram, ctx, runtime, pathWait, {1, 0}) != 0)
    {
    }
    g.st32(dStat, 4);

    // 4. display and draw environments
    auto psmOf = [&](uint32_t depthAt) { return g.ld32(depthAt) == 0x10u ? 0xAu : 0u; };
    auto sh = [&](uint32_t a) { return static_cast<uint32_t>(static_cast<int16_t>(g.ld16(a))); };
    call(rdram, ctx, runtime, 0x294708u, {env, psmOf(mode + 0x20u), sh(mode + 0x18u), sh(mode + 0x1Cu), 0, 0});
    call(rdram, ctx, runtime, 0x294708u, {env + 0x28u, psmOf(mode + 0x20u), sh(mode + 0x18u), sh(mode + 0x1Cu), 0, 0});
    auto zpsm = [&]() { return g.ld32(gp - 0x7B34u) == 0x10u ? 0x3Au : 0x31u; };
    call(rdram, ctx, runtime, 0x294B40u, {env + 0x60u, psmOf(mode + 8u), sh(mode), sh(mode + 4u), 2, zpsm()});
    call(rdram, ctx, runtime, 0x2958A8u, {env + 0xE0u, psmOf(mode + 8u), sh(mode), sh(mode + 4u), 2, zpsm()});
    call(rdram, ctx, runtime, 0x294B40u, {env + 0x1D0u, psmOf(mode + 8u), sh(mode), sh(mode + 4u), 2, zpsm()});
    call(rdram, ctx, runtime, 0x2958A8u, {env + 0x250u, psmOf(mode + 8u), sh(mode), sh(mode + 4u), 2, zpsm()});
    // the A+D GIF tags (NLOOP 16, EOP, one A+D register)
    for (uint32_t at : {0x50u, 0x1C0u})
    {
        g.st64(env + at, 0);
        g.st64(env + at + 8u, 0);
    }
    {
        const uint64_t tag50 = ((((g.ld64(env + 0x50u) & ~0x7FFFull) | 0x10u) | 0x8000u) & 0x0FFFFFFFFFFFFFFFull) |
                               0x1000000000000000ull;
        const uint64_t tag1C0 = ((((g.ld64(env + 0x1C0u) & ~0x7FFFull) | 0x10u) | 0x8000u) & 0x0FFFFFFFFFFFFFFFull) |
                                0x1000000000000000ull;
        const uint64_t regs58 = (g.ld64(env + 0x58u) & ~0xFull) | 0xEu, regs1C8 = (g.ld64(env + 0x1C8u) & ~0xFull) | 0xEu;
        g.st64(env + 0x1C8u, regs1C8);
        g.st64(env + 0x50u, tag50);
        g.st64(env + 0x58u, regs58);
        g.st64(env + 0x1C0u, tag1C0);
    }
    // frame buffer pages: (width rounded to 64) * (height rounded to 32, or 64 for 16 bits), halved for 16 bits
    auto pages = [&](uint32_t widthAt, uint32_t heightAt, uint32_t depth) {
        const uint32_t w = (g.ld32(widthAt) + 0x3Fu) & ~0x3Fu;
        const uint32_t h = depth == 0x10u ? (g.ld32(heightAt) + 0x3Fu) & ~0x3Fu : (g.ld32(heightAt) + 0x1Fu) & ~0x1Fu;
        const uint32_t words = w * h;
        return (depth == 0x10u ? words >> 1 : words) >> 11;
    };
    auto setFbp = [&](uint32_t at, uint32_t fbp) { g.st64(at, (g.ld64(at) & ~0x1FFull) | (fbp & 0x1FFu)); };
    uint32_t next; // the next free page (t2 in the game)
    if (g.ld8(mode + 0x33u) != 0)
    {
        // one display buffer; the draw buffers on it
        const uint32_t p = pages(mode, mode + 4u, g.ld32(mode + 8u));
        const uint64_t e0 = g.ld64(env + 0x38u), e1 = g.ld64(env + 0x60u), e2 = g.ld64(env + 0xE0u);
        g.st64(env + 0xE0u, (e2 & ~0x1FFull) | (p & 0x1FFu));
        g.st64(env + 0x38u, (e0 & ~0x1FFull) | (p & 0x1FFu));
        g.st64(env + 0x60u, (e1 & ~0x1FFull) | (p & 0x1FFu));
        next = p << 1;
    }
    else
    {
        next = pages(mode + 0x18u, mode + 0x1Cu, g.ld32(mode + 0x20u));
        if (g.ld8(mode + 0x31u) == 2u)
        {
            setFbp(env + 0x38u, next);
            next <<= 1;
        }
        {
            const uint64_t a = g.ld64(env + 0x1D0u), b = g.ld64(env + 0x250u);
            g.st64(env + 0x250u, (b & ~0x1FFull) | (next & 0x1FFu));
            g.st64(env + 0x1D0u, (a & ~0x1FFull) | (next & 0x1FFu));
        }
        const uint32_t p = pages(mode, mode + 4u, g.ld32(mode + 8u));
        if (g.ld8(mode + 0x30u) == 2u)
            next += p;
        {
            const uint64_t a = g.ld64(env + 0x60u), b = g.ld64(env + 0xE0u);
            g.st64(env + 0xE0u, (b & ~0x1FFull) | (next & 0x1FFu));
            g.st64(env + 0x60u, (a & ~0x1FFull) | (next & 0x1FFu));
        }
        next += p;
    }
    // the Z buffers
    const uint64_t z70 = (g.ld64(env + 0x70u) & ~0x1FFull) | (next & 0x1FFu);
    const uint64_t zF0 = (g.ld64(env + 0xF0u) & ~0x1FFull) | (next & 0x1FFu);
    const uint64_t z1E0 = (g.ld64(env + 0x1E0u) & ~0x1FFull) | (next & 0x1FFu);
    const uint64_t z260 = (g.ld64(env + 0x260u) & ~0x1FFull) | (next & 0x1FFu);
    const uint32_t zWidth = (g.ld32(mode) + 0x3Fu) & ~0x3Fu;
    const uint32_t zDepth = g.ld32(gp - 0x7B34u);
    g.st64(env + 0x260u, z260);
    g.st64(env + 0x70u, z70);
    g.st64(env + 0xF0u, zF0);
    g.st64(env + 0x1E0u, z1E0);
    const uint32_t zHeight = zDepth == 0x10u ? (g.ld32(mode + 4u) + 0x3Fu) & ~0x3Fu : (g.ld32(mode + 4u) + 0x1Fu) & ~0x1Fu;
    uint32_t zPages = zWidth * zHeight;
    if (g.ld32(gp - 0x7B34u) == 0x10u)
        zPages >>= 1;
    zPages >>= 11;
    const uint32_t flags = g.ld32(mode + 0x24u);
    g.st32(gp - 0x7144u, (next + zPages) << 11);
    // what the game has in a2-t3 here (seen by the faked cache write-back / upload queue allocation)
    uint64_t r_a2 = next & 0x1FFu, r_a3 = z1E0, r_t0 = z70, r_t1 = zPages, r_t2 = next, r_t3 = zWidth;
    if (flags & 2u)
    {
        if (flags & 0x200u)
        {
            // the second display: DISPFB / DISPLAY copies with DBY (the frame Y offset) 1 and DH (display height) - 1, PMODE both circuits
            const uint64_t kKeepDx = 0xFFC007FFFFFFFFFFull, kKeepDh = 0xFF800FFFFFFFFFFFull, kDbw1 = 0x80000000000ull;
            copy8(env + 0x338u, env + 0x18u);
            copy8(env + 0x330u, env + 0x10u);
            copy8(env + 0x348u, env + 0x40u);
            copy8(env + 0x340u, env + 0x38u);
            g.st8(env + 0x29u, 0x80u);
            const uint64_t display1 = g.ld64(env + 0x18u), display2 = g.ld64(env + 0x40u);
            g.st8(env + 1u, 0x80u);
            const uint64_t dispfb1 = g.ld64(env + 0x10u), pmode2 = g.ld64(env + 0x28u);
            const uint64_t dh1 = ((((display1 >> 44) & 0x7FFu) - 1u) & 0x7FFu) << 44;
            const uint64_t dh2 = ((((display2 >> 44) & 0x7FFu) - 1u) & 0x7FFu) << 44;
            const uint64_t pmode1 = g.ld64(env) | 1u | 2u;
            const uint64_t dispfb2 = g.ld64(env + 0x38u);
            g.st64(env + 0x28u, pmode2 | 1u | 2u);
            g.st64(env + 0x10u, (dispfb1 & kKeepDx) | kDbw1);
            g.st64(env + 0x18u, (display1 & kKeepDh) | dh1);
            g.st64(env, pmode1);
            g.st64(env + 0x38u, (dispfb2 & kKeepDx) | kDbw1);
            g.st64(env + 0x40u, (display2 & kKeepDh) | dh2);
            r_a2 = (dispfb1 & kKeepDx) | kDbw1;
            r_a3 = (dispfb2 & kKeepDx) | kDbw1;
            r_t0 = pmode1;
            r_t1 = (display1 & kKeepDh) | dh1;
            r_t2 = (display2 & kKeepDh) | dh2;
            r_t3 = kKeepDx;
        }
        argRegs(r_a2, r_a3, r_t0, r_t1, r_t2, r_t3);
        call(rdram, ctx, runtime, flushCache, {env, env + 0x44Fu});
    }
    else
        argRegs(r_a2, r_a3, r_t0, r_t1, r_t2, r_t3);

    // 5. upload queue, VIF1 program, the second draw environment
    {
        const uint32_t start = g.ld32(0x6B3F2Cu);
        call(rdram, ctx, runtime, 0x2464B8u, {start, 0x100000u - start});
    }
    g.st32(gp - 0x7BD4u, 1);
    g.st32(gp - 0x7B2Cu, 0);
    g.st32(gp - 0x7BB4u, 0);
    call(rdram, ctx, runtime, 0x297618u, {call(rdram, ctx, runtime, 0x297330u, {1}), 0x689190u});
    while (call(rdram, ctx, runtime, pathWait, {1, 0}) != 0)
    {
    }
    g.st32(dStat, 2);
    {
        const uint64_t a = g.ld64(env + 0xD0u) | 0x140Bu, b = g.ld64(env + 0x240u), c = g.ld64(env + 0x80u);
        g.st64(env + 0xD0u, a);
        g.st64(env + 0x1F0u, c);
        g.st64(env + 0x240u, b | 0x140Bu);
    }
    for (uint32_t o = 0; o < 0x20u; o += 8u)
        copy8(env + 0x350u + o, env + o);
    copy8(env + 0x370u, env + 0x20u);
    for (uint32_t o = 0; o < 0x20u; o += 8u)
        copy8(env + 0x378u + o, env + 0x28u + o);
    copy8(env + 0x398u, env + 0x48u);
    for (uint32_t o = 0; o < 0x20u; o += 8u)
        copy8(env + 0x3A0u + o, env + 0x330u + o);
    argRegs(ld8bytes(env + 0x338u), ld8bytes(env + 0x340u), ld8bytes(env + 0x348u), reg64(ctx, 9), reg64(ctx, 10),
            reg64(ctx, 11));
    setReg64(ctx, 3, ld8bytes(env + 0x330u));
    call(rdram, ctx, runtime, flushCache, {env, env + 0x44Fu});
    g.st32(gp - 0x7B4Cu, 1);
    call(rdram, ctx, runtime, 0x295A88u, {env, 0});
    while (call(rdram, ctx, runtime, pathWait, {1, 0}) != 0)
    {
    }
    g.st32(dStat, 4);
    for (uint32_t o = 0x3C0u; o <= 0x3CCu; o += 4u)
        g.st32(env + o, 0);

    // 6. DMA buffers and the cached draw state
    const uint32_t ok = call(rdram, ctx, runtime, 0x22FFD0u, {});
    if (ok == 0)
    {
        call(rdram, ctx, runtime, 0x2465B8u, {});
        return finish(0);
    }
    {
        const uint64_t xyoffset = g.ld64(env + 0x80u) & 0xFFFFFFF7FFFFFFFFull;
        const uint64_t frame1 = g.ld64(env + 0x60u), zbuf1 = g.ld64(env + 0x70u), test1 = g.ld64(env + 0xD0u);
        g.st64(gp - 0x7B40u, static_cast<uint64_t>(static_cast<int64_t>(xyoffset) >> 36) & 0xFFFu);
        g.st64(gp - 0x7B48u, static_cast<uint64_t>(static_cast<int64_t>(xyoffset) >> 4) & 0xFFFu);
        g.st64(gp - 0x7BA8u, frame1);
        g.st64(gp - 0x7BB0u, zbuf1);
        g.st64(gp - 0x7BA0u, test1);
        g.st64(gp - 0x7B98u, xyoffset);
        g.st32(gp - 0x6EF0u, 1);
        argRegs(zbuf1, frame1, reg64(ctx, 8), reg64(ctx, 9), reg64(ctx, 10), reg64(ctx, 11));
        setReg64(ctx, 4, xyoffset);
        setReg64(ctx, 5, test1);
        call(rdram, ctx, runtime, 0x2381E0u, {});
    }
    if ((g.ld32(mode + 0xCu) & 4u) == 0)
        g.st8(gp - 0x6F3Fu, 0);
    else
        g.st8(0x6B4131u, 1);
    if (g.ld32(mode + 0x24u) & 0x100u)
        call(rdram, ctx, runtime, 0x238C68u, {env});
    g.st32(0x6B3F20u, 1);
    return finish(ok);
}
} // namespace fn_00239628

// ===== 0x23A358 DeviceSystem23A358 (was 0023a358_DeviceSystem23A358.cpp) =====
// 0x23A358 DeviceSystem23A358(request, out, inOut, number): the PS2 device's system entry point, one handler per
// request (jump table at 0x6AB0C0). Returns the handler's answer; requests 13-16, 20, 21 and 23 up give 0, and 22
// writes 6 as a halfword to out and gives 1.
//   0 0x238718 (start: fade tables)   1 0x238A88 (stop)            2 0x239628 (register)        3 0x238A90
//   4 0x238668(out, inOut)            5 0x2384D0(out)              6 0x2384E0(out, number)      7 0x238390(number)
//   8 0x238598                        9 0x238C38                   10 0x238580(out)            11 0x238C40(out, number)
//   12 0x238C10(out)                  17 0x238AE0 (start device)   18 0x238BD0 (stop modules)  19 0x238C00(out)
// The handlers without arguments see the jump table's entry in a0 (the game jumps through a0).
#include "ps2x_decomp.h"
namespace fn_0023a358 {
PS2X_DECOMP(0x23A358, DeviceSystem23A358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t request = reg64(ctx, 4), out = reg64(ctx, 5), inOut = reg64(ctx, 6), number = reg64(ctx, 7);
    // handler(a0, a1) with a0 / a1 as the game sets them (the rest of a0-a3 stay as they came)
    auto handler = [&](uint32_t fn, uint64_t a0, uint64_t a1)
    {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    uint64_t result = 0;
    const uint64_t entry = request < 0x17u ? sext(g.ld32(0x6AB0C0u + 4u * static_cast<uint32_t>(request))) : 0;
    if (request < 0x17u)
        switch (static_cast<uint32_t>(request))
        {
        case 0: result = handler(0x238718u, entry, out); break;
        case 1: result = handler(0x238A88u, entry, out); break;
        case 2: result = handler(0x239628u, entry, out); break;
        case 3: result = handler(0x238A90u, entry, out); break;
        case 4: result = handler(0x238668u, out, inOut); break;
        case 5: result = handler(0x2384D0u, out, out); break;
        case 6: result = handler(0x2384E0u, out, number); break;
        case 7: result = handler(0x238390u, number, out); break;
        case 8: result = handler(0x238598u, entry, out); break;
        case 9: result = handler(0x238C38u, entry, out); break;
        case 10: result = handler(0x238580u, out, out); break;
        case 11: result = handler(0x238C40u, out, number); break;
        case 12: result = handler(0x238C10u, out, out); break;
        case 17: result = handler(0x238AE0u, entry, out); break;
        case 18: result = handler(0x238BD0u, entry, out); break;
        case 19: result = handler(0x238C00u, out, out); break;
        case 22:
            g.st16(static_cast<uint32_t>(out), 6);
            result = 1;
            break;
        default: break; // 13-16, 20, 21
        }
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023a358

// ===== 0x23A4B8 Address5C0E58 (was 0023a4b8_Address5C0E58.cpp) =====
// 0x23A4B8 Address5C0E58(): returns 0x5C0E58 (the address of a game table).
#include "ps2x_decomp.h"
namespace fn_0023a4b8 {
PS2X_DECOMP(0x23A4B8, Address5C0E58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x5C0E58u);
}
} // namespace fn_0023a4b8

// ===== 0x23A4C8 InitOnce22FD98 (was 0023a4c8_InitOnce22FD98.cpp) =====
// 0x23A4C8 InitOnce22FD98(): the first time (flag at gp - 0x7BB4 clear) runs 0x22FD98(), sets the flag and returns 1;
// afterwards returns 0.
#include "ps2x_decomp.h"
namespace fn_0023a4c8 {
PS2X_DECOMP(0x23A4C8, InitOnce22FD98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t flag = reg(ctx, 28) - 0x7BB4u;
    if (g.ld32(flag) != 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x22FD98u);
    setReg(ctx, 3, 1);
    g.st32(flag, 1);
    return ret(ctx, 1);
}
} // namespace fn_0023a4c8

// ===== 0x23A508 RestartDrawing23A508 (was 0023a508_RestartDrawing23A508.cpp) =====
// 0x23A508 RestartDrawing23A508(): with the drawing started (gp - 0x7BB4), waits for the GS (0x294D28(0), then
// 0x294DC0(1, 0) until it returns 0: the libgraph sync calls), clears DMA channels 1 and 2's interrupt bits
// (D_STAT = 6), empties the queue (0x247440), resets the draw state (0x2381E0) and starts again (0x22FC60). The
// flag becomes whether that start returned 0, and is returned. Without it: 0.
#include "ps2x_decomp.h"
namespace fn_0023a508 {
PS2X_DECOMP(0x23A508, RestartDrawing23A508, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t started = reg(ctx, 28) - 0x7BB4u;
    uint64_t result = 0;
    if (g.ld32(started) != 0)
    {
        call(rdram, ctx, runtime, 0x294D28u, {0u});
        while (call(rdram, ctx, runtime, 0x294DC0u, {1u, 0u}) != 0)
        {
        }
        g.st32(0x1000E010u, 6); // D_STAT
        call(rdram, ctx, runtime, 0x247440u, {});
        call(rdram, ctx, runtime, 0x2381E0u, {});
        call(rdram, ctx, runtime, 0x22FC60u, {});
        result = reg64(ctx, 2) == 0 ? 1 : 0;
        g.st32(started, static_cast<uint32_t>(result));
    }
    setReg64(ctx, 2, result);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023a508

// ===== 0x23A588 LinkDrawBuffers23A588 (was 0023a588_LinkDrawBuffers23A588.cpp) =====
// 0x23A588 LinkDrawBuffers23A588(): attaches this frame's pair of 16-byte buffer records (0x7355C0/0x7355D0 on odd
// frames, gp-0x7B4C bit 0, else 0x7355E0/0x7355F0) to the two rasters at gp-0x7B68 and gp-0x7B64. For each set
// raster (ext at raster + engine raster-plugin offset, gp-0x6F04) the old record loses its back-link, the new one
// gets the raster and becomes ext+0x58, and the record's base (+4 >> 6) goes into the 14-bit fields of ext+8 (bits
// 0-13) and ext+0xC (bits 5-18, plus ext+0x10).
#include "ps2x_decomp.h"
namespace fn_0023a588 {
namespace
{
// One raster: returns the last value the game leaves in v0.
uint32_t linkBuffer(const ps2x_decomp::Guest& g, uint32_t gp, uint32_t slot, uint32_t record)
{
    const uint32_t raster = g.ld32(gp + slot);
    const uint32_t extOffset = g.ld32(gp - 0x6F04u);
    if (raster == 0)
        return extOffset;
    const uint32_t ext = raster + extOffset;
    const uint32_t old = g.ld32(ext + 0x58u);
    if (old != 0)
    {
        g.st32(old, 0);
        g.st32(ext + 0x58u, 0);
    }
    g.st32(record, g.ld32(gp + slot));
    g.st32(ext + 0x58u, record);
    const uint32_t extra = g.ld32(ext + 0x10u);
    const uint32_t base = g.ld32(record + 4u) >> 6;
    const uint32_t word8 = (g.ld32(ext + 8u) & 0xFFFFC000u) | (base & 0x3FFFu);
    const uint32_t field = ((base + extra) & 0x3FFFu) << 5;
    const uint32_t wordC = (g.ld32(ext + 0xCu) & 0xFFF8001Fu) | field;
    g.st32(ext + 8u, word8);
    g.st32(ext + 0xCu, wordC);
    return field;
}
} // namespace

PS2X_DECOMP(0x23A588, LinkDrawBuffers23A588, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const bool odd = (g.ld32(gp - 0x7B4Cu) & 1u) != 0;
    const uint32_t first = odd ? 0x7355C0u : 0x7355E0u, second = odd ? 0x7355D0u : 0x7355F0u;
    linkBuffer(g, gp, static_cast<uint32_t>(-0x7B68), first);
    return ret(ctx, linkBuffer(g, gp, static_cast<uint32_t>(-0x7B64), second));
}
} // namespace fn_0023a588

// ===== 0x23A6B8 DestroyRasterIfAny (was 0023a6b8_DestroyRasterIfAny.cpp) =====
// 0x23A6B8 DestroyRasterIfAny(raster): 0x228388 RwRasterDestroy(raster) unless raster (the whole register) is NULL.
// Returns what that returns; with NULL, v0 is left as it was.
#include "ps2x_decomp.h"
namespace fn_0023a6b8 {
PS2X_DECOMP(0x23A6B8, DestroyRasterIfAny, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    if (reg64(ctx, 4) == 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x228388u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023a6b8

// ===== 0x23A6D8 CloseImageRasters (was 0023a6d8_CloseImageRasters.cpp) =====
// 0x23A6D8 CloseImageRasters(): if the module is open (0x6B3F20 set), destroys the rasters at gp-0x7B64 and
// gp-0x7B68 (0x23A6B8 DestroyRasterIfAny), each only if set, clearing its word after. Returns the 0x6B3F20 word.
#include "ps2x_decomp.h"
namespace fn_0023a6d8 {
PS2X_DECOMP(0x23A6D8, CloseImageRasters, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t open = g.ld32(0x6B3F20u);
    if (open != 0)
    {
        for (const uint32_t offset : {0x7B64u, 0x7B68u})
        {
            const uint32_t raster = g.ld32(reg(ctx, 28) - offset);
            setReg(ctx, 4, raster);
            if (raster == 0)
                continue;
            call(rdram, ctx, runtime, 0x23A6B8u);
            g.st32(reg(ctx, 28) - offset, 0);
        }
    }
    ret(ctx, open);
}
} // namespace fn_0023a6d8

// ===== 0x23A738 CreateWorkRaster23A738 (was 0023a738_CreateWorkRaster23A738.cpp) =====
// 0x23A738 CreateWorkRaster23A738(): makes the raster described at 0x703C90 (parent, width, height, flags | 2 from
// +0 / +4 / +8 / +0x14; RwRasterCreate 0x2286C0, not checked), marks its type byte (+0x20) 0x85, rounds width and
// height (+0xC / +0x10) up to powers of two (0x230310 gives the top bit) and fills the GS words of its extension
// (offset at 0x6B416C): +8 gets the frame-buffer base / width fields from the 64-bit word at gp-0x7BA8 (bits 16-21
// and 24-29) and log2 width / height in bits 26-29 / 30-31, +0xC log2 height >> 2, +0x17 = 1, +0x16 = 0. Gives the
// raster.
#include "ps2x_decomp.h"
namespace fn_0023a738 {
PS2X_DECOMP(0x23A738, CreateWorkRaster23A738, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    const uint32_t desc = 0x703C90u, gp = reg(ctx, 28);
    const uint32_t raster = call(rdram, ctx, runtime, 0x2286C0u,
                                 {g.ld32(desc), g.ld32(desc + 4u), g.ld32(desc + 8u), g.ld32(desc + 0x14u) | 2u});
    g.st8(raster + 0x20u, 0x85u);
    setReg(ctx, 2, 0x85u);
    for (const uint32_t field : {0xCu, 0x10u}) // a size that is not a power of two goes up to the next one
    {
        const uint32_t top = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + field)});
        const uint32_t size = g.ld32(raster + field), below = size & ((1u << (top & 31u)) - 1u);
        if (below != 0)
            g.st32(raster + field, (size - below) << 1);
    }
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    g.st32(ext + 8u, 0);
    const uint32_t base = static_cast<uint32_t>((static_cast<int64_t>(g.ld64(gp - 0x7BA8u)) >> 16) & 0x3F) << 14;
    g.st32(ext + 8u, base);
    const uint32_t width = static_cast<uint32_t>((static_cast<int64_t>(g.ld64(gp - 0x7BA8u)) >> 24) & 0x3F) << 20;
    g.st32(ext + 8u, base | width);
    const uint32_t logWidth = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + 0xCu)});
    const uint32_t word8 = g.ld32(ext + 8u);
    g.st32(ext + 0xCu, 0);
    g.st32(ext + 8u, word8 | ((logWidth & 0xFu) << 26));
    const uint32_t logHeight = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + 0x10u)});
    g.st32(ext + 8u, g.ld32(ext + 8u) | (logHeight << 30));
    const uint32_t logHeight2 = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + 0x10u)});
    const uint32_t wordC = g.ld32(ext + 0xCu);
    g.st8(ext + 0x17u, 1);
    g.st8(ext + 0x16u, 0);
    g.st32(ext + 0xCu, wordC | ((logHeight2 & 0xFu) >> 2));
    return ret(ctx, raster);
}
} // namespace fn_0023a738

// ===== 0x23A890 CreateWorkRaster23A890 (was 0023a890_CreateWorkRaster23A890.cpp) =====
// 0x23A890 CreateWorkRaster23A890(): the second work raster, made like 0x23A738's but from the description at
// 0x703CA8 (parent, width, height, flags | 2 from +0 / +4 / +8 / +0x14; RwRasterCreate 0x2286C0, not checked) with
// gp-0x7BCC set to 1 around the create. Type byte (+0x20) 0x85, width and height (+0xC / +0x10) rounded up to
// powers of two (0x230310 gives the top bit), and the GS words of its extension (offset at 0x6B416C): +8 gets the
// base / width fields from the 64-bit word at 0x7350D0 (bits 9-14 and 15-19) and log2 width / height in bits 26-29
// / 30-31, +0xC log2 height >> 2, +0x17 = 1, +0x16 = 0. Gives the raster.
#include "ps2x_decomp.h"
namespace fn_0023a890 {
PS2X_DECOMP(0x23A890, CreateWorkRaster23A890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    const uint32_t desc = 0x703CA8u, gp = reg(ctx, 28);
    g.st8(gp - 0x7BCCu, 1);
    const uint32_t raster = call(rdram, ctx, runtime, 0x2286C0u,
                                 {g.ld32(desc), g.ld32(desc + 4u), g.ld32(desc + 8u), g.ld32(desc + 0x14u) | 2u});
    g.st8(gp - 0x7BCCu, 0);
    g.st8(raster + 0x20u, 0x85u);
    setReg(ctx, 2, 0x85u);
    for (const uint32_t field : {0xCu, 0x10u}) // a size that is not a power of two goes up to the next one
    {
        const uint32_t top = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + field)});
        const uint32_t size = g.ld32(raster + field), below = size & ((1u << (top & 31u)) - 1u);
        if (below != 0)
            g.st32(raster + field, (size - below) << 1);
    }
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    g.st32(ext + 8u, 0);
    const uint32_t base = static_cast<uint32_t>((static_cast<int64_t>(g.ld64(0x7350D0u)) >> 9) & 0x3F) << 14;
    g.st32(ext + 8u, base);
    const uint32_t width = static_cast<uint32_t>((static_cast<int64_t>(g.ld64(0x7350D0u)) >> 15) & 0x1F) << 20;
    g.st32(ext + 8u, base | width);
    const uint32_t logWidth = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + 0xCu)});
    const uint32_t word8 = g.ld32(ext + 8u);
    g.st32(ext + 0xCu, 0);
    g.st32(ext + 8u, word8 | ((logWidth & 0xFu) << 26));
    const uint32_t logHeight = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + 0x10u)});
    g.st32(ext + 8u, g.ld32(ext + 8u) | (logHeight << 30));
    const uint32_t logHeight2 = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + 0x10u)});
    const uint32_t wordC = g.ld32(ext + 0xCu);
    g.st8(ext + 0x17u, 1);
    g.st8(ext + 0x16u, 0);
    g.st32(ext + 0xCu, wordC | ((logHeight2 & 0xFu) >> 2));
    return ret(ctx, raster);
}
} // namespace fn_0023a890

// ===== 0x23A9F8 ResetGsPacketHeads23A9F8 (was 0023a9f8_ResetGsPacketHeads23A9F8.cpp) =====
// 0x23A9F8 ResetGsPacketHeads(): only when 0x6B3F20 is set (else returns 0). Takes the low 9 bits of four GS
// register shadows (0x735120, 0x735290, 0x7350D0, 0x7350F8), stores each << 11 into the second word of the
// packet heads 0x7355D0, 0x7355F0, 0x7355C0, 0x7355E0 and clears their first words; then gp-0x7B64 =
// 0x23A738(), gp-0x7B68 = 0x23A890(), runs 0x23A588 and returns 1.
#include "ps2x_decomp.h"
namespace fn_0023a9f8 {
PS2X_DECOMP(0x23A9F8, ResetGsPacketHeads23A9F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    if (g.ld32(0x6B3F20u) == 0)
        return ret(ctx, 0);
    const uint32_t a = (static_cast<uint32_t>(g.ld64(0x735120u)) & 0x1FFu) << 11;
    const uint32_t b = (static_cast<uint32_t>(g.ld64(0x735290u)) & 0x1FFu) << 11;
    const uint32_t c = (static_cast<uint32_t>(g.ld64(0x7350D0u)) & 0x1FFu) << 11;
    const uint32_t d = (static_cast<uint32_t>(g.ld64(0x7350F8u)) & 0x1FFu) << 11;
    g.st32(0x7355D4u, a);
    g.st32(0x7355F4u, b);
    g.st32(0x7355C4u, c);
    g.st32(0x7355E4u, d);
    g.st32(0x7355D0u, 0);
    g.st32(0x7355F0u, 0);
    g.st32(0x7355C0u, 0);
    g.st32(0x7355E0u, 0);
    // the scratch registers hold what the game left in them, in case a callee looks
    setReg(ctx, 3, c);
    setReg(ctx, 12, 0x730000u);
    setReg(ctx, 13, 0x730000u);
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7B64u, call(rdram, ctx, runtime, 0x23A738u,
                              {b, a, d, 0x7355F0u, 0x7355C0u, 0x7355E0u, 0x730000u, 0x730000u}));
    g.st32(gp - 0x7B68u, call(rdram, ctx, runtime, 0x23A890u));
    call(rdram, ctx, runtime, 0x23A588u);
    return ret(ctx, 1);
}
} // namespace fn_0023a9f8

// ===== 0x23AAD0 GetWordGp7B68 (was 0023aad0_GetWordGp7B68.cpp) =====
// 0x23AAD0 GetWordGp7B68(): returns the word at gp-0x7B68.
#include "ps2x_decomp.h"
namespace fn_0023aad0 {
PS2X_DECOMP(0x23AAD0, GetWordGp7B68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(reg(ctx, 28) - 0x7B68u));
}
} // namespace fn_0023aad0

// ===== 0x23AAE0 BuildMipmapPacket23AAE0 (was 0023aae0_BuildMipmapPacket23AAE0.cpp) =====
// 0x23AAE0 BuildMipmapPacket23AAE0(raster) (GS packet that makes a raster's mip levels on the GS itself: each level
// is drawn from the one above at half size). The record is raster + *(0x6B416C): +8 TEX0 low word (TBP0 in the low
// 14 bits), +0xC TEX0 high word, +0x16 level count << 2, +0x18 .. +0x24 the MIPTBP1 / MIPTBP2 words. With no levels
// nothing is written (v0 keeps the offset).
// The packet room asked for (0x22EF58(0x80000000, n)) is levels * 9 + 9 + s, s adding 4 * (w / 64 - 1) per level
// while the width (halved each level) is over 64. Then at *(0x6B412C): a GIF tag (A+D, NLOOP levels * 9 + s + 8,
// EOP, PRIM / tag bits 0x845A << 45), register 0x14 = 0x60, TEST_1 = 0x30000, ZBUF_1 *(gp - 0x7BB0) with ZMSK,
// PRMODE 5 and XYOFFSET_1 0. For each level i:
//   - TEX0_1: the record's TEX0 (high word with bits 3-4 = 1); for levels 1-5 its TBP0 / TBW (low 20 bits) come from
//     the level's MIPTBP field (+0x18 / +0x1C / +0x20 / +0x24 as a 64-bit pair, plus TBP0 in all three 20-bit
//     fields), and a constant is added that moves the PSM field to the level's format.
//   - FRAME_1: TEX0's PSM (bits 20-25) moved to bits 24-29, and FBP / FBW from the next level's address (levels
//     0-5); its low 5 bits (the block inside the page) pick the drawing offset: for 32-bit PSMs (< 2) the block's
//     x / y in an 8 x 4 grid of 8 x 8 blocks, for PSMCT16S (0xA) in a 4 x 8 grid of 16 x 8.
//   - SCISSOR_1 at that offset, half the size; then strips of 64 source pixels: UV, XYZ2, UV, XYZ2 (sprites drawing
//     the level above at half size), TEXFLUSH, and FRAME_1 = 0x10000.
// Last *(gp - 0x7B2C) = 1 and TEST_1 *(gp - 0x7BA0), ZBUF_1 *(gp - 0x7BB0) and PRMODE *(gp - 0x7B80) come back.
// Returns the packet pointer before the last quad.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023aae0 {
PS2X_DECOMP(0x23AAE0, BuildMipmapPacket23AAE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    static const uint32_t kSave[5] = {0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s4
    for (int i = 0; i < 5; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        for (int i = 0; i < 5; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t gp = reg(ctx, 28);
    auto put = [&](uint64_t lo, uint64_t hi) // one A+D quad at the packet pointer, which moves on
    {
        const uint32_t at = g.ld32(0x6B412Cu);
        st<uint64_t>(rdram, at & ~15u, lo);
        st<uint64_t>(rdram, (at & ~15u) + 8u, hi);
        g.st32(0x6B412Cu, at + 0x10u);
    };
    const uint32_t raster = reg(ctx, 4);
    const uint32_t offset = g.ld32(0x6B416Cu);
    const uint32_t record = raster + offset;
    setReg64(ctx, 19, reg64(ctx, 4));
    setReg64(ctx, 16, sext(record));
    auto levels = [&]() { return static_cast<uint32_t>(g.ld8(record + 0x16u)) >> 2; };
    auto lwu = [&](uint32_t o) { return static_cast<uint64_t>(g.ld32(record + o)); };
    if (levels() == 0)
        return finish(sext(offset));

    // the packet size: 4 * (w / 64 - 1) more per level while the width is over 64
    uint32_t width = g.ld32(raster + 0xCu), extra = 0;
    const uint64_t tbp = g.ld32(record + 8u) & 0x3FFFu;
    const uint64_t base = tbp | (tbp << 20) | (tbp << 40); // TBP0 into each 20-bit MIPTBP field
    if (width >= 0x41u)
        for (uint32_t n = levels(); ;)
        {
            --n;
            extra += ((width >> 6) - 1u) * 4u;
            width >>= 1;
            if (n == 0 || width < 0x41u)
                break;
        }
    setReg64(ctx, 17, base);
    setReg64(ctx, 18, extra);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, levels() * 9u + extra + 9u});

    put(static_cast<uint64_t>((levels() * 9u + extra + 8u) | 0x8000u) | (0x845Aull << 45), 0xE);
    put(0x60, 0x14);
    put(0x30000, 0x47); // TEST_1
    put(ld<uint64_t>(rdram, gp - 0x7BB0u) | 0x100000000ull, 0x4E); // ZBUF_1, ZMSK
    put(5, 0x8); // PRMODE
    put(0, 0x18); // XYOFFSET_1

    uint32_t w = g.ld32(raster + 0xCu), h = g.ld32(raster + 0x10u);
    for (uint32_t i = 0; i < levels(); ++i)
    {
        const uint64_t tex0Hi = static_cast<uint64_t>((sext(g.ld32(record + 0xCu)) & 0xFFFFFFFFFFFFFFE7ull) | 8u) << 32;
        uint64_t reg64v = lwu(8) | tex0Hi;
        const uint64_t keep = reg64v & 0xFFFFFFFFFFF00000ull;
        switch (i) // TBP0 / TBW of this level, and the PSM moved on
        {
        case 1: reg64v = (keep | ((lwu(0x18) + base) & 0xFFFFFu)) + 0xFFFFFFFFBC000000ull; break;
        case 2: reg64v = (keep | ((((lwu(0x18) | (lwu(0x1C) << 32)) + base) >> 20) & 0xFFFFFu)) + 0xFFFFFFFF78000000ull; break;
        case 3: reg64v = (keep | ((((lwu(0x1C) << 32) + base) >> 40) & 0xFFFFFu)) + 0xFFFFFFFF34000000ull; break;
        case 4: reg64v = (keep | ((lwu(0x20) + base) & 0xFFFFFu)) + 0xFFFFFFFEF0000000ull; break;
        case 5: reg64v = (keep | ((((lwu(0x20) | (lwu(0x24) << 32)) + base) >> 20) & 0xFFFFFu)) + 0xFFFFFFFEAC000000ull; break;
        default: break;
        }
        put(reg64v, 0x6); // TEX0_1

        uint64_t frame1 = (reg64v & 0x3F00000u) << 4; // the PSM, moved to FRAME_1's
        uint64_t block = 0;
        if (i < 6) // FBP / FBW from the next level's address; its low 5 bits are the block inside the page
        {
            uint64_t next;
            switch (i)
            {
            case 0: next = lwu(0x18) + base; break;
            case 3: next = lwu(0x20) + base; break;
            case 1: next = ((lwu(0x18) | (lwu(0x1C) << 32)) + base) >> 20; break;
            case 4: next = ((lwu(0x20) | (lwu(0x24) << 32)) + base) >> 20; break;
            case 2: next = ((lwu(0x1C) << 32) + base) >> 40; break;
            default: next = ((lwu(0x24) << 32) + base) >> 40; break;
            }
            frame1 |= ((next << 2) & 0x3F000u) | ((next >> 5) & 0x1FFu);
            block = next & 0x1Fu;
        }
        put(frame1, 0x4C); // FRAME_1

        const uint32_t psm = static_cast<uint32_t>(frame1 >> 24) & 0x3Fu;
        const uint32_t b = static_cast<uint32_t>(block);
        uint32_t x = 0, y = 0;
        if (psm < 2) // 8 x 4 blocks of 8 x 8
        {
            const int32_t n = static_cast<int32_t>((b & 1u) | ((b & 2u) << 2) | ((b & 4u) >> 1) | ((b & 8u) << 1) | ((b & 0x10u) >> 2));
            y = static_cast<uint32_t>(n & 0x38);
            x = static_cast<uint32_t>(n - static_cast<int32_t>(y)) << 3;
        }
        else if (psm == 0xAu) // 4 x 8 blocks of 16 x 8
        {
            const int32_t n = static_cast<int32_t>(((b & 1u) << 2) | ((b & 2u) >> 1) | ((b & 4u) << 2) | (b & 8u) | ((b & 0x10u) >> 3));
            const int32_t row = (n >= 0 ? n : n + 3) >> 2;
            y = static_cast<uint32_t>(row) << 3;
            x = static_cast<uint32_t>(n - (row << 2)) << 4;
        }
        const uint32_t halfW = w >> 1, halfH = h >> 1;
        const uint32_t bottom = y + halfH;
        put(static_cast<uint64_t>(x) | (static_cast<uint64_t>(x + halfW - 1u) << 16) | (static_cast<uint64_t>(y) << 32) |
                (static_cast<uint64_t>(bottom - 1u) << 48),
            0x40); // SCISSOR_1
        setReg64(ctx, 18, i + 1u);
        setReg64(ctx, 19, halfH);
        if (w != 0) // sprites in strips of 64 source pixels
        {
            const uint32_t srcBottom = (h + 1u) << 20, dstBottom = bottom << 20, top = y << 20;
            uint32_t u = (w < 0x41u ? w : 0x40u) + 1u, v = 0x10;
            setReg64(ctx, 20, 0x100000);
            for (uint32_t done = 0; done < w; done += 0x40u, u += 0x40u, v += 0x400u)
            {
                put(v | 0x100000u, 0x3); // UV
                const uint32_t left = x + (done >> 1);
                put((left << 4) | top, 0x5); // XYZ2
                put((u << 4) | srcBottom, 0x3);
                const uint32_t right = halfW < 0x40u ? left + halfW : left + 0x20u;
                put((right << 4) | dstBottom, 0x5);
            }
        }
        put(0, 0x3F); // TEXFLUSH
        put(0x10000, 0x4C);
        w = halfW;
        h = halfH;
    }
    st<uint32_t>(rdram, gp - 0x7B2Cu, 1);
    put(ld<uint64_t>(rdram, gp - 0x7BA0u), 0x47); // TEST_1
    put(ld<uint64_t>(rdram, gp - 0x7BB0u), 0x4E); // ZBUF_1
    const uint32_t last = g.ld32(0x6B412Cu);
    put(ld<uint64_t>(rdram, gp - 0x7B80u), 0x8); // PRMODE
    finish(sext(last));
}
} // namespace fn_0023aae0

// ===== 0x23B248 MatrixMultiplyKeepW23B248 (was 0023b248_MatrixMultiplyKeepW23B248.cpp) =====
// 0x23B248 MatrixMultiplyKeepW23B248(out, a, b) (a VU0 matrix product, out = a * b, like 0x24B670 without the flags
// word): a's rows in vf1-vf4, b's in vf5-vf8, out's first row in vf13 (lqc2, the address's low 4 bits dropped). Rows
// 0-2 of out (vf9-vf11, xyz) are b0 * a.x + b1 * a.y + b2 * a.z through ACC; the position row (vf12) adds b3 *
// vf0.w. Row 0 keeps out's own w (vmove.w from vf13); the other w lanes keep what vf10-vf12 held. The four rows go
// back to out (sqc2). Nothing is returned (v0 is left alone).
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>
namespace fn_0023b248 {
PS2X_DECOMP(0x23B248, MatrixMultiplyKeepW23B248, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    auto lq = [&](int r, uint32_t at)
    {
        at &= ~0xFu;
        vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(at + 12u)), static_cast<int>(g.ld32(at + 8u)),
                                               static_cast<int>(g.ld32(at + 4u)), static_cast<int>(g.ld32(at))));
    };
    auto splat = [&](int r, int lane)
    {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    const __m128 xyz = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1));
    auto toAcc = [&](__m128 v) { ctx->vu0_acc = _mm_blendv_ps(ctx->vu0_acc, v, xyz); PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xEu); };
    auto toReg = [&](int r, __m128 v) { vf[r] = _mm_blendv_ps(vf[r], v, xyz); PS2_VU0_SET_MAC(ctx, vf[r], 0xEu); };

    for (int i = 0; i < 4; ++i)
        lq(1 + i, a + 0x10u * i);
    for (int i = 0; i < 4; ++i)
        lq(5 + i, b + 0x10u * i);
    lq(13, out);
    for (int i = 0; i < 4; ++i)
    {
        toAcc(PS2_VMUL(vf[5], splat(1 + i, 0)));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[6], splat(1 + i, 1))));
        if (i < 3)
            toReg(9 + i, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[7], splat(1 + i, 2))));
        else
        {
            toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[7], splat(4, 2))));
            toReg(12, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[8], splat(0, 3))));
        }
        if (i == 1) // vmove.w vf9, vf13 (no flags)
            vf[9] = _mm_blendv_ps(vf[9], vf[13], _mm_castsi128_ps(_mm_set_epi32(-1, 0, 0, 0)));
    }
    for (int i = 0; i < 4; ++i)
    {
        uint32_t w[4];
        std::memcpy(w, &vf[9 + i], 16);
        for (int k = 0; k < 4; ++k)
            g.st32(((out + 0x10u * i) & ~0xFu) + 4u * k, w[k]);
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023b248

// ===== 0x23B2C0 TransformPoint23B2C0 (was 0023b2c0_TransformPoint23B2C0.cpp) =====
// 0x23B2C0 TransformPoint23B2C0(out, in, matrix) (VU0: transforms one 3-float point by the matrix, rows in vf1-vf4
// (lqc2), with its position row). The point goes into vf5 with w 0 (three lwu words through a GPR, qmtc2); the
// result vf5.xyz = row0 * x + row1 * y + row2 * z + row3 * vf0.w goes back out as three words. Returns out.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>
namespace fn_0023b2c0 {
PS2X_DECOMP(0x23B2C0, TransformPoint23B2C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
    auto lq = [&](int r, uint32_t at)
    {
        at &= ~0xFu;
        vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(at + 12u)), static_cast<int>(g.ld32(at + 8u)),
                                               static_cast<int>(g.ld32(at + 4u)), static_cast<int>(g.ld32(at))));
    };
    auto splat = [&](int r, int lane)
    {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    const __m128 xyz = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1));
    auto toAcc = [&](__m128 v) { ctx->vu0_acc = _mm_blendv_ps(ctx->vu0_acc, v, xyz); PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xEu); };
    auto toReg = [&](int r, __m128 v) { vf[r] = _mm_blendv_ps(vf[r], v, xyz); PS2_VU0_SET_MAC(ctx, vf[r], 0xEu); };
    // three words into a GPR pair as the game builds it ({x | y << 32, z}), then into vf
    auto load3 = [&](int r, int gpr, uint32_t at)
    {
        const uint64_t q[2] = {static_cast<uint64_t>(g.ld32(at)) | (static_cast<uint64_t>(g.ld32(at + 4u)) << 32), g.ld32(at + 8u)};
        std::memcpy(&ctx->r[gpr], q, 16);
        std::memcpy(&vf[r], q, 16);
    };
    auto transform = [&](int dst, int src) // ACC / dst.xyz from the matrix rows and src's x, y, z
    {
        toAcc(PS2_VMUL(vf[1], splat(src, 0)));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[2], splat(src, 1))));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[3], splat(src, 2))));
        toReg(dst, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[4], splat(0, 3))));
    };
    auto store3 = [&](int gpr, int r, uint32_t at) // qmfc2, then the three low words out
    {
        uint32_t w[4];
        std::memcpy(&ctx->r[gpr], &vf[r], 16);
        std::memcpy(w, &vf[r], 16);
        g.st32(at, w[0]);
        setReg64(ctx, 2, w[1]);
        g.st32(at + 4u, w[1]);
        const uint64_t hi[2] = {static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32), static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32)};
        std::memcpy(&ctx->r[3], hi, 16);
        g.st32(at + 8u, w[2]);
    };
    const uint32_t out = reg(ctx, 4), in = reg(ctx, 5), matrix = reg(ctx, 6);
    for (int i = 0; i < 4; ++i)
        lq(1 + i, matrix + 0x10u * i);
    load3(5, 3, in);
    setReg64(ctx, 1, g.ld32(in) | (static_cast<uint64_t>(g.ld32(in + 4u)) << 32));
    transform(5, 5);
    store3(1, 5, out);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023b2c0

// ===== 0x23B320 TransformPoints23B320 (was 0023b320_TransformPoints23B320.cpp) =====
// 0x23B320 TransformPoints23B320(out, in, count, matrix) (VU0: transforms count 3-float points at in into out, 12 bytes each,
// by the matrix (rows in vf1-vf4, lqc2), with its position row). Each point goes into vf5 with w 0 (three
// lwu words through a GPR, qmtc2); the result vf6.xyz = row0 * x + row1 * y + row2 * z + row3 * vf0.w keeps
// vf6's own w. The next point is loaded before each result is stored, so one more point is read than written
// (count <= 0 still reads the first). Returns out.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>
namespace fn_0023b320 {
PS2X_DECOMP(0x23B320, TransformPoints23B320, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
    auto lq = [&](int r, uint32_t at)
    {
        at &= ~0xFu;
        vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(at + 12u)), static_cast<int>(g.ld32(at + 8u)),
                                               static_cast<int>(g.ld32(at + 4u)), static_cast<int>(g.ld32(at))));
    };
    auto splat = [&](int r, int lane)
    {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    const __m128 xyz = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1));
    auto toAcc = [&](__m128 v) { ctx->vu0_acc = _mm_blendv_ps(ctx->vu0_acc, v, xyz); PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xEu); };
    auto toReg = [&](int r, __m128 v) { vf[r] = _mm_blendv_ps(vf[r], v, xyz); PS2_VU0_SET_MAC(ctx, vf[r], 0xEu); };
    // three words into a GPR pair as the game builds it ({x | y << 32, z}), then into vf
    auto load3 = [&](int r, int gpr, uint32_t at)
    {
        const uint64_t q[2] = {static_cast<uint64_t>(g.ld32(at)) | (static_cast<uint64_t>(g.ld32(at + 4u)) << 32), g.ld32(at + 8u)};
        std::memcpy(&ctx->r[gpr], q, 16);
        std::memcpy(&vf[r], q, 16);
    };
    auto transform = [&](int dst, int src) // ACC / dst.xyz from the matrix rows and src's x, y, z
    {
        toAcc(PS2_VMUL(vf[1], splat(src, 0)));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[2], splat(src, 1))));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[3], splat(src, 2))));
        toReg(dst, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[4], splat(0, 3))));
    };
    auto store3 = [&](int gpr, int r, uint32_t at) // qmfc2, then the three low words out
    {
        uint32_t w[4];
        std::memcpy(&ctx->r[gpr], &vf[r], 16);
        std::memcpy(w, &vf[r], 16);
        g.st32(at, w[0]);
        setReg64(ctx, 2, w[1]);
        g.st32(at + 4u, w[1]);
        const uint64_t hi[2] = {static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32), static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32)};
        std::memcpy(&ctx->r[3], hi, 16);
        g.st32(at + 8u, w[2]);
    };
    const uint64_t out64 = reg64(ctx, 4);
    uint32_t out = reg(ctx, 4), in = reg(ctx, 5);
    int64_t count = static_cast<int64_t>(reg64(ctx, 6));
    const uint32_t matrix = reg(ctx, 7);
    setReg64(ctx, 8, out64);
    for (int i = 0; i < 4; ++i)
        lq(1 + i, matrix + 0x10u * i);
    load3(5, 12, in);
    setReg64(ctx, 13, g.ld32(in));
    in += 12u;
    setReg(ctx, 5, in);
    while (count > 0)
    {
        transform(6, 5);
        load3(5, 12, in);
        setReg64(ctx, 13, g.ld32(in));
        --count;
        setReg64(ctx, 6, sext(static_cast<uint32_t>(count)));
        in += 12u;
        setReg(ctx, 5, in);
        store3(25, 6, out);
        out += 12u;
        setReg(ctx, 4, out);
    }
    setReg64(ctx, 2, out64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023b320

// ===== 0x23B3B0 TransformVector23B3B0 (was 0023b3b0_TransformVector23B3B0.cpp) =====
// 0x23B3B0 TransformVector23B3B0(out, in, matrix) (VU0: transforms one 3-float vector by the matrix, rows in vf1-vf3
// (lqc2), rotation only). The vector goes into vf4 with w 0 (three lwu words through a GPR, qmtc2); the
// result vf4.xyz = row0 * x + row1 * y + row2 * z goes back out as three words. Returns out.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>
namespace fn_0023b3b0 {
PS2X_DECOMP(0x23B3B0, TransformVector23B3B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
    auto lq = [&](int r, uint32_t at)
    {
        at &= ~0xFu;
        vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(at + 12u)), static_cast<int>(g.ld32(at + 8u)),
                                               static_cast<int>(g.ld32(at + 4u)), static_cast<int>(g.ld32(at))));
    };
    auto splat = [&](int r, int lane)
    {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    const __m128 xyz = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1));
    auto toAcc = [&](__m128 v) { ctx->vu0_acc = _mm_blendv_ps(ctx->vu0_acc, v, xyz); PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xEu); };
    auto toReg = [&](int r, __m128 v) { vf[r] = _mm_blendv_ps(vf[r], v, xyz); PS2_VU0_SET_MAC(ctx, vf[r], 0xEu); };
    // three words into a GPR pair as the game builds it ({x | y << 32, z}), then into vf
    auto load3 = [&](int r, int gpr, uint32_t at)
    {
        const uint64_t q[2] = {static_cast<uint64_t>(g.ld32(at)) | (static_cast<uint64_t>(g.ld32(at + 4u)) << 32), g.ld32(at + 8u)};
        std::memcpy(&ctx->r[gpr], q, 16);
        std::memcpy(&vf[r], q, 16);
    };
    auto transform = [&](int dst, int src) // ACC / dst.xyz from the matrix rows and src's x, y, z
    {
        toAcc(PS2_VMUL(vf[1], splat(src, 0)));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[2], splat(src, 1))));
        toReg(dst, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[3], splat(src, 2))));
    };
    auto store3 = [&](int gpr, int r, uint32_t at) // qmfc2, then the three low words out
    {
        uint32_t w[4];
        std::memcpy(&ctx->r[gpr], &vf[r], 16);
        std::memcpy(w, &vf[r], 16);
        g.st32(at, w[0]);
        setReg64(ctx, 2, w[1]);
        g.st32(at + 4u, w[1]);
        const uint64_t hi[2] = {static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32), static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32)};
        std::memcpy(&ctx->r[3], hi, 16);
        g.st32(at + 8u, w[2]);
    };
    const uint32_t out = reg(ctx, 4), in = reg(ctx, 5), matrix = reg(ctx, 6);
    for (int i = 0; i < 3; ++i)
        lq(1 + i, matrix + 0x10u * i);
    load3(4, 3, in);
    setReg64(ctx, 1, g.ld32(in) | (static_cast<uint64_t>(g.ld32(in + 4u)) << 32));
    transform(4, 4);
    store3(1, 4, out);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023b3b0

// ===== 0x23B408 TransformVectors23B408 (was 0023b408_TransformVectors23B408.cpp) =====
// 0x23B408 TransformVectors23B408(out, in, count, matrix) (VU0: transforms count 3-float vectors at in into out, 12 bytes each,
// by the matrix (rows in vf1-vf3, lqc2), rotation only). Each vector goes into vf5 with w 0 (three
// lwu words through a GPR, qmtc2); the result vf6.xyz = row0 * x + row1 * y + row2 * z keeps
// vf6's own w. The next vector is loaded before each result is stored, so one more vector is read than written
// (count <= 0 still reads the first). Returns out.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>
namespace fn_0023b408 {
PS2X_DECOMP(0x23B408, TransformVectors23B408, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
    auto lq = [&](int r, uint32_t at)
    {
        at &= ~0xFu;
        vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(at + 12u)), static_cast<int>(g.ld32(at + 8u)),
                                               static_cast<int>(g.ld32(at + 4u)), static_cast<int>(g.ld32(at))));
    };
    auto splat = [&](int r, int lane)
    {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    const __m128 xyz = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1));
    auto toAcc = [&](__m128 v) { ctx->vu0_acc = _mm_blendv_ps(ctx->vu0_acc, v, xyz); PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xEu); };
    auto toReg = [&](int r, __m128 v) { vf[r] = _mm_blendv_ps(vf[r], v, xyz); PS2_VU0_SET_MAC(ctx, vf[r], 0xEu); };
    // three words into a GPR pair as the game builds it ({x | y << 32, z}), then into vf
    auto load3 = [&](int r, int gpr, uint32_t at)
    {
        const uint64_t q[2] = {static_cast<uint64_t>(g.ld32(at)) | (static_cast<uint64_t>(g.ld32(at + 4u)) << 32), g.ld32(at + 8u)};
        std::memcpy(&ctx->r[gpr], q, 16);
        std::memcpy(&vf[r], q, 16);
    };
    auto transform = [&](int dst, int src) // ACC / dst.xyz from the matrix rows and src's x, y, z
    {
        toAcc(PS2_VMUL(vf[1], splat(src, 0)));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[2], splat(src, 1))));
        toReg(dst, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[3], splat(src, 2))));
    };
    auto store3 = [&](int gpr, int r, uint32_t at) // qmfc2, then the three low words out
    {
        uint32_t w[4];
        std::memcpy(&ctx->r[gpr], &vf[r], 16);
        std::memcpy(w, &vf[r], 16);
        g.st32(at, w[0]);
        setReg64(ctx, 2, w[1]);
        g.st32(at + 4u, w[1]);
        const uint64_t hi[2] = {static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32), static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32)};
        std::memcpy(&ctx->r[3], hi, 16);
        g.st32(at + 8u, w[2]);
    };
    const uint64_t out64 = reg64(ctx, 4);
    uint32_t out = reg(ctx, 4), in = reg(ctx, 5);
    int64_t count = static_cast<int64_t>(reg64(ctx, 6));
    const uint32_t matrix = reg(ctx, 7);
    setReg64(ctx, 8, out64);
    for (int i = 0; i < 3; ++i)
        lq(1 + i, matrix + 0x10u * i);
    load3(5, 15, in);
    setReg64(ctx, 24, g.ld32(in));
    in += 12u;
    setReg(ctx, 5, in);
    while (count > 0)
    {
        transform(6, 5);
        load3(5, 15, in);
        setReg64(ctx, 24, g.ld32(in));
        --count;
        setReg64(ctx, 6, sext(static_cast<uint32_t>(count)));
        in += 12u;
        setReg(ctx, 5, in);
        store3(25, 6, out);
        out += 12u;
        setReg(ctx, 4, out);
    }
    setReg64(ctx, 2, out64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023b408

// ===== 0x23B490 CreateTwoContextRasters (was 0023b490_CreateTwoContextRasters.cpp) =====
// 0x23B490 CreateTwoContextRasters(): clears 0x6B3F30, then creates two 0x0 rasters of type 0x80 (0x2286C0
// RwRasterCreate(0, 0, 0, 0x80)): the first kept at gp-0x7138, the second at 0x6B3F3C. Returns 1 when both worked
// (clearing gp-0x7130); when only the first did, destroys it (0x228388, the gp-0x7138 one) and clears 0x6B3F38;
// returns 0 then and when the first failed.
#include "ps2x_decomp.h"
namespace fn_0023b490 {
PS2X_DECOMP(0x23B490, CreateTwoContextRasters, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 1, 0x6B0000u);
    g.st32(0x6B3F30u, 0);
    const uint32_t first = call(rdram, ctx, runtime, 0x2286C0u, {0, 0, 0, 0x80});
    g.st32(reg(ctx, 28) - 0x7138u, first);
    if (first == 0)
        return ret(ctx, 0);
    const uint32_t second = call(rdram, ctx, runtime, 0x2286C0u, {0, 0, 0, 0x80});
    setReg(ctx, 1, 0x6B0000u);
    g.st32(0x6B3F3Cu, second);
    if (second != 0)
    {
        g.st32(reg(ctx, 28) - 0x7130u, 0);
        return ret(ctx, 1);
    }
    call(rdram, ctx, runtime, 0x228388u, {g.ld32(reg(ctx, 28) - 0x7138u)});
    setReg(ctx, 1, 0x6B0000u);
    g.st32(0x6B3F38u, 0);
    ret(ctx, 0);
}
} // namespace fn_0023b490

// ===== 0x23B508 DestroyTwoRasters (was 0023b508_DestroyTwoRasters.cpp) =====
// 0x23B508 DestroyTwoRasters(): destroys the rasters kept at 0x6B3F38 and 0x6B3F3C (0x228388 RwRasterDestroy), each
// only if set, clearing its word after. v0 as the last callee leaves it.
#include "ps2x_decomp.h"
namespace fn_0023b508 {
PS2X_DECOMP(0x23B508, DestroyTwoRasters, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    for (const uint32_t slot : {0x6B3F38u, 0x6B3F3Cu})
    {
        const uint32_t raster = g.ld32(slot);
        setReg(ctx, 4, raster);
        if (raster == 0)
            continue;
        call(rdram, ctx, runtime, 0x228388u);
        setReg(ctx, 1, 0x6B0000u);
        g.st32(slot, 0);
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023b508

// ===== 0x23B558 BeginClearContext23B558 (was 0023b558_BeginClearContext23B558.cpp) =====
// 0x23B558 BeginClearContext23B558(mode) (before a camera clear, 0x23BD00: points the GS at the raster to clear).
// The saved FRAME_1 *(0x6B34C8) is first set from *(0x735120) (when *(0x6B3524) bit 0 is set) or *(0x735290).
// Makes room in the packet (0x22EF58(0x80000000, 0x20)) and writes at the packet pointer *(0x6B412C) a GIF tag for 6
// A+D registers; the moved pointer goes to gp - 0x6F44 (the same word in the game), while the next writes still use
// the old one. Each register is a 64-bit value with its number in the high half:
//   - mode 2: FRAME_1 with only the low word of *(0x6B34C8) (no draw mask), ZBUF_1 *(0x6B34C0) with ZMSK set (bit
//     32), TEST_1 *(0x6B34D0) with bits 0 / 14 / 16 cleared and 16-17 set (always pass, no alpha test); then at
//     *(0x6B412C) DTHE 1 when the raster's depth (+0x14) is 16 or 4, else 0.
//   - otherwise: ZBUF_1 with ZMSK cleared, FRAME_1 with all of the high word set (everything masked), TEST_1 with bits
//     0 / 14 / 18 cleared and 16-17 set, DTHE 0.
// Then PRMODECONT 0x44 (register 0x42 ... the pair as the game writes it), the old *(0x6B34F8) saved at 0x6B3F48 and
// written back with bits 5-8 set to 3 (0x60), and XYOFFSET_1 from the raster's +0x1C / +0x1E (12 bits each, as 12.4
// fixed point); with the field flag *(0x6B4131) set, interrupts are off while bit 35 becomes *(0x6B4132) ^
// (*(0x6B415D) & 1) ^ *(0x6B415C) (all 8 bits, shifted up by 35). Returns the packet pointer after the last quad.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023b558 {
PS2X_DECOMP(0x23B558, BeginClearContext23B558, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto quad = [&](uint32_t at, uint64_t lo, uint64_t hi)
    {
        st<uint64_t>(rdram, at & ~15u, lo);
        st<uint64_t>(rdram, (at & ~15u) + 8u, hi);
    };
    auto advance = [&](uint32_t to) { g.st32(0x6B412Cu, to); };

    const uint64_t mode = reg64(ctx, 4);
    st<uint64_t>(rdram, 0x6B34C8u, ld<uint64_t>(rdram, (g.ld32(0x6B3524u) & 1u) ? 0x735120u : 0x735290u));
    setReg64(ctx, 16, mode);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u});

    const uint32_t old = g.ld32(0x6B412Cu);
    quad(old, 0x1000000000008006ull, 0xE); // GIF tag: NLOOP 6, EOP, one A+D register
    const uint32_t a1 = old + 0x10u;
    g.st32(reg(ctx, 28) - 0x6F44u, a1);
    if (mode == 2u)
    {
        quad(a1, g.ld32(0x6B34C8u), 0x4C); // FRAME_1, low word only
        advance(a1 + 0x10u);
        quad(a1 + 0x10u, ld<uint64_t>(rdram, 0x6B34C0u) | 0x100000000ull, 0x4E); // ZBUF_1, ZMSK
        advance(a1 + 0x20u);
        quad(a1 + 0x20u, (ld<uint64_t>(rdram, 0x6B34D0u) & 0xFFFFFFFFFFFABFFEull) | 0x30000u, 0x47); // TEST_1
        advance(a1 + 0x30u);
        const uint32_t depth = g.ld32(g.ld32(0x6B3F30u) + 0x14u);
        const uint32_t at = g.ld32(0x6B412Cu);
        quad(at, (depth == 0x10u || depth == 4u) ? 1u : 0u, 0x45); // DTHE
        advance(at + 0x10u);
    }
    else
    {
        quad(a1, ld<uint64_t>(rdram, 0x6B34C0u) & 0xFFFFFFFEFFFFFFFFull, 0x4E); // ZBUF_1, ZMSK clear
        advance(a1 + 0x10u);
        quad(a1 + 0x10u, ld<uint64_t>(rdram, 0x6B34C8u) | 0xFFFFFFFF00000000ull, 0x4C); // FRAME_1, all masked
        advance(a1 + 0x20u);
        quad(a1 + 0x20u, (ld<uint64_t>(rdram, 0x6B34D0u) & 0xFFFFFFFFFFFBBFFEull) | 0x30000u, 0x47); // TEST_1
        advance(a1 + 0x30u);
        quad(a1 + 0x30u, 0, 0x45); // DTHE
        advance(a1 + 0x40u);
    }
    uint32_t at = g.ld32(0x6B412Cu);
    quad(at, 0x44, 0x42);
    advance(at + 0x10u);

    const uint64_t test = ld<uint64_t>(rdram, 0x6B34F8u);
    st<uint64_t>(rdram, 0x6B3F48u, test);
    st<uint64_t>(rdram, 0x6B34F8u, (test & ~0x1E0ull) | 0x60u);
    const uint32_t raster = g.ld32(0x6B3F30u);
    const uint8_t field = g.ld8(0x6B4131u);
    uint64_t offset = (static_cast<uint64_t>(g.ld16(raster + 0x1Cu) & 0xFFFu) << 4) |
                      (static_cast<uint64_t>(g.ld16(raster + 0x1Eu) & 0xFFFu) << 36);
    uint64_t a0 = sext(raster);
    if (field != 0)
    {
        ctx->cop0_status &= ~0x10000u; // di, then wait for Status.EIE to read back clear
        while ((ctx->cop0_status & 0x10000u) != 0)
            ctx->cop0_status &= ~0x10000u;
        a0 = g.ld8(0x6B415Cu);
        const uint64_t bit = static_cast<uint64_t>(g.ld8(0x6B4132u) ^ (g.ld8(0x6B415Du) & 1u) ^ g.ld8(0x6B415Cu));
        ctx->cop0_status |= 0x10000u; // ei
        offset |= bit << 35;
    }
    at = g.ld32(0x6B412Cu);
    quad(at, offset, 0x18); // XYOFFSET_1
    setReg64(ctx, 4, a0);
    setReg(ctx, 5, field);
    setReg64(ctx, 6, offset);
    const uint64_t v1[2] = {offset, 0x18};
    std::memcpy(&ctx->r[3], v1, 16);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    advance(at + 0x10u);
    setReg(ctx, 2, at + 0x10u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023b558

// ===== 0x23B848 DrawFlatSprite23B848 (was 0023b848_DrawFlatSprite23B848.cpp) =====
// 0x23B848 DrawFlatSprite23B848(x0, y0, x1, y1, r, g, b, a, [sp+0] z, [sp+8] blend): makes room in the GS packet
// (0x22EF58(0x80000000, 32)), then writes at the packet pointer (0x6B412C) an A+D GIFtag (4 registers, EOP), PRIM =
// sprite (0x46 with alpha blending when blend is set, else 6), XYZ2 (x0 << 4, y0 << 4, z), RGBAQ and XYZ2 (x1, y1, z).
// The GIFtag's end is kept at [gp-0x6F44].
// The game does not move the packet pointer past the GIFtag before the no-blend PRIM, so then PRIM lands on the
// GIFtag's own qword and the sprite is one qword shorter; copied as it is.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023b848 {
namespace
{
void sq(const ps2x_decomp::Guest &g, uint32_t addr, uint64_t lo, uint64_t hi) // sq: the low 4 address bits are ignored
{
    addr &= ~15u;
    g.st64(addr, lo);
    g.st64(addr + 8u, hi);
}
} // namespace

PS2X_DECOMP(0x23B848, DrawFlatSprite23B848, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29);
    const uint32_t x0 = arg(ctx, 0), y0 = arg(ctx, 1), x1 = arg(ctx, 2), y1 = arg(ctx, 3);
    const uint32_t r = arg(ctx, 4), gr = arg(ctx, 5), b = arg(ctx, 6), a = arg(ctx, 7);
    const uint32_t blend = g.ld32(sp + 8u);
    {
        Frame frame(ctx, 0xA0);
        std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
        std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
        std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
        std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
        std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
        std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
        std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[22], 16);
        std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[23], 16);
        std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[30], 16);
        st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u});
    }
    const uint32_t gp = reg(ctx, 28);
    const uint32_t tag = g.ld32(0x6B412Cu);
    sq(g, tag, 0x1000000000008004ull, 0xE); // NLOOP 4, EOP, 1 register: A+D
    g.st32(gp - 0x6F44u, tag + 0x10u);
    uint32_t at;
    if (blend != 0)
    {
        at = g.ld32(gp - 0x6F44u);
        sq(g, at, 0x46, 0); // PRIM: sprite, alpha blending
    }
    else
    {
        at = g.ld32(0x6B412Cu);
        sq(g, at, 6, 0); // PRIM: sprite
    }
    at += 0x10u;
    g.st32(0x6B412Cu, at);
    const uint64_t z = static_cast<uint64_t>(g.ld32(sp)) << 32;
    sq(g, at, sext(x0 << 4) | sext(y0 << 20) | z, 5); // XYZ2
    g.st32(0x6B412Cu, at + 0x10u);
    sq(g, at + 0x10u, (a << 24) | (b << 16) | (gr << 8) | r, 1); // RGBAQ
    g.st32(0x6B412Cu, at + 0x20u);
    const uint64_t corner = sext(x1 << 4) | sext(y1 << 20) | z;
    sq(g, at + 0x20u, corner, 5); // XYZ2
    g.st32(0x6B412Cu, at + 0x30u);
    setReg64(ctx, 2, corner);
    retVoid(ctx);
}
} // namespace fn_0023b848

// ===== 0x23B9D0 DrawTexturedSprite23B9D0 (was 0023b9d0_DrawTexturedSprite23B9D0.cpp) =====
// 0x23B9D0 DrawTexturedSprite23B9D0(x0, y0, x1, y1, u0, v0, u1, v1, [sp+0] blend): like 0x23B848 but textured:
// after making room (0x22EF58(0x80000000, 32)) it writes at the packet pointer (0x6B412C) an A+D GIFtag (6
// registers, EOP), PRIM 0x156 (textured sprite, UV, alpha blending) or 0x116, UV (u0 | v0 << 16), XYZ2 (x0 << 4,
// y0 << 4), RGBAQ 0x80FFFFFF, UV (u1 | v1 << 16) and XYZ2 (x1, y1). The GIFtag's end is kept at [gp-0x6F44].
// As in 0x23B848, without blending PRIM lands on the GIFtag's own qword; copied as it is. The u registers are
// or-ed in with all 64 bits, as the game does.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023b9d0 {
namespace
{
void sq(const ps2x_decomp::Guest &g, uint32_t addr, uint64_t lo, uint64_t hi) // sq: the low 4 address bits are ignored
{
    addr &= ~15u;
    g.st64(addr, lo);
    g.st64(addr + 8u, hi);
}
} // namespace

PS2X_DECOMP(0x23B9D0, DrawTexturedSprite23B9D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29);
    const uint32_t x0 = arg(ctx, 0), y0 = arg(ctx, 1), x1 = arg(ctx, 2), y1 = arg(ctx, 3);
    const uint64_t u0 = reg64(ctx, 8), u1 = reg64(ctx, 10);
    const uint32_t v0 = arg(ctx, 5), v1 = arg(ctx, 7);
    const uint32_t blend = g.ld32(sp);
    {
        Frame frame(ctx, 0xA0);
        std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
        std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
        std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
        std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
        std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
        std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
        std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[22], 16);
        std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[23], 16);
        std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[30], 16);
        st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u});
    }
    const uint32_t gp = reg(ctx, 28);
    const uint32_t tag = g.ld32(0x6B412Cu);
    sq(g, tag, 0x1000000000008006ull, 0xE); // NLOOP 6, EOP, 1 register: A+D
    g.st32(gp - 0x6F44u, tag + 0x10u);
    uint32_t at;
    if (blend != 0)
    {
        at = g.ld32(gp - 0x6F44u);
        sq(g, at, 0x156, 0); // PRIM: textured sprite, UV, alpha blending
    }
    else
    {
        at = g.ld32(0x6B412Cu);
        sq(g, at, 0x116, 0); // PRIM: textured sprite, UV
    }
    at += 0x10u;
    g.st32(0x6B412Cu, at);
    sq(g, at, sext(v0 << 16) | u0, 3); // UV
    g.st32(0x6B412Cu, at + 0x10u);
    sq(g, at + 0x10u, sext(y0 << 20) | sext(x0 << 4), 5); // XYZ2
    g.st32(0x6B412Cu, at + 0x20u);
    sq(g, at + 0x20u, 0x80FFFFFFull, 1); // RGBAQ
    g.st32(0x6B412Cu, at + 0x30u);
    sq(g, at + 0x30u, sext(v1 << 16) | u1, 3); // UV
    g.st32(0x6B412Cu, at + 0x40u);
    sq(g, at + 0x40u, sext(y1 << 20) | sext(x1 << 4), 5); // XYZ2
    g.st32(0x6B412Cu, at + 0x50u);
    return ret(ctx, x1 << 4); // v0 still holds the last x shifted into place
}
} // namespace fn_0023b9d0

// ===== 0x23BB70 EndClearContext23BB70 (was 0023bb70_EndClearContext23BB70.cpp) =====
// 0x23BB70 EndClearContext23BB70() (after a camera clear, 0x23BD00: puts the GS drawing context back). Makes room
// in the packet (0x22EF58(0x80000000, 0x20)), then writes at the packet pointer *(0x6B412C) a GIF tag for 5 A+D
// registers (EOP, NLOOP 5) and FRAME_1 = *(0x6B34C8), ZBUF_1 = *(0x6B34C0), ALPHA_1 = *(0x6B3500), each a 64-bit
// value with its register number in the high half. TEST_1 comes back as *(0x6B34F8) with its alpha-test bits
// (0x1E0) taken from *(0x6B3F48), kept at gp - 0x7B78. Then XYOFFSET_1 and register 0x19 both get *(0x6B34D8) with
// bit 35 cleared; when the field flag *(0x6B4131) is set, interrupts are off (di, waiting for Status.EIE to drop)
// while bit 35 becomes *(0x6B4132) ^ (*(0x6B415D) & 1) ^ *(0x6B415C) (shifted up by 35, all 8 bits). Clears
// *(0x6B4138). The packet pointer moves on by 0x50; v0 holds the last quad.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023bb70 {
PS2X_DECOMP(0x23BB70, EndClearContext23BB70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto quad = [&](uint32_t at, uint64_t lo, uint64_t hi)
    {
        st<uint64_t>(rdram, at & ~15u, lo);
        st<uint64_t>(rdram, (at & ~15u) + 8u, hi);
    };
    auto advance = [&](uint32_t to) { g.st32(0x6B412Cu, to); };

    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u});

    uint32_t packet = g.ld32(0x6B412Cu);
    quad(packet, 0x1000000000008005ull, 0xE); // GIF tag: NLOOP 5, EOP, one A+D register
    packet += 0x10u;
    advance(packet);
    quad(packet, ld<uint64_t>(rdram, 0x6B34C8u), 0x4C); // FRAME_1
    advance(packet + 0x10u);
    quad(packet + 0x10u, ld<uint64_t>(rdram, 0x6B34C0u), 0x4E); // ZBUF_1
    advance(packet + 0x20u);
    quad(packet + 0x20u, ld<uint64_t>(rdram, 0x6B3500u), 0x42); // ALPHA_1
    packet += 0x30u;
    advance(packet);

    uint64_t test = (ld<uint64_t>(rdram, 0x6B34F8u) & ~0x1E0ull) | (ld<uint64_t>(rdram, 0x6B3F48u) & 0x1E0u);
    uint64_t offset = ld<uint64_t>(rdram, 0x6B34D8u) & 0xFFFFFFF7FFFFFFFFull;
    const uint8_t field = g.ld8(0x6B4131u);
    st<uint64_t>(rdram, reg(ctx, 28) - 0x7B78u, test);
    uint64_t a0 = test;
    if (field != 0)
    {
        ctx->cop0_status &= ~0x10000u; // di, then wait for Status.EIE to read back clear
        while ((ctx->cop0_status & 0x10000u) != 0)
            ctx->cop0_status &= ~0x10000u;
        a0 = g.ld8(0x6B415Cu);
        const uint64_t bit = static_cast<uint64_t>(g.ld8(0x6B4132u) ^ (g.ld8(0x6B415Du) & 1u) ^ g.ld8(0x6B415Cu));
        ctx->cop0_status |= 0x10000u; // ei
        offset |= bit << 35;
    }
    quad(packet, offset, 0x18); // XYOFFSET_1
    packet += 0x10u;
    advance(packet);
    quad(packet, offset, 0x19);
    packet += 0x10u;
    advance(packet);
    g.st32(0x6B4138u, 0);

    setReg64(ctx, 4, a0);
    setReg(ctx, 5, field);
    setReg64(ctx, 6, offset);
    setReg(ctx, 3, packet);
    const uint64_t v0[2] = {offset, 0x19};
    std::memcpy(&ctx->r[2], v0, 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023bb70

// ===== 0x23BD00 RasterClearRect23BD00 (was 0023bd00_RasterClearRect23BD00.cpp) =====
// 0x23BD00 RasterClearRect23BD00(unused, rect, colour) (fills a rectangle of the current raster, *(0x6B3F30),
// with one colour). rect: +0 x, +4 y, +8 w, +0xC h.
//   - Camera-like types 1 and 2 (+0x20): 0x23B558 sets the draw context up, then 0x23B848 draws a flat sprite
//     from (x, y) to (x + w, y + h) with the colour split into r, g, b, a (a 16-bit frame, +0x23 & 0xF = 1, takes
//     5:5:5:1 and scales each to 8 bits), z 0; 0x23BB70 puts the context back. Returns 1.
//   - Textures (types 0 and 4) with pixels: a 16-bit or 32-bit raster ((+0x14 depth + 7) >> 3 is 2 or 4) has the
//     colour written to w pixels of h rows from (x, y), the stride at +0x18. Returns 0 even then.
//   - Anything else returns 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023bd00 {
PS2X_DECOMP(0x23BD00, RasterClearRect23BD00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };

    const uint32_t rect = reg(ctx, 5), colour = reg(ctx, 6);
    setReg64(ctx, 16, reg64(ctx, 5));
    setReg64(ctx, 17, reg64(ctx, 6));
    const uint32_t raster = g.ld32(0x6B3F30u);
    const uint32_t type = g.ld8(raster + 0x20u);
    setReg(ctx, 4, type);
    setReg(ctx, 5, raster);

    if (type == 1u || type == 2u)
    {
        call(rdram, ctx, runtime, 0x23B558u);
        const uint32_t now = g.ld32(0x6B3F30u);
        const uint32_t frameFormat = (static_cast<uint32_t>(g.ld8(now + 0x23u)) << 8) & 0xF00u;
        const uint32_t x = g.ld32(rect), y = g.ld32(rect + 4u);
        uint32_t r, gr, b, a;
        if (frameFormat == 0x100u) // 5:5:5:1
        {
            r = (colour & 0x1Fu) << 3;
            gr = (colour & 0x3E0u) >> 2;
            b = (colour & 0x7C00u) >> 7;
            a = (colour & 0x8000u) >> 8;
        }
        else
        {
            r = colour & 0xFFu;
            gr = (colour >> 8) & 0xFFu;
            b = (colour >> 16) & 0xFFu;
            a = colour >> 24;
        }
        g.st32(frame.at(0), colour); // z (only its use as a word on the stack) and blend 0
        g.st32(frame.at(8), 0);
        setReg64(ctx, 2, sext(now));
        setReg64(ctx, 3, frameFormat);
        setReg(ctx, 8, r);
        setReg(ctx, 9, gr);
        setReg(ctx, 10, b);
        setReg(ctx, 11, a);
        call(rdram, ctx, runtime, 0x23B848u, {x, y, x + g.ld32(rect + 8u), y + g.ld32(rect + 0xCu)});
        call(rdram, ctx, runtime, 0x23BB70u);
        return finish(1);
    }
    if (type != 0u && type != 4u)
        return finish(0);

    const uint32_t pixels = g.ld32(raster + 4u);
    if (pixels == 0)
        return finish(0);
    const int32_t bytes = static_cast<int32_t>(g.ld32(raster + 0x14u) + 7u) >> 3;
    if (bytes != 2 && bytes != 4)
        return finish(0);
    const uint32_t stride = g.ld32(raster + 0x18u);
    const uint32_t x = g.ld32(rect), y = g.ld32(rect + 4u), w = g.ld32(rect + 8u), h = g.ld32(rect + 0xCu);
    const uint32_t shift = bytes == 4 ? 2u : 1u;
    const uint32_t skip = ((stride >> shift) - w) << shift; // from a row's end to the next row's start
    uint32_t p = stride * y + pixels + (x << shift);
    for (uint32_t row = h; row != 0; --row)
    {
        for (uint32_t n = w; n != 0; --n)
        {
            if (bytes == 4)
                g.st32(p, colour);
            else
                g.st16(p, static_cast<uint16_t>(colour));
            p += 1u << shift;
        }
        p += skip;
    }
    finish(0);
}
} // namespace fn_0023bd00

// ===== 0x23BF60 ClipRect (was 0023bf60_ClipRect.cpp) =====
// 0x23BF60 ClipRect(pos, rect): clips rect {x, y, w, h} (signed) to the clip rectangle at 0x704100; whatever is cut
// off the left / top is added to pos->x / y. Returns 1 and pos->+8 / +0xC = the clipped w / h if something is left,
// else 0.
#include "ps2x_decomp.h"
namespace fn_0023bf60 {
PS2X_DECOMP(0x23BF60, ClipRect, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 0), r = arg(ctx, 1), c = 0x704100u;
    auto ld = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    auto st = [&](uint32_t a, int32_t v) { g.st32(a, static_cast<uint32_t>(v)); };
    const int32_t rx = ld(r), rw = ld(r + 8), cx = ld(c);
    if (!(cx < rx + rw))
        return ret(ctx, 0);
    const int32_t ry = ld(r + 4), cy = ld(c + 4);
    if (!(cy < ry + ld(r + 0xC)) || !(rx < cx + ld(c + 8)) || !(ry < cy + ld(c + 0xC)))
        return ret(ctx, 0);
    if (rx < cx)
    {
        const int32_t cut = cx - rx;
        st(r + 8, rw - cut);
        st(pos, ld(pos) + cut);
        st(r, ld(c));
    }
    {
        const int32_t right = ld(c) + ld(c + 8), x = ld(r);
        if (right < x + ld(r + 8))
            st(r + 8, right - x);
    }
    {
        const int32_t y = ld(r + 4), top = ld(c + 4);
        if (y < top)
        {
            const int32_t cut = top - y;
            st(r + 0xC, ld(r + 0xC) - cut);
            st(pos + 4, ld(pos + 4) + cut);
            st(r + 4, ld(c + 4));
        }
    }
    {
        const int32_t bottom = ld(c + 0xC), y = ld(r + 4), h = ld(r + 0xC);
        const int32_t b = ld(c + 4) + bottom;
        if (b < y + h)
            st(r + 0xC, b - y);
    }
    const int32_t w = ld(r + 8);
    if (w <= 0 || ld(r + 0xC) <= 0)
        return ret(ctx, 0);
    st(pos + 8, w);
    st(pos + 0xC, ld(r + 0xC));
    ret(ctx, 1);
}
} // namespace fn_0023bf60

// ===== 0x23C0A0 ClipBlitRects23C0A0 (was 0023c0a0_ClipBlitRects23C0A0.cpp) =====
// 0x23C0A0 ClipBlitRects23C0A0(src, dst): clips the dst rect (x, y, w, h ints) to the clip rect at 0x704100 and cuts
// the src rect by the same share (cut * src size / dst size, signed, from before the cut). Returns 0 when dst lies
// outside the clip rect, else 1 if both rects keep a positive size, 0 if not.
#include "ps2x_decomp.h"
namespace fn_0023c0a0 {
namespace
{
int32_t mul32(int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) * static_cast<uint32_t>(b)); }
}

PS2X_DECOMP(0x23C0A0, ClipBlitRects23C0A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    const uint32_t clip = 0x704100u;
    auto ld = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    auto st = [&](uint32_t a, int32_t v) { g.st32(a, static_cast<uint32_t>(v)); };
    auto add = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) + static_cast<uint32_t>(b)); };
    auto sub = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b)); };

    const int32_t cx = ld(clip), dx = ld(dst), dw = ld(dst + 8u);
    if (!(cx < add(dx, dw)))
        return ret(ctx, 0);
    const int32_t cy = ld(clip + 4u), dy = ld(dst + 4u);
    if (!(cy < add(dy, ld(dst + 0xCu))))
        return ret(ctx, 0);
    if (!(dx < add(cx, ld(clip + 8u))))
        return ret(ctx, 0);
    if (!(dy < add(cy, ld(clip + 0xCu))))
        return ret(ctx, 0);

    // x: left edge, then right edge (each cut is scaled by the dst width before it)
    if (dx < cx)
    {
        const int32_t cut = sub(cx, dx);
        const int32_t scaled = mul32(cut, ld(src + 8u));
        st(dst + 8u, sub(dw, cut));
        const int32_t share = scaled / dw;
        st(src + 8u, sub(ld(src + 8u), share));
        st(dst, ld(clip));
        st(src, add(ld(src), share));
    }
    {
        const int32_t w = ld(dst + 8u);
        const int32_t end = add(ld(dst), w), clipEnd = add(ld(clip), ld(clip + 8u));
        if (clipEnd < end)
        {
            const int32_t cut = sub(end, clipEnd);
            const int32_t scaled = mul32(cut, ld(src + 8u));
            st(dst + 8u, sub(w, cut));
            st(src + 8u, sub(ld(src + 8u), scaled / w));
        }
    }
    // y: top edge, then bottom edge
    {
        const int32_t y = ld(dst + 4u), top = ld(clip + 4u);
        if (y < top)
        {
            const int32_t cut = sub(top, y);
            const int32_t scaled = mul32(cut, ld(src + 0xCu));
            const int32_t h = ld(dst + 0xCu);
            st(dst + 0xCu, sub(h, cut));
            const int32_t share = scaled / h;
            st(src + 0xCu, sub(ld(src + 0xCu), share));
            st(dst + 4u, ld(clip + 4u));
            st(src + 4u, add(ld(src + 4u), share));
        }
    }
    {
        const int32_t h = ld(dst + 0xCu);
        const int32_t end = add(ld(dst + 4u), h), clipEnd = add(ld(clip + 4u), ld(clip + 0xCu));
        if (clipEnd < end)
        {
            const int32_t cut = sub(end, clipEnd);
            const int32_t scaled = mul32(cut, ld(src + 0xCu));
            st(dst + 0xCu, sub(h, cut));
            st(src + 0xCu, sub(ld(src + 0xCu), scaled / h));
        }
    }
    const bool visible = ld(dst + 8u) > 0 && ld(dst + 0xCu) > 0 && ld(src + 8u) > 0 && ld(src + 0xCu) > 0;
    return ret(ctx, visible ? 1 : 0);
}
} // namespace fn_0023c0a0

// ===== 0x23C288 Call23BD00ForCurrentRaster (was 0023c288_Call23BD00ForCurrentRaster.cpp) =====
// 0x23C288 Call23BD00ForCurrentRaster(): 0 when there is no raster at 0x6B3F30; else 0x23BD00(0, a rect on the stack
// {0, 0, the raster's +0xC, its +0x10}).
#include "ps2x_decomp.h"
namespace fn_0023c288 {
PS2X_DECOMP(0x23C288, Call23BD00ForCurrentRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = g.ld32(0x6B3F30u);
    setReg(ctx, 3, raster);
    if (raster == 0)
        return ret(ctx, 0);
    const uint32_t rect = stackFrame.at(0);
    g.st32(rect + 4u, 0);
    g.st32(rect, 0);
    const uint32_t w = g.ld32(raster + 0xCu);
    g.st32(rect + 8u, w);
    const uint32_t h = g.ld32(raster + 0x10u);
    g.st32(rect + 0xCu, h);
    setReg(ctx, 2, w);
    setReg(ctx, 3, h);
    call(rdram, ctx, runtime, 0x23BD00u, {0, rect});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023c288

// ===== 0x23C2D0 SetupRasterRecord23C2D0 (was 0023c2d0_SetupRasterRecord23C2D0.cpp) =====
// 0x23C2D0 SetupRasterRecord23C2D0(raster): fills in the GS register words of a raster's record (raster + the
// offset at 0x6B416C) from its width +0xC, height +0x10, depth +0x14 and format byte +0x23:
// - the width / height rounded up to powers of two (0x230310 HighestBitIndex of size - 1, plus 1);
// - frees the record's old buffers (+0x38 and the seven at +0x3C, through RwGlobals' free at 0x7310D4) and clears them;
// - +8 = TEX0 low word: TW (bits 26-29) from the width's bit index, TH's low bits (30-31), TBW (bit 14 up) = width / 64
//   or 1; +0xC = TH's high bits; +0x14 halfword 0;
// - by format (byte +0x23 & 0x6F, the game's switch table at 0x6AB160): 0x01 PSMCT32 with TCC|TFX bits, 0x05 / 0x06,
//   0x21 / 0x25 / 0x41 / 0x45 the palettized ones (PSMT8 / PSMT4 with a CLUT word in +0xC), others nothing;
// - +0x28 = width * height * bytes per pixel;
// - +0x30 the size in GS memory (in 2048-byte units << 11) and +0x2C 0, for 8- and 4-bit rasters +0x2C = 1, the CLUT
//   after the pixels (+0x10 = (size + 0x800) >> 6, +0x30 = size + 0x1000), with the page counts multiplied through
//   0x1F9390 __muldi3 for depths 16 and below;
// - +0x16 byte 0, +0x18 / +0x20 = 0x4000, +0x1C / +0x24 = 0x400004.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023c2d0 {
PS2X_DECOMP(0x23C2D0, SetupRasterRecord23C2D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const uint32_t kSave[9] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto set = [&](int n, uint32_t v) { setReg(ctx, n, v); };
    auto highestBit = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x230310u, {v});
        return reg(ctx, 2);
    };
    constexpr uint32_t kFreePtr = 0x7310D4u; // RwGlobals memoryFuncs.rwfree
    const uint32_t raster = reg(ctx, 4);
    setReg64(ctx, 19, reg64(ctx, 4));
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    set(17, record);
    set(16, 1);

    const uint32_t width2 = 1u << ((highestBit(g.ld32(raster + 0xCu) - 1u) + 1u) & 31u);
    set(23, width2);
    const uint32_t height2 = 1u << ((highestBit(g.ld32(raster + 0x10u) - 1u) + 1u) & 31u);
    set(22, height2);
    const uint32_t bytesPerPixel = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(raster + 0x14u) + 7u) >> 3);
    set(30, bytesPerPixel);

    // the old buffers
    if (g.ld32(record + 0x38u) != 0)
    {
        set(3, 0x730000);
        set(2, g.ld32(kFreePtr));
        call(rdram, ctx, runtime, g.ld32(kFreePtr), {g.ld32(record + 0x38u)});
        g.st32(record + 0x38u, 0);
    }
    const uint32_t tbw = width2 >> 6;
    set(21, 0x730FC8u);
    set(20, tbw);
    for (uint32_t i = 0; i < 7; ++i)
    {
        const uint32_t slot = record + 0x3Cu + 4u * i;
        set(16, slot);
        set(18, i + 1u);
        if (g.ld32(slot) != 0)
        {
            set(2, g.ld32(kFreePtr));
            call(rdram, ctx, runtime, g.ld32(kFreePtr), {g.ld32(slot)});
            g.st32(slot, 0);
        }
    }
    set(16, record + 0x58u);

    // TEX0
    const uint32_t tw = (highestBit(width2) & 0xFu) << 26;
    set(18, tw);
    const uint32_t thLow = highestBit(height2) << 30;
    const uint32_t tex0 = tbw != 0 ? (tbw << 14) | tw | thLow : tw | thLow | 0x4000u;
    g.st32(record + 8u, tex0);
    const uint32_t th = highestBit(height2);
    g.st16(record + 0x14u, 0);
    g.st32(record + 0xCu, static_cast<uint32_t>(static_cast<int32_t>(th & 0xFu) >> 2));

    // the pixel format
    switch (g.ld8(raster + 0x23u) & 0x6Fu)
    {
    case 0x01:
        g.st32(record + 8u, g.ld32(record + 8u) | 0xA00000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2Cu);
        break;
    case 0x21:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x1300000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2050002Cu);
        break;
    case 0x25:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x1300000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2000002Cu);
        break;
    case 0x41:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x1400000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2050002Cu);
        break;
    case 0x45:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x1400000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2000002Cu);
        break;
    case 0x06:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x100000u);
        break;
    case 0x05:
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2Cu);
        break;
    default:
        break;
    }
    const int64_t area = static_cast<int64_t>(static_cast<int32_t>(height2)) * static_cast<int32_t>(width2);
    const int64_t bytes = static_cast<int64_t>(static_cast<int32_t>(area)) * static_cast<int32_t>(bytesPerPixel);
    ctx->lo = sext(static_cast<uint32_t>(bytes));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(bytes) >> 32));
    g.st32(record + 0x28u, static_cast<uint32_t>(bytes));

    // the size in GS memory
    const int32_t depth = static_cast<int32_t>(g.ld32(raster + 0x14u));
    const uint32_t wu = g.ld32(raster + 0xCu), hu = g.ld32(raster + 0x10u);
    // (x + d - 1) / d in 32-bit signed arithmetic, as the compiler's shift-and-fix-up does it (d = 1 << k)
    auto pagesOf = [](uint32_t x, int k) {
        const uint32_t up = x + (1u << k) - 1u;
        return static_cast<int32_t>(static_cast<int32_t>(up) < 0 ? up + (1u << k) - 1u : up) >> k;
    };
        if (depth > 16)
    {
        // pages of 64 x 32
        const int32_t across = pagesOf(wu, 6), down = pagesOf(hu, 5);
        g.st32(record + 0x2Cu, 0);
        const int64_t pages = static_cast<int64_t>(across) * down;
        ctx->lo = sext(static_cast<uint32_t>(pages));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(pages) >> 32));
        g.st32(record + 0x30u, static_cast<uint32_t>(pages) << 11);
        set(4, static_cast<int32_t>(hu + 0x1Fu) > -1 ? 1u : 0u);
        set(5, hu + 0x1Fu);
        set(6, static_cast<int32_t>(wu + 0x3Fu) > -1 ? 1u : 0u);
        set(7, wu + 0x3Fu);
    }
    else if (depth == 16)
    {
        // pages of 64 x 64
        set(7, wu + 0x3Fu);
        setReg64(ctx, 5, static_cast<uint32_t>(pagesOf(hu, 6)));
        setReg(ctx, 4, static_cast<uint32_t>(pagesOf(wu, 6)));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        g.st32(record + 0x2Cu, 0);
        g.st32(record + 0x30u, reg(ctx, 2) << 11);
    }
    else
    {
        // pages of 128 x 64 (8-bit) or 128 x 128 (4-bit), then the CLUT
        const int32_t down = depth == 8 ? pagesOf(hu, 6) : pagesOf(hu, 7);
        set(7, wu + 0x7Fu);
        setReg64(ctx, 5, static_cast<uint32_t>(down));
        setReg(ctx, 4, static_cast<uint32_t>(pagesOf(wu, 7)));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        const uint32_t size = reg(ctx, 2) << 11;
        set(4, 1);
        g.st32(record + 0x2Cu, 1);
        g.st32(record + 0x30u, size + 0x1000u);
        g.st32(record + 0x10u, (size + 0x800u) >> 6);
    }
    g.st32(record + 0x20u, 0x4000u);
    g.st8(record + 0x16u, 0);
    g.st32(record + 0x24u, 0x400004u);
    g.st32(record + 0x18u, 0x4000u);
    g.st32(record + 0x1Cu, 0x400004u);
    set(2, 0x400004u);
    set(3, 0x4000u);
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0023c2d0

// ===== 0x23C688 RasterRenderBlendedToCamera23C688 (was 0023c688_RasterRenderBlendedToCamera23C688.cpp) =====
// 0x23C688 RasterRenderBlendedToCamera23C688(raster, pos): 0x23F668 RasterRenderToCamera with alpha: the same checks,
// clipping and video-memory path (the sprites drawn with blending on), and on the CPU path (switch table at 0x6AB280)
// every source pixel is tested or blended into the camera raster:
// - 32-bit sources (32-bit target): a pixel above 0x7F000000 is copied, any other is blended with alpha a = its top
//   byte (0..0x7F, 0x80 = 1.0): each byte becomes ((src * a + dst * (128 - a)) >> 7) & 0xFF, alpha included.
// - into 16-bit targets: a pixel whose top byte is above 0x7F is written as 1555 with the alpha bit set, any other
//   is blended with the 1555 target the same way per 5-bit channel (alpha bit: a * a + dst alpha * (128 - a) + 0x2000
//   has bit 14).
// - 16-bit (1555) sources and 16-bit palette entries are an alpha test: only pixels with bit 15 are written (to 32
//   bit as 0x80000000 | 8888, to 16 bit as they are).
// - 8 / 4-bit palettised sources as in 0x23F668 (CSM1 index swizzle, low nibble first), each entry handled as above,
//   with the raster locked for reading unless its flags byte +0x22 has bit 1. Same-size 32 / 16-bit pairs blend or
//   test; other pairs return 0. The registers the lock / unlock driver hooks see (a3, t0-t3) are set as the game
//   leaves them.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023c688 {
PS2X_DECOMP(0x23C688, RasterRenderBlendedToCamera23C688, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame frame(ctx, 0xF0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60};
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[kSave[i]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[kSave[i]], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x50)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto ldi = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    const uint32_t raster = reg(ctx, 4), pos = reg(ctx, 5);
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    if (g.ld8(record + 0x36u) & 6u)
        return finish(0);

    // the source rect {0, 0, w, h} at sp + 0x20 and the target rect {pos + camera x / y, w, h} at sp + 0x10
    const uint32_t src = frame.at(0x20), dst = frame.at(0x10);
    const uint32_t w = g.ld32(raster + 0xCu), h = g.ld32(raster + 0x10u);
    g.st32(src, 0);
    g.st32(src + 4, 0);
    g.st32(src + 8, w);
    g.st32(src + 0xC, h);
    const uint32_t camera = g.ld32(0x6B3F30u);
    g.st32(dst, g.ld32(pos) + static_cast<int16_t>(g.ld16(camera + 0x1Cu)));
    g.st32(dst + 8, w);
    g.st32(dst + 0xC, h);
    const uint32_t y = g.ld32(pos + 4u) + static_cast<int16_t>(g.ld16(camera + 0x1Eu));
    g.st32(dst + 4, y);
    setReg(ctx, 2, g.ld32(dst));
    setReg(ctx, 3, y);
    setReg(ctx, 8, w);
    setReg(ctx, 9, h);
    setReg(ctx, 10, pos);
    setReg(ctx, 30, src);
    call(rdram, ctx, runtime, 0x23BF60u, {src, dst, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(camera + 0x1Eu))), camera});
    if (reg(ctx, 2) == 0)
        return finish(1);
    const uint8_t type = g.ld8(raster + 0x20u);
    if (static_cast<uint32_t>(type - 1u) < 2u)
        return finish(0);
    const uint32_t target = g.ld32(gp - 0x7140u);
    const uint8_t targetType = g.ld8(target + 0x20u);
    setReg(ctx, 9, target);

    if (targetType == 2)
    {
        // upload in bands of up to 64 rows and draw each as a textured sprite
        uint32_t row = g.ld32(src + 4);
        const uint32_t end = row + g.ld32(src + 0xC);
        uint32_t top = g.ld32(dst + 4);
        setReg(ctx, 2, g.ld32(src + 0xC));
        setReg(ctx, 3, 2);
        call(rdram, ctx, runtime, 0x23B558u, {2u});
        constexpr uint32_t kUpload = 0x6B3F38u;
        auto slotAt = [&] { return kUpload + 4u * g.ld32(0x6B3F40u); };
        while (end != row)
        {
            const uint32_t left = end - row;
            const uint32_t more = 0x40u < left ? 1u : 0u;
            const uint32_t rows = more ? 0x40u : left;
            g.st32(src + 4, row);
            g.st32(src + 0xC, rows);
            const uint32_t step = rows - more; // one row overlaps the next band
            const uint32_t bottom = top + step;
            row += step;
            setReg(ctx, 2, step);
            setReg(ctx, 3, slotAt());
            call(rdram, ctx, runtime, 0x246F40u, {g.ld32(slotAt()), more});
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x228620u, {g.ld32(slotAt()), raster, src});
            setReg(ctx, 3, slotAt());
            call(rdram, ctx, runtime, 0x23C2D0u, {g.ld32(slotAt())});
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(slotAt()), 0u});
            const uint32_t x0 = g.ld32(dst);
            st<uint32_t>(rdram, frame.at(0), 1); // blending
            call(rdram, ctx, runtime, 0x23B9D0u,
                 {x0, top, x0 + g.ld32(dst + 8), bottom, 8u, 8u, (g.ld32(src + 8) << 4) - 8u, (g.ld32(src + 0xC) << 4) - 8u});
            top = bottom;
            const uint32_t next = g.ld32(0x6B3F40u) ^ 1u;
            g.st32(gp - 0x7130u, next);
            setReg(ctx, 2, next);
            setReg(ctx, 4, end - row);
        }
        setReg(ctx, 4, 0);
        setReg(ctx, 30, 1);
        call(rdram, ctx, runtime, 0x23BB70u, {});
        call(rdram, ctx, runtime, 0x326E90u, {});
        g.st32(record, g.ld32(record) + 1u);
        call(rdram, ctx, runtime, 0x326EE0u, {});
        const uint32_t uses = g.ld32(record + 4u) + 1u;
        g.st32(record + 4u, uses);
        if (uses == 1u)
        {
            setReg(ctx, 2, 1);
            setReg(ctx, 3, uses);
            call(rdram, ctx, runtime, 0x22E5F8u, {record});
        }
        return finish(1);
    }
    if (targetType != 0 && targetType != 4)
        return finish(0);

    // copy by the CPU
    if (g.ld32(target + 4u) == 0 || g.ld32(raster + 4u) == 0)
        return finish(0);
    const int32_t dx = ldi(dst) - static_cast<int16_t>(g.ld16(target + 0x1Cu));
    g.st32(dst, static_cast<uint32_t>(dx));
    const int32_t dstBytes = (ldi(target + 0x14u) + 7) >> 3;
    const int32_t srcDepth = ldi(raster + 0x14u);
    const int32_t dy = ldi(dst + 4) - static_cast<int16_t>(g.ld16(target + 0x1Eu));
    g.st32(dst + 4, static_cast<uint32_t>(dy));
    const int32_t srcBytes = (srcDepth + 7) >> 3;
    const uint32_t srcStride = g.ld32(raster + 0x18u);
    const int32_t width = ldi(dst + 8);
    uint32_t srcSkip; // pixels (4-bit: bytes) from the end of one source row to the start of the next
    if (srcDepth == 4)
        srcSkip = srcStride - static_cast<uint32_t>(width / 2) - (g.ld32(src) & (static_cast<uint32_t>(width) & 1u));
    else
        srcSkip = srcStride / static_cast<uint32_t>(srcBytes) - static_cast<uint32_t>(width);
    const uint32_t cam = g.ld32(0x6B3F30u);
    const uint32_t pair = static_cast<uint32_t>(dstBytes * 10 + srcBytes - 0x15);
    const uint32_t dstSkip = g.ld32(cam + 0x18u) / static_cast<uint32_t>(dstBytes) - static_cast<uint32_t>(width);
    g.st32(frame.at(0x30), srcSkip);
    g.st32(frame.at(0x34), dstSkip);
    if (pair >= 24u)
        return finish(0);
    const uint32_t sx = g.ld32(src), sy = g.ld32(src + 4);
    const uint32_t rowsTotal = g.ld32(dst + 0xC);
    auto swizzle = [](uint32_t b) { return (b & 0xE7u) | ((b & 0x10u) >> 1) | ((b & 8u) << 1); };
    // a 1555 pixel with its alpha bit, as 8888 (alpha 0x80)
    auto opaque32 = [](uint32_t c) { return 0x80000000u | ((c & 0x7C00u) << 9) | ((c & 0x3E0u) << 6) | ((c & 0x1Fu) << 3); };
    // a 32-bit pixel over a 32-bit one: above 0x7F000000 it is copied, else blended by its alpha byte
    auto over32 = [](uint32_t s, uint32_t d) {
        if (s > 0x7F000000u)
            return s;
        const uint32_t a = s >> 24, ia = 0x80u - a;
        auto mix = [&](int shift) { return ((((s >> shift) & 0xFFu) * a + ((d >> shift) & 0xFFu) * ia) & 0x7F80u); };
        return (mix(24) << 17) + (mix(16) << 9) + (mix(8) << 1) + (mix(0) >> 7);
    };
    // a 32-bit pixel over a 1555 one
    auto over16 = [](uint32_t s, uint32_t d) {
        const uint32_t top = s & 0xFF000000u;
        if (top > 0x7F000000u)
            return static_cast<uint16_t>(((s & 0xF80000u) >> 9) | ((s & 0xF800u) >> 6) | 0x8000u | ((s & 0xF8u) >> 3));
        const uint32_t a = top >> 24, ia = 0x80u - a;
        const uint32_t alpha = ((a * a + ((d & 0x8000u) >> 8) * ia + 0x2000u) & 0x4000u) << 1;
        const uint32_t b = (((s & 0xFF0000u) >> 16) * a + ((d & 0x7C00u) >> 7) * ia) & 0x7C00u;
        const uint32_t g = ((((s & 0xFF00u) >> 8) * a + ((d & 0x3E0u) >> 2) * ia) & 0x7C00u) >> 5;
        const uint32_t r = (((s & 0xFFu) * a + ((d & 0x1Fu) << 3) * ia) & 0x7C00u) >> 10;
        return static_cast<uint16_t>(alpha + b + g + r);
    };
    const uint32_t dstBase = g.ld32(cam + 4u) + g.ld32(cam + 0x18u) * static_cast<uint32_t>(dy) +
                             static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(dx);
    const uint32_t srcBase = g.ld32(raster + 4u) + srcStride * sy + static_cast<uint32_t>(srcBytes) * sx;

    const uint32_t label = g.ld32(0x6AB280u + 4u * pair);
    switch (label)
    {
    case 0x23C9F8u: // 32 over 32
    case 0x23CB70u: // 16 (alpha-tested) into 32
    case 0x23D4C8u: // 32 over 16
    case 0x23D66Cu: // 16 (alpha-tested) into 16
    {
        const uint32_t inSize = label == 0x23C9F8u || label == 0x23D4C8u ? 4u : 2u;
        const uint32_t outSize = label == 0x23C9F8u || label == 0x23CB70u ? 4u : 2u;
        uint32_t to = dstBase, from = srcBase;
        for (uint32_t n = rowsTotal; n != 0; --n)
        {
            for (uint32_t i = g.ld32(dst + 8); i != 0; --i, from += inSize, to += outSize)
            {
                if (label == 0x23C9F8u)
                {
                    const uint32_t c = g.ld32(from);
                    g.st32(to, c > 0x7F000000u ? c : over32(c, g.ld32(to)));
                }
                else if (label == 0x23D4C8u)
                {
                    const uint32_t c = g.ld32(from);
                    g.st16(to, (c & 0xFF000000u) > 0x7F000000u ? over16(c, 0) : over16(c, g.ld16(to)));
                }
                else if (const uint32_t c = g.ld16(from); c & 0x8000u)
                {
                    if (outSize == 4u)
                        g.st32(to, opaque32(c));
                    else
                        g.st16(to, static_cast<uint16_t>(c));
                }
            }
            from += g.ld32(frame.at(0x30)) * inSize;
            to += g.ld32(frame.at(0x34)) * outSize;
        }
        return finish(1);
    }
    case 0x23CC58u: // palettised into 32 bit
    case 0x23D728u: // palettised into 16 bit
        break;
    default: // 0x23C744: no such pair
        return finish(0);
    }

    // palettised sources (8-bit, or anything else up to 8 bits read as 4-bit)
    const bool out32 = label == 0x23CC58u;
    const uint32_t keep = (g.ld8(raster + 0x22u) >> 1) & 1u; // 1: already readable, no lock
    g.st32(frame.at(out32 ? 0x38 : 0x3C), keep);
    setReg(ctx, 9, cam);
    setReg(ctx, 10, srcStride);
    if (keep == 0)
        call(rdram, ctx, runtime, 0x2287C8u, {raster, 0u, 2u});
    const uint32_t cam2 = g.ld32(0x6B3F30u);
    uint32_t to = g.ld32(cam2 + 4u) + g.ld32(cam2 + 0x18u) * static_cast<uint32_t>(ldi(dst + 4)) +
                  static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(ldi(dst));
    const uint32_t pal = g.ld32(raster + 8u);
    const bool pal16 = (g.ld8(raster + 0x23u) & 0xFu) == 1u;
    const uint32_t x = g.ld32(src);
    const uint32_t rowStart = g.ld32(raster + 0x18u) * g.ld32(src + 4);
    auto entry = [&](uint32_t index) { return pal16 ? g.ld16(pal + 2u * index) : g.ld32(pal + 4u * index); };
    // a3 and t0-t3 as the game leaves them (the unlock hook sees them); a3 = 8 from the depth check
    enum { A3, T0, T1, T2, T3 };
    uint64_t r[5] = {sext(8u), reg64(ctx, 8), reg64(ctx, 9), reg64(ctx, 10), reg64(ctx, 11)};
    auto set = [&](int i, uint32_t v) { r[i] = sext(v); };
    enum Where { Plain, Single, Pair }; // a pixel of an 8-bit row, a 4-bit row's odd first / last one, or a pair's
    auto put = [&](uint32_t c, Where where) { // one pixel from a palette entry, then the next target pixel
        if (out32)
        {
            if (pal16)
            {
                if (c & 0x8000u)
                    g.st32(to, opaque32(c));
            }
            else
            {
                const uint32_t d = g.ld32(to);
                if (where != Single)
                    set(A3, c);
                else if (c <= 0x7F000000u)
                {
                    const uint32_t ia = 0x80u - (c >> 24);
                    set(T0, (d & 0xFFu) * ia);
                    set(T1, (d >> 24) * ia);
                    set(T2, ((d >> 16) & 0xFFu) * ia);
                    set(T3, ia);
                    set(A3, ((d >> 8) & 0xFFu) * ia);
                }
                g.st32(to, over32(c, d));
            }
            to += 4;
        }
        else
        {
            if (pal16)
            {
                if (c & 0x8000u)
                    g.st16(to, static_cast<uint16_t>(c));
            }
            else
            {
                const uint32_t d = g.ld16(to), top = c & 0xFF000000u;
                const uint32_t a = top >> 24, ia = 0x80u - a;
                if (where == Single)
                    set(T1, top);
                if (top <= 0x7F000000u)
                {
                    if (where != Single)
                        set(T3, ((d & 0x8000u) >> 8) * ia + 0x2000u);
                    else
                    {
                        set(T1, a);
                        set(T2, ((d & 0x7C00u) >> 7) * ia);
                        set(T0, (((c & 0xFF0000u) >> 16) * a + ((d & 0x7C00u) >> 7) * ia) & 0x7C00u);
                        set(A3, ((d & 0x3E0u) >> 2) * ia);
                    }
                }
                g.st16(to, over16(c, d));
            }
            to += 2;
        }
    };
    const uint32_t rows = g.ld32(dst + 0xC);
    if (srcDepth == 8)
    {
        uint32_t from = g.ld32(raster + 4u) + rowStart + static_cast<uint32_t>(srcBytes) * x;
        for (uint32_t n = rows; n != 0; --n)
        {
            if (out32 && !pal16 && g.ld32(dst + 8) != 0)
            {
                set(T3, 0xFF000000u);
                set(T1, 0xFF0000u);
            }
            for (uint32_t i = g.ld32(dst + 8); i != 0; --i)
                put(entry(swizzle(g.ld8(from++))), Plain);
            to += g.ld32(frame.at(0x34)) * (out32 ? 4u : 2u);
            from += g.ld32(frame.at(0x30));
        }
    }
    else
    {
        uint32_t from = g.ld32(raster + 4u) + rowStart + static_cast<uint32_t>(static_cast<int32_t>(x) >> 1);
        if (out32 && pal16 && rows != 0)
            set(A3, 0x80000000u);
        for (uint32_t n = rows; n != 0; --n)
        {
            int32_t left = ldi(dst + 8);
            if (g.ld32(src) & 1u)
            {
                put(entry(g.ld8(from) >> 4), Single);
                ++from;
                --left;
            }
            if (left >= 2 && out32 && !pal16)
            {
                set(T3, 0xFF000000u);
                set(T1, 0xFF0000u);
            }
            while (left >= 2)
            {
                put(entry(g.ld8(from) & 0xFu), Pair);
                put(entry(g.ld8(from) >> 4), Pair);
                left -= 2;
                ++from;
            }
            if (left > 0)
                put(entry(g.ld8(from) & 0xFu), Single);
            to += g.ld32(frame.at(0x34)) * (out32 ? 4u : 2u);
            from += g.ld32(frame.at(0x30));
        }
    }
    for (int i = 0; i < 5; ++i)
        setReg64(ctx, 7 + i, r[i]);
    if (g.ld32(frame.at(out32 ? 0x38 : 0x3C)) == 0)
        call(rdram, ctx, runtime, 0x2282C0u, {raster});
    finish(1);
}
} // namespace fn_0023c688

// ===== 0x23DFE8 RasterRenderScaledToCamera23DFE8 (was 0023dfe8_RasterRenderScaledToCamera23DFE8.cpp) =====
// 0x23DFE8 RasterRenderScaledToCamera23DFE8(raster, rect): 0x23C688 RasterRenderBlendedToCamera stretched to
// rect {x, y, w, h} (camera x / y added); 0x23C0A0 ClipBlitRects clips the target rect and cuts the source rect
// {0, 0, raster size} by the same share. Returns 0 / 1 as 0x23C688.
// - Video-memory camera (type 2): bands of up to 64 source rows (overlapping by one when more follow) are uploaded
//   as in 0x23F668 and drawn with blending from y = (band top << 16) to the next band's top, the band tops stepping
//   by (rows << 16) * target h / source h (16.16 fixed point, unsigned).
// - In-memory camera (type 0 / 4): nearest-pixel stretch with error terms: for each target pixel the error
//   starting at -target w grows by source w and every time it is above 0 it drops by target w and the source moves
//   one pixel on; rows the same with the heights (one error for the whole picture, starting at -target h). The
//   pixels themselves are blended / alpha-tested as in 0x23C688 (switch table at 0x6AB2E0); 4-bit sources count
//   source x in nibbles (low nibble first). The target pointer starts from the gp - 0x7140 word, rows step by the
//   stride of the raster at 0x6B3F30 (the same word in the game).
// The registers the lock / unlock driver hooks see (a3, t0-t3) are set as the game leaves them.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023dfe8 {
PS2X_DECOMP(0x23DFE8, RasterRenderScaledToCamera23DFE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame frame(ctx, 0xF0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60};
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[kSave[i]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[kSave[i]], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x50)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto ldi = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    const uint32_t raster = reg(ctx, 4), rect = reg(ctx, 5);
    g.st32(frame.at(0x30), raster);
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    if (g.ld8(record + 0x36u) & 6u)
        return finish(0);

    // the source rect {0, 0, raster size} at sp + 0x20, the target rect at sp + 0x10
    const uint32_t src = frame.at(0x20), dst = frame.at(0x10);
    const uint32_t camera = g.ld32(0x6B3F30u);
    g.st32(src + 8, g.ld32(raster + 0xCu));
    g.st32(src + 0xC, g.ld32(raster + 0x10u));
    g.st32(src, 0);
    g.st32(src + 4, 0);
    const uint32_t x = g.ld32(rect) + static_cast<int16_t>(g.ld16(camera + 0x1Cu));
    g.st32(dst, x);
    const uint32_t y = g.ld32(rect + 4u) + static_cast<int16_t>(g.ld16(camera + 0x1Eu));
    g.st32(dst + 0xC, g.ld32(rect + 0xCu));
    g.st32(dst + 8, g.ld32(rect + 8u));
    g.st32(dst + 4, y);
    setReg(ctx, 2, x);
    setReg(ctx, 3, g.ld32(rect + 8u));
    setReg(ctx, 8, g.ld32(rect + 0xCu));
    setReg(ctx, 9, rect);
    call(rdram, ctx, runtime, 0x23C0A0u, {src, dst, y, camera});
    if (reg(ctx, 2) == 0)
        return finish(1);
    const uint8_t type = g.ld8(raster + 0x20u);
    if (static_cast<uint32_t>(type - 1u) < 2u)
        return finish(0);
    const uint32_t target = g.ld32(gp - 0x7140u);
    const uint8_t targetType = g.ld8(target + 0x20u);
    setReg(ctx, 8, target);

    if (targetType == 2)
    {
        // upload in bands of up to 64 source rows, each drawn stretched with blending
        uint32_t row = g.ld32(src + 4);
        const uint32_t srcH = g.ld32(src + 0xC), end = row + srcH;
        const uint32_t dstH = g.ld32(dst + 0xC);
        uint32_t top = g.ld32(dst + 4) << 16; // 16.16
        setReg(ctx, 2, srcH);
        setReg(ctx, 3, g.ld32(dst + 4));
        call(rdram, ctx, runtime, 0x23B558u, {2u});
        constexpr uint32_t kUpload = 0x6B3F38u;
        auto slotAt = [&] { return kUpload + 4u * g.ld32(0x6B3F40u); };
        while (end != row)
        {
            const uint32_t left = end - row;
            const uint32_t more = 0x40u < left ? 1u : 0u;
            const uint32_t rows = more ? 0x40u : left;
            g.st32(src + 4, row);
            g.st32(src + 0xC, rows);
            const uint32_t step = rows - more; // one row overlaps the next band
            const uint32_t span = (step << 16) * dstH / srcH;
            row += step;
            setReg(ctx, 2, slotAt());
            setReg(ctx, 3, step);
            call(rdram, ctx, runtime, 0x246F40u, {g.ld32(slotAt())});
            const uint32_t bottom = top + span;
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x228620u, {g.ld32(slotAt()), raster, src});
            setReg(ctx, 3, slotAt());
            call(rdram, ctx, runtime, 0x23C2D0u, {g.ld32(slotAt())});
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(slotAt()), 0u});
            const uint32_t x0 = g.ld32(dst);
            st<uint32_t>(rdram, frame.at(0), 1); // blending
            setReg(ctx, 2, 1);
            call(rdram, ctx, runtime, 0x23B9D0u,
                 {x0, top >> 16, x0 + g.ld32(dst + 8), bottom >> 16, 8u, 8u, (g.ld32(src + 8) << 4) - 8u,
                  (g.ld32(src + 0xC) << 4) - 8u});
            top = bottom;
            const uint32_t next = g.ld32(0x6B3F40u) ^ 1u;
            g.st32(gp - 0x7130u, next);
            setReg(ctx, 2, next);
            setReg(ctx, 4, end - row);
        }
        setReg(ctx, 4, 0);
        call(rdram, ctx, runtime, 0x23BB70u, {});
        call(rdram, ctx, runtime, 0x326E90u, {});
        g.st32(record, g.ld32(record) + 1u);
        call(rdram, ctx, runtime, 0x326EE0u, {});
        const uint32_t uses = g.ld32(record + 4u) + 1u;
        g.st32(record + 4u, uses);
        if (uses == 1u)
        {
            setReg(ctx, 2, 1);
            setReg(ctx, 3, uses);
            call(rdram, ctx, runtime, 0x22E5F8u, {record});
        }
        return finish(1);
    }
    if (targetType != 0 && targetType != 4)
        return finish(0);

    // stretch by the CPU
    if (g.ld32(target + 4u) == 0)
        return finish(0);
    const uint32_t srcPixels = g.ld32(raster + 4u);
    if (srcPixels == 0)
        return finish(0);
    const int32_t dstBytes = (ldi(target + 0x14u) + 7) >> 3;
    const int32_t dx = ldi(dst) - static_cast<int16_t>(g.ld16(target + 0x1Cu));
    g.st32(dst, static_cast<uint32_t>(dx));
    const int32_t dstW = ldi(dst + 8);
    const int32_t srcDepth = ldi(raster + 0x14u);
    const int32_t dstH = ldi(dst + 0xC);
    g.st32(frame.at(0x34), static_cast<uint32_t>(dstH));
    const int32_t srcBytes = (srcDepth + 7) >> 3;
    const int32_t dy = ldi(dst + 4) - static_cast<int16_t>(g.ld16(target + 0x1Eu));
    g.st32(dst + 4, static_cast<uint32_t>(dy));
    const int32_t srcH = ldi(src + 0xC), srcW = ldi(src + 8);
    g.st32(frame.at(0x38), static_cast<uint32_t>(srcH));
    g.st32(frame.at(0x3C), static_cast<uint32_t>(srcW));
    int32_t vErr = -dstH;
    uint32_t dstRow = g.ld32(target + 4u) + g.ld32(target + 0x18u) * static_cast<uint32_t>(dy) +
                      static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(dx);
    const uint32_t sx = g.ld32(src);
    uint32_t srcRow = srcPixels + g.ld32(raster + 0x18u) * g.ld32(src + 4);
    if (srcDepth != 4)
        srcRow += static_cast<uint32_t>(srcBytes) * sx;
    const uint32_t pair = static_cast<uint32_t>(dstBytes * 10 + srcBytes - 0x15);
    if (pair >= 24u)
        return finish(0);
    const uint32_t label = g.ld32(0x6AB2E0u + 4u * pair);

    auto swizzle = [](uint32_t b) { return (b & 0xE7u) | ((b & 0x10u) >> 1) | ((b & 8u) << 1); };
    // a 1555 pixel with its alpha bit, as 8888 (alpha 0x80)
    auto opaque32 = [](uint32_t c) { return 0x80000000u | ((c & 0x7C00u) << 9) | ((c & 0x3E0u) << 6) | ((c & 0x1Fu) << 3); };
    // a 32-bit pixel over a 32-bit one: above 0x7F000000 it is copied, else blended by its alpha byte
    auto over32 = [](uint32_t s, uint32_t d) {
        if (s > 0x7F000000u)
            return s;
        const uint32_t a = s >> 24, ia = 0x80u - a;
        auto mix = [&](int shift) { return ((((s >> shift) & 0xFFu) * a + ((d >> shift) & 0xFFu) * ia) & 0x7F80u); };
        return (mix(24) << 17) + (mix(16) << 9) + (mix(8) << 1) + (mix(0) >> 7);
    };
    // a 32-bit pixel over a 1555 one
    auto over16 = [](uint32_t s, uint32_t d) {
        const uint32_t top = s & 0xFF000000u;
        if (top > 0x7F000000u)
            return static_cast<uint16_t>(((s & 0xF80000u) >> 9) | ((s & 0xF800u) >> 6) | 0x8000u | ((s & 0xF8u) >> 3));
        const uint32_t a = top >> 24, ia = 0x80u - a;
        const uint32_t alpha = ((a * a + ((d & 0x8000u) >> 8) * ia + 0x2000u) & 0x4000u) << 1;
        const uint32_t b = (((s & 0xFF0000u) >> 16) * a + ((d & 0x7C00u) >> 7) * ia) & 0x7C00u;
        const uint32_t gr = ((((s & 0xFF00u) >> 8) * a + ((d & 0x3E0u) >> 2) * ia) & 0x7C00u) >> 5;
        const uint32_t r = (((s & 0xFFu) * a + ((d & 0x1Fu) << 3) * ia) & 0x7C00u) >> 10;
        return static_cast<uint16_t>(alpha + b + gr + r);
    };

    bool out32, palettised = false;
    uint32_t inSize = 4;
    switch (label)
    {
    case 0x23E384u: out32 = true; break;                // 32 over 32
    case 0x23E514u: out32 = true; inSize = 2; break;    // 16 (alpha-tested) into 32
    case 0x23ECC4u: out32 = false; break;               // 32 over 16
    case 0x23EE84u: out32 = false; inSize = 2; break;   // 16 (alpha-tested) into 16
    case 0x23E61Cu: out32 = true; palettised = true; break;
    case 0x23EF64u: out32 = false; palettised = true; break;
    default: // 0x23E0B4: no such pair
        return finish(0);
    }
    const uint32_t outSize = out32 ? 4u : 2u;
    // one row-stepping pass; pixel(to, from, nibble) draws one target pixel from the current source position,
    // rowEnd(to, from, nibble) sees where a row's pixels ended
    auto stretch = [&](auto &&pixel, auto &&rowEnd, bool nibbles, uint32_t step) {
        for (int32_t n = dstH; n != 0; --n)
        {
            const int32_t rowErr = vErr + srcH;
            int32_t hErr = -dstW;
            uint32_t to = dstRow, from = srcRow, nibble = sx;
            for (int32_t i = dstW; i != 0; --i)
            {
                pixel(to, from, nibble);
                to += outSize;
                hErr += srcW;
                while (hErr > 0)
                {
                    hErr -= dstW;
                    if (nibbles)
                        ++nibble;
                    else
                        from += step;
                }
            }
            rowEnd(to, from, nibble);
            dstRow += g.ld32(g.ld32(0x6B3F30u) + 0x18u);
            vErr = rowErr;
            while (vErr > 0)
            {
                vErr -= dstH;
                srcRow += g.ld32(raster + 0x18u);
            }
        }
    };
    auto noRowEnd = [](uint32_t, uint32_t, uint32_t) {};
    if (!palettised)
    {
        stretch(
            [&](uint32_t to, uint32_t from, uint32_t) {
                if (inSize == 4u)
                {
                    const uint32_t c = g.ld32(from);
                    if (out32)
                        g.st32(to, over32(c, g.ld32(to)));
                    else
                        g.st16(to, over16(c, g.ld16(to)));
                }
                else if (const uint32_t c = g.ld16(from); c & 0x8000u)
                {
                    if (out32)
                        g.st32(to, opaque32(c));
                    else
                        g.st16(to, static_cast<uint16_t>(c));
                }
            },
            noRowEnd, false, inSize);
        return finish(1);
    }

    // palettised sources (8-bit, or anything else up to 8 bits read as 4-bit)
    const uint32_t keep = (g.ld8(raster + 0x22u) >> 1) & 1u; // 1: already readable, no lock
    g.st32(frame.at(out32 ? 0x40 : 0x44), keep);
    setReg(ctx, 7, 4);
    setReg(ctx, 9, srcPixels);
    setReg(ctx, 10, static_cast<uint32_t>(srcBytes));
    setReg(ctx, 11, static_cast<uint32_t>(dstBytes));
    if (keep == 0)
        call(rdram, ctx, runtime, 0x2287C8u, {raster, 0u, 2u});
    const bool eight = ldi(raster + 0x14u) == 8;
    const bool pal16 = (g.ld8(raster + 0x23u) & 0xFu) == 1u;
    const uint32_t pal = g.ld32(raster + 8u);
    if (!out32 && !pal16)
        g.st32(frame.at(eight ? 0x48 : 0x4C), pal);
    auto entry = [&](uint32_t index) { return pal16 ? g.ld16(pal + 2u * index) : g.ld32(pal + 4u * index); };
    // a3 and t0-t3 as the game leaves them (the unlock hook sees them)
    enum { A3, T0, T1, T2, T3 };
    uint64_t r[5] = {sext(4u), sext(target), sext(srcPixels), sext(static_cast<uint32_t>(srcBytes)),
                     sext(static_cast<uint32_t>(dstBytes))};
    auto set = [&](int i, uint32_t v) { r[i] = sext(v); };
    if (out32 && pal16 && eight)
        set(T0, pal);
    if (pal16 && (eight != out32)) // 4-bit into 32 bit, 8-bit into 16 bit: the palette sits in a3
        set(A3, pal);
    // into 32 bit the game keeps the target pointer in t1 (32-bit palettes) and the source pointer / nibble in t3
    // (32-bit palettes; 4-bit sources with 16-bit ones too)
    auto rowEnd = [&](uint32_t to, uint32_t from, uint32_t nibble) {
        if (out32 && pal16 && dstW != 0)
            set(eight ? A3 : T0, 0x80000000u);
        if (out32 && !pal16)
            set(T1, to);
        if (out32 && (!pal16 || !eight))
            set(T3, eight ? from : nibble);
    };
    stretch(
        [&](uint32_t to, uint32_t from, uint32_t nibble) {
            const uint32_t c = eight ? entry(swizzle(g.ld8(from)))
                                     : entry((nibble & 1u) ? g.ld8(from + (nibble >> 1)) >> 4
                                                           : g.ld8(from + (nibble >> 1)) & 0xFu);
            if (out32 && pal16)
            {
                if (c & 0x8000u)
                    g.st32(to, opaque32(c));
            }
            else if (out32)
            {
                set(A3, c);
                g.st32(to, over32(c, g.ld32(to)));
            }
            else if (pal16)
            {
                if (c & 0x8000u)
                    g.st16(to, static_cast<uint16_t>(c));
            }
            else
            {
                const uint32_t d = g.ld16(to), top = c & 0xFF000000u;
                if (top <= 0x7F000000u)
                    set(T3, ((d & 0x8000u) >> 8) * (0x80u - (top >> 24)) + 0x2000u);
                g.st16(to, over16(c, d));
            }
        },
        rowEnd, !eight, 1u);
    for (int i = 0; i < 5; ++i)
        setReg64(ctx, 7 + i, r[i]);
    if (g.ld32(frame.at(out32 ? 0x40 : 0x44)) == 0)
        call(rdram, ctx, runtime, 0x2282C0u, {raster});
    finish(1);
}
} // namespace fn_0023dfe8

// ===== 0x23F668 RasterRenderToCamera23F668 (was 0023f668_RasterRenderToCamera23F668.cpp) =====
// 0x23F668 RasterRenderToCamera23F668(raster, pos): draws a raster at pos {x, y} into the camera raster (the word at
// 0x6B3F30, the same word as gp - 0x7140 in the game). Returns 0 when it cannot (the raster's record byte +0x36
// has bit 1 or 2, the raster is a camera / z raster (type 1 or 2), or the camera raster's type is not 0, 2 or 4),
// 1 otherwise (also when nothing is left after 0x23BF60 ClipRect clips {pos + camera x / y, size} against
// {0, 0, size}).
// - Camera raster type 2 (in video memory): BeginClearContext(2), then for each band of up to 64 rows (bands
//   overlap by one row when more follow) the band is uploaded through one of the two upload rasters at 0x6B3F38
//   (index *(0x6B3F40), toggled into the word at gp - 0x7130 after each band): 0x246F40, 0x228620(upload, raster,
//   source rect), 0x23C2D0 SetupRasterRecord, 0x246AF8(upload, 0), then 0x23B9D0 DrawTexturedSprite(x0, y0, x1,
//   y1, 8, 8, w * 16 - 8, rows * 16 - 8) with no blending; then EndClearContext, the record's words +0 / +4 count
//   up between 0x326E90 / 0x326EE0 (interrupts off / on), and when +4 becomes 1, 0x22E5F8(record).
// - Camera raster type 0 / 4 (in memory, with pixels): the pixels are copied by the CPU, chosen by the bytes per
//   pixel of both rasters (the switch table at 0x6AB340): the same size row by row with 0x1D7F70 MemCopy; 16 to 32
//   bit (1555 to 8888) and 32 to 16 bit (alpha set above 0x3FFFFFFF); 8 or 4 bit palettised sources (palette at
//   +8, 16-bit entries when the format byte +0x23 & 0xF is 1, else 32-bit; 8-bit indexes with bits 3 and 4
//   swapped, the PS2 CSM1 order; 4-bit ones low nibble first) into 32 or 16 bit, the raster locked for reading
//   (0x2287C8(raster, 0, 2) / 0x2282C0) unless its flags byte +0x22 has bit 1. Any other pair returns 0.
// The registers the lock / unlock calls see are set as the game leaves them. Without the lock the game builds the
// target pointer from the gp - 0x7140 word, with it from 0x6B3F30 (the same word in the game).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0023f668 {
PS2X_DECOMP(0x23F668, RasterRenderToCamera23F668, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame frame(ctx, 0xD0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40};
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[kSave[i]], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[kSave[i]], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x30)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto ldi = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    const uint32_t raster = reg(ctx, 4), pos = reg(ctx, 5);
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    if (g.ld8(record + 0x36u) & 6u)
        return finish(0);

    // the source rect {0, 0, w, h} at sp + 0x20 and the target rect {pos + camera x / y, w, h} at sp + 0x10
    const uint32_t src = frame.at(0x20), dst = frame.at(0x10);
    const uint32_t w = g.ld32(raster + 0xCu), h = g.ld32(raster + 0x10u);
    g.st32(src, 0);
    g.st32(src + 4, 0);
    g.st32(src + 8, w);
    g.st32(src + 0xC, h);
    const uint32_t camera = g.ld32(0x6B3F30u);
    g.st32(dst, g.ld32(pos) + static_cast<int16_t>(g.ld16(camera + 0x1Cu)));
    g.st32(dst + 8, w);
    g.st32(dst + 0xC, h);
    const uint32_t y = g.ld32(pos + 4u) + static_cast<int16_t>(g.ld16(camera + 0x1Eu));
    g.st32(dst + 4, y);
    setReg(ctx, 2, g.ld32(dst));
    setReg(ctx, 3, y);
    setReg(ctx, 8, w);
    setReg(ctx, 9, h);
    setReg(ctx, 10, pos);
    setReg(ctx, 30, src);
    call(rdram, ctx, runtime, 0x23BF60u, {src, dst, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(camera + 0x1Eu))), camera});
    if (reg(ctx, 2) == 0)
        return finish(1);
    const uint8_t type = g.ld8(raster + 0x20u);
    if (static_cast<uint32_t>(type - 1u) < 2u)
        return finish(0);
    const uint32_t target = g.ld32(gp - 0x7140u);
    const uint8_t targetType = g.ld8(target + 0x20u);
    setReg(ctx, 11, target);

    if (targetType == 2)
    {
        // upload in bands of up to 64 rows and draw each as a textured sprite
        uint32_t row = g.ld32(src + 4);
        const uint32_t end = row + g.ld32(src + 0xC);
        uint32_t top = g.ld32(dst + 4);
        setReg(ctx, 2, g.ld32(src + 0xC));
        setReg(ctx, 3, 2);
        call(rdram, ctx, runtime, 0x23B558u, {2u});
        constexpr uint32_t kUpload = 0x6B3F38u;
        auto slotAt = [&] { return kUpload + 4u * g.ld32(0x6B3F40u); };
        while (end != row)
        {
            const uint32_t left = end - row;
            const uint32_t more = 0x40u < left ? 1u : 0u;
            const uint32_t rows = more ? 0x40u : left;
            g.st32(src + 4, row);
            g.st32(src + 0xC, rows);
            const uint32_t step = rows - more; // one row overlaps the next band
            const uint32_t bottom = top + step;
            row += step;
            setReg(ctx, 2, step);
            setReg(ctx, 3, slotAt());
            call(rdram, ctx, runtime, 0x246F40u, {g.ld32(slotAt()), more});
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x228620u, {g.ld32(slotAt()), raster, src});
            setReg(ctx, 3, slotAt());
            call(rdram, ctx, runtime, 0x23C2D0u, {g.ld32(slotAt())});
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(slotAt()), 0u});
            const uint32_t x0 = g.ld32(dst);
            st<uint32_t>(rdram, frame.at(0), 0); // no blending
            call(rdram, ctx, runtime, 0x23B9D0u,
                 {x0, top, x0 + g.ld32(dst + 8), bottom, 8u, 8u, (g.ld32(src + 8) << 4) - 8u, (g.ld32(src + 0xC) << 4) - 8u});
            top = bottom;
            const uint32_t next = g.ld32(0x6B3F40u) ^ 1u;
            g.st32(gp - 0x7130u, next);
            setReg(ctx, 2, next);
            setReg(ctx, 4, end - row);
        }
        setReg(ctx, 4, 0);
        call(rdram, ctx, runtime, 0x23BB70u, {});
        call(rdram, ctx, runtime, 0x326E90u, {});
        g.st32(record, g.ld32(record) + 1u);
        call(rdram, ctx, runtime, 0x326EE0u, {});
        const uint32_t uses = g.ld32(record + 4u) + 1u;
        g.st32(record + 4u, uses);
        if (uses == 1u)
        {
            setReg(ctx, 2, 1);
            setReg(ctx, 3, uses);
            call(rdram, ctx, runtime, 0x22E5F8u, {record});
        }
        return finish(1);
    }
    if (targetType != 0 && targetType != 4)
        return finish(0);

    // copy by the CPU
    if (g.ld32(target + 4u) == 0 || g.ld32(raster + 4u) == 0)
        return finish(0);
    const int32_t dx = ldi(dst) - static_cast<int16_t>(g.ld16(target + 0x1Cu));
    g.st32(dst, static_cast<uint32_t>(dx));
    const int32_t dstBytes = (ldi(target + 0x14u) + 7) >> 3;
    const int32_t srcDepth = ldi(raster + 0x14u);
    const int32_t dy = ldi(dst + 4) - static_cast<int16_t>(g.ld16(target + 0x1Eu));
    g.st32(dst + 4, static_cast<uint32_t>(dy));
    const int32_t srcBytes = (srcDepth + 7) >> 3;
    const uint32_t srcStride = g.ld32(raster + 0x18u);
    const int32_t width = ldi(dst + 8);
    uint32_t srcSkip; // pixels (4-bit: bytes) from the end of one source row to the start of the next
    if (srcDepth == 4)
        srcSkip = srcStride - static_cast<uint32_t>(width / 2) - (g.ld32(src) & (static_cast<uint32_t>(width) & 1u));
    else
        srcSkip = srcStride / static_cast<uint32_t>(srcBytes) - static_cast<uint32_t>(width);
    const uint32_t cam = g.ld32(0x6B3F30u);
    const uint32_t pair = static_cast<uint32_t>(dstBytes * 10 + srcBytes - 0x15);
    const uint32_t dstSkip = g.ld32(cam + 0x18u) / static_cast<uint32_t>(dstBytes) - static_cast<uint32_t>(width);
    if (pair >= 24u)
        return finish(0);
    const uint32_t sx = g.ld32(src), sy = g.ld32(src + 4);
    const uint32_t rowsTotal = g.ld32(dst + 0xC);
    auto swizzle = [](uint32_t b) { return (b & 0xE7u) | ((b & 0x10u) >> 1) | ((b & 8u) << 1); };
    auto to32 = [](uint32_t c) {
        return ((c & 0x8000u) << 16) | ((c & 0x7C00u) << 9) | ((c & 0x3E0u) << 6) | ((c & 0x1Fu) << 3);
    };
    auto to16 = [](uint32_t c) {
        return static_cast<uint16_t>(((c & 0xF80000u) >> 9) | ((c & 0xF800u) >> 6) | ((c & 0xF8u) >> 3) |
                                     (c > 0x3FFFFFFFu ? 0x8000u : 0u));
    };
    const uint32_t dstBase = g.ld32(cam + 4u) + g.ld32(cam + 0x18u) * static_cast<uint32_t>(dy) +
                             static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(dx);
    const uint32_t srcBase = g.ld32(raster + 4u) + srcStride * sy + static_cast<uint32_t>(srcBytes) * sx;

    switch (g.ld32(0x6AB340u + 4u * pair))
    {
    case 0x23F9DCu: // same size: row by row
    {
        const uint32_t bytes = static_cast<uint32_t>((ldi(cam + 0x14u) + 7) >> 3);
        uint32_t to = dstBase, from = srcBase;
        for (uint32_t n = rowsTotal; n != 0; --n)
        {
            call(rdram, ctx, runtime, 0x1D7F70u, {to, from, g.ld32(dst + 8) * bytes});
            from += g.ld32(raster + 0x18u);
            to += g.ld32(g.ld32(0x6B3F30u) + 0x18u);
        }
        return finish(1);
    }
    case 0x23FA84u: // 16 (1555) to 32 bit
    {
        uint32_t to = dstBase, from = srcBase;
        for (uint32_t n = rowsTotal; n != 0; --n)
        {
            for (uint32_t i = g.ld32(dst + 8); i != 0; --i, from += 2, to += 4)
                g.st32(to, to32(g.ld16(from)));
            from += srcSkip * 2u;
            to += dstSkip * 4u;
        }
        return finish(1);
    }
    case 0x240018u: // 32 to 16 bit
    {
        uint32_t to = dstBase, from = srcBase;
        for (uint32_t n = rowsTotal; n != 0; --n)
        {
            for (uint32_t i = g.ld32(dst + 8); i != 0; --i, from += 4, to += 2)
                g.st16(to, to16(g.ld32(from)));
            from += srcSkip * 4u;
            to += dstSkip * 2u;
        }
        return finish(1);
    }
    case 0x23FB68u: // palettised to 32 bit
    case 0x240110u: // palettised to 16 bit
        break;
    default: // 0x23F728: no such pair
        return finish(0);
    }

    // palettised sources (8-bit, or anything else up to 8 bits read as 4-bit)
    const bool to32bit = g.ld32(0x6AB340u + 4u * pair) == 0x23FB68u;
    const bool locked = ((g.ld8(raster + 0x22u) >> 1) & 1u) == 0;
    if (locked)
    {
        setReg(ctx, 10, srcStride);
        setReg(ctx, 11, cam);
        call(rdram, ctx, runtime, 0x2287C8u, {raster, 0u, 2u});
    }
    // the target is read again from 0x6B3F30 after the lock; without it the game keeps the gp - 0x7140 word
    const uint32_t cam2 = locked ? g.ld32(0x6B3F30u) : g.ld32(gp - 0x7140u);
    uint32_t to = g.ld32(cam2 + 4u) + g.ld32(cam2 + 0x18u) * static_cast<uint32_t>(ldi(dst + 4)) +
                  static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(ldi(dst));
    const uint32_t pal = g.ld32(raster + 8u);
    const bool pal16 = (g.ld8(raster + 0x23u) & 0xFu) == 1u;
    const uint32_t rows = ldi(dst + 0xC), cols = g.ld32(dst + 8), x = g.ld32(src);
    const uint32_t rowStart = g.ld32(raster + 0x18u) * g.ld32(src + 4);
    const uint32_t dstStep = dstSkip * (to32bit ? 4u : 2u);
    // the game's registers at the unlock call: a0-a3, t0-t3
    uint64_t r[8] = {};
    for (int i = 0; i < 8; ++i)
        r[i] = reg64(ctx, 4 + i);
    auto set = [&](int i, uint32_t v) { r[i] = sext(v); };
    enum { A0, A1, A2, A3, T0, T1, T2, T3 };
    set(A3, 8); // the destination's depth check
    auto put = [&](uint32_t c) { // one pixel from a palette entry
        if (to32bit)
        {
            g.st32(to, pal16 ? to32(c) : c);
            to += 4;
        }
        else
        {
            g.st16(to, pal16 ? static_cast<uint16_t>(c) : to16(c));
            to += 2;
        }
    };
    auto entry = [&](uint32_t index) { return pal16 ? g.ld16(pal + 2u * index) : g.ld32(pal + 4u * index); };
    // what the conversion leaves in a0 / a2 (and a1) for the last pixel
    auto leaveFor = [&](uint32_t c) {
        if (to32bit && pal16)
        {
            set(A0, (c & 0x1Fu) << 3);
            set(A1, (c & 0x3E0u) << 6);
        }
        else if (!to32bit && !pal16)
        {
            set(A0, (c & 0xF8u) >> 3);
            set(A2, (c & 0xF80000u) >> 9);
        }
    };

    if (srcDepth == 8)
    {
        uint32_t from = g.ld32(raster + 4u) + rowStart + static_cast<uint32_t>(srcBytes) * x;
        set(A1, rowStart);
        set(A0, static_cast<uint32_t>(srcBytes) * x);
        set(A2, 1);
        if (to32bit)
            set(A3, from);
        if (rows != 0)
        {
            if (to32bit && pal16)
            {
                set(T1, 0xFFFFFFFFu);
                set(T3, dstSkip << 2);
            }
            else if (to32bit)
            {
                set(A2, 0xFFFFFFFFu);
                set(T3, dstSkip << 2);
            }
            else if (pal16)
                set(A3, 0xFFFFFFFFu);
            else
                set(T3, 0xFFFFFFFFu);
        }
        if (to32bit && !pal16)
            set(T1, pal);
        else if (!to32bit && pal16)
            set(T1, pal);
        for (uint32_t n = rows; n != 0; --n)
        {
            if (cols != 0)
            {
                if (to32bit && pal16)
                    set(A2, 0xFFFFFFFFu);
                else if (to32bit)
                    set(A1, 0xFFFFFFFFu);
                else if (pal16)
                    set(A2, 0xFFFFFFFFu);
                else
                {
                    set(A3, 0x3FFFFFFFu);
                    set(T1, 0xFFFFFFFFu);
                }
            }
            for (uint32_t i = cols; i != 0; --i)
            {
                const uint32_t b = g.ld8(from++);
                const uint32_t c = entry(swizzle(b));
                put(c);
                if (!pal16)
                    set(A0, (b & 8u) << 1);
                if (pal16 && !to32bit)
                    set(A0, (b & 8u) << 1);
                leaveFor(c);
            }
            set(T2, 0xFFFFFFFFu);
            from += srcSkip;
            to += dstStep;
        }
        if (to32bit)
            set(A3, from);
        else
            set(A1, from);
    }
    else
    {
        const uint32_t base = g.ld32(raster + 4u) + rowStart;
        uint32_t from = base + static_cast<uint32_t>(static_cast<int32_t>(x) >> 1);
        set(A1, rowStart);
        set(A0, base);
        set(A2, 1);
        if (pal16)
            set(A2, pal);
        else if (to32bit)
            set(A1, pal);
        else
            set(T1, pal);
        if (rows != 0 && to32bit)
            set(T3, dstSkip << 2);
        for (uint32_t n = rows; n != 0; --n)
        {
            uint32_t left = cols;
            if (x & 1u)
            {
                const uint32_t c = entry(g.ld8(from) >> 4);
                put(c);
                leaveFor(c);
                ++from;
                --left;
            }
            if (left >= 2u)
            {
                if (!to32bit && !pal16)
                {
                    set(A3, 0x3FFFFFFFu);
                    set(T3, 0xF80000u);
                }
                do
                {
                    const uint32_t lo = entry(g.ld8(from) & 0xFu);
                    put(lo);
                    const uint32_t hi = entry(g.ld8(from) >> 4);
                    put(hi);
                    leaveFor(hi);
                    left -= 2;
                    ++from;
                } while (left >= 2u);
                if (to32bit != pal16) // 32-bit palette into 32 bit, 16-bit into 16: the loop's own "fewer than 2 left"
                    set(A0, 1);
            }
            if (left != 0)
            {
                const uint32_t c = entry(g.ld8(from) & 0xFu);
                put(c);
                leaveFor(c);
            }
            set(T2, left);
            from += srcSkip;
            to += dstStep;
        }
        if (to32bit)
            set(A3, from);
        else
            set(A1, from);
    }
    set(T0, to);
    for (int i = 0; i < 8; ++i)
        setReg64(ctx, 4 + i, r[i]);
    if (locked)
        call(rdram, ctx, runtime, 0x2282C0u, {raster});
    finish(1);
}
} // namespace fn_0023f668

// ===== 0x240620 SetCurrentRaster6B3F30 (was 00240620_SetCurrentRaster6B3F30.cpp) =====
// 0x240620 SetCurrentRaster6B3F30(unused, raster): remembers raster at 0x6B3F30 and copies its width / height
// (the shorts at +0x1C / +0x1E) and the words at +0xC / +0x10 into 0x704100..0x70410C; returns 1.
#include "ps2x_decomp.h"
namespace fn_00240620 {
PS2X_DECOMP(0x240620, SetCurrentRaster6B3F30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kInfo = 0x704100u;
    const uint32_t raster = arg(ctx, 1);
    g.st32(0x6B3F30u, raster);
    const int32_t width = static_cast<int16_t>(g.ld16(raster + 0x1Cu));
    g.st32(kInfo, static_cast<uint32_t>(width));
    const int32_t height = static_cast<int16_t>(g.ld16(raster + 0x1Eu));
    g.st32(kInfo + 4u, static_cast<uint32_t>(height));
    const uint32_t wordC = g.ld32(raster + 0xCu);
    g.st32(kInfo + 8u, wordC);
    const uint32_t word10 = g.ld32(raster + 0x10u);
    g.st32(kInfo + 0xCu, word10);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 7, 0x700000u);
    setReg(ctx, 6, kInfo);
    setReg(ctx, 3, wordC);
    setReg(ctx, 4, word10);
    return ret(ctx, 1);
}
} // namespace fn_00240620

// ===== 0x240658 PackPixelRgba240658 (was 00240658_PackPixelRgba240658.cpp) =====
// 0x240658 PackPixelRgba(out, rgba, format): the reverse of 0x240750: packs RGBA bytes rgba[0..3] into the pixel
// word *out by the raster format (format & 0xF00): 0 and 0x100 = 1555 (top 5 bits of each channel, bit 15 from
// alpha bit 7); 0x500 = 8888 (alpha byte * 0x808081, top byte kept: the 0..0xFF alpha scaled to PS2 0..0x80);
// 0x600 = 888 with bit 31 set. Returns 1, or 0 for any other format.
#include "ps2x_decomp.h"
namespace fn_00240658 {
PS2X_DECOMP(0x240658, PackPixelRgba240658, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), rgba = arg(ctx, 1);
    const uint32_t format = arg(ctx, 2) & 0xF00u;
    const uint32_t r = g.ld8(rgba), gr = g.ld8(rgba + 1u), b = g.ld8(rgba + 2u), a = g.ld8(rgba + 3u);
    if (format == 0x100 || format == 0) {
        const uint32_t word = ((b << 7) & 0x7C00u) | ((gr << 2) & 0x3E0u) | (r >> 3) | ((a << 8) & 0x8000u);
        g.st32(out, word);
        return ret(ctx, 1);
    }
    if (format == 0x500) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * 0x808081; // mult: lo/hi
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        g.st32(out, (b << 16) | (gr << 8) | r | (static_cast<uint32_t>(product) & 0xFF000000u));
        return ret(ctx, 1);
    }
    if (format == 0x600) {
        g.st32(out, r | (gr << 8) | 0x80000000u | (b << 16));
        return ret(ctx, 1);
    }
    return ret(ctx, 0);
}
} // namespace fn_00240658

// ===== 0x240750 UnpackPixelRgba240750 (was 00240750_UnpackPixelRgba240750.cpp) =====
// 0x240750 UnpackPixelRgba(out, in, format): converts one pixel word *in to RGBA bytes out[0..3] by the raster
// format (format & 0xF00): 0 and 0x100 = 1555 (5-bit channels scaled by 8, alpha 0xFF when bit 15 is set);
// 0x500 = 8888 (alpha = (word & 0xFF000000) / 0x808080, the PS2 0..0x80 alpha scaled up); 0x600 = 888 (alpha
// 0xFF). Returns 1, or 0 for any other format.
#include "ps2x_decomp.h"
namespace fn_00240750 {
PS2X_DECOMP(0x240750, UnpackPixelRgba240750, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    const uint32_t format = arg(ctx, 2) & 0xF00u;
    const uint32_t pixel = g.ld32(arg(ctx, 1));
    if (format == 0x100 || format == 0) {
        g.st8(out + 2u, (pixel >> 7) & 0xF8u);
        g.st8(out + 1u, (pixel >> 2) & 0xF8u);
        g.st8(out, static_cast<uint8_t>(pixel << 3));
        g.st8(out + 3u, (pixel & 0x8000u) ? 0xFF : 0);
        return ret(ctx, 1);
    }
    if (format == 0x500) {
        const uint32_t alpha = pixel & 0xFF000000u;
        const uint32_t q = alpha / 0x808080u, r = alpha % 0x808080u; // divu: lo/hi
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(q)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r)));
        g.st8(out + 2u, static_cast<uint8_t>(pixel >> 16));
        g.st8(out + 1u, static_cast<uint8_t>(pixel >> 8));
        g.st8(out, static_cast<uint8_t>(pixel));
        g.st8(out + 3u, static_cast<uint8_t>(q));
        return ret(ctx, 1);
    }
    if (format == 0x600) {
        g.st8(out + 1u, static_cast<uint8_t>(pixel >> 8));
        g.st8(out + 3u, 0xFF);
        g.st8(out + 2u, static_cast<uint8_t>(pixel >> 16));
        g.st8(out, static_cast<uint8_t>(pixel));
        return ret(ctx, 1);
    }
    return ret(ctx, 0);
}
} // namespace fn_00240750

// ===== 0x240838 RasterFormatFlags (was 00240838_RasterFormatFlags.cpp) =====
// 0x240838 RasterFormatFlags(raster): picks raster format flags. kind = 0x24F7B0(); fills a stack info block with
// 0x225908(&info, 0x225950()). Start from 0x500, or 0x100 when info +8 is 16 and kind is not 3. Then OR in 0x4000
// for depth (raster +0xC) 4 or 0x2000 for depth 8.
#include "ps2x_decomp.h"
namespace fn_00240838 {
PS2X_DECOMP(0x240838, RasterFormatFlags, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint32_t raster = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24F7B0u);
    const uint64_t kind = reg64(ctx, 2);
    const uint32_t mode = call(rdram, ctx, runtime, 0x225950u);
    const uint32_t info = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x225908u, {info, mode});
    uint32_t flags = 0x500;
    if (g.ld32(info + 8) == 0x10 && (kind ^ 3) != 0)
        flags = 0x100;
    const uint32_t depth = g.ld32(raster + 0xC);
    if (depth == 4)
        flags |= 0x4000;
    else if (depth == 8)
        flags |= 0x2000;
    setReg(ctx, 5, flags);
    ret(ctx, flags);
}
} // namespace fn_00240838

// ===== 0x2408B8 RasterCreateDesc2408B8 (was 002408b8_RasterCreateDesc2408B8.cpp) =====
// 0x2408B8 RasterCreateDesc2408B8(raster, desc, flags): fills a raster's description for the PS2 driver's raster
// create. Width / height from desc +4 / +8, type flags & 7 (+0x20), the other low flags (& 0xF8, +0x21), depth 0.
//   - type 0 (normal): format = flags bits 8-11, or 1 when none.
//   - type 1 (z buffer): format 0.
//   - types 2 / 5 (camera, camera texture): format 5 when the video mode (*(0x6B3498) +8) is 32 bits deep, else 1.
//   - type 4 (texture): format = 0x240838 RasterFormatFlags(desc) >> 8 | flags bits 12 / 15, and the size rounded
//     to powers of two (1 << 0x230310 HighestBitIndex), at most 0x400 each.
// Returns 1; type 3 and types above 5 return 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002408b8 {
PS2X_DECOMP(0x2408B8, RasterCreateDesc2408B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kSave[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t raster = reg(ctx, 4), desc = reg(ctx, 5), flags = reg(ctx, 6);
    const uint32_t type = flags & 7u, highFlags = flags & 0x9000u;
    setReg64(ctx, 16, reg64(ctx, 4)); // s0 / s1 / s3 as the game keeps them (callees save them)
    setReg64(ctx, 17, reg64(ctx, 5));
    setReg64(ctx, 19, highFlags);
    g.st32(raster + 0xCu, g.ld32(desc + 4u));
    g.st8(raster + 0x20u, static_cast<uint8_t>(type));
    g.st32(raster + 0x10u, g.ld32(desc + 8u));
    g.st8(raster + 0x21u, static_cast<uint8_t>(flags & 0xF8u));
    g.st32(raster + 0x14u, 0);
    uint32_t result = 1;
    // a size rounded to a power of two (its top bit), at most 0x400
    auto powerOfTwo = [&](uint32_t at, uint32_t from)
    {
        const uint32_t size = 1u << (call(rdram, ctx, runtime, 0x230310u, {g.ld32(from)}) & 31u);
        g.st32(at, size);
        if (!(static_cast<int32_t>(size) < 0x401))
            g.st32(at, 0x400);
    };
    switch (type)
    {
    case 0:
    {
        const uint32_t format = static_cast<uint32_t>(static_cast<int32_t>(flags & 0xF00u) >> 8);
        g.st8(raster + 0x23u, static_cast<uint8_t>(format));
        if (format == 0)
            g.st8(raster + 0x23u, 1);
        break;
    }
    case 1:
        g.st8(raster + 0x23u, 0);
        break;
    case 2:
    case 5:
        g.st8(raster + 0x23u, g.ld32(g.ld32(0x6B3498u) + 8u) == 0x20u ? 5 : 1);
        break;
    case 4:
    {
        setReg64(ctx, 18, 1); // s2
        const uint32_t format = call(rdram, ctx, runtime, 0x240838u, {desc});
        g.st8(raster + 0x23u, static_cast<uint8_t>((static_cast<int32_t>(format) >> 8) | (highFlags >> 8)));
        powerOfTwo(raster + 0xCu, desc + 4u);
        powerOfTwo(raster + 0x10u, desc + 8u);
        break;
    }
    default: // 3, 6, 7
        result = 0;
        break;
    }
    for (int i = 0; i < 4; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002408b8

// ===== 0x240A00 ImageSetFromRaster240A00 (was 00240a00_ImageSetFromRaster240A00.cpp) =====
// 0x240A00 ImageSetFromRaster240A00(image, raster): RwImageSetFromRaster for the PS2 driver: copies the raster's
// pixels into the image, converting them. The raster is locked for reading (0x2287C8(raster, 0, 2)) unless byte +0x22
// bit 1 says it already is, and a palettized raster's palette too (0x2284C0(raster, 2)) unless bit 3; both are
// unlocked again at the end (0x228340 / 0x2282C0). Returns 1, or 0 for a combination it cannot convert.
// - 4-bit image: a PAL4 raster (format byte +0x23 bit 0x40): the 16 palette colours converted to RGBA (palette format
//   +0x23 & 0xF: 1 = 1555, 5 = 8888, else left), the pixels unpacked to one index per byte (low nibble first, the
//   raster's x +0x1C giving the starting nibble).
// - 8-bit image: the same for a PAL4 raster; a PAL8 raster (bit 0x20): its 256 colours converted in the GS's CSM1
//   order (index bits 3 / 4 swapped through the table at 0x6AB3A0), the rows copied (0x1D7F70).
// - 32-bit image: by format (+0x23 & 0x6F, the game's switch table at 0x6AB3D0): PAL4 / PAL8 with 1555 or 8888
//   palettes looked up per pixel, 1555, 888 and 8888 pixels converted.
// 1555 -> RGBA: +2 = (c >> 7) & 0xF8, +1 = (c >> 2) & 0xF8, +0 = (c << 3) & 0xF8, +3 = 0xFF if bit 15 else 0;
// 8888 -> RGBA: bytes 2, 1, 0 kept, alpha = (c & 0xFF000000) / 0x808080 (the PS2's 0-0x80 alpha doubled).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00240a00 {
PS2X_DECOMP(0x240A00, ImageSetFromRaster240A00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    for (int i = 0; i < 7; ++i) // s0 at 0x70 ... s6 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (7 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto R = [&](int n, uint32_t v) { setReg(ctx, n, v); };
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 7; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (7 - i))], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        R(2, result);
        ctx->pc = reg(ctx, 31);
    };
    constexpr uint32_t kCsm1 = 0x6AB3A0u; // index bits 3 / 4 swapped: (i & 0xE7) | kCsm1[(i >> 3) & 3]
    // a 1555 colour into RGBA at dst; the registers named as the game's loop leaves them
    auto put1555 = [&](uint32_t c, uint32_t dst, int rR, int rG, int rB, int rA, uint32_t alphaOn) {
        const uint32_t r = (c >> 7) & 0xF8u, gr = (c >> 2) & 0xF8u, b = (c << 3) & 0xFFFFFFF8u;
        g.st8(dst + 2u, static_cast<uint8_t>(r));
        g.st8(dst + 1u, static_cast<uint8_t>(gr));
        g.st8(dst + 0u, static_cast<uint8_t>(b));
        g.st8(dst + 3u, (c & 0x8000u) ? static_cast<uint8_t>(alphaOn) : 0u);
        R(rR, r);
        R(rG, gr);
        R(rB, b);
        R(rA, c & 0x8000u);
    };
    // an 8888 colour into RGBA at dst
    auto put8888 = [&](uint32_t c, uint32_t dst, int rHi, int rMid, int rQ) {
        const uint32_t q = (c & 0xFF000000u) / 0x808080u;
        ctx->lo = sext(q);
        ctx->hi = sext((c & 0xFF000000u) % 0x808080u);
        g.st8(dst + 2u, static_cast<uint8_t>(c >> 16));
        g.st8(dst + 1u, static_cast<uint8_t>(c >> 8));
        g.st8(dst + 0u, static_cast<uint8_t>(c));
        g.st8(dst + 3u, static_cast<uint8_t>(q));
        R(rHi, c >> 16);
        R(rMid, c >> 8);
        R(rQ, q);
    };
    auto csm1 = [&](uint32_t i) { return (i & 0xE7u) | g.ld32(kCsm1 + ((i >> 1) & 0xCu)); };

    const uint32_t image = reg(ctx, 4), raster = reg(ctx, 5);
    setReg64(ctx, 17, reg64(ctx, 5));
    setReg64(ctx, 20, reg64(ctx, 4));
    const uint32_t wasLocked = (g.ld8(raster + 0x22u) & 2u) != 0 ? 1u : 0u;
    R(21, wasLocked);
    R(22, 0);
    uint32_t paletteWasLocked = 0;
    if (!wasLocked)
    {
        call(rdram, ctx, runtime, 0x2287C8u, {raster, 0u, 2u});
        if (reg(ctx, 2) == 0)
            return finish(0);
    }
    if (g.ld8(raster + 0x23u) & 0x60u)
    {
        paletteWasLocked = (g.ld8(raster + 0x22u) & 8u) != 0 ? 1u : 0u;
        R(22, paletteWasLocked);
        if (!paletteWasLocked)
        {
            call(rdram, ctx, runtime, 0x2284C0u, {raster, 2u});
            if (reg(ctx, 2) == 0)
                return finish(0);
        }
    }
    auto cleanup = [&](uint32_t result) { // unlock what this locked
        R(2, g.ld8(raster + 0x23u) & 0x60u);
        if ((g.ld8(raster + 0x23u) & 0x60u) && !paletteWasLocked)
            call(rdram, ctx, runtime, 0x228340u, {raster});
        if (!wasLocked)
            call(rdram, ctx, runtime, 0x2282C0u, {raster});
        finish(result);
    };

    const uint32_t depth = g.ld32(image + 0xCu);
    R(3, depth);
    R(2, 8);
    uint32_t src = g.ld32(raster + 4u), dst = g.ld32(image + 0x14u);
    const uint32_t imagePalette = g.ld32(image + 0x18u);
    R(18, src);
    R(19, dst);
    R(7, imagePalette);
    auto nextRow = [&](uint32_t row) { // the row pointers stepped by the strides
        R(4, g.ld32(image + 0x10u));
        R(16, row);
        R(3, g.ld32(raster + 0x18u));
        R(2, static_cast<int32_t>(row) < static_cast<int32_t>(g.ld32(raster + 0x10u)) ? 1u : 0u);
        dst += g.ld32(image + 0x10u);
        R(19, dst);
        src += g.ld32(raster + 0x18u);
        R(18, src);
    };
    // the 16 colours of a PAL4 palette, for 4- and 8-bit images
    auto palette16 = [&](uint32_t format) {
        R(2, 1);
        R(3, format);
        if (format == 1u)
        {
            uint32_t from = g.ld32(raster + 8u), to = imagePalette;
            R(10, 0xFFFFFFF8u);
            R(9, 0xFF);
            for (int32_t i = 15; i >= 0; --i)
            {
                put1555(g.ld16(from), to, 2, 4, 5, 3, 0xFFu);
                to += 4u;
                from += 2u;
            }
            R(8, 0xFFFFFFFFu);
            R(6, from);
            R(7, to);
            return;
        }
        R(2, 5);
        R(6, 0x800000u);
        if (format == 5u)
        {
            uint32_t from = g.ld32(raster + 8u), to = imagePalette;
            R(11, 0xFF000000u);
            R(6, 0x808080u);
            R(10, 0);
            for (int32_t i = 15; i >= 0; --i)
            {
                const uint32_t c = g.ld32(from);
                R(4, c);
                from += 4u;
                put8888(c, to, 5, 2, 3);
                to += 4u;
            }
            R(8, 0xFFFFFFFFu);
            R(9, from);
            R(7, to);
        }
    };
    // index rows: one 4-bit index per byte
    auto unpackRows = [&] {
        const uint32_t height = g.ld32(raster + 0x10u);
        R(2, height);
        R(16, 0);
        if (static_cast<int32_t>(height) <= 0)
            return;
        for (uint32_t row = 0; static_cast<int32_t>(row) < static_cast<int32_t>(g.ld32(raster + 0x10u));)
        {
            R(11, row + 1u);
            uint32_t from = src, to = dst, x = 0;
            R(4, from);
            R(3, to);
            R(8, 0);
            R(2, g.ld32(raster + 0xCu));
            while (static_cast<int32_t>(x) < static_cast<int32_t>(g.ld32(raster + 0xCu)))
            {
                uint32_t v;
                if (((x + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(raster + 0x1Cu)))) & 1u) == 0)
                    v = g.ld8(from) & 0xFu;
                else
                    v = g.ld8(from++) >> 4;
                g.st8(to, static_cast<uint8_t>(v));
                ++x;
                ++to;
                R(8, x);
                R(4, from);
                R(3, to);
                R(2, static_cast<int32_t>(x) < static_cast<int32_t>(g.ld32(raster + 0xCu)) ? 1u : 0u);
            }
            row = row + 1u;
            nextRow(row);
        }
    };

    if (depth == 4u || depth == 8u)
    {
        const uint32_t format = g.ld8(raster + 0x23u);
        if (depth == 8u)
            R(4, format);
        R(3, depth == 8u ? format & 0x60u : format);
        if (depth == 8u && (format & 0x60u) == 0x20u)
        {
            // PAL8: 256 colours in CSM1 order, then the rows as they are
            const uint32_t pf = format & 0xFu;
            R(3, pf);
            R(2, 1);
            if (pf == 1u)
            {
                const uint32_t from = g.ld32(raster + 8u);
                uint32_t to = imagePalette;
                R(6, from);
                R(11, kCsm1);
                R(10, 0xFFFFFFF8u);
                R(9, 0xFF);
                for (uint32_t i = 0; i < 0x100u; ++i)
                {
                    put1555(g.ld16(csm1(i) * 2u + from), to, 3, 2, 5, 4, 0xFFu);
                    to += 4u;
                }
                R(8, 0x100);
                R(2, 0);
                R(7, to);
            }
            else if (pf == 5u)
            {
                const uint32_t from = g.ld32(raster + 8u);
                uint32_t to = imagePalette;
                R(9, 0x808080u);
                R(10, from);
                R(13, kCsm1);
                R(12, 0xFF000000u);
                R(11, 0);
                for (uint32_t i = 0; i < 0x100u; ++i)
                {
                    const uint32_t c = g.ld32(csm1(i) * 4u + from);
                    R(2, c);
                    put8888(c, to, 5, 3, 4);
                    to += 4u;
                }
                R(8, 0x100);
                R(6, 0);
                R(7, to);
            }
            else
                R(2, 0x6B0000u);
            const uint32_t height = g.ld32(raster + 0x10u);
            R(2, height);
            R(16, 0);
            for (uint32_t row = 0; static_cast<int32_t>(row) < static_cast<int32_t>(row == 0 ? height : g.ld32(raster + 0x10u));)
            {
                ++row;
                R(16, row);
                call(rdram, ctx, runtime, 0x1D7F70u, {dst, src, g.ld32(raster + 0xCu)});
                R(3, g.ld32(image + 0x10u));
                R(4, g.ld32(raster + 0x18u));
                R(2, static_cast<int32_t>(row) < static_cast<int32_t>(g.ld32(raster + 0x10u)) ? 1u : 0u);
                dst += g.ld32(image + 0x10u);
                R(19, dst);
                src += g.ld32(raster + 0x18u);
                R(18, src);
            }
            return cleanup(1);
        }
        if (depth == 4u ? (format & 0x40u) == 0 : (format & 0x60u) != 0x40u)
        {
            R(2, 1);
            return cleanup(0);
        }
        // PAL4
        palette16(format & 0xFu);
        unpackRows();
        return cleanup(1);
    }
    if (depth != 32u)
        return cleanup(0);

    // a 32-bit image
    const uint32_t height = g.ld32(raster + 0x10u);
    R(2, height);
    R(16, 0);
    uint32_t format = g.ld8(raster + 0x23u);
    R(10, format);
    R(5, height);
    for (uint32_t row = 0; static_cast<int32_t>(row) < static_cast<int32_t>(height);)
    {
        const uint32_t kind = format & 0x6Fu;
        R(3, kind);
        R(2, kind < 0x46u ? 1u : 0u);
        R(6, dst);
        const uint32_t width = g.ld32(raster + 0xCu);
        auto pixels = [&] { return static_cast<int32_t>(g.ld32(raster + 0xCu)); };
        const int32_t x0 = static_cast<int16_t>(g.ld16(raster + 0x1Cu));
        uint32_t to = dst, x = 0;
        bool known = true;
        auto endPixel = [&] {
            ++x;
            to += 4u;
            R(8, x);
            R(6, to);
            R(2, static_cast<int32_t>(x) < pixels() ? 1u : 0u);
        };
        switch (kind)
        {
        case 0x40: // PAL4, 1555 palette
        case 0x41:
        {
            const uint32_t palette = g.ld32(raster + 8u);
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(9, palette);
            R(7, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(12, 0xFFFFFFF8u);
            R(10, 0xFF);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t index = ((x + static_cast<uint32_t>(x0)) & 1u) == 0 ? g.ld8(from) & 0xFu : g.ld8(from++) >> 4;
                R(7, from);
                put1555(g.ld16(index * 2u + palette), to, 3, 2, 4, 5, 0xFFu);
                endPixel();
            }
            break;
        }
        case 0x45: // PAL4, 8888 palette
        {
            const uint32_t palette = g.ld32(raster + 8u);
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(12, palette);
            R(9, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(7, 0x808080u);
            R(13, 0xFF000000u);
            R(10, 0);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t index = ((x + static_cast<uint32_t>(x0)) & 1u) == 0 ? g.ld8(from) & 0xFu : g.ld8(from++) >> 4;
                R(9, from);
                const uint32_t c = g.ld32(index * 4u + palette);
                R(5, c);
                put8888(c, to, 4, 2, 3);
                endPixel();
            }
            break;
        }
        case 0x20: // PAL8, 1555 palette
        case 0x21:
        {
            const uint32_t palette = g.ld32(raster + 8u);
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(9, palette);
            R(7, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(13, 0xFFFFFFF8u);
            R(12, kCsm1);
            R(10, 0xFF);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t index = g.ld8(from++);
                R(7, from);
                put1555(g.ld16(csm1(index) * 2u + palette), to, 4, 3, 5, 2, 0xFFu);
                endPixel();
            }
            break;
        }
        case 0x25: // PAL8, 8888 palette
        {
            const uint32_t palette = g.ld32(raster + 8u);
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(12, palette);
            R(9, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(7, 0x808080u);
            R(14, kCsm1);
            R(13, 0xFF000000u);
            R(10, 0);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t index = g.ld8(from++);
                R(9, from);
                const uint32_t c = g.ld32(csm1(index) * 4u + palette);
                R(5, c);
                put8888(c, to, 3, 2, 4);
                endPixel();
            }
            break;
        }
        case 0x00: // 1555
        case 0x01:
        {
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(7, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(10, 0xFFFFFFF8u);
            R(9, 0xFF);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t c = g.ld16(from);
                from += 2u;
                R(7, from);
                put1555(c, to, 3, 4, 5, 2, 0xFFu);
                endPixel();
            }
            break;
        }
        case 0x06: // 888
        {
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(7, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(9, 0xFF);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t c = g.ld8(from) | (g.ld8(from + 1u) << 8) | (g.ld8(from + 2u) << 16);
                g.st8(to + 3u, 0xFFu);
                R(4, g.ld8(from + 2u) << 16);
                from += 3u;
                R(7, from);
                g.st8(to + 1u, static_cast<uint8_t>(c >> 8));
                g.st8(to + 2u, static_cast<uint8_t>(c >> 16));
                g.st8(to + 0u, static_cast<uint8_t>(c));
                R(3, c);
                R(5, c >> 16);
                endPixel();
            }
            break;
        }
        case 0x05: // 8888
        {
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(9, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(7, 0x808080u);
            R(12, 0xFF000000u);
            R(10, 0);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t c = g.ld32(from);
                from += 4u;
                R(9, from);
                R(4, c);
                put8888(c, to, 5, 2, 3);
                endPixel();
            }
            break;
        }
        default:
            if (kind < 0x46u) // through the table to its default label
            {
                R(2, 0x6AB3D0u);
                R(3, 0x6AB3D0u + 4u * kind);
                R(4, 0x24138Cu);
            }
            known = false;
            break;
        }
        if (!known)
            return cleanup(0);
        if (static_cast<int32_t>(width) > 0)
        {
            format = g.ld8(raster + 0x23u);
            R(10, format);
            R(5, g.ld32(raster + 0x10u));
        }
        row = row + 1u;
        R(2, g.ld32(image + 0x10u));
        R(16, row);
        R(3, g.ld32(raster + 0x18u));
        R(4, static_cast<int32_t>(row) < static_cast<int32_t>(reg(ctx, 5)) ? 1u : 0u);
        dst += g.ld32(image + 0x10u);
        R(19, dst);
        src += g.ld32(raster + 0x18u);
        R(18, src);
        if (static_cast<int32_t>(row) >= static_cast<int32_t>(reg(ctx, 5)))
            break;
    }
    cleanup(1);
}
} // namespace fn_00240a00

// ===== 0x241448 PaletteToRaster241448 (was 00241448_PaletteToRaster241448.cpp) =====
// 0x241448 PaletteToRaster241448(raster, palette) (fills a palettised raster's CLUT, at raster +8, from 8-bit RGBA
// entries): by the raster format (+0x23 & 0x6F): PAL4 1555 (0x40 / 0x41) or 8888 (0x45) take 16 entries in order;
// PAL8 1555 (0x20 / 0x21) or 8888 (0x25) take 256 with the GS CSM1 order (entry i comes from palette index
// (i & 0xE7) | swap[(i >> 3) & 3], the swap table 0, 0x10, 8, 0x18 at 0x6AB3A0, so bits 3 and 4 trade places).
// 1555 keeps the top 5 bits of each colour and alpha bit 7; 8888 keeps the colours, alpha * 0x808081 >> 24 (about
// half). The CLUT is then written back from the cache (0x321B90). Other formats do nothing.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00241448 {
PS2X_DECOMP(0x241448, PaletteToRaster241448, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint64_t raster64 = reg64(ctx, 4);
    const uint32_t raster = static_cast<uint32_t>(raster64), palette = reg(ctx, 5);
    auto to16 = [&](uint32_t e)
    {
        const uint32_t r = g.ld8(e), gr = g.ld8(e + 1u), b = g.ld8(e + 2u), a = g.ld8(e + 3u);
        return static_cast<uint16_t>((r >> 3) | ((gr << 2) & 0x3E0u) | ((b << 7) & 0x7C00u) | ((a << 8) & 0x8000u));
    };
    auto to32 = [&](uint32_t e)
    {
        const uint32_t r = g.ld8(e), gr = g.ld8(e + 1u), b = g.ld8(e + 2u), a = g.ld8(e + 3u);
        return (b << 16) | (gr << 8) | r | ((a * 0x808081u) & 0xFF000000u);
    };
    auto writeBack = [&](uint32_t bytes) // 0x321B90(clut, clut + bytes - 1)
    {
        const uint32_t clut = g.ld32(raster + 8u);
        setReg64(ctx, 11, raster64);
        call(rdram, ctx, runtime, 0x321B90u, {clut, clut + bytes - 1u});
        finish(reg64(ctx, 2));
    };
    const uint32_t swap = 0x6AB3A0u;

    const uint32_t format = g.ld8(raster + 0x23u) & 0x6Fu;
    switch (format)
    {
    case 0x40: case 0x41: // PAL4 1555
    {
        uint32_t out = g.ld32(raster + 8u);
        for (uint32_t k = 0; k < 16; ++k, out += 2u)
            g.st16(out, to16(palette + 4u * k));
        setReg64(ctx, 6, sext(palette + 0x40u));
        setReg64(ctx, 7, sext(g.ld32(raster + 8u)));
        setReg64(ctx, 8, ~0ull);
        return writeBack(0xA0u);
    }
    case 0x45: // PAL4 8888
    {
        uint32_t out = g.ld32(raster + 8u);
        for (uint32_t k = 0; k < 16; ++k, out += 4u)
            g.st32(out, to32(palette + 4u * k));
        setReg64(ctx, 6, sext(palette + 0x40u));
        setReg64(ctx, 7, sext(g.ld32(raster + 8u)));
        setReg64(ctx, 8, ~0ull);
        setReg64(ctx, 9, 0x808081u);
        setReg64(ctx, 10, 0xFFFFFFFFFF000000ull);
        return writeBack(0xC0u);
    }
    case 0x20: case 0x21: case 0x25: // PAL8, CSM1 order
    {
        const bool full = format == 0x25u;
        uint32_t out = g.ld32(raster + 8u);
        uint32_t e = 0;
        for (uint32_t i = 0; i < 0x100u; ++i)
        {
            e = palette + 4u * ((i & 0xE7u) | g.ld32(swap + ((static_cast<uint32_t>(static_cast<int32_t>(i) >> 1)) & 0xCu)));
            if (full)
            {
                g.st32(out, to32(e));
                out += 4u;
            }
            else
            {
                g.st16(out, to16(e));
                out += 2u;
            }
        }
        setReg64(ctx, 6, full ? g.ld8(e) : (g.ld8(e + 3u) << 8) & 0x8000u);
        setReg64(ctx, 7, 0);
        setReg64(ctx, 8, 0x100u);
        setReg64(ctx, 9, sext(g.ld32(raster + 8u)));
        setReg64(ctx, 10, full ? 0x808081u : swap);
        return writeBack(full ? 0x480u : 0x280u);
    }
    default:
        finish(format - 0x20u < 0x26u ? 0x6AB4F0u : format);
    }
}
} // namespace fn_00241448

// ===== 0x2416A0 UploadMipLevel2416A0 (was 002416a0_UploadMipLevel2416A0.cpp) =====
// 0x2416A0 UploadMipLevel(level, source): with a 0x4000-byte work image on the stack (0x22D1C0(&work, source)
// prepares it; 0 = return 0): 0x22BEF0(&work, source) with scale 1.0, 0x22CB00(&table, 1 << level->shift (+0x14),
// &work) into the table at sp+0x4010, 0x22CDD0(level->pixels (+4), width (+0x18), shift, 1, &work, source),
// flushes the pixels' cache lines (0x321B90(pixels, pixels + width * height (+0x10) + 0x7F)), applies the table
// (0x241448(level, &table)) and frees the work image (0x22D348). Returns 1.
#include "ps2x_decomp.h"
namespace fn_002416a0 {
PS2X_DECOMP(0x2416A0, UploadMipLevel2416A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x4470); // the game's stack frame: callees see the same stack addresses
    const uint32_t level = arg(ctx, 0), source = arg(ctx, 1);
    const uint32_t work = stackFrame.at(0), table = stackFrame.at(0x4010);
    const uint32_t colours = 1u << (g.ld32(level + 0x14u) & 31u);
    if (call(rdram, ctx, runtime, 0x22D1C0u, {work}) == 0)
        return ret(ctx, 0);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x22BEF0u, {work, source});
    call(rdram, ctx, runtime, 0x22CB00u, {table, colours, work});
    const uint32_t pixels = g.ld32(level + 4u);
    call(rdram, ctx, runtime, 0x22CDD0u,
         {pixels, g.ld32(level + 0x18u), g.ld32(level + 0x14u), 1, work, source});
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(level + 0x18u))) *
                            static_cast<int32_t>(g.ld32(level + 0x10u));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    call(rdram, ctx, runtime, 0x321B90u, {pixels, static_cast<uint32_t>(product) + pixels + 0x7Fu});
    call(rdram, ctx, runtime, 0x241448u, {level, table});
    call(rdram, ctx, runtime, 0x22D348u, {work});
    return ret(ctx, 1);
}
} // namespace fn_002416a0

// ===== 0x241780 CopyImageToRaster241780 (was 00241780_CopyImageToRaster241780.cpp) =====
// 0x241780 CopyImageToRaster241780(raster, image): copies an image's pixels into a locked raster by the raster's
// palette type (byte +0x23 & 0x60). PAL4 (0x40): a 4-bit image is packed two pixels a byte (0x241448(raster)
// first; the nibble order follows the raster's x offset at +0x1C), an 8- or 32-bit image goes to 0x2416A0(raster,
// image). PAL8 (0x20): a 4- or 8-bit image is copied row by row (0x241448, then 0x1D7F70 per row), a 32-bit one
// goes to 0x2416A0. Rows advance by the image stride (+0x10) and the raster stride (+0x18). Returns 1, 0x2416A0's
// result, or 0 for any other type / depth.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00241780 {
PS2X_DECOMP(0x241780, CopyImageToRaster241780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t raster = arg(ctx, 0), image = arg(ctx, 1);
    const uint32_t type = g.ld8(raster + 0x23u) & 0x60u;
    const uint32_t palette = g.ld32(image + 0x18u);
    uint32_t to = g.ld32(raster + 4u);
    uint32_t from = g.ld32(image + 0x14u);
    setReg(ctx, 5, palette);
    setReg64(ctx, 6, 0x20u);

    auto other = [&]() { return (static_cast<void>(call(rdram, ctx, runtime, 0x2416A0u, {raster, image})), retVoid(ctx)); };
    auto copyRows = [&]()
    {
        call(rdram, ctx, runtime, 0x241448u, {raster});
        for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(image + 8u)); ++row)
        {
            call(rdram, ctx, runtime, 0x1D7F70u, {to, from, g.ld32(image + 4u)});
            from += g.ld32(image + 0x10u);
            to += g.ld32(raster + 0x18u);
        }
        return ret(ctx, 1);
    };
    const int32_t depth = static_cast<int32_t>(g.ld32(image + 0xCu));

    if (type == 0x20u)
    {
        if (depth == 8 || depth == 4)
            return copyRows();
        if (depth == 0x20)
            return other();
        return ret(ctx, 0);
    }
    if (type != 0x40u)
        return ret(ctx, 0);
    if (depth == 8 || depth == 0x20)
        return other();
    if (depth != 4)
        return ret(ctx, 0);

    call(rdram, ctx, runtime, 0x241448u, {raster});
    for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(image + 8u)); ++row)
    {
        uint32_t out = to, in = from;
        for (int32_t x = 0; x < static_cast<int32_t>(g.ld32(image + 4u)); ++x, ++in)
        {
            const uint32_t phase = static_cast<uint32_t>(x) + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(raster + 0x1Cu))));
            const uint32_t old = g.ld8(out);
            if (phase & 1u)
            {
                g.st8(out, static_cast<uint8_t>(old & 0xFu));
                g.st8(out, static_cast<uint8_t>((old & 0xFu) | ((g.ld8(in) & 0xFu) << 4)));
                ++out;
            }
            else
            {
                g.st8(out, static_cast<uint8_t>(old & 0xF0u));
                g.st8(out, static_cast<uint8_t>((old & 0xF0u) | (g.ld8(in) & 0xFu)));
            }
        }
        from += g.ld32(image + 0x10u);
        to += g.ld32(raster + 0x18u);
    }
    return ret(ctx, 1);
}
} // namespace fn_00241780

// ===== 0x2419D0 RasterSetFromImage2419D0 (was 002419d0_RasterSetFromImage2419D0.cpp) =====
// 0x2419D0 RasterSetFromImage2419D0(raster, image) (fills a non-palette raster from an image, row by row): the raster
// has +4 pixels, +0xC width, +0x10 height, +0x18 stride and the format in +0x23 (& 0x6F: 0 / 1 = 1555 16-bit,
// 5 = 8888 32-bit, 6 = 888 24-bit, anything else fails); the image +0xC depth, +0x10 stride, +0x14 pixels and +0x18
// palette. A 4- or 8-bit image goes through its palette (one index byte per pixel), and after each row the row's
// cache lines are written back (0x321B90(row, row + stride + 0x7F)); a 32-bit image is read directly (4 bytes a
// pixel). 16-bit pixels keep the top 5 bits of each colour and alpha bit 7; 24-bit ones are the three colour bytes;
// 32-bit ones keep the colours, with alpha * 0x808081 >> 24 (about half). Other depths return 0; done returns 1.
// The raster's width, height and format are read again as the game does (each pixel / row), so rows that overlap the
// raster's header behave the same.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002419d0 {
PS2X_DECOMP(0x2419D0, RasterSetFromImage2419D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    static const uint32_t kAt[6] = {0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 6; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ret(ctx, v0);
    };
    const uint32_t raster = reg(ctx, 4), image = reg(ctx, 5);
    auto width = [&]() { return static_cast<int32_t>(g.ld32(raster + 0xCu)); };
    auto height = [&]() { return static_cast<int32_t>(g.ld32(raster + 0x10u)); };
    auto format = [&]() { return g.ld8(raster + 0x23u) & 0x6Fu; };
    // 1555 from 8-bit r, g, b, a
    auto to16 = [](uint32_t r, uint32_t gr, uint32_t b, uint32_t a)
    {
        return static_cast<uint16_t>((r >> 3) | ((gr << 2) & 0x3E0u) | ((b << 7) & 0x7C00u) | ((a << 8) & 0x8000u));
    };
    auto to32 = [](uint32_t r, uint32_t gr, uint32_t b, uint32_t a)
    {
        return (b << 16) | (gr << 8) | r | ((a * 0x808081u) & 0xFF000000u);
    };
    const int32_t depth = static_cast<int32_t>(g.ld32(image + 0xCu));
    uint32_t dst = g.ld32(raster + 4u);
    uint32_t src = g.ld32(image + 0x14u);

    if (depth == 4 || depth == 8) // through the palette
    {
        const uint32_t palette = g.ld32(image + 0x18u);
        // what the register arguments a2-t3 hold at each write-back call
        uint64_t a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10);
        const uint64_t t3 = reg64(ctx, 11);
        if (height() <= 0)
            return finish(1);
        int32_t row = 0;
        do
        {
            const uint32_t fmt = format();
            uint32_t n = 0;
            if (fmt == 5)
            {
                t0 = sext(dst);
                if (width() > 0)
                {
                    t1 = 0x808081u;
                    t2 = 0xFFFFFFFFFF000000ull;
                    do
                    {
                        const uint32_t e = palette + 4u * g.ld8(src + n);
                        ++n;
                        a2 = g.ld8(e);
                        g.st32(static_cast<uint32_t>(t0), to32(g.ld8(e), g.ld8(e + 1u), g.ld8(e + 2u), g.ld8(e + 3u)));
                        t0 = sext(static_cast<uint32_t>(t0) + 4u);
                    } while (static_cast<int32_t>(n) < width());
                }
            }
            else if (fmt == 6)
            {
                a2 = sext(dst);
                if (width() > 0)
                {
                    t0 = 0xFFFFFFFF80000000ull;
                    do
                    {
                        const uint32_t e = palette + 4u * g.ld8(src + n);
                        ++n;
                        const uint32_t at = static_cast<uint32_t>(a2);
                        const uint8_t r = g.ld8(e), gr = g.ld8(e + 1u), b = g.ld8(e + 2u);
                        g.st8(at, r);
                        g.st8(at + 1u, gr);
                        g.st8(at + 2u, b);
                        a2 = sext(at + 3u);
                    } while (static_cast<int32_t>(n) < width());
                }
            }
            else if (fmt < 2)
            {
                t0 = sext(dst);
                if (width() > 0)
                    do
                    {
                        const uint32_t e = palette + 4u * g.ld8(src + n);
                        ++n;
                        const uint32_t a = g.ld8(e + 3u);
                        a2 = (a << 8) & 0x8000u;
                        g.st16(static_cast<uint32_t>(t0), to16(g.ld8(e), g.ld8(e + 1u), g.ld8(e + 2u), a));
                        t0 = sext(static_cast<uint32_t>(t0) + 2u);
                    } while (static_cast<int32_t>(n) < width());
            }
            else
                return finish(0);
            a3 = n;
            const uint32_t stride = g.ld32(raster + 0x18u);
            setReg64(ctx, 6, a2);
            setReg64(ctx, 7, a3);
            setReg64(ctx, 8, t0);
            setReg64(ctx, 9, t1);
            setReg64(ctx, 10, t2);
            setReg64(ctx, 11, t3);
            call(rdram, ctx, runtime, 0x321B90u, {dst, dst + stride + 0x7Fu}); // write the row back from the cache
            ++row;
            dst += g.ld32(raster + 0x18u);
            src += g.ld32(image + 0x10u);
        } while (row < height());
        return finish(1);
    }
    if (depth != 0x20)
        return finish(0);

    int32_t rows = height(); // t1: read again only after a row with pixels
    if (rows <= 0)
        return finish(1);
    int32_t row = 0;
    do
    {
        const uint32_t fmt = format();
        uint32_t at = src;
        if (fmt == 5)
        {
            if (width() > 0)
            {
                uint32_t out = dst, n = 0;
                do
                {
                    ++n;
                    g.st32(out, to32(g.ld8(at), g.ld8(at + 1u), g.ld8(at + 2u), g.ld8(at + 3u)));
                    at += 4u;
                    out += 4u;
                } while (static_cast<int32_t>(n) < width());
                rows = height();
            }
        }
        else if (fmt == 6)
        {
            if (width() > 0)
            {
                uint32_t out = dst, n = 0;
                do
                {
                    ++n;
                    const uint8_t r = g.ld8(at), gr = g.ld8(at + 1u), b = g.ld8(at + 2u);
                    g.st8(out, r);
                    g.st8(out + 1u, gr);
                    g.st8(out + 2u, b);
                    at += 4u;
                    out += 3u;
                } while (static_cast<int32_t>(n) < width());
                rows = height();
            }
        }
        else if (fmt < 2)
        {
            if (width() > 0)
            {
                uint32_t out = dst, n = 0;
                do
                {
                    ++n;
                    g.st16(out, to16(g.ld8(at), g.ld8(at + 1u), g.ld8(at + 2u), g.ld8(at + 3u)));
                    at += 4u;
                    out += 2u;
                } while (static_cast<int32_t>(n) < width());
                rows = height();
            }
        }
        else
            return finish(0);
        ++row;
        dst += g.ld32(raster + 0x18u);
        src += g.ld32(image + 0x10u);
    } while (row < rows);
    finish(1);
}
} // namespace fn_002419d0

// ===== 0x241E30 RasterSetImage241E30 (was 00241e30_RasterSetImage241E30.cpp) =====
// 0x241E30 RasterSetImage241E30(raster, image): copies an image into a raster, locking it for the copy. Unless the
// raster is already locked (+0x22 bit 2) it locks it (0x2287C8(raster, 0, 1); failing: return 0). A palettised
// raster (+0x23 bits 5-6) also gets its palette locked (0x2284C0(raster, 1); failing: return 0) unless it already
// is (+0x22 bit 4). Then 0x241780 (palettised formats 0x20 / 0x40) or 0x2419D0 does the copy; the locks it took
// are released again (0x228340 palette, 0x2282C0 raster). Returns the copy's answer.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00241e30 {
PS2X_DECOMP(0x241E30, RasterSetImage241E30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kSave[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint64_t raster = reg64(ctx, 4);
    uint64_t image = reg64(ctx, 5);
    const uint32_t r = reg(ctx, 4);
    const bool wasLocked = (g.ld8(r + 0x22u) & 4u) != 0;
    bool paletteWasLocked = false;
    setReg64(ctx, 16, raster); // s0-s3 as the game keeps them (callees save them)
    setReg64(ctx, 17, image);
    setReg64(ctx, 18, 0);
    setReg64(ctx, 19, wasLocked ? 1 : 0);
    auto callOn = [&](uint32_t fn) // fn(raster, a1 as set)
    {
        setReg64(ctx, 4, raster);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    if (!wasLocked)
    {
        setReg64(ctx, 5, 0);
        setReg64(ctx, 6, 1);
        if (callOn(0x2287C8u) == 0) // lock
            return finish(0);
    }
    if ((g.ld8(r + 0x23u) & 0x60u) != 0)
    {
        paletteWasLocked = (g.ld8(r + 0x22u) & 0x10u) != 0;
        setReg64(ctx, 18, paletteWasLocked ? 1 : 0);
        if (!paletteWasLocked)
        {
            setReg64(ctx, 5, 1);
            if (callOn(0x2284C0u) == 0) // lock the palette
                return finish(0);
        }
    }
    const uint32_t format = g.ld8(r + 0x23u) & 0x60u;
    setReg64(ctx, 5, image);
    image = callOn(format == 0x20u || format == 0x40u ? 0x241780u : 0x2419D0u);
    setReg64(ctx, 17, image);
    if ((g.ld8(r + 0x23u) & 0x60u) != 0 && !paletteWasLocked)
        callOn(0x228340u); // unlock the palette
    if (!wasLocked)
        callOn(0x2282C0u); // unlock
    finish(image);
}
} // namespace fn_00241e30

// ===== 0x241F40 BeginImageUpload241F40 (was 00241f40_BeginImageUpload241F40.cpp) =====
// 0x241F40 BeginImageUpload241F40(rows, width, depth, dest, tex): starts an image upload packet.
// Opens it with 0x22EF58 BeginPacket(0, rows * ((depth + 15) >> 4) + width * depth + 9 + 0xC, or + 0xD when tex
// differs from the last one at gp - 0x7B1C). Then writes at the packet pointer (the word at 0x6B412C; sq, low 4
// address bits ignored, the pointer moved on after each qword):
//   the DMA tag at 0x5C0F70, the GIF tag {0x01000404, 0x11000000}, the qwords at 0x5C1100 and 0x5C1120,
//   the BITBLTBUF qword at 0x5C0F90 after putting ((the 64-bit word at 0x6B3510 | dest) & 0x7FF) into bits 15..25 of
//   its word +4, the qword at 0x5C10F0 or 0x5C10E0 (bit 4 of 0x6B3510 set or not),
//   then (the pointer read again) the DMA tag at 0x5C0F70 and the qword at 0x5C10B0,
//   and when tex is new: {(tex << 32) | 0x50000000, 0}, keeping tex at gp - 0x7B1C.
// Returns 1.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>
namespace fn_00241f40 {
PS2X_DECOMP(0x241F40, BeginImageUpload241F40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t gp = reg(ctx, 28), lastTex = gp - 0x7B1Cu;
    const uint32_t rows = reg(ctx, 4), width = reg(ctx, 5), depth = reg(ctx, 6);
    const uint64_t dest = reg64(ctx, 7), tex = reg64(ctx, 8);
    auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
    auto upper = [&](int n, __m128i v) { std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[n]) + 8, reinterpret_cast<uint8_t *>(&v) + 8, 8); };
    auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
    auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };

    // the packet size
    const uint32_t blocks = (depth + 0xFu) >> 4;
    const uint32_t bytes = mult(width, depth);
    const uint32_t base = mult(rows, blocks) + bytes + 9u;
    const uint64_t changed = sext(g.ld32(lastTex)) ^ tex;
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    setReg(ctx, 2, blocks);
    setReg64(ctx, 9, changed);
    setReg64(ctx, 17, tex);
    setReg64(ctx, 16, dest);
    setReg(ctx, 3, base + 0xDu);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, changed != 0 ? base + 0xDu : base + 0xCu);
    call(rdram, ctx, runtime, 0x22EF58u, {});

    const uint32_t p = g.ld32(kPacket);
    put(p, read128(0x5C0F70u));
    const uint32_t q = p + 0x10u;
    g.st32(kPacket, q);
    put(q, _mm_set_epi64x(0x11000000, 0x01000404));
    g.st32(kPacket, q + 0x10u);
    put(q + 0x10u, read128(0x5C1100u));
    g.st32(kPacket, q + 0x20u);
    put(q + 0x20u, read128(0x5C1120u));
    g.st32(kPacket, q + 0x30u);
    // BITBLTBUF: the destination base
    const uint32_t dbp = static_cast<uint32_t>((g.ld64(0x6B3510u) | (dest & 0xFFFFFFFFu)) & 0x7FFu);
    g.st32(0x5C0F94u, (g.ld32(0x5C0F94u) & 0xFC007FFFu) | (dbp << 15));
    put(q + 0x30u, read128(0x5C0F90u));
    g.st32(kPacket, q + 0x40u);
    const uint32_t sel = (g.ld64(0x6B3510u) & 0x10u) != 0 ? 0x5C10F0u : 0x5C10E0u;
    const __m128i selected = read128(sel);
    put(q + 0x40u, selected);
    g.st32(kPacket, q + 0x50u);

    const uint32_t r = g.ld32(kPacket);
    put(r, read128(0x5C0F70u));
    const uint32_t s = r + 0x10u;
    g.st32(kPacket, s);
    const __m128i tail = read128(0x5C10B0u);
    put(s, tail);
    g.st32(kPacket, s + 0x10u);
    const uint64_t texShifted = tex << 32;
    set128(4, _mm_set_epi64x(0x11000000, static_cast<int64_t>(texShifted)));
    upper(2, tail);
    upper(3, selected);
    setReg(ctx, 3, 0x5C10B0u);
    if (sext(g.ld32(lastTex)) != tex)
    {
        const uint64_t tag = texShifted | 0x50000000u;
        put(s + 0x10u, _mm_set_epi64x(0, static_cast<int64_t>(tag)));
        g.st32(kPacket, s + 0x20u);
        g.st32(lastTex, static_cast<uint32_t>(tex));
        set128(4, _mm_set_epi64x(0, static_cast<int64_t>(tag)));
        setReg64(ctx, 3, 0);
    }
    setReg(ctx, 5, s);
    setReg(ctx, 6, 0x5C0000u);
    setReg(ctx, 7, q);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg(ctx, 2, 1);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00241f40

// ===== 0x242130 UploadVuConstants242130 (was 00242130_UploadVuConstants242130.cpp) =====
// 0x242130 UploadVuConstants242130(matrix, data, count): waits for packet room (0x22EF58(0, n + 3), result not
// used) and appends at the packet pointer (0x6B412C, moved on): a CNT DMA tag for n qwords, the qword at 0x5C10C0,
// a VIF STCYCL 4/4 + UNPACK V4-32 (num rows at VU address 0x3F0, or 0x3F6 when matrix is NULL), then for a
// matrix its 4 rows with the w word replaced by z (as the game packs them) and 2 zero qwords, the 5 qwords at
// 0x5C1070 ... 0x5C10B0, and count qwords copied from data. n = rows + count + 3, rows = 10 (4 without a matrix).
// Returns 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00242130 {
namespace
{
void putQword(uint8_t *rdram, uint32_t addr, uint64_t lo, uint64_t hi)
{
    using namespace ps2x_decomp;
    st<uint64_t>(rdram, addr & ~15u, lo);
    st<uint64_t>(rdram, (addr & ~15u) + 8u, hi);
}
void copyQword(uint8_t *rdram, uint32_t to, uint32_t from)
{
    using namespace ps2x_decomp;
    uint8_t q[16];
    std::memcpy(q, mem(rdram, from & ~15u), 16);
    std::memcpy(mem(rdram, to & ~15u), q, 16);
}
}

PS2X_DECOMP(0x242130, UploadVuConstants242130, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t matrix = arg(ctx, 0);
    uint32_t data = arg(ctx, 1);
    const uint32_t count = arg(ctx, 2);
    const uint32_t rows = (matrix != 0 ? 6u : 0u) + 4u;
    const uint32_t vuAddr = matrix != 0 ? 0x3F0u : 0x3F6u;
    const uint32_t qwc = rows + count + 3u;
    call(rdram, ctx, runtime, 0x22EF58u, {0u, qwc + 2u});

    uint32_t p = g.ld32(0x6B412Cu);
    putQword(rdram, p, qwc | 0x10000000u, 0); // CNT tag
    p += 0x10u;
    copyQword(rdram, p, 0x5C10C0u);
    p += 0x10u;
    const uint64_t unpack = static_cast<uint64_t>((rows << 16) | vuAddr | 0x6C000000u) << 32;
    putQword(rdram, p, 0, unpack | 0x01000404u); // STCYCL 4/4, UNPACK V4-32
    p += 0x10u;
    if (matrix != 0)
    {
        for (uint32_t r = 0; r < 4; ++r)
        {
            const uint32_t row = matrix + 0x10u * r;
            const uint64_t z = g.ld32(row + 8u), y = g.ld32(row + 4u), x = g.ld32(row);
            putQword(rdram, p, x | (y << 32), z | (z << 32));
            p += 0x10u;
        }
        putQword(rdram, p, 0, 0);
        p += 0x10u;
        putQword(rdram, p, 0, 0);
        p += 0x10u;
    }
    for (uint32_t i = 0; i < 5; ++i)
    {
        copyQword(rdram, p, 0x5C1070u + 0x10u * i);
        if (i < 4)
            p += 0x10u;
    }
    p += 0x10u;
    for (uint32_t n = count; n != 0; --n)
    {
        copyQword(rdram, p, data);
        p += 0x10u;
        data += 0x10u;
    }
    g.st32(0x6B412Cu, p);
    return ret(ctx, 1);
}
} // namespace fn_00242130

// ===== 0x242380 PacketAddHeader (was 00242380_PacketAddHeader.cpp) =====
// 0x242380 PacketAddHeader(): adds 4 qwords at the packet pointer (the word at 0x6B412C; sq, low 4 address bits
// ignored): the ones at 0x5C0F70, {0x11000000, 0}, 0x5C0F60 and 0x5C0FF0, updating the pointer after each of the
// first three. Quirk of the original: the final pointer (+0x40) goes to the word at gp-0x6F44 (which in the game is
// 0x6B412C again). v0 = the last qword.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00242380 {
PS2X_DECOMP(0x242380, PacketAddHeader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x6B412Cu);
    WRITE128(p & ~0xFu, READ128(0x5C0F70u));
    g.st32(0x6B412Cu, p + 0x10);
    WRITE128((p + 0x10) & ~0xFu, _mm_set_epi64x(0, 0x11000000));
    g.st32(0x6B412Cu, p + 0x20);
    WRITE128((p + 0x20) & ~0xFu, READ128(0x5C0F60u));
    g.st32(0x6B412Cu, p + 0x30);
    const __m128i last = READ128(0x5C0FF0u);
    WRITE128((p + 0x30) & ~0xFu, last);
    g.st32(reg(ctx, 28) - 0x6F44u, p + 0x40);
    ctx->r[2] = last;
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00242380

// ===== 0x2423F8 LimitedTransferA (was 002423f8_LimitedTransferA.cpp) =====
// 0x2423F8 LimitedTransferA(handler, count, data): count 0 returns 0. Otherwise n = count, but at
// most the limit at gp-0x7B08; calls handler->fn (+0)(3, 0x8, n, 1, handler->word_4, data) and returns n when
// that returned nonzero, else 0.
#include "ps2x_decomp.h"
namespace fn_002423f8 {
PS2X_DECOMP(0x2423F8, LimitedTransferA, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t handler = reg64(ctx, 4), count = reg64(ctx, 5), data = reg64(ctx, 6);
    setReg64(ctx, 2, handler);
    setReg64(ctx, 9, data);
    if (count == 0)
        return ret(ctx, 0);
    const uint32_t h = static_cast<uint32_t>(handler);
    const uint64_t limit = sext(g.ld32(reg(ctx, 28) - 0x7B08u));
    const uint64_t n = limit < count ? limit : count; // sltu on whole registers
    const uint32_t fn = g.ld32(h);
    setReg(ctx, 8, g.ld32(h + 0x4u));
    setReg(ctx, 3, limit < count ? 1 : 0);
    setReg(ctx, 2, fn);
    setReg64(ctx, 6, n);
    setReg(ctx, 4, 3);
    setReg(ctx, 5, 0x8);
    setReg(ctx, 7, 1);
    call(rdram, ctx, runtime, fn);
    const bool ok = reg64(ctx, 2) != 0;
    setReg64(ctx, 3, reg64(ctx, 2));
    setReg64(ctx, 2, ok ? n : 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002423f8

// ===== 0x242460 LimitedTransferB (was 00242460_LimitedTransferB.cpp) =====
// 0x242460 LimitedTransferB(handler, count, data): count 0 returns 0. Otherwise n = count, but at
// most the limit at gp-0x7B08; calls handler->fn (+0)(3, 0x8, n, 1, handler->word_4, data) and returns n when
// that returned nonzero, else 0.
#include "ps2x_decomp.h"
namespace fn_00242460 {
PS2X_DECOMP(0x242460, LimitedTransferB, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t handler = reg64(ctx, 4), count = reg64(ctx, 5), data = reg64(ctx, 6);
    setReg64(ctx, 2, handler);
    setReg64(ctx, 9, data);
    if (count == 0)
        return ret(ctx, 0);
    const uint32_t h = static_cast<uint32_t>(handler);
    const uint64_t limit = sext(g.ld32(reg(ctx, 28) - 0x7B08u));
    const uint64_t n = limit < count ? limit : count; // sltu on whole registers
    const uint32_t fn = g.ld32(h);
    setReg(ctx, 8, g.ld32(h + 0x4u));
    setReg(ctx, 3, limit < count ? 1 : 0);
    setReg(ctx, 2, fn);
    setReg64(ctx, 6, n);
    setReg(ctx, 4, 3);
    setReg(ctx, 5, 0x8);
    setReg(ctx, 7, 1);
    call(rdram, ctx, runtime, fn);
    const bool ok = reg64(ctx, 2) != 0;
    setReg64(ctx, 3, reg64(ctx, 2));
    setReg64(ctx, 2, ok ? n : 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00242460

// ===== 0x2424C8 LimitedTransferC (was 002424c8_LimitedTransferC.cpp) =====
// 0x2424C8 LimitedTransferC(handler, count, data): count 0 returns 0. Otherwise n = count, but at
// most the limit at gp-0x7B04; calls handler->fn (+0)(3, 0xC, n, 5, handler->word_8, data) and returns n when
// that returned nonzero, else 0.
#include "ps2x_decomp.h"
namespace fn_002424c8 {
PS2X_DECOMP(0x2424C8, LimitedTransferC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t handler = reg64(ctx, 4), count = reg64(ctx, 5), data = reg64(ctx, 6);
    setReg64(ctx, 2, handler);
    setReg64(ctx, 9, data);
    if (count == 0)
        return ret(ctx, 0);
    const uint32_t h = static_cast<uint32_t>(handler);
    const uint64_t limit = sext(g.ld32(reg(ctx, 28) - 0x7B04u));
    const uint64_t n = limit < count ? limit : count; // sltu on whole registers
    const uint32_t fn = g.ld32(h);
    setReg(ctx, 8, g.ld32(h + 0x8u));
    setReg(ctx, 3, limit < count ? 1 : 0);
    setReg(ctx, 2, fn);
    setReg64(ctx, 6, n);
    setReg(ctx, 4, 3);
    setReg(ctx, 5, 0xC);
    setReg(ctx, 7, 5);
    call(rdram, ctx, runtime, fn);
    const bool ok = reg64(ctx, 2) != 0;
    setReg64(ctx, 3, reg64(ctx, 2));
    setReg64(ctx, 2, ok ? n : 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002424c8

// ===== 0x242530 InitGsPackets242530 (was 00242530_InitGsPackets242530.cpp) =====
// 0x242530 InitGsPackets242530() (builds the fixed GIF / DMA packets at 0x5C0F40..0x5C1120): the tags and register
// lists are constants; the screen (*(0x6B3498): width +0, height +4) gives the two scales at 0x5C1070 / 0x5C1074,
// size / (2047.9999 - size / 2), and 0x5C10E0..0x5C10FC get the factors 1.00004 / 0.50200. gp - 0x7B04 and gp - 0x7B08
// become the largest n whose packet (12 (n + 1) + 3 ((n + 16) / 16) + 0x20 quads) stays under 0x1FF; then the data
// cache over 0x5C0FC0.. is written back (0x321B90).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00242530 {
PS2X_DECOMP(0x242530, InitGsPackets242530, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const uint32_t kAt[8] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a, lo); st<uint64_t>(rdram, a + 8u, hi); };
    float *f = ctx->f;
    const uint32_t gp = reg(ctx, 28);

    sq(0x5C1110u, 0x1000000Du, 0x6C0D03F000000000ull);
    sq(0x5C1100u, 0x10000003u, 0x6C0303F900000000ull);
    sq(0x5C1000u, 0, 0);
    f[2] = fbits(0x44FFFDFFu); // 2047.9999
    const uint32_t screen = g.ld32(0x6B3498u);
    int32_t size = static_cast<int32_t>(g.ld32(screen));
    f[1] = cvtsw(size);
    f[0] = cvtsw(size >> 1);
    f[0] = sub_s(f[2], f[0]);
    f[1] = div_s(f[1], f[0]);
    g.stf(0x5C1070u, f[1]);
    size = static_cast<int32_t>(g.ld32(screen + 4u));
    sq(0x5C0F90u, 0x3000400000000001ull, 0x412u);
    f[0] = cvtsw(size);
    f[1] = cvtsw(size >> 1);
    sq(0x5C0F60u, 0x10000001u, 0);
    sq(0x5C0F80u, 0x60000001u, 0);
    sq(0x5C0F70u, 0x10000001u, 0);
    f[2] = sub_s(f[2], f[1]);
    f[0] = div_s(f[0], f[2]);
    f[3] = fbits(0x3F008312u); // 0.50200
    f[4] = fbits(0x3F800149u); // 1.00004
    g.stf(0x5C1074u, f[0]);
    sq(0x5C0F50u, 0x1000000Au, 0);
    sq(0x5C0FE0u, 0x1500000011000000ull, 0);
    sq(0x5C0F40u, 0x1700000010000000ull, 0);
    sq(0x5C10C0u, 0, 0x11000000u);
    sq(0x5C10D0u, 0x10000000u, 0);
    sq(0x5C10B0u, 0x020001E103000000ull, 0);
    g.stf(0x5C10ECu, f[3]);
    g.stf(0x5C10F0u, f[3]);
    g.stf(0x5C10FCu, f[3]);
    g.stf(0x5C10E0u, f[4]);
    g.stf(0x5C10E8u, f[4]);
    g.stf(0x5C10F4u, f[3]);
    g.stf(0x5C10F8u, f[3]);
    g.stf(0x5C10E4u, f[4]);

    auto largest = [&](uint32_t at) // counts up while the packet still fits; leaves the last n that did
    {
        g.st32(at, 0);
        uint32_t n;
        for (;;)
        {
            n = g.ld32(at);
            const uint32_t quads = ((n + 0x10u) >> 4) * 3u + 0x20u + (n + 1u) * 12u;
            g.st32(at, n + 1u);
            if (quads >= 0x1FFu)
                break;
        }
        return n;
    };
    g.st32(gp - 0x7B04u, largest(gp - 0x7B04u));
    const uint32_t n2 = largest(gp - 0x7B08u);
    sq(0x5C0FB0u, 0x1100000011000000ull, 0x11000000u);
    sq(0x5C0FF0u, 0x11000000u, 0);
    g.st32(gp - 0x7B08u, n2);
    g.st32(0x5C0FD0u, 0);
    sq(0x5C0FC0u, 0x10000001u, 0x6C0103D401000404ull);
    g.st32(0x5C0FD4u, 0);
    g.st32(0x5C0FD8u, 0);
    g.st32(0x5C0FDCu, 0);
    {
        const uint64_t a2[2] = {0x10000001u, 0x6C0103D401000404ull}, a3[2] = {0x11000000u, 0};
        std::memcpy(&ctx->r[6], a2, 16); // the registers as the game leaves them for the (faked) cache call
        std::memcpy(&ctx->r[7], a3, 16);
        setReg(ctx, 8, n2);
        setReg64(ctx, 9, 0x6C0103D401000404ull);
        setReg(ctx, 10, 0x5C0000u);
        setReg(ctx, 11, 0x5C0FE0u);
    }
    call(rdram, ctx, runtime, 0x321B90u, {0x5C0FC0u, 0x5C105Fu});
    for (int i = 0; i < 8; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
    std::memcpy(&ctx->r[30], &rdram[frame.at(0x10)], 16);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00242530

// ===== 0x2428D0 UploadTwoMatrices2428D0 (was 002428d0_UploadTwoMatrices2428D0.cpp) =====
// 0x2428D0 UploadTwoMatrices2428D0(a0, a1, first, second): when 0x2423F8(a0, 1, a1) agrees, adds to the packet at
// 0x6B412C a DMA tag (0x1000000A with its VIF words), a VIF unpack header, the two 4x4 matrices first and second
// and the quadword at 0x5C0FE0, keeps the end at [gp-0x6F44] and runs 0x242380. Returns 0 when 0x2423F8 says no,
// else what 0x242380 gives. (lq / sq ignore the low 4 address bits, as on the EE.)
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002428d0 {
namespace
{
void copyQword(uint8_t *rdram, uint32_t to, uint32_t from) // lq + sq
{
    std::memmove(ps2x_decomp::mem(rdram, to & ~15u), ps2x_decomp::mem(rdram, from & ~15u), 16);
}
void sq(const ps2x_decomp::Guest &g, uint32_t addr, uint64_t lo, uint64_t hi)
{
    addr &= ~15u;
    g.st64(addr, lo);
    g.st64(addr + 8u, hi);
}
} // namespace

PS2X_DECOMP(0x2428D0, UploadTwoMatrices2428D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 2), second = arg(ctx, 3), gp = reg(ctx, 28);
    Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    if (call(rdram, ctx, runtime, 0x2423F8u, {arg(ctx, 0), 1u, arg(ctx, 1)}) == 0)
        return ret(ctx, 0);
    uint32_t at = g.ld32(0x6B412Cu);
    sq(g, at, 0x1000000Aull, 0x0100040404000001ull); // DMA cnt tag, 10 quadwords
    at += 0x10u;
    g.st32(0x6B412Cu, at);
    sq(g, at, 0xC000C00020000000ull, 0x7C08800000000000ull);
    for (uint32_t i = 0; i < 9; ++i)
    {
        g.st32(0x6B412Cu, at + 0x10u * (i + 1));
        const uint32_t from = i < 4 ? first + 0x10u * i : i < 8 ? second + 0x10u * (i - 4) : 0x5C0FE0u;
        copyQword(rdram, at + 0x10u * (i + 1), from);
    }
    g.st32(gp - 0x6F44u, at + 0xA0u);
    std::memcpy(&ctx->r[2], mem(rdram, 0x5C0FE0u), 16); // v0 / v1 as the copies leave them
    setReg(ctx, 3, at + 0x90u);
    call(rdram, ctx, runtime, 0x242380u, {at, 0x5C0FE0u});
    retVoid(ctx);
}
} // namespace fn_002428d0

// ===== 0x242A38 Call2428D0ForRange (was 00242a38_Call2428D0ForRange.cpp) =====
// 0x242A38 DrawIm2DLine(base, unused, first, last): 0x2428D0(0x6AB5A0 when bit 0 of the byte at gp - 0x7B20
// is set, else 0x6AB590, 0, base + first * 64, base + last * 64); returns 1.
#include "ps2x_decomp.h"
#include "ps2x_im2d_12411.h" // port 12411
namespace fn_00242a38 {
PS2X_DECOMP(0x242A38, DrawIm2DLine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    if (ps2x_im2d_12411::skipGsPackets()) // port 12411: drawn on the PC from the call already; no GS packet
        return ret(ctx, 1);
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t base = arg(ctx, 0);
    const bool alt = (g.ld8(reg(ctx, 28) - 0x7B20u) & 1u) != 0;
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg(ctx, 2, 0x6B0000u);
    call(rdram, ctx, runtime, 0x2428D0u,
         {alt ? 0x6AB5A0u : 0x6AB590u, 0, base + (arg(ctx, 2) << 6), base + (arg(ctx, 3) << 6)});
    return ret(ctx, 1);
}
} // namespace fn_00242a38

// ===== 0x242A90 DrawTriangle242A90 (was 00242a90_DrawTriangle242A90.cpp) =====
// 0x242A90 DrawTriangle242A90(handler, data, v0, v1, v2): sends one triangle. First 0x2424C8 LimitedTransferC
// (handler, 1, data); when that sends nothing, returns its 0. Else writes at the packet pointer (the word at
// 0x6B412C; sq, low 4 address bits ignored) two header qwords ({0x1000000E, 0x0100040404000001} and
// {0xC000C00020000000, 0x7C0C800000000000}), the three 64-byte vertices (4 qwords each) and the qword at 0x5C0FE0,
// moving the pointer on after each qword but the last. The pointer just past them goes to the word at gp - 0x6F44
// (0x6B412C again in the game), then 0x242380 PacketAddHeader closes the packet (its result is returned).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>
namespace fn_00242a90 {
PS2X_DECOMP(0x242A90, DrawTriangle242A90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t vertex[3] = {reg(ctx, 6), reg(ctx, 7), reg(ctx, 8)};
    setReg64(ctx, 16, reg64(ctx, 6));
    setReg64(ctx, 17, reg64(ctx, 7));
    setReg64(ctx, 18, reg64(ctx, 8));
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x2424C8u, {});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t start = g.ld32(kPacket);
        WRITE128(start & ~0xFu, _mm_set_epi64x(0x0100040404000001ll, 0x1000000Ell));
        uint32_t p = start + 0x10u;
        g.st32(kPacket, p);
        WRITE128(p & ~0xFu, _mm_set_epi64x(0x7C0C800000000000ll, static_cast<int64_t>(0xC000C00020000000ull)));
        // the three vertices, one qword at a time
        for (int v = 0; v < 3; ++v)
            for (uint32_t q = 0; q < 4; ++q)
            {
                const uint32_t to = p + 0x10u * (4u * v + q + 1u);
                g.st32(kPacket, to);
                WRITE128(to & ~0xFu, READ128((vertex[v] + 0x10u * q) & ~0xFu));
            }
        g.st32(kPacket, p + 0xD0u);
        const __m128i last = READ128(0x5C0FE0u);
        WRITE128((p + 0xD0u) & ~0xFu, last);
        ctx->r[2] = last;
        setReg(ctx, 3, p + 0xE0u);
        setReg(ctx, 4, p);
        setReg(ctx, 5, 0x5C0FE0u);
        g.st32(reg(ctx, 28) - 0x6F44u, p + 0xE0u);
        call(rdram, ctx, runtime, 0x242380u, {});
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00242a90

// ===== 0x242C58 DrawTriangleFromList (was 00242c58_DrawTriangleFromList.cpp) =====
// 0x242C58 DrawIm2DTriangle(vertices, unused, i0, i1, i2): calls 0x242A90 with the vertex template at 0x6AB5A0
// (when bit 0 of the byte at gp-0x7B20 is set) or 0x6AB590, 0, and the three 64-byte vertices vertices + i0 / i1 /
// i2 * 64. Returns 1.
#include "ps2x_decomp.h"
#include "ps2x_im2d_12411.h" // port 12411
namespace fn_00242c58 {
PS2X_DECOMP(0x242C58, DrawIm2DTriangle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    if (ps2x_im2d_12411::skipGsPackets()) // port 12411: drawn on the PC from the call already; no GS packet
        return ret(ctx, 1);
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t vertices = arg(ctx, 0);
    const uint32_t flags = g.ld8(reg(ctx, 28) - 0x7B20u) & 1;
    setReg(ctx, 2, 0x6B0000);
    setReg(ctx, 3, vertices);
    const uint32_t templ = flags != 0 ? 0x6AB5A0u : 0x6AB590u;
    call(rdram, ctx, runtime, 0x242A90u,
         {templ, 0, vertices + (arg(ctx, 2) << 6), vertices + (arg(ctx, 3) << 6), vertices + (arg(ctx, 4) << 6)});
    ret(ctx, 1);
}
} // namespace fn_00242c58

// ===== 0x242CB8 DrawVertexList242CB8 (was 00242cb8_DrawVertexList242CB8.cpp) =====
// 0x242CB8 DrawVertexList242CB8(handler, data, vertices, count): sends count / 2 vertices of 128 bytes, granted by 0x2423F8 LimitedTransferA.
// The body is vertex_list::sendVertexList (vertex_list.h).
#include "vertex_list.h"
namespace fn_00242cb8 {
PS2X_DECOMP(0x242CB8, DrawVertexList242CB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    vertex_list::sendVertexList(rdram, ctx, runtime, 0x2423F8u, reg(ctx, 7) >> 1, 0x80u);
}
} // namespace fn_00242cb8

// ===== 0x242EE0 DrawVertexListB242EE0 (was 00242ee0_DrawVertexListB242EE0.cpp) =====
// 0x242EE0 DrawVertexListB242EE0(handler, data, vertices, count): sends count / 2 vertices of 128 bytes, granted by 0x242460 LimitedTransferB.
// The body is vertex_list::sendVertexList (vertex_list.h).
#include "vertex_list.h"
namespace fn_00242ee0 {
PS2X_DECOMP(0x242EE0, DrawVertexListB242EE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    vertex_list::sendVertexList(rdram, ctx, runtime, 0x242460u, reg(ctx, 7) >> 1, 0x80u);
}
} // namespace fn_00242ee0

// ===== 0x243108 DrawVertexStrip243108 (was 00243108_DrawVertexStrip243108.cpp) =====
// 0x243108 DrawVertexStrip243108(handler, data, vertices, count): sends count - 1 vertices 0x40 bytes apart (each reuses the second half of the one before), granted by 0x2423F8 LimitedTransferA.
// The body is vertex_list::sendVertexList (vertex_list.h).
#include "vertex_list.h"
namespace fn_00243108 {
PS2X_DECOMP(0x243108, DrawVertexStrip243108, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    vertex_list::sendVertexList(rdram, ctx, runtime, 0x2423F8u, reg(ctx, 7) - 1u, 0x40u);
}
} // namespace fn_00243108

// ===== 0x243330 DrawTriangleList243330 (was 00243330_DrawTriangleList243330.cpp) =====
// 0x243330 DrawTriangleList243330(handler, data, vertices, count): sends count / 3 triangles of three 64-byte
// vertices. The body is vertex_list::sendTriangles (vertex_list.h).
#include "vertex_list.h"
namespace fn_00243330 {
PS2X_DECOMP(0x243330, DrawTriangleList243330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    // divu by the constant 3 (never 0; the game's divide-by-zero break is never taken)
    const uint32_t count = reg(ctx, 7);
    ctx->lo = sext(count / 3u);
    ctx->hi = sext(count % 3u);
    setReg(ctx, 7, count / 3u);
    setReg(ctx, 2, 3);
    setReg(ctx, 3, 0x5C0000u);
    vertex_list::sendTriangles(rdram, ctx, runtime, count / 3u, false);
}
} // namespace fn_00243330

// ===== 0x2435C8 DrawTriangleStrip2435C8 (was 002435c8_DrawTriangleStrip2435C8.cpp) =====
// 0x2435C8 DrawTriangleStrip2435C8(handler, data, vertices, count): sends count - 2 triangles (none under 3) of a
// strip of 64-byte vertices: triangle i is vertex i with vertices i + k and i + (k ^ 3), k starting at 1 and
// flipping between 1 and 2 each triangle (so every other triangle keeps the winding). Grants, chunks of 16, tags and
// closing qwords as vertex_list::sendTriangles (vertex_list.h; 0x2424C8 LimitedTransferC), with its own register
// use: s0 the vertex, s1 k, s2 triangles left, s3 16, s4 0x5C0F40, s5 data, s6 handler, s7 0x5C0FE0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>
namespace fn_002435c8 {
PS2X_DECOMP(0x2435C8, DrawTriangleStrip2435C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    for (int i = 0; i < 8; ++i) // s0 at 0x80 ... s7 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (8 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t packetGp = reg(ctx, 28) - 0x6F44u; // the same word as the game reaches it through gp
    const uint64_t handler = reg64(ctx, 4), data = reg64(ctx, 5), count = reg64(ctx, 7);
    uint32_t vertex = reg(ctx, 6);
    uint32_t k = 1;
    uint32_t left = count < 3 ? 0u : static_cast<uint32_t>(count) - 2u;
    setReg(ctx, 3, static_cast<uint32_t>(count) - 2u);
    setReg(ctx, 2, 0x5C0000u);
    setReg64(ctx, 7, count < 3);
    setReg64(ctx, 16, reg64(ctx, 6));
    setReg(ctx, 17, k);
    setReg(ctx, 18, left);
    setReg64(ctx, 21, data);
    setReg64(ctx, 22, handler);
    setReg(ctx, 23, 0x5C0FE0u);
    auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
    auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
    auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };
    auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint64_t kVifHigh = 0x0100040400000000ull; // t6
    constexpr uint64_t kGifRegs = 0xC000C00020000000ull;

    while (true)
    {
        setReg64(ctx, 4, handler);
        setReg(ctx, 5, left);
        setReg64(ctx, 6, data);
        call(rdram, ctx, runtime, 0x2424C8u, {});
        uint64_t granted = reg64(ctx, 2); // t1
        setReg64(ctx, 9, granted);
        if (granted == 0)
            break;
        setReg(ctx, 2, 0x5C0000u);

        // the constants the chunks use
        set128(11, read128(0x5C0FE0u)); // t3: the qword closing the first chunk
        setReg(ctx, 20, 0x5C0F40u);
        left -= static_cast<uint32_t>(granted);
        setReg(ctx, 18, left);
        setReg(ctx, 19, 0x10);
        setReg(ctx, 25, 0xC);
        setReg(ctx, 24, 0x10000000u);
        setReg(ctx, 15, 0x04000000u);
        setReg64(ctx, 14, kVifHigh);
        setReg(ctx, 13, 0x7C008000u);
        setReg64(ctx, 12, ~0ull);
        do
        {
            const bool small = granted < 17;
            setReg(ctx, 2, small);
            const uint64_t chunk = small ? granted : 16u;
            const uint32_t c = static_cast<uint32_t>(chunk);
            const uint32_t qwords = mult(c, 12u);
            granted = sext(static_cast<uint32_t>(granted) - c);
            setReg64(ctx, 9, granted);
            const uint64_t tagHi = static_cast<uint64_t>(static_cast<uint32_t>(chunk | 0x04000000u)) | kVifHigh;
            const uint64_t tagLo = (static_cast<uint64_t>(qwords) + 2u) | 0x10000000u;
            const uint32_t p = g.ld32(kPacket);
            put(p, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
            g.st32(kPacket, p + 0x10u);
            const uint64_t nloop = sext(qwords << 16) | 0x7C008000u;
            const uint64_t gifHi = nloop << 32;
            put(p + 0x10u, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            set128(3, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            setReg64(ctx, 4, nloop);
            setReg64(ctx, 5, gifHi);
            setReg(ctx, 2, p + 0x20u);
            g.st32(packetGp, p + 0x20u);
            uint32_t n = c - 1u;
            setReg(ctx, 8, n);
            if (n != 0xFFFFFFFFu)
            {
                setReg64(ctx, 10, ~0ull);
                // the triangles: vertex, vertex + k, vertex + (k ^ 3); 4 qwords each
                do
                {
                    const uint32_t other = k ^ 3u;
                    const uint32_t a = vertex + (k << 6), b = vertex + (other << 6);
                    const uint32_t to = g.ld32(kPacket);
                    const uint32_t from[3] = {vertex, a, b};
                    for (uint32_t q = 0; q < 12; ++q)
                    {
                        const __m128i v = read128(from[q / 4] + 0x10u * (q & 3u));
                        set128(2, v);
                        put(to + 0x10u * q, v);
                        g.st32(kPacket, to + 0x10u * (q + 1u));
                    }
                    setReg(ctx, 3, to + 0xB0u);
                    setReg(ctx, 4, to + 0xC0u);
                    setReg(ctx, 5, a);
                    setReg(ctx, 6, b);
                    setReg(ctx, 7, other);
                    vertex += 0x40u;
                    setReg(ctx, 16, vertex);
                    k = other;
                    setReg(ctx, 17, k);
                    setReg(ctx, 8, --n);
                } while (n != 0xFFFFFFFFu);
            }
            // the closing qword
            const uint32_t end = g.ld32(kPacket);
            __m128i closing;
            std::memcpy(&closing, &ctx->r[11], 16);
            put(end, closing);
            g.st32(kPacket, end + 0x10u);
            setReg(ctx, 2, end + 0x10u);
            set128(11, read128(0x5C0F40u));
        } while (granted != 0);
        call(rdram, ctx, runtime, 0x242380u, {});
    }
    for (int i = 0; i < 8; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (8 - i))], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002435c8

// ===== 0x243888 DrawTriangleFan243888 (was 00243888_DrawTriangleFan243888.cpp) =====
// 0x243888 DrawTriangleFan243888(handler, data, vertices, count): sends count - 2 triangles (none under 3) of a fan:
// vertex 0 with vertices i + 1 and i + 2 (64 bytes each). The body is vertex_list::sendTriangles (vertex_list.h).
#include "vertex_list.h"
namespace fn_00243888 {
PS2X_DECOMP(0x243888, DrawTriangleFan243888, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t count = reg64(ctx, 7);
    const uint32_t triangles = count < 3 ? 0u : static_cast<uint32_t>(count) - 2u;
    setReg(ctx, 3, static_cast<uint32_t>(count) - 2u);
    setReg64(ctx, 7, count < 3);
    setReg(ctx, 2, 0x5C0000u);
    vertex_list::sendTriangles(rdram, ctx, runtime, triangles, true);
}
} // namespace fn_00243888

// ===== 0x243B20 CallDrawHandler5C1130 (was 00243b20_CallDrawHandler5C1130.cpp) =====
// 0x243B20 DrawIm2DPrimitive(kind, x, y): for kind 1..6, calls the handler in the table at 0x5C1130 (by kind) with
// (0x6AB5A0 when bit 0 of the byte at gp - 0x7B20 is set, else 0x6AB590, 0, x, y); returns 1.
#include "ps2x_decomp.h"
#include "ps2x_im2d_12411.h" // port 12411
namespace fn_00243b20 {
PS2X_DECOMP(0x243B20, DrawIm2DPrimitive, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    if (ps2x_im2d_12411::skipGsPackets()) // port 12411: drawn on the PC from the call already; no GS packet
        return ret(ctx, 1);
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t kind = arg(ctx, 0);
    const bool alt = (g.ld8(reg(ctx, 28) - 0x7B20u) & 1u) != 0;
    const uint32_t target = alt ? 0x6AB5A0u : 0x6AB590u;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, target);
    setReg(ctx, 2, 0x5C0000u);
    if (kind - 1u < 6u)
    {
        const uint32_t at = (kind << 2) + 0x5C1130u;
        const uint32_t fn = g.ld32(at);
        setReg(ctx, 3, at);
        setReg(ctx, 2, fn);
        setReg64(ctx, 6, reg64(ctx, 5));
        setReg(ctx, 4, target);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, fn);
    }
    return ret(ctx, 1);
}
} // namespace fn_00243b20

// ===== 0x243B90 DrawIndexedList243B90 (was 00243b90_DrawIndexedList243B90.cpp) =====
// 0x243B90 DrawIndexedList243B90(handler, data, vertices, indices, count): sends count / 2 index pairs (4 bytes apart), granted by 0x2423F8 LimitedTransferA.
// The body is vertex_list::sendIndexedList (vertex_list.h).
#include "vertex_list.h"
namespace fn_00243b90 {
PS2X_DECOMP(0x243B90, DrawIndexedList243B90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    vertex_list::sendIndexedList(rdram, ctx, runtime, 0x2423F8u, reg(ctx, 8) >> 1, 4u);
}
} // namespace fn_00243b90

// ===== 0x243DD8 DrawIndexedStrip243DD8 (was 00243dd8_DrawIndexedStrip243DD8.cpp) =====
// 0x243DD8 DrawIndexedStrip243DD8(handler, data, vertices, indices, count): sends count - 1 overlapping index pairs (a strip, 2 bytes apart), granted by 0x2423F8 LimitedTransferA.
// The body is vertex_list::sendIndexedList (vertex_list.h).
#include "vertex_list.h"
namespace fn_00243dd8 {
PS2X_DECOMP(0x243DD8, DrawIndexedStrip243DD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    vertex_list::sendIndexedList(rdram, ctx, runtime, 0x2423F8u, reg(ctx, 8) - 1u, 2u);
}
} // namespace fn_00243dd8

// ===== 0x244020 DrawIndexedTriangles244020 (was 00244020_DrawIndexedTriangles244020.cpp) =====
// 0x244020 DrawIndexedTriangles244020(handler, data, vertices, indices, count): sends count / 3 triangles, each three
// 64-byte vertices picked by three halfword indices (vertices + i * 64; the index pointer moves 6 bytes a
// triangle). Grants, chunks of 16, tags and closing qwords as vertex_list::sendTriangles (vertex_list.h; 0x2424C8
// LimitedTransferC), with its own register use: s0 the index pointer, s1 vertices, s2 triangles left, s3 16,
// s4 0x5C0F40, s5 data, s6 handler, s7 0x5C0FE0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>
namespace fn_00244020 {
PS2X_DECOMP(0x244020, DrawIndexedTriangles244020, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    for (int i = 0; i < 8; ++i) // s0 at 0x80 ... s7 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (8 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t packetGp = reg(ctx, 28) - 0x6F44u; // the same word as the game reaches it through gp
    const uint64_t handler = reg64(ctx, 4), data = reg64(ctx, 5);
    const uint32_t vertices = reg(ctx, 6);
    uint32_t index = reg(ctx, 7);
    // divu by the constant 3 (never 0; the game's divide-by-zero break is never taken)
    const uint32_t count = reg(ctx, 8);
    uint32_t left = count / 3u;
    ctx->lo = sext(left);
    ctx->hi = sext(count % 3u);
    setReg(ctx, 2, 3);
    setReg(ctx, 3, 0x5C0000u);
    setReg(ctx, 8, left);
    setReg64(ctx, 16, reg64(ctx, 7));
    setReg64(ctx, 17, reg64(ctx, 6));
    setReg(ctx, 18, left);
    setReg64(ctx, 21, data);
    setReg64(ctx, 22, handler);
    setReg(ctx, 23, 0x5C0FE0u);
    auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
    auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
    auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };
    auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint64_t kVifHigh = 0x0100040400000000ull; // t6
    constexpr uint64_t kGifRegs = 0xC000C00020000000ull;

    while (true)
    {
        setReg64(ctx, 4, handler);
        setReg(ctx, 5, left);
        setReg64(ctx, 6, data);
        call(rdram, ctx, runtime, 0x2424C8u, {});
        uint64_t granted = reg64(ctx, 2); // t1
        setReg64(ctx, 9, granted);
        if (granted == 0)
            break;
        setReg(ctx, 2, 0x5C0000u);

        // the constants the chunks use
        set128(11, read128(0x5C0FE0u)); // t3: the qword closing the first chunk
        setReg(ctx, 20, 0x5C0F40u);
        left -= static_cast<uint32_t>(granted);
        setReg(ctx, 18, left);
        setReg(ctx, 19, 0x10);
        setReg(ctx, 25, 0xC);
        setReg(ctx, 24, 0x10000000u);
        setReg(ctx, 15, 0x04000000u);
        setReg64(ctx, 14, kVifHigh);
        setReg(ctx, 13, 0x7C008000u);
        setReg64(ctx, 12, ~0ull);
        do
        {
            const bool small = granted < 17;
            setReg(ctx, 2, small);
            const uint64_t chunk = small ? granted : 16u;
            const uint32_t c = static_cast<uint32_t>(chunk);
            const uint32_t qwords = mult(c, 12u);
            granted = sext(static_cast<uint32_t>(granted) - c);
            setReg64(ctx, 9, granted);
            const uint64_t tagHi = static_cast<uint64_t>(static_cast<uint32_t>(chunk | 0x04000000u)) | kVifHigh;
            const uint64_t tagLo = (static_cast<uint64_t>(qwords) + 2u) | 0x10000000u;
            const uint32_t p = g.ld32(kPacket);
            put(p, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
            g.st32(kPacket, p + 0x10u);
            const uint64_t nloop = sext(qwords << 16) | 0x7C008000u;
            const uint64_t gifHi = nloop << 32;
            put(p + 0x10u, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            set128(3, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            setReg64(ctx, 4, nloop);
            setReg64(ctx, 5, gifHi);
            setReg(ctx, 2, p + 0x20u);
            g.st32(packetGp, p + 0x20u);
            uint32_t n = c - 1u;
            setReg(ctx, 8, n);
            if (n != 0xFFFFFFFFu)
            {
                setReg64(ctx, 10, ~0ull);
                // the triangles: the three vertices the indices pick, 4 qwords each
                do
                {
                    const uint32_t from[3] = {vertices + (static_cast<uint32_t>(g.ld16(index + 0u)) << 6),
                                              vertices + (static_cast<uint32_t>(g.ld16(index + 2u)) << 6),
                                              vertices + (static_cast<uint32_t>(g.ld16(index + 4u)) << 6)};
                    const uint32_t to = g.ld32(kPacket);
                    for (uint32_t q = 0; q < 12; ++q)
                    {
                        const __m128i v = read128(from[q / 4] + 0x10u * (q & 3u));
                        set128(2, v);
                        put(to + 0x10u * q, v);
                        g.st32(kPacket, to + 0x10u * (q + 1u));
                    }
                    setReg(ctx, 3, to + 0xB0u);
                    setReg(ctx, 4, to + 0xC0u);
                    setReg(ctx, 5, from[0]);
                    setReg(ctx, 6, from[1]);
                    setReg(ctx, 7, from[2]);
                    index += 6u;
                    setReg(ctx, 16, index);
                    setReg(ctx, 8, --n);
                } while (n != 0xFFFFFFFFu);
            }
            // the closing qword
            const uint32_t end = g.ld32(kPacket);
            __m128i closing;
            std::memcpy(&closing, &ctx->r[11], 16);
            put(end, closing);
            g.st32(kPacket, end + 0x10u);
            setReg(ctx, 2, end + 0x10u);
            set128(11, read128(0x5C0F40u));
        } while (granted != 0);
        call(rdram, ctx, runtime, 0x242380u, {});
    }
    for (int i = 0; i < 8; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (8 - i))], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00244020

// ===== 0x2442F0 DrawIndexedTriangleStrip2442F0 (was 002442f0_DrawIndexedTriangleStrip2442F0.cpp) =====
// 0x2442F0 DrawIndexedTriangleStrip2442F0(handler, data, vertices, indices, count): sends count - 2 triangles (none
// under 3) of an indexed strip: triangle i takes the 64-byte vertices of indices i, i + k and i + (k ^ 3), k
// starting at 1 and flipping between 1 and 2 each triangle (the index pointer moves one halfword a triangle).
// Grants, chunks of 16, tags and closing qwords as vertex_list::sendTriangles (vertex_list.h; 0x2424C8
// LimitedTransferC), but this one stores the pointer past the GIF tag at 0x6B412C itself (the others go through
// gp - 0x6F44, the same word in the game). Registers: s0 the index pointer, s1 vertices, s2 k, s3 triangles left,
// s4 0x5C0F40, s5 data, s6 handler, s7 0x5C0FE0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>
namespace fn_002442f0 {
PS2X_DECOMP(0x2442F0, DrawIndexedTriangleStrip2442F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    for (int i = 0; i < 8; ++i) // s0 at 0x80 ... s7 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (8 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t packetGp = reg(ctx, 28) - 0x6F44u;
    const uint64_t handler = reg64(ctx, 4), data = reg64(ctx, 5), count = reg64(ctx, 8);
    const uint32_t vertices = reg(ctx, 6);
    uint32_t index = reg(ctx, 7);
    uint32_t k = 1;
    uint32_t left = count < 3 ? 0u : static_cast<uint32_t>(count) - 2u;
    setReg(ctx, 3, static_cast<uint32_t>(count) - 2u);
    setReg(ctx, 2, 0x5C0000u);
    setReg64(ctx, 8, count < 3);
    setReg64(ctx, 16, reg64(ctx, 7));
    setReg64(ctx, 17, reg64(ctx, 6));
    setReg(ctx, 18, k);
    setReg(ctx, 19, left);
    setReg64(ctx, 21, data);
    setReg64(ctx, 22, handler);
    setReg(ctx, 23, 0x5C0FE0u);
    auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
    auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
    auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };
    auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint64_t kVifHigh = 0x0100040400000000ull; // t5
    constexpr uint64_t kGifRegs = 0xC000C00020000000ull;

    while (true)
    {
        setReg64(ctx, 4, handler);
        setReg(ctx, 5, left);
        setReg64(ctx, 6, data);
        call(rdram, ctx, runtime, 0x2424C8u, {});
        uint64_t granted = reg64(ctx, 2); // t2
        setReg64(ctx, 10, granted);
        if (granted == 0)
            break;
        setReg(ctx, 2, 0x5C0000u);

        // the constants the chunks use
        set128(12, read128(0x5C0FE0u)); // t4: the qword closing the first chunk
        setReg(ctx, 20, 0x5C0F40u);
        left -= static_cast<uint32_t>(granted);
        setReg(ctx, 19, left);
        setReg(ctx, 25, 0x10);
        setReg(ctx, 24, 0xC);
        setReg(ctx, 15, 0x10000000u);
        setReg(ctx, 14, 0x04000000u);
        setReg64(ctx, 13, kVifHigh);
        do
        {
            const bool small = granted < 17;
            setReg(ctx, 2, small);
            const uint64_t chunk = small ? granted : 16u;
            const uint32_t c = static_cast<uint32_t>(chunk);
            const uint32_t qwords = mult(c, 12u);
            granted = sext(static_cast<uint32_t>(granted) - c);
            setReg64(ctx, 10, granted);
            const uint64_t tagHi = static_cast<uint64_t>(static_cast<uint32_t>(chunk | 0x04000000u)) | kVifHigh;
            const uint64_t tagLo = (static_cast<uint64_t>(qwords) + 2u) | 0x10000000u;
            const uint32_t p = g.ld32(kPacket);
            put(p, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
            g.st32(kPacket, p + 0x10u);
            const uint64_t nloop = sext(qwords << 16) | 0x7C008000u;
            const uint64_t gifHi = nloop << 32;
            put(p + 0x10u, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            g.st32(kPacket, p + 0x20u);
            set128(3, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            setReg64(ctx, 4, nloop);
            setReg64(ctx, 5, kGifRegs);
            uint32_t n = c - 1u;
            setReg(ctx, 9, n);
            setReg(ctx, 2, g.ld32(packetGp)); // read in a delay slot, not used
            if (n != 0xFFFFFFFFu)
            {
                setReg64(ctx, 11, ~0ull);
                // the triangles: the vertices of indices i, i + k, i + (k ^ 3); 4 qwords each
                do
                {
                    const uint32_t other = k ^ 3u;
                    const uint32_t ka = index + (k << 1), kb = index + (other << 1);
                    setReg(ctx, 3, kb);
                    const uint32_t from[3] = {vertices + (static_cast<uint32_t>(g.ld16(index)) << 6),
                                              vertices + (static_cast<uint32_t>(g.ld16(ka)) << 6),
                                              vertices + (static_cast<uint32_t>(g.ld16(kb)) << 6)};
                    const uint32_t to = g.ld32(kPacket);
                    for (uint32_t q = 0; q < 12; ++q)
                    {
                        const __m128i v = read128(from[q / 4] + 0x10u * (q & 3u));
                        set128(2, v);
                        put(to + 0x10u * q, v);
                        g.st32(kPacket, to + 0x10u * (q + 1u));
                    }
                    setReg(ctx, 3, to + 0xB0u);
                    setReg(ctx, 4, to + 0xC0u);
                    setReg(ctx, 5, from[0]);
                    setReg(ctx, 6, from[1]);
                    setReg(ctx, 7, from[2]);
                    setReg(ctx, 8, other);
                    index += 2u;
                    setReg(ctx, 16, index);
                    k = other;
                    setReg(ctx, 18, k);
                    setReg(ctx, 9, --n);
                } while (n != 0xFFFFFFFFu);
            }
            // the closing qword
            const uint32_t end = g.ld32(kPacket);
            __m128i closing;
            std::memcpy(&closing, &ctx->r[12], 16);
            put(end, closing);
            g.st32(kPacket, end + 0x10u);
            setReg(ctx, 2, end + 0x10u);
            set128(12, read128(0x5C0F40u));
        } while (granted != 0);
        call(rdram, ctx, runtime, 0x242380u, {});
    }
    for (int i = 0; i < 8; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (8 - i))], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002442f0

// ===== 0x2445D8 DrawIndexedTriangleFan2445D8 (was 002445d8_DrawIndexedTriangleFan2445D8.cpp) =====
// 0x2445D8 DrawIndexedTriangleFan2445D8(handler, data, vertices, indices, count): sends count - 2 triangles (none
// under 3) of an indexed fan: the 64-byte vertex of index 0 (looked up once) with those of indices i + 1 and i + 2
// (the index pointer moves one halfword a triangle). Grants, chunks of 16, tags and closing qwords as
// vertex_list::sendTriangles (vertex_list.h; 0x2424C8 LimitedTransferC), with its own register use: s0 vertex 0,
// s1 the index pointer, s2 vertices, s3 triangles left, s4 0x5C0F40, s5 data, s6 handler, s7 0x5C0FE0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>
namespace fn_002445d8 {
PS2X_DECOMP(0x2445D8, DrawIndexedTriangleFan2445D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    for (int i = 0; i < 8; ++i) // s0 at 0x80 ... s7 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (8 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t packetGp = reg(ctx, 28) - 0x6F44u; // the same word as the game reaches it through gp
    const uint64_t handler = reg64(ctx, 4), data = reg64(ctx, 5), count = reg64(ctx, 8);
    const uint32_t vertices = reg(ctx, 6);
    uint32_t index = reg(ctx, 7);
    uint32_t left = count < 3 ? 0u : static_cast<uint32_t>(count) - 2u;
    const uint32_t offset0 = static_cast<uint32_t>(g.ld16(index)) << 6;
    const uint32_t vertex0 = vertices + offset0;
    setReg(ctx, 3, 0x5C0000u);
    setReg(ctx, 6, static_cast<uint32_t>(count) - 2u);
    setReg64(ctx, 8, count < 3);
    setReg(ctx, 2, offset0);
    setReg(ctx, 16, vertex0);
    setReg64(ctx, 17, reg64(ctx, 7));
    setReg64(ctx, 18, reg64(ctx, 6));
    setReg(ctx, 19, left);
    setReg64(ctx, 21, data);
    setReg64(ctx, 22, handler);
    setReg(ctx, 23, 0x5C0FE0u);
    auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
    auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
    auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };
    auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint64_t kVifHigh = 0x0100040400000000ull; // t5
    constexpr uint64_t kGifRegs = 0xC000C00020000000ull;

    while (true)
    {
        setReg64(ctx, 4, handler);
        setReg(ctx, 5, left);
        setReg64(ctx, 6, data);
        call(rdram, ctx, runtime, 0x2424C8u, {});
        uint64_t granted = reg64(ctx, 2); // t0
        setReg64(ctx, 8, granted);
        if (granted == 0)
            break;
        setReg(ctx, 2, 0x5C0000u);

        // the constants the chunks use
        set128(10, read128(0x5C0FE0u)); // t2: the qword closing the first chunk
        setReg(ctx, 20, 0x5C0F40u);
        left -= static_cast<uint32_t>(granted);
        setReg(ctx, 19, left);
        setReg(ctx, 25, 0x10);
        setReg(ctx, 24, 0xC);
        setReg(ctx, 15, 0x10000000u);
        setReg(ctx, 14, 0x04000000u);
        setReg64(ctx, 13, kVifHigh);
        setReg(ctx, 12, 0x7C008000u);
        setReg64(ctx, 11, ~0ull);
        do
        {
            const bool small = granted < 17;
            setReg(ctx, 2, small);
            const uint64_t chunk = small ? granted : 16u;
            const uint32_t c = static_cast<uint32_t>(chunk);
            const uint32_t qwords = mult(c, 12u);
            granted = sext(static_cast<uint32_t>(granted) - c);
            setReg64(ctx, 8, granted);
            const uint64_t tagHi = static_cast<uint64_t>(static_cast<uint32_t>(chunk | 0x04000000u)) | kVifHigh;
            const uint64_t tagLo = (static_cast<uint64_t>(qwords) + 2u) | 0x10000000u;
            const uint32_t p = g.ld32(kPacket);
            put(p, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
            g.st32(kPacket, p + 0x10u);
            const uint64_t nloop = sext(qwords << 16) | 0x7C008000u;
            const uint64_t gifHi = nloop << 32;
            put(p + 0x10u, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            set128(3, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            setReg64(ctx, 4, nloop);
            setReg64(ctx, 5, gifHi);
            setReg(ctx, 2, p + 0x20u);
            g.st32(packetGp, p + 0x20u);
            uint32_t n = c - 1u;
            setReg(ctx, 7, n);
            if (n != 0xFFFFFFFFu)
            {
                setReg64(ctx, 9, ~0ull);
                // the triangles: vertex 0 and the vertices of indices i + 1, i + 2; 4 qwords each
                do
                {
                    const uint32_t from[3] = {vertex0,
                                              vertices + (static_cast<uint32_t>(g.ld16(index + 2u)) << 6),
                                              vertices + (static_cast<uint32_t>(g.ld16(index + 4u)) << 6)};
                    const uint32_t to = g.ld32(kPacket);
                    for (uint32_t q = 0; q < 12; ++q)
                    {
                        const __m128i v = read128(from[q / 4] + 0x10u * (q & 3u));
                        set128(2, v);
                        put(to + 0x10u * q, v);
                        g.st32(kPacket, to + 0x10u * (q + 1u));
                    }
                    setReg(ctx, 3, to + 0xB0u);
                    setReg(ctx, 4, to + 0xC0u);
                    setReg(ctx, 5, from[1]);
                    setReg(ctx, 6, from[2]);
                    index += 2u;
                    setReg(ctx, 17, index);
                    setReg(ctx, 7, --n);
                } while (n != 0xFFFFFFFFu);
            }
            // the closing qword
            const uint32_t end = g.ld32(kPacket);
            __m128i closing;
            std::memcpy(&closing, &ctx->r[10], 16);
            put(end, closing);
            g.st32(kPacket, end + 0x10u);
            setReg(ctx, 2, end + 0x10u);
            set128(10, read128(0x5C0F40u));
        } while (granted != 0);
        call(rdram, ctx, runtime, 0x242380u, {});
    }
    for (int i = 0; i < 8; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (8 - i))], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002445d8

// ===== 0x2448A0 CallDrawHandler5C1150 (was 002448a0_CallDrawHandler5C1150.cpp) =====
// 0x2448A0 DrawIm2DIndexedPrimitive(kind, x): for kind 1..5, calls the handler in the table at 0x5C1150 (by kind) with
// (0x6AB5A0 when bit 0 of the byte at gp - 0x7B20 is set, else 0x6AB590, 0, x); returns 1.
#include "ps2x_decomp.h"
#include "ps2x_im2d_12411.h" // port 12411
namespace fn_002448a0 {
PS2X_DECOMP(0x2448A0, DrawIm2DIndexedPrimitive, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    if (ps2x_im2d_12411::skipGsPackets()) // port 12411: drawn on the PC from the call already; no GS packet
        return ret(ctx, 1);
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t kind = arg(ctx, 0);
    const bool alt = (g.ld8(reg(ctx, 28) - 0x7B20u) & 1u) != 0;
    const uint32_t target = alt ? 0x6AB5A0u : 0x6AB590u;
    setReg(ctx, 9, target);
    setReg(ctx, 2, 0x5C0000u);
    if (kind - 1u < 5u)
    {
        const uint32_t at = (kind << 2) + 0x5C1150u;
        const uint32_t fn = g.ld32(at);
        setReg(ctx, 3, at);
        setReg(ctx, 2, fn);
        setReg64(ctx, 6, reg64(ctx, 5));
        setReg(ctx, 4, target);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, fn);
    }
    return ret(ctx, 1);
}
} // namespace fn_002448a0

// ===== 0x244908 SetIm2DRenderFunctions (was 00244908_SetIm2DRenderFunctions.cpp) =====
// 0x244908 SetIm2DRenderFunctions() (RenderWare): fills in the open device's Im2D render functions in
// RwEngineInstance (line 0x242A38, triangle 0x242C58, primitive 0x243B20, indexed primitive 0x2448A0), then
// 0x242530(line, triangle, primitive). Returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00244908 {
PS2X_DECOMP(0x244908, SetIm2DRenderFunctions, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t line = 0x242A38u, triangle = 0x242C58u, primitive = 0x243B20u, indexedPrimitive = 0x2448A0u;
    const uint32_t device = rw_engine::kGlobals + 0x10u; // dOpenDevice
    g.st32(device + 0x24u, indexedPrimitive);
    g.st32(device + 0x18u, line);
    g.st32(device + 0x1Cu, triangle);
    g.st32(device + 0x20u, primitive);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, indexedPrimitive);
    call(rdram, ctx, runtime, 0x242530u, {line, triangle, primitive});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00244908

// ===== 0x244958 DoNothing_244958 (was 00244958_DoNothing_244958.cpp) =====
// 0x244958 DoNothing_244958(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00244958 {
PS2X_DECOMP(0x244958, DoNothing_244958, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00244958

// ===== 0x244960 SetupProjection (was 00244960_SetupProjection.cpp) =====
// 0x244960 SetupProjection(cam): fills the projection block at 0x5C1010..0x5C112F from cam (near +0x80, far +0x84,
// +0x88, +0x8C, +0x90, mode +0x14, raster info at *(cam+0x60): {raster +0, width +0xC, height +0x10, x / y offset
// as halfwords +0x1C / +0x1E}, the raster's own width / height at +0xC / +0x10): near / far in four floats each,
// screen sizes and offsets (integer halves as the compiler does them, round toward 0), the depth scale -255 / (far -
// +0x88) or, when the word at 0x6B4180 is 0, -255 / (the float at 0x6B4184 - +0x88) with that float as far, clip
// sizes min(offset, 4095.94 - offset) and their inverses, 1 / (far - near) terms. Mode 1 (perspective) clears bit 3
// of the byte at gp-0x7B20 and stores -2 far near / (far - near) and (far + near) / (far - near); other modes set
// it and store -(far + near) / (far - near) and 2 / (far - near). v0 = the new byte, f0 = the last value computed.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00244960 {
PS2X_DECOMP(0x244960, SetupProjection, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), gp = reg(ctx, 28);
    const uint32_t info = g.ld32(cam + 0x60);
    auto half = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(v) / 2); }; // (v + sign) >> 1
    auto i32 = [](uint32_t v) { return static_cast<int32_t>(v); };                             // 32-bit wrap
    auto cvt = [&](uint32_t addr) { return cvtsw(static_cast<int32_t>(g.ld32(addr))); };
    const float nearZ = g.ldf(cam + 0x80);
    g.stf(0x5C1050u, nearZ);
    g.stf(0x5C1054u, nearZ);
    g.stf(0x5C105Cu, nearZ);
    g.stf(0x5C1058u, nearZ);
    const float farZ = g.ldf(cam + 0x84);
    g.stf(0x5C1060u, farZ);
    g.stf(0x5C1064u, farZ);
    g.stf(0x5C106Cu, farZ);
    g.stf(0x5C1068u, farZ);
    g.stf(0x5C1080u, cvt(info + 0xC));
    g.stf(0x5C1084u, cvt(info + 0x10));
    const float f8c = g.ldf(cam + 0x8C);
    g.st32(0x5C108Cu, 0);
    g.stf(0x5C1088u, f8c);
    g.st32(0x5C1090u, 0);
    g.st32(0x5C1094u, 0);
    const float f90 = g.ldf(cam + 0x90);
    g.st32(0x5C109Cu, 0);
    g.stf(0x5C1098u, f90);
    for (uint32_t i = 0; i < 2; ++i) // screen offsets: x / y offset - (raster size / 2 - 0x800) + own size / 2
    {
        const uint32_t raster = g.ld32(info), own = g.ld32(info + 0xC + i * 4);
        const uint32_t rs = half(g.ld32(raster + 0xC + i * 4)) - 0x800;
        const uint32_t pos = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(info + 0x1C + i * 2)));
        g.stf(0x5C10A0u + i * 4, cvtsw(i32(pos - rs + half(own))));
    }
    g.st32(0x5C10A8u, 0);
    g.st32(0x5C10ACu, 0);
    {
        const uint32_t raster = g.ld32(info);
        const uint32_t x = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(info + 0x1C)));
        const uint32_t rw = g.ld32(raster + 0xC);
        const uint32_t useFar = g.ld32(0x6B4180u);
        g.stf(0x5C1120u, cvtsw(i32(x - (half(rw) - 0x800))));
        const uint32_t raster2 = g.ld32(info);
        const uint32_t y = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(info + 0x1E)));
        const uint32_t rh = g.ld32(raster2 + 0x10);
        g.st32(0x5C112Cu, 0);
        g.st32(0x5C1128u, 0);
        g.stf(0x5C1124u, cvtsw(i32(y - (half(rh) - 0x800))));
        float depth;
        if (useFar != 0)
        {
            g.stf(0x5C107Cu, g.ldf(cam + 0x84));
            depth = div_s(fbits(0xC37F0000u), sub_s(g.ldf(cam + 0x84), g.ldf(cam + 0x88))); // -255
        }
        else
        {
            const float f = g.ldf(0x6B4184u);
            g.stf(0x5C107Cu, f);
            depth = div_s(fbits(0xC37F0000u), sub_s(f, g.ldf(cam + 0x88)));
        }
        g.stf(0x5C1078u, depth);
    }
    const float lim = fbits(0x457FFF00u), one = 1.0f; // 4095.94
    const float ox = g.ldf(0x5C10A0u);
    const float range = sub_s(g.ldf(cam + 0x84), g.ldf(cam + 0x80));
    const float mx = sub_s(lim, ox);
    const float k = div_s(one, range); // 1 / (far - near)
    g.stf(0x5C1010u, le_s(ox, mx) ? ox : mx);
    {
        const float inv = div_s(one, g.ldf(0x5C1010u));
        const float oy = g.ldf(0x5C10A4u), my = sub_s(lim, oy);
        g.stf(0x5C1014u, inv);
        g.stf(0x5C101Cu, g.ldf(cam + 0x84));
        g.stf(0x5C1020u, le_s(oy, my) ? oy : my);
        g.stf(0x5C1024u, div_s(one, g.ldf(0x5C1020u)));
        g.stf(0x5C102Cu, g.ldf(cam + 0x80));
    }
    for (uint32_t i = 0; i < 2; ++i) // width / 2 + 5 and its inverse, height likewise
    {
        const uint32_t at = 0x5C1030u + i * 0x10;
        g.stf(at, cvtsw(i32(static_cast<uint32_t>(i32(g.ld32(info + 0xC + i * 4)) >> 1) + 5)));
        g.stf(at + 4, div_s(one, cvtsw(i32(static_cast<uint32_t>(i32(g.ld32(info + 0xC + i * 4)) >> 1) + 5))));
        g.stf(at + 0xC, g.ldf(cam + (i == 0 ? 0x84 : 0x80)));
    }
    const uint32_t mode = g.ld32(cam + 0x14);
    const float n = g.ldf(cam + 0x80);
    uint8_t flags;
    if (mode == 1)
    {
        const float a = mul_s(mul_s(mul_s(g.ldf(cam + 0x84), fbits(0xC0000000u)), n), k); // -2 far near k
        flags = g.ld8(gp - 0x7B20u) & 0xF7;
        g.stf(0x5C1018u, a);
        g.stf(0x5C1038u, a);
        const float nn = g.ldf(cam + 0x80), ff = g.ldf(cam + 0x84);
        g.st8(gp - 0x7B20u, flags);
        const float b = mul_s(add_s(ff, nn), k);
        g.stf(0x5C1028u, b);
        g.stf(0x5C1048u, b);
        ctx->f[0] = b;
    }
    else
    {
        const float ff = g.ldf(cam + 0x84);
        const float two = add_s(k, k);
        flags = g.ld8(gp - 0x7B20u) | 8;
        g.stf(0x5C1028u, two);
        g.stf(0x5C1048u, two);
        const float a = mul_s(add_s(ff, n), neg_s(k));
        g.st8(gp - 0x7B20u, flags);
        g.stf(0x5C1018u, a);
        g.stf(0x5C1038u, a);
        ctx->f[0] = a;
    }
    ret(ctx, flags);
}
} // namespace fn_00244960

// ===== 0x244D28 BuildImageUploadChain244D28 (was 00244d28_BuildImageUploadChain244D28.cpp) =====
// 0x244D28 BuildImageUploadChain244D28(buf, data, size, flag): builds a DMA chain at buf rounded up to 64 bytes
// that sends size bytes (rounded up to quadwords) from data to the GS in pieces of at most 0x7FEE quadwords. Each
// piece is a CNT tag (1 qword, VIF DIRECT 1) with an IMAGE GIFtag of n quadwords, then a REF tag to the data with
// VIF DIRECT n. The chain ends with a CNT tag (2 qwords, DIRECT 2), a GIFtag (A+D, 1 reg, EOP) holding the TEXFLUSH
// register (0xE) and the quadword at 0x704140. 0x321B90(start, last qword + 0x8F) then flushes the chain.
// The flag (a3 & 0xFF) is not used. Returns buf.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00244d28 {
namespace
{
void putQword(uint8_t *rdram, uint32_t addr, uint64_t lo, uint64_t hi)
{
    using namespace ps2x_decomp;
    st<uint64_t>(rdram, addr & ~15u, lo);
    st<uint64_t>(rdram, (addr & ~15u) + 8u, hi);
}
}

PS2X_DECOMP(0x244D28, BuildImageUploadChain244D28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t buf = arg(ctx, 0);
    uint32_t data = arg(ctx, 1);
    // quadwords: (size + 15) >> 4, taken from the 64-bit register
    int32_t left = static_cast<int32_t>(static_cast<int64_t>((reg64(ctx, 6) + 0xFu) << 28) >> 32);
    const int32_t roundUp = static_cast<int32_t>(static_cast<uint32_t>(left) + 0x7FEDu);
    const int32_t pieces = roundUp / 0x7FEE;
    const uint64_t cntTagLo = 0x10000001u, cntTagHi = 0x5000000100000000ull;
    uint32_t p = (buf + 0x3Fu) & ~0x3Fu;
    uint64_t a3 = reg64(ctx, 7);
    for (int32_t i = 0; i < pieces; ++i)
    {
        putQword(rdram, p, cntTagLo, cntTagHi);
        p += 0x10u;
        const uint32_t n = static_cast<uint32_t>(left < 0x7FEF ? left : 0x7FEE);
        putQword(rdram, p, static_cast<uint64_t>(n) | 0x0800000000000000ull, 0); // GIFtag, IMAGE, NLOOP n
        p += 0x10u;
        const uint64_t refLo = static_cast<uint64_t>(n | 0x30000000u) | (reg64(ctx, 5) << 32);
        putQword(rdram, p, refLo, static_cast<uint64_t>(n | 0x50000000u) << 32); // REF tag, DIRECT n
        p += 0x10u;
        data += 0x7FEE0u;
        setReg(ctx, 5, data);
        left = static_cast<int32_t>(static_cast<uint32_t>(left) - 0x7FEEu);
        a3 = 0x50000000u;
    }
    putQword(rdram, p, 0x60000002u, 0x5000000200000000ull); // CNT tag, 2 qwords, DIRECT 2
    p += 0x10u;
    const uint64_t texflushTag = 0x1000000000008001ull;
    putQword(rdram, p, texflushTag, 0xEu);
    p += 0x10u;
    uint64_t last[2];
    std::memcpy(last, mem(rdram, 0x704140u), 16);
    putQword(rdram, p, last[0], last[1]);

    // registers as the game leaves them for the flush call
    setReg64(ctx, 7, a3);
    const uint64_t a2[2] = {texflushTag, 0xEu};
    std::memcpy(&ctx->r[6], a2, 16);
    setReg64(ctx, 8, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p))));
    setReg64(ctx, 9, texflushTag);
    setReg64(ctx, 10, static_cast<uint64_t>(static_cast<int64_t>(left)));
    setReg64(ctx, 11, static_cast<uint64_t>(static_cast<int64_t>(roundUp)));
    std::memcpy(&ctx->r[2], last, 16);
    setReg(ctx, 3, 0x704140u);
    call(rdram, ctx, runtime, 0x321B90u, {(buf + 0x3Fu) & ~0x3Fu, p + 0x8Fu});
    return ret(ctx, buf);
}
} // namespace fn_00244d28

// ===== 0x244ED8 NewPacketBuffer244ED8 (was 00244ed8_NewPacketBuffer244ED8.cpp) =====
// 0x244ED8 NewPacketBuffer(width, height, data, depth, fromHeap): bytes = width * height * depth / 8. Room for
// ((bytes + 15) / 0x7FEE0 + 1) * 48 + 0xB0 bytes (0x1F6C28 = 64-bit unsigned divide) comes from RwMalloc (hint
// 0x30411) when fromHeap (low byte) is set, else from 0x22F778(size, 0) after 0x22E958(10). Then
// 0x244D28(buffer, data, bytes, fromHeap) builds it; returns that.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00244ed8 {
PS2X_DECOMP(0x244ED8, NewPacketBuffer244ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t area = static_cast<int64_t>(static_cast<int32_t>(reg(ctx, 4))) * static_cast<int32_t>(reg(ctx, 5));
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(area)) * static_cast<int32_t>(reg(ctx, 7));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t data = arg(ctx, 2);
    const uint32_t fromHeap = reg(ctx, 8) & 0xFFu;
    const uint64_t bytes = static_cast<uint32_t>(product) >> 3; // srl, then zero-extended
    const auto blocks = [&] {
        setReg64(ctx, 4, bytes + 0xF);
        setReg(ctx, 5, 0x7FEE0);
        call(rdram, ctx, runtime, 0x1F6C28u);
        const uint64_t q = reg64(ctx, 2) + 1;
        return static_cast<uint32_t>((q * 3) << 4) + 0xB0u;
    };
    uint32_t buffer;
    if (fromHeap != 0) {
        const uint32_t size = blocks();
        buffer = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {size, 0x30411u});
    } else {
        call(rdram, ctx, runtime, 0x22E958u, {10});
        const uint32_t size = blocks();
        buffer = call(rdram, ctx, runtime, 0x22F778u, {size, 0});
    }
    setReg64(ctx, 6, bytes);
    return (static_cast<void>(call(rdram, ctx, runtime, 0x244D28u, {buffer, data, static_cast<uint32_t>(bytes), fromHeap})), retVoid(ctx));
}
} // namespace fn_00244ed8

// ===== 0x244FC8 RasterBuildUploadPackets244FC8 (was 00244fc8_RasterBuildUploadPackets244FC8.cpp) =====
// 0x244FC8 RasterBuildUploadPackets244FC8(raster): for each mip level (0 .. the ext byte +0x16 / 4) of a raster
// {+4 pixels, +8 palette, +0xC width, +0x10 height, +0x14 depth, +0x18 stride} whose rows are packed (stride ==
// width * depth / 8) and whose level data is 16-byte aligned, builds that level's upload packet (0x244ED8(width,
// height, pixels, depth, ext byte +0x34)) into ext +0x3C + 4 * level unless one is there; with the ext byte +0x34
// clear the slot is cleared instead. The levels follow each other, each rounded up to 16 bytes. Then, for a raster
// with a palette (ext +0x2C) of depth 1..8, the palette packet goes into ext +0x38 the same way, its size (8x2 or 16x16)
// from the tables at 0x6AB5B0 / 0x6AB5D0 and 32 bits per entry for palette format (ext +0xC bits 19..22) 0, else 16.
// Returns the ext byte +0x34 (0 when there is no palette packet to build).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00244fc8 {
PS2X_DECOMP(0x244FC8, RasterBuildUploadPackets244FC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t raster = arg(ctx, 0);
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    const uint32_t depthAt = frame.at(0), packedAt = frame.at(4);
    g.st32(depthAt, g.ld32(raster + 0x14u));
    const int32_t rowBytes = static_cast<int32_t>(g.ld32(raster + 0xCu) * g.ld32(depthAt)) >> 3;
    g.st32(packedAt, g.ld32(raster + 0x18u) == static_cast<uint32_t>(rowBytes) ? 1u : 0u);

    uint32_t pixels = g.ld32(raster + 4u);
    for (int32_t level = 0;; ++level)
    {
        const int32_t width = static_cast<int32_t>(g.ld32(raster + 0xCu)) >> level;
        const int32_t height = static_cast<int32_t>(g.ld32(raster + 0x10u)) >> level;
        const int32_t stride = static_cast<int32_t>(g.ld32(raster + 0x18u)) >> level;
        const uint32_t slot = ext + 0x3Cu + 4u * static_cast<uint32_t>(level);
        if ((pixels & 0xFu) == 0 && g.ld32(packedAt) != 0)
        {
            if (g.ld32(slot) == 0 && g.ld8(ext + 0x34u) != 0)
            {
                // t1 (the slot offset) is kept on the stack around the call, as in the game
                setReg(ctx, 9, 4u * static_cast<uint32_t>(level));
                std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[9], 16);
                setReg(ctx, 8, g.ld8(ext + 0x34u));
                g.st32(slot, call(rdram, ctx, runtime, 0x244ED8u, {static_cast<uint32_t>(width), static_cast<uint32_t>(height), pixels, g.ld32(depthAt)}));
            }
            if (g.ld8(ext + 0x34u) == 0)
                g.st32(slot, 0);
        }
        pixels += static_cast<uint32_t>(stride * height);
        if (pixels & 0xFu)
            pixels = (pixels + 0xFu) & ~0xFu;
        if (static_cast<int32_t>(g.ld8(ext + 0x16u) >> 2) < level + 1)
            break;
    }

    if (g.ld32(ext + 0x2Cu) == 0)
        return ret(ctx, 0);
    const int32_t depth = static_cast<int32_t>(g.ld32(raster + 0x14u));
    if (depth >= 9)
        return ret(ctx, 0);
    const uint32_t index = static_cast<uint32_t>(depth - 1) * 4u;
    const uint32_t paletteWidth = g.ld32(0x6AB5B0u + index), paletteHeight = g.ld32(0x6AB5D0u + index); // 8x2 / 16x16
    const uint32_t format = (g.ld32(ext + 0xCu) >> 19) & 0xFu;
    const uint32_t bits = format == 0 ? 0x20u : 0x10u;
    if (g.ld32(ext + 0x38u) == 0 && g.ld8(ext + 0x34u) != 0)
    {
        setReg(ctx, 8, g.ld8(ext + 0x34u));
        setReg(ctx, 9, paletteHeight);
        g.st32(ext + 0x38u, call(rdram, ctx, runtime, 0x244ED8u, {paletteWidth, paletteHeight, g.ld32(raster + 8u), bits}));
    }
    const uint32_t keep = g.ld8(ext + 0x34u);
    if (keep == 0)
        g.st32(ext + 0x38u, 0);
    return ret(ctx, keep);
}
} // namespace fn_00244fc8

// ===== 0x2451C8 PacketImageTransfer2451C8 (was 002451c8_PacketImageTransfer2451C8.cpp) =====
// 0x2451C8 PacketImageTransfer2451C8(x, y, dbp, dbw, psm, bytes, flag): asks for 10 quadwords of packet room
// (0x22E958), then adds a GS image transfer setup at the packet pointer (0x6B412C, sq: low 4 bits ignored): a DMA
// tag 0x50000006 with the byte count rounded up to 64, the quadwords at 0x704170 and 0x704140, BITBLTBUF (register
// 0x50: dbp & 0x3FFF at bit 32, dbw at 48, psm at 56 and again at 24, 0xA0000), the quadword at 0x704150, TRXPOS
// (0x52: x low, y high) and the one at 0x704160. The flag (a byte) picks between two identical copies of the code.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002451c8 {
PS2X_DECOMP(0x2451C8, PacketImageTransfer2451C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    setReg64(ctx, 10, reg64(ctx, 10) & 0xFFu); // the flag is masked first, and stays so in t2
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[21], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t a0 = reg64(ctx, 4), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7);
    const uint64_t t0 = reg64(ctx, 8), t1 = reg64(ctx, 9);

    call(rdram, ctx, runtime, 0x22E958u, {0xA});
    const uint32_t p = g.ld32(0x6B412Cu), q = p & ~0xFu;
    auto put = [&](uint32_t at, uint64_t lo, uint64_t hi) { g.st64(q + at, lo); g.st64(q + at + 8u, hi); };
    auto copy = [&](uint32_t at, uint32_t from) { put(at, g.ld64(from), g.ld64(from + 8u)); };
    const uint64_t bytes = static_cast<uint32_t>(static_cast<uint32_t>(t1) + 0x3Fu) & ~0x3Fu;
    const uint64_t psm = static_cast<uint32_t>(t0);
    const uint64_t bitbltbuf = (psm << 56) | (a3 << 48) | ((a2 & 0x3FFFu) << 32) | (psm << 24) | 0xA0000u;

    put(0, (bytes << 32) | 0x50000006u, 0);
    copy(0x10, 0x704170u);
    copy(0x20, 0x704140u);
    put(0x30, bitbltbuf, 0x50);
    copy(0x40, 0x704150u);
    put(0x50, (a1 << 32) | static_cast<uint32_t>(a0), 0x52);
    copy(0x60, 0x704160u);
    g.st32(0x6B412Cu, p + 0x70u);
    std::memcpy(&ctx->r[2], mem(rdram, 0x704160u), 16); // v0: the last quadword copied
    return retVoid(ctx);
}
} // namespace fn_002451c8
