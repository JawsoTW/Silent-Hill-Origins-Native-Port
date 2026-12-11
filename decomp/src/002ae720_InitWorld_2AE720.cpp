// 0x2AE720 InitWorld_2AE720(world, owner, desc, f12 scale): sets up a physics world in place. desc +0 holds flags;
// its counts size the tables. Two arenas live in the world: +0x40C the "scratch" one (base +0x40C, top +0x414) and
// +0x418 the main one (base +0x418, top +0x420), each with memory from AllocAligned_2B4AD0(size, 16, 0x30900) sized
// by SizeScratch_2AE2C0 / SizeTotal_2AE4B0. Most tables come from the main arena; a flag picks the scratch arena for
// one table and starts it over from its base:
//   flag 8    the broadphase (2C49B0) and, with flag 2 or 4, the tables after them keep using it,
//   flag 2    the 0x14-byte contacts unless flag 8,  flag 4  the 0x28-byte bodies' solver data unless 2 or 8,
//   flag 1    the islands (2C48B0),  flag 0x20  the joints' lists,  flag 0x10  the solver (2C0880) unless 0x20,
//   flag 0x40 the 0x40-byte joint rows unless 0x10 or 0x20.
// Every table is 16-aligned and cleared (MemSet_2B4A40). Constants come from gp -0x7EFC .. -0x7EE8 (+0xC is
// scale * [gp-0x7EFC], +0x14 2 * scale). It ends with three function pointers (+0x404, +0xF4, +0xF8) and returns
// the world. Register writes before each call are kept as the game does them (the kit's fakes hash them).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2AE720, InitWorld_2AE720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    enum { V0 = 2, V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10, T3 = 11 };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const auto rr = [&](int r) { return reg(ctx, r); };
    const uint32_t world = arg(ctx, 0), owner = arg(ctx, 1), desc = arg(ctx, 2);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x90);
    const uint32_t scratch = world + 0x40Cu, mainArena = world + 0x418u;
    const auto d = [&](uint32_t off) { return g.ld32(desc + off); };
    const auto align16 = [](uint32_t x) { return (x + 0xFu) & 0xFFFFFFF0u; };
    const auto mult = [&](uint32_t a, uint32_t b) { // mult: lo / hi, the low word returned
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto memset0 = [&](uint32_t at, uint32_t bytes) { // MemSet_2B4A40(at, 0, bytes)
        R(A0, at);
        R(A1, 0u);
        R(A2, bytes);
        call(rdram, ctx, runtime, 0x2B4A40u, {});
    };
    const auto restartScratch = [&] { // the scratch arena starts over from its base
        R(V0, g.ld32(scratch));
        g.st32(scratch + 8u, g.ld32(scratch));
    };

    // the two arenas
    R(V0, d(0));
    g.st32(world + 0x6Cu, d(0));
    call(rdram, ctx, runtime, 0x2AE2C0u, {desc}); // SizeScratch
    const uint32_t scratchSize = rr(V0);
    g.st32(world + 0x410u, scratchSize);
    call(rdram, ctx, runtime, 0x2B4AD0u, {scratchSize, 0x10u, 0x30900u}); // AllocAligned
    g.st32(world + 0x414u, rr(V0));
    g.st32(world + 0x40Cu, rr(V0));
    call(rdram, ctx, runtime, 0x2AE4B0u, {desc}); // SizeTotal
    const uint32_t mainSize = rr(V0) - g.ld32(world + 0x410u);
    g.st32(world + 0x41Cu, mainSize);
    call(rdram, ctx, runtime, 0x2B4AD0u, {mainSize, 0x10u, 0x30900u});
    g.st32(world + 0x420u, rr(V0));
    g.st32(world + 0x418u, rr(V0));
    call(rdram, ctx, runtime, 0x2C0EB0u, {});
    const uint32_t clock = rr(V0);

    // the settings
    // PS2RECOMP-QUIRK: mul.s / add.s go through the PS2 float helpers
    const float scaled = mul_s(scale, g.ldf(rr(28) - 0x7EFCu));
    const float twice = add_s(scale, scale);
    const float k6 = g.ldf(rr(28) - 0x7EF8u), k5 = g.ldf(rr(28) - 0x7EF4u), k2 = g.ldf(rr(28) - 0x7EF0u);
    const float k3 = g.ldf(rr(28) - 0x7EECu), k4 = g.ldf(rr(28) - 0x7EE8u);
    ctx->f[0] = 0.0f;
    ctx->f[1] = scaled;
    ctx->f[2] = k2;
    ctx->f[3] = k3;
    ctx->f[4] = k4;
    ctx->f[5] = k5;
    ctx->f[6] = k6;
    g.st32(world + 4u, 100u);
    g.st32(world + 0x20u, d(0x3C));
    g.st32(world + 8u, 300u);
    g.st32(world + 0x48u, 0xA0u);
    g.st32(world + 0x44u, 0xA0u);
    g.stf(world + 0x50u, 0.0f);
    g.stf(world + 0x54u, 0.0f);
    g.st32(world + 0x70u, owner);
    g.st32(world + 0x58u, clock);
    g.stf(world + 0x4Cu, 0.0f);
    g.stf(world + 0xCu, scaled);
    g.stf(world + 0x10u, k2);
    g.stf(world + 0x18u, k3);
    g.stf(world + 0x24u, k6);
    g.stf(world + 0x28u, k4);
    g.stf(world + 0x60u, k5);
    g.st32(world + 0x68u, 1u);
    g.stf(world + 0x1Cu, k6);
    g.stf(world + 0x5Cu, k5);
    g.stf(world + 0x14u, twice);

    // per-body words (+0x74), the 0x14-byte records (+0x80, count +0x88), the pair words (+0xB4, count +0xBC)
    uint32_t at = align16(g.ld32(mainArena + 8u));
    R(V1, at);
    g.st32(mainArena + 8u, at);
    g.st32(world + 0x74u, at);
    R(A3, world + 0x4Cu);
    R(T0, 1u);
    memset0(at, d(0x10) << 2);
    g.st32(world + 0x78u, 0u);
    g.st32(world + 0x7Cu, d(0x10));
    at = align16(align16(g.ld32(mainArena + 8u) + (d(0x10) << 2)));
    R(V1, d(0x10));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0x80u, at);
    memset0(at, mult(d(0x1C), 0x14u));
    {
        const uint32_t n = d(0x1C);
        R(V1, n);
        const uint32_t bytes = mult(n, 0x14u);
        g.st32(world + 0x88u, n);
        g.st32(world + 0x84u, 0u);
        at = align16(align16(g.ld32(mainArena + 8u) + bytes));
        g.st32(mainArena + 8u, at);
        g.st32(world + 0xB4u, at);
        memset0(at, d(0xC) << 2);
    }
    {
        const uint32_t n = d(0xC);
        g.st32(world + 0xBCu, n);
        g.st32(world + 0xB8u, 0u);
        R(V1, n << 2);
        at = align16(g.ld32(mainArena + 8u) + (n << 2));
        R(V0, at);
        g.st32(mainArena + 8u, at);
        call(rdram, ctx, runtime, 0x2D4F20u, {mainArena, d(0x20)}); // the shape table
        g.st32(world + 0xC0u, rr(V0));
    }

    // the broadphase
    uint32_t arena = mainArena;
    R(V1, d(0) & 8u);
    if (d(0) & 8u)
    {
        arena = scratch;
        restartScratch();
    }
    call(rdram, ctx, runtime, 0x2C49B0u, {arena, world + 0x37Cu, world, desc});

    // the contacts (0x14 bytes each)
    arena = mainArena;
    {
        const uint32_t n = d(0x20);
        g.st32(world + 0x3E8u, n);
        const uint32_t list = align16(g.ld32(mainArena + 8u));
        R(V1, list);
        const uint32_t flags = d(0);
        R(A1, flags);
        R(A0, flags & 2u);
        g.st32(world + 0x3E0u, list);
        const uint32_t bytes = mult(d(0x20), 0x14u);
        R(A2, bytes);
        g.st32(world + 0x3E4u, 0u);
        R(V0, align16(bytes + list));
        g.st32(mainArena + 8u, align16(bytes + list));
        if (flags & 2u)
        {
            R(V0, flags & 8u);
            arena = scratch;
            if (!(flags & 8u))
                restartScratch();
        }
    }

    // the bodies' solver data: +0xD8 (0x40 bytes), +0xDC (0x28 bytes each but the last), +0xE0 count, then (main
    // arena) +0xCC / +0xD0 word tables and +0xD4 the 0x28-byte records
    {
        const uint32_t base = align16(g.ld32(arena + 8u));
        R(A2, base);
        const uint32_t rows = mult(d(0x10) - 1u, 0x28u);
        R(A0, rows);
        const uint32_t count = d(8);
        R(A3, count);
        g.st32(world + 0xD8u, base);
        g.st32(world + 0xE0u, count);
        const uint32_t second = align16(align16(align16((base + 0x3Fu) & 0xFFFFFFF0u) + rows)); // after the 0x40-byte block
        R(V0, second);
        const uint32_t end = align16(second + (count << 4));
        R(V1, end);
        g.st32(world + 0xDCu, second);
        g.st32(arena + 8u, end);
    }
    arena = mainArena;
    at = align16(g.ld32(mainArena + 8u));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0xCCu, at);
    memset0(at, d(0x10) << 2);
    R(V1, d(0x10) << 2);
    at = align16(align16(g.ld32(mainArena + 8u) + (d(0x10) << 2)));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0xD0u, at);
    memset0(at, d(0xC) << 2);
    R(V1, d(0xC) << 2);
    at = align16(align16(g.ld32(mainArena + 8u) + (d(0xC) << 2)));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0xD4u, at);
    memset0(at, mult(d(0x10), 0x28u));
    {
        const uint32_t n = d(0x10);
        R(V1, n);
        const uint32_t bytes = mult(n, 0x28u);
        const uint32_t flags = d(0);
        R(A1, flags);
        R(A0, flags & 4u);
        g.st32(world + 0xC4u, n);
        g.st32(world + 0xC8u, 0u);
        R(V0, align16(g.ld32(mainArena + 8u) + bytes));
        g.st32(mainArena + 8u, align16(g.ld32(mainArena + 8u) + bytes));
        if (flags & 4u)
        {
            R(V0, flags & 0xAu);
            arena = scratch;
            if (!(flags & 0xAu))
                restartScratch();
        }
    }
    call(rdram, ctx, runtime, 0x2AE1F8u, {arena, world + 0x1Cu, desc});

    // the islands
    R(V0, d(0) & 1u);
    if (d(0) & 1u)
    {
        arena = scratch;
        restartScratch();
    }
    else
        arena = mainArena;
    R(A2, d(8));
    R(A3, d(0xC));
    R(T0, d(0x14));
    call(rdram, ctx, runtime, 0x2C48B0u, {arena, world + 0xE4u});

    // the joints: +0x8C (0xE0 bytes each), then the lists +0x9C / +0xA8 (words, 16 bytes each)
    arena = mainArena;
    at = align16(g.ld32(mainArena + 8u));
    g.st32(mainArena + 8u, at);
    g.st32(world + 0x8Cu, at);
    memset0(at, mult(d(0x20), 0xE0u));
    {
        const uint32_t n = d(0x20);
        const uint32_t bytes = mult(n, 0xE0u);
        g.st32(world + 0x94u, n);
        R(V1, d(0) & 0x20u);
        g.st32(world + 0x90u, 0u);
        R(V0, align16(g.ld32(mainArena + 8u) + bytes));
        g.st32(mainArena + 8u, align16(g.ld32(mainArena + 8u) + bytes));
        if (d(0) & 0x20u)
        {
            restartScratch();
            arena = scratch;
        }
    }
    at = align16(g.ld32(arena + 8u));
    g.st32(arena + 8u, at);
    g.st32(world + 0x9Cu, at);
    memset0(at, d(0x20) << 2);
    {
        const uint32_t n = d(0x20);
        R(V1, n << 2);
        g.st32(world + 0xA4u, n);
        g.st32(world + 0xA0u, 0u);
        at = align16(align16(g.ld32(arena + 8u) + (n << 2)));
        g.st32(arena + 8u, at);
        g.st32(world + 0xA8u, at);
        memset0(at, d(0x20) << 4);
    }
    {
        const uint32_t n = d(0x20);
        const uint32_t flags = d(0);
        R(A0, n << 4);
        R(A2, flags);
        R(V1, n << 2);
        R(A1, flags & 0x10u);
        const uint32_t end = align16(g.ld32(arena + 8u) + (n << 4));
        R(V0, end);
        g.st32(world + 0xB0u, n << 2);
        g.st32(world + 0xACu, 0u);
        g.st32(arena + 8u, end);
        if (!(flags & 0x10u))
            arena = mainArena;
        else
        {
            R(V0, flags & 0x20u);
            arena = scratch;
            if (!(flags & 0x20u))
                restartScratch();
        }
    }

    // the solver
    R(V0, d(0x20));
    R(T0, d(0x28) << 2);
    R(T2, d(0x20) + d(0x18));
    R(T1, d(0x14));
    R(T3, d(0x10));
    call(rdram, ctx, runtime, 0x2C0880u, {arena, world + 0xFCu, world + 0x168u, world + 0x400u});
    R(T0, d(0x28) << 2);
    R(T1, d(0x14));
    R(T2, d(0x10));
    call(rdram, ctx, runtime, 0x2C0430u, {arena, world + 0x364u, world + 0x2C4u, world + 0x3FCu});

    // the 0x40-byte joint rows (+0x98), one for each joint (+0xB0 of each)
    {
        const uint32_t flags = d(0);
        R(V1, flags);
        R(V0, flags & 0x30u);
        if (!(flags & 0x40u))
            arena = mainArena;
        else
        {
            arena = scratch;
            if (!(flags & 0x30u))
                restartScratch();
        }
    }
    at = align16(g.ld32(arena + 8u));
    g.st32(arena + 8u, at);
    g.st32(world + 0x98u, at);
    memset0(at, d(0x20) << 6);
    {
        const uint32_t n = d(0x20);
        R(A0, n);
        R(T0, 0u);
        R(V1, n << 6);
        R(V0, align16(g.ld32(arena + 8u) + (n << 6)));
        g.st32(arena + 8u, align16(g.ld32(arena + 8u) + (n << 6)));
        if (n != 0u)
        {
            // the compiler's four-times unrolled loop, with its registers: joint i's +0xB0 = rows + 0x40 * i
            const uint32_t joints = g.ld32(world + 0x8Cu);
            R(A1, joints);
            R(T2, n);
            R(A0, n & 3u);
            R(A3, 0u);
            uint32_t done = 0, off = 0, slot = joints + 0xB0u;
            R(V1, slot);
            const auto one = [&] {
                ++done;
                const uint32_t v = g.ld32(world + 0x98u) + off;
                R(V0, v);
                g.st32(slot, v);
                off += 0x40u;
                slot += 0xE0u;
            };
            int start; // where the unrolled loop is entered
            if (static_cast<int32_t>(n) <= 0)
                start = 2;
            else if ((n & 3u) == 0u)
                start = 3;
            else if ((n & 3u) < 2u)
                start = 2;
            else if ((n & 3u) < 3u)
                start = 1;
            else
                start = 0;
            bool more = true;
            if (start == 0)
            {
                g.st32(joints + 0xB0u, g.ld32(world + 0x98u));
                slot = joints + 0x190u;
                off = 0x40u;
                done = 1;
            }
            if (start <= 1)
                one();
            if (start <= 2)
            {
                one();
                more = done < n;
                R(T1, more ? 1u : 0u);
            }
            if (more)
            {
                uint32_t row = slot;
                do
                {
                    const uint32_t rows = g.ld32(world + 0x98u);
                    R(V1, off + 0x40u);
                    R(A0, off + 0x80u);
                    R(A1, off + 0xC0u);
                    done += 4u;
                    g.st32(row, rows + off);
                    more = done < n;
                    R(T1, more ? 1u : 0u);
                    g.st32(row + 0xE0u, g.ld32(world + 0x98u) + off + 0x40u);
                    R(V1, g.ld32(world + 0x98u) + off + 0x80u);
                    g.st32(row + 0x1C0u, g.ld32(world + 0x98u) + off + 0x80u);
                    R(V0, g.ld32(world + 0x98u) + off + 0xC0u);
                    g.st32(row + 0x2A0u, g.ld32(world + 0x98u) + off + 0xC0u);
                    off += 0x100u;
                    row += 0x380u;
                } while (more);
                R(A2, row);
            }
            R(A3, off);
            R(T0, done);
        }
    }

    // the callbacks
    g.st32(world + 0x44u, d(0x2C));
    R(V1, 0x2B4B68u);
    R(A0, 0x2A6338u);
    R(A1, 0x2A59A8u);
    R(A2, d(0x28));
    g.st32(world + 0x404u, 0x2B4B68u);
    g.st32(world + 0xF4u, 0x2A6338u);
    g.st32(world + 0x48u, d(0x28));
    g.st32(world + 0xF8u, 0x2A59A8u);
    g.st32(world + 0x64u, 0u);
    ret(ctx, world);
}
