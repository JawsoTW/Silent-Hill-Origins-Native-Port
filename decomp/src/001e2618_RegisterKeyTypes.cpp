// 0x1E2618 RegisterKeyTypes(): puts the 100 0x18-byte slots at 0x6F8D08..0x6F9668 on the free list at 0x33E6DC
// (each pushed on the front), then registers the key chunk types with 0x275CF8(&desc), desc being a 0x34-byte
// descriptor on the stack: 0x1101 (key lists: 0x1E2958 / 0x1E28B0 / 0x1E2A40 / 0x1E2078), 0x1103 (packed keys,
// 0x14 bytes: UnpackKeyPair 0x1E1760, ReadKeyBlock 0x1E0B18, WriteKeyBlock 0x1E08C0), then, from a copy of the
// descriptor 0x275F30(0x44A07195) finds (none there: returns 1), 0x1102 (its +0x14 function kept at 0x6F8D00), and
// 0x1104 (packed keys, 0x1C bytes: UnpackKeyPair1104 0x1E1A38). Returns 1 when the last registration works, 0 when
// any fails. 0xE0-byte frame: return address at +0x40, fp +0x50, s7..s0 at +0x60..+0xD0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E2618, RegisterKeyTypes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kFree = 0x33E6DCu, kPool = 0x6F8D08u, kPoolEnd = kPool + 0x960u, kFn1102 = 0x6F8D00u;
    Frame f(ctx, 0xE0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8); // s0..s7
    std::memcpy(s + 16, &ctx->r[30], 16);  // fp
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x50), s[16]);
    g.st64(f.at(0x58), s[17]);
    g.st64(f.at(0x40), reg64(ctx, 31));

    uint32_t head = g.ld32(kFree);
    for (uint32_t slot = kPool; static_cast<int32_t>(slot) < static_cast<int32_t>(kPoolEnd); slot += 0x18u)
    {
        g.st32(kFree, slot);
        g.st32(slot, head);
        head = g.ld32(kFree);
    }

    const uint32_t d = f.at(0);
    const auto put = [&](uint32_t o, uint32_t v) { g.st32(d + o, v); };
    // s registers hold the shared reader functions through the calls, as in the original
    setReg(ctx, 16, 0x24u);
    setReg(ctx, 17, 0x14u);
    setReg(ctx, 18, 0x1E2A40u);
    setReg(ctx, 19, 0x251120u);
    setReg(ctx, 20, 0x251868u);
    setReg(ctx, 21, 0x2521A8u);
    setReg(ctx, 30, 0x1E2958u);
    put(0x0u, 0x1101u);
    put(0x14u, 0x251230u);
    put(0x1Cu, 0x252038u);
    put(0x4u, 0x24u);
    put(0x8u, 0x24u);
    put(0xCu, 0x251120u);
    put(0x10u, 0x251868u);
    put(0x18u, 0x2521A8u);
    put(0x20u, 0x1E2958u);
    put(0x24u, 0x1E28B0u);
    put(0x28u, 0x1E2A40u);
    put(0x2Cu, 0x14u);
    put(0x30u, 0x1E2078u);
    setReg(ctx, 2, 0x1E28B0u);
    setReg(ctx, 3, 0x1E2078u);
    uint32_t result = 0;
    call(rdram, ctx, runtime, 0x275CF8u, {d, 0x252038u, 0x251230u});
    if (reg64(ctx, 2) != 0)
    {
        setReg(ctx, 22, 0x1E08C0u);
        setReg(ctx, 23, 0x1E0B18u);
        put(0x0u, 0x1103u);
        put(0x4u, 0x24u);
        put(0xCu, 0x251120u);
        put(0x10u, 0x251868u);
        put(0x14u, 0x1E1760u);
        put(0x18u, 0x2521A8u);
        put(0x2Cu, 0x18u);
        put(0x8u, 0x14u);
        put(0x1Cu, 0u);
        put(0x20u, 0x1E0B18u);
        put(0x24u, 0x1E08C0u);
        put(0x28u, 0x1E2A40u);
        put(0x30u, 0u);
        setReg(ctx, 2, 0x1103u);
        setReg(ctx, 3, 0x18u);
        call(rdram, ctx, runtime, 0x275CF8u, {d, 0x1E1760u});
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t base = call(rdram, ctx, runtime, 0x275F30u, {0x44A07195u});
            if (reg64(ctx, 2) == 0)
            {
                result = 1;
            }
            else
            {
                uint8_t copy[0x30];
                for (uint32_t i = 0; i < 0x30u; ++i)
                    copy[i] = g.ld8(base + i);
                const uint32_t last = g.ld32(base + 0x30u);
                for (uint32_t i = 0; i < 0x30u; ++i)
                    g.st8(d + i, copy[i]);
                g.st32(d + 0x30u, last);
                uint64_t q[6];
                std::memcpy(q, copy, sizeof q);
                setReg64(ctx, 3, q[3]);
                g.st32(kFn1102, g.ld32(d + 0x14u));
                put(0x20u, 0x1E2958u);
                put(0x0u, 0x1102u);
                put(0x24u, 0x1E28B0u);
                put(0x2Cu, 0x14u);
                put(0x30u, 0x1E2078u);
                put(0x28u, 0x1E2A40u);
                setReg(ctx, 3, 0x1102u);
                call(rdram, ctx, runtime, 0x275CF8u, {d, 0x1E28B0u, 0x1E2078u});
                if (reg64(ctx, 2) != 0)
                {
                    put(0x0u, 0x1104u);
                    put(0x8u, 0x1Cu);
                    put(0x14u, 0x1E1A38u);
                    put(0x20u, 0x1E0B18u);
                    put(0x24u, 0x1E08C0u);
                    put(0x28u, 0x1E2A40u);
                    put(0x2Cu, 0x30u);
                    put(0x1Cu, 0u);
                    put(0x30u, 0u);
                    setReg(ctx, 2, 0x1E1A38u);
                    setReg(ctx, 3, 0x1Cu);
                    call(rdram, ctx, runtime, 0x275CF8u, {d, 0x30u});
                    setReg64(ctx, 3, reg64(ctx, 2));
                    result = reg64(ctx, 2) != 0 ? 1u : 0u;
                }
            }
        }
    }
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0x40)));
    ret(ctx, result);
}
