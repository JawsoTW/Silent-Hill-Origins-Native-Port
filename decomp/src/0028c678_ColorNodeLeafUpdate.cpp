// 0x28C678 ColorNodeLeafUpdate(node, scale, offset) (type 2 of DispatchByType289A20): when the node is active
// (flag 4 of +8) the colour transform is combined with the caller's: scale' = +0x90 * scale, offset' = +0xA0 *
// scale + offset * 255 (four floats each, on the stack at +0 / +0x10). Then either
// - a node with a target (+0xB8): every colour of its source (+0xB0, its +8: count +0x24, destinations +0x20) is
//   the byte colour at +0xB4 (RGBA) * scale' + offset', converted (cvt.w.s) and clamped to 0..255, stored at the
//   destination's +4; flag 8 is cleared, the level matrix updated (as below), the target's frame (+4) transformed
//   by the view matrix (0x2267A0(frame, 0x287680(), 0)) and the target's callback (+0x48) called with it; or
// - else the level matrix is updated (flag 2: push +0x10 with 0x287570, copy the current level entry (0x287920) to
//   +0x50, clear flag 2; else push +0x50 with 0x287850), and each entry of the list at +0xB0 (12 bytes: flags,
//   data, material; 0x24A4A8 / 0x24A530 of its +0) has its material's four colours (+0x30, +0x48, +0x18, +0x00;
//   16 bytes each) copied to the stack, scaled and biased there (0x28E9A8), handed with the data to 0x28FBD8 (flag
//   1) or 0x2906A8, and copied back.
// Last 0x287818. Returns the node.
// PS2RECOMP-QUIRK: mul.s / add.s / cvt.s.w / cvt.w.s as in the game (f0 as the game leaves it).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x28C678, ColorNodeLeafUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xD0); // the game's stack frame: scale' +0, offset' +0x10, colours +0x20..+0x5F, bytes +0x60
    const uint32_t node = arg(ctx, 0), scale = arg(ctx, 1), offset = arg(ctx, 2);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    if ((g.ld32(node + 8u) & 4u) == 0)
        return ret(ctx, node);

    // the combined colour transform
    const uint32_t scaleOut = stackFrame.at(0), offsetOut = stackFrame.at(0x10);
    for (uint32_t i = 0; i < 4; ++i)
        stf(scaleOut + 4u * i, mul_s(ldf(node + 0x90u + 4u * i), ldf(scale + 4u * i)));
    float last = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        last = add_s(mul_s(ldf(node + 0xA0u + 4u * i), ldf(scale + 4u * i)), mul_s(ldf(offset + 4u * i), 255.0f));
        stf(offsetOut + 4u * i, last);
    }
    ctx->f[0] = last;

    auto updateLevelMatrix = [&]() {
        if ((g.ld32(node + 8u) & 2u) == 0)
        {
            call(rdram, ctx, runtime, 0x287850u, {node + 0x50u});
            return;
        }
        call(rdram, ctx, runtime, 0x287570u, {node + 0x10u});
        const uint32_t level = call(rdram, ctx, runtime, 0x287920u);
        auto load16 = [&](uint32_t at, uint64_t &lo, uint64_t &hi) { // lq / sq ignore the low 4 address bits
            lo = g.ld64(at & ~15u);
            hi = g.ld64((at & ~15u) + 8u);
        };
        auto store16 = [&](uint32_t at, uint64_t lo, uint64_t hi) {
            g.st64(at & ~15u, lo);
            g.st64((at & ~15u) + 8u, hi);
        };
        uint64_t lo, hi;
        load16(level, lo, hi);
        const uint32_t cleared = g.ld32(node + 8u) & ~2u;
        store16(node + 0x50u, lo, hi);
        load16(level + 0x10u, lo, hi);
        store16(node + 0x60u, lo, hi);
        load16(level + 0x20u, lo, hi);
        store16(node + 0x70u, lo, hi);
        const uint64_t quad[2] = {lo, hi}; // left in a0 (and the flags in a1) for the callees after this
        load16(level + 0x30u, lo, hi);
        g.st32(node + 8u, cleared);
        store16(node + 0x80u, lo, hi);
        std::memcpy(&ctx->r[4], quad, 16);
        setReg(ctx, 5, cleared);
    };

    if (g.ld32(node + 0xB8u) != 0)
    {
        // per-vertex colours for the target
        const uint32_t source = g.ld32(g.ld32(node + 0xB0u) + 8u);
        const uint32_t count = g.ld32(source + 0x24u);
        const uint32_t bytesAt = stackFrame.at(0x60);
        for (uint32_t k = 0; k < count; ++k)
        {
            const uint32_t colour = g.ld32(node + 0xB4u) + 4u * k;
            uint8_t out[4];
            int32_t whole4[4];
            for (uint32_t i = 0; i < 4; ++i)
            {
                const float value = add_s(mul_s(cvtsw(g.ld8(colour + i)), ldf(scaleOut + 4u * i)),
                                          ldf(offsetOut + 4u * i));
                const int32_t whole = cvtws(value);
                whole4[i] = whole;
                int32_t clamped = whole < 0x100 ? whole : 0xFF;
                if (!(-1 < clamped))
                    clamped = 0;
                out[i] = static_cast<uint8_t>(clamped);
                if (i == 3)
                    ctx->f[0] = std::bit_cast<float>(whole); // the game's last cvt.w.s lands in f0
            }
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(bytesAt + i, out[i]);
            const uint32_t to = g.ld32(g.ld32(source + 0x20u) + 4u * k);
            for (uint32_t i = 0; i < 4; ++i) // lwl / lwr, swl / swr: 4 bytes at any alignment
                g.st8(to + 4u + i, g.ld8(bytesAt + i));
            // what the game's loop leaves in a0-a3 (the callees below pass them on to fake ones)
            const int32_t alpha = whole4[3] < 0x100 ? whole4[3] : 0xFF;
            setReg(ctx, 4, g.ld32(bytesAt));
            setReg(ctx, 5, -1 < alpha ? 1u : 0u);
            setReg(ctx, 6, static_cast<uint32_t>(whole4[1]));
            setReg(ctx, 7, static_cast<uint32_t>(whole4[2]));
        }
        g.st32(node + 8u, g.ld32(node + 8u) & ~8u);
        updateLevelMatrix();
        const uint32_t target = g.ld32(node + 0xB8u);
        const uint32_t view = call(rdram, ctx, runtime, 0x287680u);
        call(rdram, ctx, runtime, 0x2267A0u, {g.ld32(target + 4u), view, 0});
        const uint32_t again = g.ld32(node + 0xB8u);
        call(rdram, ctx, runtime, g.ld32(again + 0x48u), {again});
        call(rdram, ctx, runtime, 0x287818u);
        return ret(ctx, node);
    }

    // each material of the list, through the stack
    updateLevelMatrix();
    const uint32_t list = g.ld32(g.ld32(node + 0xB0u));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {list});
    const uint32_t count = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(g.ld32(node + 0xB0u))});
    const uint32_t end = entries + count * 12u;
    constexpr uint32_t kParts[4][2] = {{0x30u, 0x20u}, {0x48u, 0x30u}, {0x18u, 0x40u}, {0x00u, 0x50u}};
    auto move16 = [&](uint32_t to, uint32_t from) { // two ldl / ldr and sdl / sdr pairs
        uint32_t w[4];
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ld32(from + 4u * i);
        for (uint32_t i = 0; i < 4; ++i)
            g.st32(to + 4u * i, w[i]);
    };
    for (uint32_t e = entries; e != end; e += 12u)
    {
        const uint32_t material = g.ld32(e + 8u);
        for (const auto &p : kParts)
            move16(stackFrame.at(p[1]), material + p[0]);
        call(rdram, ctx, runtime, 0x28E9A8u,
             {material, stackFrame.at(0x20), stackFrame.at(0x30), stackFrame.at(0x40), stackFrame.at(0x50), scaleOut,
              offsetOut});
        const uint32_t data = g.ld32(e + 4u);
        call(rdram, ctx, runtime, (g.ld32(e) & 1u) != 0 ? 0x28FBD8u : 0x2906A8u, {data, material});
        for (const auto &p : kParts)
            move16(material + p[0], stackFrame.at(p[1]));
    }
    call(rdram, ctx, runtime, 0x287818u);
    return ret(ctx, node);
}
