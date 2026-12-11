// 0x231788 CameraBeginUpdate231788(unused, camera): starts drawing to a camera (its raster at +0x60, its PS2
// plugin data at camera + the offset at 0x6B4170).
// - A raster wider or taller than the screen size (the two words the word at gp - 0x7BD8 points at) is an error:
//   RwError {1, 0x24A120(0x80000010)} through 0x24A068, and the result is 0.
// - Otherwise, after 0x22E840 SyncPacketState (and the word at gp - 0x7BB8 set to 1 when it was 0), the frame-buffer
//   word (gp - 0x7BA8) is picked as 0x2324A0 ClearCameraRaster does (a type 5 sub-raster whose record byte +0x17 is 0
//   returns 0 here), 0x2474E8 runs once when the word at gp - 0x7B2C is set (then cleared), and a 10-qword packet
//   (0x22EF58 BeginPacket(0x80000000, 10)) gets the GIF tag {0x1000000000008009, 0xE} and XYOFFSET_1 / _2 (0x18,
//   0x19): for a type 5 raster, (0x800 - parent width / 2) << 4 and (0x800 - parent height / 2) << 36 (the parent
//   is the raster's word +0), otherwise the words at gp - 0x7B48 << 4 and gp - 0x7B40 << 36, with bit 35 from the
//   field flags (*(0x6B4132) ^ (*(0x6B415D) & 1) ^ *(0x6B415C), interrupts off, when *(0x6B4131) is set); the
//   word is saved at gp - 0x7B98. SCISSOR_1 / _2 (0x40, 0x41) from the raster's x / y (s16 +0x1C / +0x1E) and size,
//   saved at gp - 0x7B90; TEST_1 / _2 (0x47, 0x48) the word at gp - 0x7BA0; DTHE (0x45) on for depth 16 or 4;
//   FRAME_1 / _2 (0x4C, 0x4D) the frame-buffer word.
// - 0x244960(camera) then builds the camera's matrices, and the frustum is worked out in the plugin data: the
//   near and far corner quads (camera +0x124 and +0x154, four points each, made 2047.94 / half size bigger: by
//   kx = ((2047.94 - w/2) / (w/2) - 1) / 2 across, ky the same down) into plugin +0x00 / +0x30, camera +0x94 /
//   +0xA8 (20 bytes each) copied to plugin +0x60 / +0x74, and four side planes (plugin +0x88, +0x9C, +0xB0, +0xC4:
//   normal by 0x24E998 Normalize, distance, and three bytes "component >= 0" for each).
// - The camera's 64 bytes at +0x20 are copied to 0x735580, the word at 0x6B4174 counts up, and the result is 1.
// PS2RECOMP-QUIRK: the float maths uses the recompiler's FPU macros (round to nearest, not the EE's chop).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x231788, CameraBeginUpdate231788, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t screen = g.ld32(gp - 0x7BD8u);
    Frame frame(ctx, 0xC0);
    for (int i = 0; i < 4; ++i) // s0 at 0xB0 ... s3 at 0x80
        std::memcpy(&rdram[frame.at(0xB0u - 0x10u * i)], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t camera = reg(ctx, 5);
    setReg64(ctx, 18, reg64(ctx, 5));
    setReg64(ctx, 19, reg64(ctx, 5));
    const uint32_t plugin = camera + g.ld32(0x6B4170u);
    setReg(ctx, 17, plugin);
    auto raster = [&] { return g.ld32(camera + 0x60u); };
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0xB0u - 0x10u * i)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x70)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto put = [&](uint32_t p, uint64_t data, uint64_t reg) { // one GIF A+D qword; the game builds it in a0
        WRITE128(p & ~0xFu, _mm_set_epi64x(static_cast<int64_t>(reg), static_cast<int64_t>(data)));
        const uint64_t q[2] = {data, reg};
        std::memcpy(&ctx->r[4], q, 16);
    };

    // the raster must fit the screen
    const uint32_t r0 = raster();
    const int32_t width = static_cast<int32_t>(g.ld32(r0 + 0xCu));
    setReg(ctx, 5, r0);
    setReg(ctx, 6, screen);
    setReg(ctx, 4, width);
    bool tooBig = static_cast<int32_t>(g.ld32(screen)) < width;
    setReg(ctx, 3, tooBig ? 1u : 0u);
    if (!tooBig)
    {
        const int32_t height = static_cast<int32_t>(g.ld32(r0 + 0x10u));
        setReg(ctx, 3, height);
        tooBig = static_cast<int32_t>(g.ld32(screen + 4u)) < height;
        setReg(ctx, 2, tooBig ? 1u : 0u);
    }
    if (tooBig)
    {
        setReg(ctx, 2, 1);
        st<uint32_t>(rdram, frame.at(0x60), 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000010u});
        st<uint32_t>(rdram, frame.at(0x64), reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {frame.at(0x60)});
        return finish(0);
    }

    call(rdram, ctx, runtime, 0x22E840u, {});
    if (g.ld32(gp - 0x7BB8u) == 0)
        g.st32(gp - 0x7BB8u, 1);
    // the frame-buffer word, as ClearCameraRaster2324A0 picks it
    uint32_t r = raster();
    setReg(ctx, 4, r);
    setReg(ctx, 3, 5);
    const uint32_t pick = g.ld32(gp - 0x7B4Cu);
    setReg(ctx, 2, pick);
    bool fromSaved = true;
    const bool sub = (g.ld8(r + 0x20u) & 7u) == 5u;
    if (sub)
    {
        const uint32_t offset = g.ld32(0x6B416Cu);
        const uint32_t record = g.ld32(r) + offset;
        setReg(ctx, 2, record);
        setReg(ctx, 3, offset);
        const uint8_t ready = g.ld8(record + 0x17u);
        setReg(ctx, 4, ready);
        if (ready == 0)
            return finish(0);
        const uint32_t tex0 = g.ld32(record + 8u);
        const uint64_t frameWord = ((tex0 >> 5) & 0x1FFu) | ((tex0 << 2) & 0x3F0000u) | ((tex0 << 4) & 0x3F000000u);
        g.st64(gp - 0x7BA8u, frameWord);
        setReg(ctx, 4, (tex0 << 2) & 0x3F0000u);
        setReg(ctx, 5, 0x3F0000);
        setReg(ctx, 6, 0x3F000000);
        setReg(ctx, 3, raster());
        fromSaved = (g.ld8(raster() + 0x23u) & 0x60u) != 0;
        setReg(ctx, 2, pick);
    }
    if (fromSaved)
    {
        setReg(ctx, 2, 0x730000);
        const uint64_t v = g.ld64((pick & 1u) ? 0x735120u : 0x735290u);
        setReg64(ctx, 3, v);
        g.st64(gp - 0x7BA8u, v);
    }
    const uint32_t refresh = g.ld32(gp - 0x7B2Cu);
    setReg(ctx, 2, refresh);
    if (refresh != 0)
    {
        call(rdram, ctx, runtime, 0x2474E8u, {});
        g.st32(gp - 0x7B2Cu, 0);
    }
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0xAu});

    uint32_t p = g.ld32(kPacket);
    setReg64(ctx, 5, 0x1000000000008009ull);
    setReg(ctx, 10, 0xE);
    put(p, 0x1000000000008009ull, 0xE); // GIF tag: NLOOP 9, EOP, one A+D register
    g.st32(kPacket, p + 0x10u);
    setReg(ctx, 2, p + 0x10u);

    // XYOFFSET: the drawing offset
    r = raster();
    setReg(ctx, 5, r);
    setReg(ctx, 3, 5);
    uint64_t offset;
    if ((g.ld8(r + 0x20u) & 7u) == 5u)
    {
        const uint32_t parent = g.ld32(r);
        const int64_t w = static_cast<int32_t>(g.ld32(parent + 0xCu)), h = static_cast<int32_t>(g.ld32(parent + 0x10u));
        const uint64_t y = static_cast<uint64_t>(0x800 - (h >> 1)) << 36;
        offset = (static_cast<uint64_t>(0x800 - (w >> 1)) << 4) | y;
        setReg64(ctx, 5, parent);
        setReg64(ctx, 4, static_cast<uint64_t>(w));
        setReg64(ctx, 2, y);
        setReg64(ctx, 3, offset);
    }
    else
    {
        const uint64_t x = g.ld64(gp - 0x7B48u) << 4, y = g.ld64(gp - 0x7B40u) << 36;
        offset = x | y;
        const uint8_t field = g.ld8(0x6B4131u);
        setReg64(ctx, 2, x);
        setReg64(ctx, 3, y);
        setReg(ctx, 4, field);
        if (field != 0)
        {
            ctx->cop0_status &= ~0x10000u; // di, then wait for Status.EIE to read back clear
            while ((ctx->cop0_status & 0x10000u) != 0)
                ctx->cop0_status &= ~0x10000u;
            const uint32_t odd = g.ld8(0x6B415Du) & 1u;
            const uint32_t flip = g.ld8(0x6B415Cu);
            const uint64_t bit = static_cast<uint64_t>(g.ld8(0x6B4132u) ^ odd ^ flip) << 35;
            ctx->cop0_status |= 0x10000u; // ei
            offset |= bit;
            setReg(ctx, 3, odd);
            setReg(ctx, 4, flip);
            setReg64(ctx, 2, bit);
        }
    }
    if ((g.ld8(r + 0x20u) & 7u) != 5u)
        setReg64(ctx, 5, offset);
    g.st64(gp - 0x7B98u, offset);
    p = g.ld32(kPacket);
    put(p, g.ld64(gp - 0x7B98u), 0x18); // XYOFFSET_1
    g.st32(kPacket, p + 0x10u);
    put(p + 0x10u, g.ld64(gp - 0x7B98u), 0x19); // XYOFFSET_2
    g.st32(kPacket, p + 0x20u);

    // SCISSOR: the raster's rectangle
    r = raster();
    const uint16_t x0 = g.ld16(r + 0x1Cu), y0 = g.ld16(r + 0x1Eu);
    const int32_t sx = static_cast<int16_t>(x0), sy = static_cast<int16_t>(y0);
    const uint64_t right = sext(static_cast<uint32_t>(g.ld32(r + 0xCu) + sx - 1u) << 16);
    const uint64_t bottom = (sext(g.ld32(r + 0x10u) + static_cast<uint32_t>(sy)) - 1u) << 48;
    const uint64_t top = static_cast<uint64_t>(y0 & 0x7FFu) << 32;
    const uint64_t scissor = right | (x0 & 0x7FFu) | top | bottom;
    g.st64(gp - 0x7B90u, scissor);
    put(p + 0x20u, scissor, 0x40); // SCISSOR_1
    g.st32(kPacket, p + 0x30u);
    put(p + 0x30u, g.ld64(gp - 0x7B90u), 0x41); // SCISSOR_2
    g.st32(kPacket, p + 0x40u);
    put(p + 0x40u, g.ld64(gp - 0x7BA0u), 0x47); // TEST_1
    g.st32(kPacket, p + 0x50u);
    put(p + 0x50u, g.ld64(gp - 0x7BA0u), 0x48); // TEST_2
    g.st32(kPacket, p + 0x60u);
    setReg(ctx, 8, r);
    setReg64(ctx, 9, top);
    setReg64(ctx, 6, scissor);
    setReg64(ctx, 7, bottom);

    const uint32_t depth = g.ld32(raster() + 0x14u);
    setReg(ctx, 2, depth == 16u ? 0x10u : 4u);
    p = g.ld32(kPacket);
    put(p, (depth == 16u || depth == 4u) ? 1u : 0u, 0x45); // DTHE
    g.st32(kPacket, p + 0x10u);
    const uint64_t frameWord = g.ld64(gp - 0x7BA8u);
    put(p + 0x10u, frameWord, 0x4C); // FRAME_1
    g.st32(kPacket, p + 0x20u);
    put(p + 0x20u, frameWord, 0x4D); // FRAME_2
    g.st32(kPacket, p + 0x30u);
    setReg64(ctx, 5, frameWord);
    setReg(ctx, 10, 0x4D);
    setReg(ctx, 2, p + 0x20u);
    setReg(ctx, 3, p + 0x30u);
    setReg64(ctx, 4, sext(camera));
    call(rdram, ctx, runtime, 0x244960u, {});

    // the frustum
    const uint32_t planes = plugin + 0x60u;
    setReg(ctx, 16, planes);
    r = raster();
    const int32_t halfW = static_cast<int32_t>(g.ld32(r + 0xCu)) >> 1, halfH = static_cast<int32_t>(g.ld32(r + 0x10u)) >> 1;
    const float edge = fbits(0x44FFFDFFu), one = fbits(0x3F800000u), half = fbits(0x3F000000u);
    const float fw = cvtsw(halfW), fh = cvtsw(halfH);
    const float kx = mul_s(sub_s(div_s(sub_s(edge, fw), fw), one), half);
    const float ky = mul_s(sub_s(div_s(sub_s(edge, fh), fh), one), half);
    auto lf = [&](uint32_t a) { return std::bit_cast<float>(g.ld32(a)); };
    auto sf = [&](uint32_t a, float v) { g.st32(a, std::bit_cast<uint32_t>(v)); };
    // four corners A, B, C, D at camera + base: out A + (u + v), B + (u - v), C - (u + v), D - (u - v),
    // u = (B - C) * ky, v = (D - C) * kx
    float u[3], v[3], pl[3], mi[3];
    auto corners = [&](uint32_t base, uint32_t out, bool keep) {
        for (int i = 0; i < 3; ++i)
        {
            u[i] = mul_s(sub_s(lf(camera + base + 0xC + 4 * i), lf(camera + base + 0x18 + 4 * i)), ky);
            v[i] = mul_s(sub_s(lf(camera + base + 0x24 + 4 * i), lf(camera + base + 0x18 + 4 * i)), kx);
            pl[i] = add_s(u[i], v[i]);
            mi[i] = sub_s(u[i], v[i]);
            if (keep) // the second quad's terms go to the stack too
            {
                sf(frame.at(4 * i), u[i]);
                sf(frame.at(0x10 + 4 * i), v[i]);
                sf(frame.at(0x20 + 4 * i), pl[i]);
                sf(frame.at(0x30 + 4 * i), mi[i]);
            }
        }
        for (int i = 0; i < 3; ++i)
            sf(out + 4 * i, add_s(lf(camera + base + 4 * i), pl[i]));
        for (int i = 0; i < 3; ++i)
            sf(out + 0xC + 4 * i, add_s(lf(camera + base + 0xC + 4 * i), mi[i]));
        for (int i = 0; i < 3; ++i)
            sf(out + 0x18 + 4 * i, sub_s(lf(camera + base + 0x18 + 4 * i), pl[i]));
        for (int i = 0; i < 3; ++i)
            sf(out + 0x24 + 4 * i, sub_s(lf(camera + base + 0x24 + 4 * i), mi[i]));
    };
    corners(0x124u, plugin, false);
    corners(0x154u, plugin + 0x30u, true);
    uint8_t copy[20];
    std::memcpy(copy, &rdram[camera + 0x94u], 20);
    std::memcpy(&rdram[plugin + 0x60u], copy, 20);
    std::memcpy(copy, &rdram[camera + 0xA8u], 20);
    std::memcpy(&rdram[planes + 0x14u], copy, 20);

    // the side planes: point k of the corners is at plugin + 0xC * k
    auto pt = [&](int k, int i) { return lf(plugin + 0xCu * k + 4u * i); };
    float e1[3], e2[3];
    auto edge1 = [&](int a, int b) {
        for (int i = 0; i < 3; ++i)
            e1[i] = sub_s(pt(a, i), pt(b, i));
        for (int i = 0; i < 3; ++i)
            sf(frame.at(0x40 + 4 * i), e1[i]);
    };
    auto edge2 = [&](int a, int b) {
        for (int i = 0; i < 3; ++i)
            e2[i] = sub_s(pt(a, i), pt(b, i));
        for (int i = 0; i < 3; ++i)
            sf(frame.at(0x50 + 4 * i), e2[i]);
    };
    float last[3] = {}; // the cross terms the game leaves in f5 / f6 / f7
    auto plane = [&](uint32_t at, int through, const float (&a)[3], const float (&b)[3]) { // normal a x b
        const float n[3] = {sub_s(mul_s(a[1], b[2]), mul_s(a[2], b[1])), sub_s(mul_s(a[2], b[0]), mul_s(a[0], b[2])),
                            sub_s(mul_s(a[0], b[1]), mul_s(a[1], b[0]))};
        last[0] = n[0];
        for (int i = 0; i < 3; ++i)
            sf(at + 4 * i, n[i]);
        setReg(ctx, 5, at);
        call(rdram, ctx, runtime, 0x24E998u, {at, at});
        const float p0 = pt(through, 0), p1 = pt(through, 1), p2 = pt(through, 2);
        const float d = add_s(add_s(mul_s(p0, lf(at)), mul_s(p1, lf(at + 4))), mul_s(p2, lf(at + 8)));
        sf(at + 0xC, d);
        for (int i = 0; i < 3; ++i)
            rdram[at + 0x10 + i] = static_cast<uint8_t>((static_cast<int32_t>(g.ld32(at + 4 * i)) >> 31) + 1);
        ctx->f[0] = lf(at + 8);
        ctx->f[1] = d;
        ctx->f[2] = mul_s(p1, lf(at + 4));
        ctx->f[3] = lf(at + 4);
        ctx->f[4] = mul_s(p2, lf(at + 8));
        setReg(ctx, 4, (static_cast<int32_t>(g.ld32(at)) >> 31) + 1);
        setReg(ctx, 2, (static_cast<int32_t>(g.ld32(at + 4)) >> 31) + 1);
        setReg(ctx, 3, (static_cast<int32_t>(g.ld32(at + 8)) >> 31) + 1);
    };
    edge1(1, 5);
    edge2(6, 5);
    plane(plugin + 0x88u, 1, e1, e2);
    edge2(4, 5);
    plane(plugin + 0x9Cu, 1, e2, e1);
    edge1(3, 7);
    edge2(4, 7);
    plane(plugin + 0xB0u, 3, e1, e2);
    const float cx = last[0];
    edge2(6, 7);
    plane(plugin + 0xC4u, 3, e2, e1);
    setReg(ctx, 5, (static_cast<int32_t>(g.ld32(plugin + 0xC8u)) >> 31) + 1);
    ctx->f[5] = e1[1];
    ctx->f[6] = mul_s(e2[0], e1[2]);
    ctx->f[7] = cx;
    ctx->f[8] = pt(7, 1);
    ctx->f[9] = ky;
    ctx->f[10] = kx;

    // the camera's frame matrix for the renderer, and the begin-update count
    for (int i = 0; i < 4; ++i)
    {
        std::memcpy(&rdram[0x735580u + 0x10u * i], &rdram[camera + 0x20u + 0x10u * i], 16);
        if (i == 2)
            std::memcpy(&ctx->r[4], &rdram[camera + 0x40u], 16);
        else
            std::memcpy(&ctx->r[3], &rdram[camera + 0x20u + 0x10u * i], 16);
    }
    const uint32_t count = g.ld32(0x6B4174u) + 1u;
    g.st32(0x6B4174u, count);
    setReg(ctx, 5, count);
    setReg(ctx, 6, 0x735580u);
    finish(1);
}
