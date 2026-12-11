// 0x1E3788 ReadMeshKeyAt(a0, key, a2, mesh, t in f12): picks the pair of keys around t and hands it to the mesh's
// reader. Pair = (key, a2) by default. When the anim set at 0x338A30 is loaded, its table (+0x1C, 16-byte rows by
// the key's first word) gives the row's keys at +4 and +8: if both are set with key4+4 < t < key8+4 they become the
// pair; else 0x184E50(set, index, mesh+0x24's +8 word, &pair[0], &pair[1], t) looks the pair up.
// Then the function at (mesh+0x24)+0x14 is called with (a0, pair[0], pair[1], mesh, t), and its v0 is returned.
// 0x50-byte frame: the pair at +0/+4, return address +0x10, s1 +0x20, s0 +0x30, f20 +0x40.
#include "upper_fpu.h"

PS2X_DECOMP(0x1E3788, ReadMeshKeyAt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kSet = 0x338A30u;
    const uint32_t a0 = arg(ctx, 0), key = arg(ctx, 1), a2 = arg(ctx, 2), mesh = arg(ctx, 3);
    const float t = ctx->f[12];
    Frame f(ctx, 0x50);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    const float f20 = ctx->f[20];
    g.stf(f.at(0x40), f20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 16, mesh);
    setReg64(ctx, 17, a0);

    const uint32_t set = g.ld32(kSet);
    const uint32_t index = g.ld32(key);
    g.st32(f.at(4), a2);
    g.st32(f.at(0), key);
    const uint32_t reader = g.ld32(mesh + 0x24u);
    const uint32_t readerArg = g.ld32(reader + 8u);
    if (set != 0)
    {
        const uint32_t row = g.ld32(set + 0x1Cu) + (index << 4);
        const uint32_t k4 = g.ld32(row + 4u);
        bool found = false;
        if (k4 != 0 && lt_s(g.ldf(k4 + 4u), t))
        {
            const uint32_t k8 = g.ld32(row + 8u);
            if (lt_s(t, g.ldf(k8 + 4u)))
            {
                g.st32(f.at(0), k4);
                g.st32(f.at(4), g.ld32(row + 8u));
                found = true;
            }
        }
        if (!found)
        {
            setReg(ctx, 8, f.at(4));
            setReg(ctx, 9, index);
            setReg(ctx, 10, 0x340000u);
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x184E50u, {g.ld32(kSet), index, readerArg, f.at(0)});
        }
        else
        {
            setReg(ctx, 8, f.at(4));
            setReg(ctx, 9, index);
            setReg(ctx, 10, 0x340000u);
        }
    }
    else
    {
        setReg(ctx, 8, f.at(4));
        setReg(ctx, 9, index);
        setReg(ctx, 10, 0x340000u);
    }
    ctx->f[20] = t;
    ctx->f[12] = t;
    const uint32_t fn = g.ld32(g.ld32(mesh + 0x24u) + 0x14u);
    call(rdram, ctx, runtime, fn, {a0, g.ld32(f.at(0)), g.ld32(f.at(4)), mesh});
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ld64(f.at(0x10)));
    ctx->f[20] = g.ldf(f.at(0x40));
    retVoid(ctx);
}
