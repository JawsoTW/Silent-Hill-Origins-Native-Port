// 0x1D12C8 ListSaveSlots_1D12C8(): rebuilds the ten save-slot entries (0x12C bytes each, at *0x339B18).
// It looks up three strings (*0x339A54 "no data", *0x339A58 and *0x339A50, 0x1F3648), stores 0x1D65F8's result at
// 0x339B1C and refreshes the slots (0x1D1110). For slot n = 1..10 it formats the slot's file name (0x313F10 with the
// format at 0x6A0CC0 and 0x1F3750's value) and reads its header (0x1D6610, into +0x124). With a header the name goes
// to +0x40; when the slot also holds a game, +0x60 gets the header's place name, the play time (float seconds at
// header +0x20) is split into hours, minutes and seconds (0x26C4A8 rounding) and written to +0x64 and +0xA4, the
// save count (header +0x24) to +0xE4, and +0x128 gets the picture loaded from the header's path (0x1B4390). The
// slot's title line (+0) is then formatted from the chosen string and n. At the end the list's cursor 0x339B34 is
// reset to 0, the line at *0x339B20 is cleared and set to the first slot's title (format 0x6A0CB0).
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1D12C8, ListSaveSlots_1D12C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x180);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x160u, 0x150u, 0x140u, 0x130u, 0x120u, 0x110u, 0x100u, 0xF0u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0xE0u), q[16]);
        g.st64(f.at(0xE8u), q[17]);
        g.st64(f.at(0xD0u), reg64(ctx, 31));
        g.stf(f.at(0x178u), ctx->f[21]);
        g.stf(f.at(0x170u), ctx->f[20]);
    }
    const uint32_t name = f.at(0), path = f.at(0x40u), strings = f.at(0xC0u);
    g.st32(strings + 0u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x339A54u), 0}));
    g.st32(strings + 4u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x339A58u), 0}));
    g.st32(strings + 8u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x339A50u), 0}));
    g.st32(0x339B1Cu, call(rdram, ctx, runtime, 0x1D65F8u, {}));
    call(rdram, ctx, runtime, 0x1D1110u, {});
    g.st32(strings + 0xCu, path);
    for (uint32_t index = 0; index < 10; )
    {
        const uint32_t number = index + 1;
        const uint32_t value = call(rdram, ctx, runtime, 0x1F3750u, {});
        uint32_t title = g.ld32(strings + 0u);
        call(rdram, ctx, runtime, 0x313F10u, {name, 0x6A0CC0u, value, number});
        const uint32_t offset = index * 0x12Cu;
        const uint32_t header = call(rdram, ctx, runtime, 0x1D6610u, {name, g.ld32(0x339B18u) + offset + 0x124u});
        if (header != 0)
        {
            call(rdram, ctx, runtime, 0x3129C8u, {g.ld32(0x339B18u) + offset + 0x40u, name});
            title = g.ld32(strings + 4u);
            if (g.ld32(g.ld32(0x339B18u) + offset + 0x124u) != 0)
            {
                const uint32_t place = call(rdram, ctx, runtime, 0x1F3648u, {header, 0});
                title = g.ld32(strings + 8u);
                g.st32(g.ld32(0x339B18u) + offset + 0x60u, place);
                float time = g.ldf(header + 0x20u);
                ctx->f[12] = FPU_DIV_S(time, 3600.0f);
                call(rdram, ctx, runtime, 0x26C4A8u, {});
                const int32_t hours = cvtWS(ctx->f[0]);
                time = FPU_SUB_S(time, FPU_MUL_S(FPU_MUL_S(static_cast<float>(hours), 60.0f), 60.0f));
                ctx->f[12] = FPU_DIV_S(time, 60.0f);
                call(rdram, ctx, runtime, 0x26C4A8u, {});
                const int32_t minutes = cvtWS(ctx->f[0]);
                ctx->f[12] = FPU_SUB_S(time, FPU_MUL_S(static_cast<float>(minutes), 60.0f));
                call(rdram, ctx, runtime, 0x26C4A8u, {});
                const int32_t seconds = cvtWS(ctx->f[0]);
                const uint32_t h = static_cast<uint32_t>(hours), m = static_cast<uint32_t>(minutes),
                               s = static_cast<uint32_t>(seconds);
                call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B18u) + offset + 0x64u, 0x6A0CC8u, h, m, s});
                call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B18u) + offset + 0xA4u, 0x6A0CE8u, h, m, s});
                const int32_t saves = static_cast<int16_t>(g.ld16(header + 0x24u));
                call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B18u) + offset + 0xE4u, 0x6A0D08u, static_cast<uint32_t>(saves)});
                call(rdram, ctx, runtime, 0x313F10u, {g.ld32(strings + 0xCu), 0x6A0D18u, header});
                const uint32_t picture = call(rdram, ctx, runtime, 0x1B4390u, {g.ld32(strings + 0xCu), 1});
                g.st32(g.ld32(0x339B18u) + offset + 0x128u, picture);
            }
        }
        call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B18u) + offset, title, number});
        index = number;
    }
    g.st32(0x339B34u, 0);
    g.st16(g.ld32(0x339B20u), 0);
    const uint32_t first = g.ld32(0x339B34u) * 0x12Cu;
    call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B20u), 0x6A0CB0u, g.ld32(0x339B18u) + first});
    retVoid(ctx); // v0 is what the last call left
}
