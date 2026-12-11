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
