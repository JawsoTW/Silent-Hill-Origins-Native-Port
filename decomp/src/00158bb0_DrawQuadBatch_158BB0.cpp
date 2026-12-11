// 0x158BB0 DrawQuadBatch(batch): sets the batch's texture (+0xC) through the state hook at [0x730FE8] (state 1),
// then turns its quads (count +4, 0x50 bytes each from +8: four positions of 12 bytes, RGBA at +0x40, the UV
// rectangle u0 v0 u1 v1 at +0x30) into a stack vertex buffer of 0x24-byte vertices {x y z, RGBA, -, u v} and an index
// list of two triangles per quad, skipping quads with alpha 0. If any were made, they go to the GS
// (SendPacketToGs (vertices, 4n, 0, 0x19)) and, when that worked, are drawn (Im2DRenderPrimitive2480A8 (3,
// indices, 6n), ClearCurrentRecord48).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x158BB0, DrawQuadBatch, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t batch = arg(ctx, 0);
    const Frame frame(ctx, 0x1410);
    const uint32_t sp = frame.at(0), indices = frame.at(0x1200), temp = frame.at(0x1380);
    const int saves[8][2] = {{16, 0x1400}, {17, 0x13F0}, {20, 0x13C0}, {18, 0x13E0}, {19, 0x13D0}, {21, 0x13B0},
                             {22, 0x13A0}, {31, 0x1390}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        retVoid(ctx);
    };

    setReg64(ctx, 5, sext(g.ld32(batch + 0xCu)));
    setReg(ctx, 4, 1u);
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {}); // the texture
    int32_t left = static_cast<int32_t>(g.ld32(batch + 4u));
    uint32_t quad = g.ld32(batch + 8u);
    uint32_t vertex = sp, index = indices, first = 0, made = 0, lastPos = 0;
    for (; left > 0; --left, quad += 0x50u)
    {
        setReg(ctx, 2, g.ld8(quad + 0x43u));
        if (g.ld8(quad + 0x43u) == 0) // invisible
            continue;
        ++made;
        for (uint32_t k = 0; k < 4; ++k)
        {
            const uint32_t v = vertex + k * 0x24u;
            for (uint32_t c = 0; c < 3; ++c)
                g.st32(temp + c * 4u, g.ld32(quad + k * 12u + c * 4u));
            g.stu64(v, g.ldu64(temp));
            g.st32(v + 8u, g.ld32(temp + 8u));
            for (uint32_t c = 0; c < 4; ++c)
                g.st8(v + 0xCu + c, g.ld8(quad + 0x40u + c));
        }
        lastPos = quad + 0x38u;
        const uint32_t u0 = g.ld32(quad + 0x30u), v0 = g.ld32(quad + 0x34u), u1 = g.ld32(quad + 0x38u),
                       v1 = g.ld32(quad + 0x3Cu);
        g.st32(vertex + 0x1Cu, u0);
        g.st32(vertex + 0x20u, v0);
        g.st32(vertex + 0x40u, u1);
        g.st32(vertex + 0x44u, g.ld32(quad + 0x34u));
        g.st32(vertex + 0x64u, g.ld32(quad + 0x38u));
        g.st32(vertex + 0x68u, v1);
        g.st32(vertex + 0x88u, g.ld32(quad + 0x30u));
        g.st32(vertex + 0x8Cu, g.ld32(quad + 0x3Cu));
        const uint16_t tri[6] = {static_cast<uint16_t>(first), static_cast<uint16_t>(first + 1),
                                 static_cast<uint16_t>(first + 2), static_cast<uint16_t>(first + 2),
                                 static_cast<uint16_t>(first + 3), static_cast<uint16_t>(first)};
        for (uint32_t c : {5u, 0u, 1u, 3u, 4u, 2u})
            g.st16(index + c * 2u, tri[c]);
        vertex += 0x90u;
        first += 4u;
        index += 0xCu;
    }
    if (made == 0)
        return finish();

    if (lastPos != 0)
        setReg64(ctx, 8, sext(lastPos));
    setReg64(ctx, 9, sext(vertex));
    setReg64(ctx, 10, sext(index));
    setReg64(ctx, 11, sext(first));
    setReg(ctx, 4, sp);
    setReg(ctx, 5, made * 4u);
    setReg(ctx, 6, 0u);
    setReg(ctx, 7, 0x19u);
    call(rdram, ctx, runtime, 0x247FA8u, {}); // SendPacketToGs
    if (static_cast<uint32_t>(reg64(ctx, 2)) == 0)
        return finish();
    ctx->lo = made * 6u;
    ctx->hi = 0;
    setReg(ctx, 4, 3u);
    setReg(ctx, 5, indices);
    setReg(ctx, 6, made * 6u);
    call(rdram, ctx, runtime, 0x2480A8u, {}); // Im2DRenderPrimitive2480A8
    call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    finish();
}
