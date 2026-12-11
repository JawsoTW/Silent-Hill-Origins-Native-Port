// 0x25DB28 CollectVisibleSectors(world, camera): walks the world's sector tree (from the root at +0x1C of the world
// in the camera's plugin block, camera + the word at gp-0x7A08) and lists every sector inside the camera's six
// frustum planes (camera+0x94, 0x14 each: normal, distance, and the indices of the box corner to test) in the
// block {list +0, capacity +4, count +8}, growing it by 0x32 with 0x25D038 when full (returning early when that
// fails). A split node (+0 = its axis offset) is skipped on a side the camera's box (max +0x118, min +0x10C)
// misses; with both sides in, the far side waits on a stack and the near one (the camera position's side of the
// plane value +4; the other order when the world's +0xC is 2) is walked first. Returns the world. The registers
// the original works in are left as it leaves them.
// 0x1D0-byte frame: the node stack +0, the camera position +0x100, box max +0x110 / min +0x120, the tested corner
// +0x130, ra +0x140, s7..s0 +0x150..+0x1C0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x25DB28, CollectVisibleSectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t world64 = reg64(ctx, 4);
    const uint32_t world = static_cast<uint32_t>(world64);
    const uint32_t camera = reg(ctx, 5);
    Frame f(ctx, 0x1D0);
    const uint32_t sp = f.at(0);
    uint64_t s[16]; // s0-s7
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x1C0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x1C8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x140u), ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, world64);
        retVoid(ctx);
    };
    const uint32_t block = camera + g.ld32(reg(ctx, 28) - 0x7A08u);
    const uint32_t planes = camera + 0x94u;
    setReg(ctx, 4, g.ld32(camera + 4u));
    call(rdram, ctx, runtime, 0x226528u);
    const uint32_t m = reg(ctx, 2);
    const auto copy12 = [&](uint32_t to, uint32_t from, int r8, int r4) {
        const uint64_t lo = g.ld64(from);
        const uint32_t hi = g.ld32(from + 8u);
        g.st64(to, lo);
        g.st32(to + 8u, hi);
        setReg64(ctx, r8, lo);
        setReg(ctx, r4, hi);
    };
    copy12(sp + 0x100u, m + 0x30u, 3, 4);      // the camera position
    copy12(sp + 0x110u, camera + 0x118u, 7, 8); // the box max
    copy12(sp + 0x120u, camera + 0x10Cu, 4, 5); // the box min
    setReg(ctx, 3, g.ld32(block + 0xCu));
    const bool reversed = g.ld32(world + 0xCu) == 2u; // s6
    setReg(ctx, 2, g.ld32(world + 0xCu) ^ 2u);
    uint32_t node = g.ld32(g.ld32(block + 0xCu) + 0x1Cu);
    uint32_t stack = sp; // s1
    int32_t depth = 0;   // s3
    int32_t count = 0;   // s4
    do
    {
        const int32_t kind = static_cast<int32_t>(g.ld32(node));
        setReg(ctx, 4, static_cast<uint32_t>(kind));
        setReg(ctx, 3, sp + static_cast<uint32_t>(kind));
        if (kind < 0)
        {
            // a sector: inside every plane?
            const uint32_t box = node + 0x48u;
            setReg(ctx, 9, box);
            setReg(ctx, 7, planes + 0x78u);
            setReg(ctx, 6, 0xC);
            bool outside = false;
            uint32_t p = planes;
            do
            {
                setReg(ctx, 5, p);
                const uint32_t ix = g.ld8(p + 0x10u) * 0xCu, iy = g.ld8(p + 0x11u) * 0xCu, iz = g.ld8(p + 0x12u) * 0xCu;
                ctx->lo = sx(iz);
                ctx->hi = 0;
                setReg(ctx, 2, box + ix);
                setReg(ctx, 3, box + iy);
                setReg(ctx, 8, iz);
                setReg(ctx, 4, box + iz);
                const float x = g.ldf(box + ix), y = g.ldf(box + iy + 4u), z = g.ldf(box + iz + 8u);
                g.stf(sp + 0x130u, x);
                g.stf(sp + 0x134u, y);
                g.stf(sp + 0x138u, z);
                ctx->f[4] = g.ldf(p + 4u);
                ctx->f[5] = g.ldf(p + 0xCu);
                ctx->f[0] = mul_s(y, ctx->f[4]);
                ctx->f[2] = z;
                ctx->f[3] = mul_s(z, g.ldf(p + 8u));
                ctx->f[1] = sub_s(add_s(add_s(mul_s(x, g.ldf(p)), ctx->f[0]), ctx->f[3]), ctx->f[5]);
                const uint32_t d = std::bit_cast<uint32_t>(ctx->f[1]);
                setReg(ctx, 3, d);
                if (static_cast<int32_t>(d) > 0)
                {
                    outside = true;
                    break;
                }
                p += 0x14u;
                setReg(ctx, 5, p);
                setReg(ctx, 2, p < planes + 0x78u ? 1u : 0u);
            } while (p < planes + 0x78u);
            if (!outside)
            {
                setReg(ctx, 2, count < static_cast<int32_t>(g.ld32(block + 4u)) ? 1u : 0u);
                if (count >= static_cast<int32_t>(g.ld32(block + 4u)))
                {
                    setReg(ctx, 4, block);
                    setReg(ctx, 5, 0x32);
                    call(rdram, ctx, runtime, 0x25D038u);
                    if (reg64(ctx, 2) == 0)
                    {
                        g.st32(block + 8u, static_cast<uint32_t>(count));
                        return finish();
                    }
                }
                const uint32_t list = g.ld32(block);
                setReg(ctx, 3, list);
                setReg(ctx, 2, list + (static_cast<uint32_t>(count) << 2));
                g.st32(list + (static_cast<uint32_t>(count) << 2), node);
                ++count;
            }
            // the next node waiting
            node = g.ld32(stack);
            --depth;
            stack -= 4u;
        }
        else
        {
            // a split: which sides does the camera's box reach?
            const uint32_t at = sp + static_cast<uint32_t>(kind);
            setReg(ctx, 2, at);
            setReg(ctx, 5, node);
            const float hiSide = sub_s(g.ldf(at + 0x110u), g.ldf(node + 0x10u));
            const float loSide = sub_s(g.ldf(node + 0x14u), g.ldf(at + 0x120u));
            ctx->f[3] = g.ldf(node + 0x10u);
            ctx->f[2] = g.ldf(at + 0x120u);
            ctx->f[1] = hiSide;
            ctx->f[0] = loSide;
            setReg(ctx, 3, std::bit_cast<uint32_t>(hiSide));
            setReg(ctx, 2, std::bit_cast<uint32_t>(loSide));
            if (static_cast<int32_t>(std::bit_cast<uint32_t>(hiSide)) >= 0)
                node = g.ld32(node + 0xCu); // only the right side
            else if (static_cast<int32_t>(std::bit_cast<uint32_t>(loSide)) >= 0)
                node = g.ld32(node + 8u); // only the left side
            else
            {
                // both: the camera's side first
                ctx->f[1] = g.ldf(node + 4u);
                ctx->f[0] = g.ldf(at + 0x100u);
                const bool below = lt_s(ctx->f[1], ctx->f[0]);
                const bool leftFirst = reversed ? below : !below;
                stack += 4u;
                ++depth;
                if (leftFirst)
                {
                    const uint32_t right = g.ld32(node + 0xCu);
                    setReg(ctx, 2, right);
                    node = g.ld32(node + 8u);
                    g.st32(stack, right);
                }
                else
                {
                    const uint32_t left = g.ld32(node + 8u);
                    setReg(ctx, 2, left);
                    node = g.ld32(node + 0xCu);
                    g.st32(stack, left);
                }
            }
        }
    } while (depth >= 0);
    g.st32(block + 8u, static_cast<uint32_t>(count));
    finish();
}
