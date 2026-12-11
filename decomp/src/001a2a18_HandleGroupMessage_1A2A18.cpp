// 0x1A2A18 HandleGroupMessage_1A2A18(group, msg): a monster group's message handler. msg +0 is the message id,
// compared with five ids the game sets at run time; msg +4 is its data. The members are group +0xC.. (count +8);
// each member's brain is at member +0x1510 (its mode at brain +0x1340). "Player" below is
// [Addr6F8948_1D8030() +0x14], its position GetPart40_13C330(player).
//   [0x6BF880]: clears group +0x470 and the global 0x33909C.
//   [0x6F8880]: StepAll_1AA2B8(GetSingleton_1A9F10(), f12 = data +8), then UpdateGroup_1A30A0(group, data +0x14).
//   [0x6B4668]: every member within the radius data +0x10 of the point data +0..+8 that is not already in mode 2 or 3
//               goes to mode 2 toward the player (SetMode_1A1768(brain, 2, player position)).
//   [0x6B4608]: the member whose +0x40 part is [0x6B4250] gives a range (+0x2820..+0x2824, default 3..4); every
//               other member's +0x285C becomes the larger of it and a random value in the range (not below 0).
//   [0x6F8180]: every member faces the player: its +0x40 part gets the matrix (right, up (0, 1, 0), direction to
//               the player flattened and normalised, member position) through its virtual slot +0x38 (vtable at
//               member +0x74), then goes to mode 2 unless already in 2 or 3.
// The game builds every vector in 12-byte stack copies; they are written the same way here (the kit hashes the
// registers they leave behind).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1A2A18, HandleGroupMessage_1A2A18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t group = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x180);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    // a 12-byte copy (ldl/ldr + lw, sdl/sdr + sw) whose two words are left in registers lo64 and hi32
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const auto setF = [&](uint32_t at, float v) { g.stf(at, v); };
    // PS2RECOMP-QUIRK: sub.s, mul.s, add.s, div.s, sqrt.s, cvt.s.w and the compares go through the PS2 float helpers
    const auto playerPosition = [&] {
        const uint32_t players = call(rdram, ctx, runtime, 0x1D8030u, {});
        setReg(ctx, 4, players != 0u ? g.ld32(players + 0x14u) : 0u);
        return call(rdram, ctx, runtime, 0x13C330u, {arg(ctx, 0)});
    };
    const auto inAttackMode = [&](uint32_t brain) { return g.ld32(brain + 0x1340u) - 2u < 2u; };
    const auto countMembers = [&] { return g.ld32(group + 8u); };

    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    setReg(ctx, 3, 0x6C0000u);
    if (id == g.ld32(0x6BF880u))
    {
        g.st32(group + 0x470u, 0u);
        setReg(ctx, 2, 0x340000u);
        g.st32(0x33909Cu, 0u);
        return retVoid(ctx);
    }
    setReg(ctx, 3, g.ld32(0x6F8880u));
    setReg(ctx, 2, 0x6B0000u);
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t data = g.ld32(msg + 4u);
        const uint32_t which = g.ld32(data + 0x14u);
        const uint32_t singleton = call(rdram, ctx, runtime, 0x1A9F10u, {group, msg, id});
        f[12] = g.ldf(data + 8u);
        call(rdram, ctx, runtime, 0x1AA2B8u, {singleton});
        f[12] = g.ldf(data + 8u);
        call(rdram, ctx, runtime, 0x1A30A0u, {group, which});
        return retVoid(ctx);
    }
    setReg(ctx, 3, g.ld32(0x6B4668u));
    if (id == g.ld32(0x6B4668u))
    {
        // members near a point go after the player
        const uint32_t data = g.ld32(msg + 4u);
        if (data == 0u)
            return retVoid(ctx);
        const uint32_t players = call(rdram, ctx, runtime, 0x1D8030u, {group, msg, id});
        if ((players != 0u ? g.ld32(players + 0x14u) : 0u) == 0u)
            return retVoid(ctx);
        const float radius = g.ldf(data + 0x10u);
        setReg(ctx, 2, countMembers());
        const float radius2 = mul_s(radius, radius);
        f[0] = radius;
        if (countMembers() == 0u)
            return retVoid(ctx);
        for (uint32_t i = 0; i < countMembers(); ++i)
        {
            const uint32_t member = g.ld32(group + 0xCu + 4u * i);
            setReg(ctx, 4, member);
            if (member == 0u)
                continue;
            const uint32_t brain = member + 0x1510u;
            if (inAttackMode(brain))
                continue;
            const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {member + 0x40u});
            copy12(sp(0u), at, 3, 4);
            f[1] = sub_s(g.ldf(sp(0u)), g.ldf(data));
            f[2] = sub_s(g.ldf(sp(4u)), g.ldf(data + 4u));
            f[3] = sub_s(g.ldf(sp(8u)), g.ldf(data + 8u));
            setF(sp(0x20u), f[1]);
            setF(sp(0x24u), f[2]);
            setF(sp(0x28u), f[3]);
            copy12(sp(0x10u), sp(0x20u), 7, 2);
            f[0] = mul_s(g.ldf(sp(0x10u)), g.ldf(sp(0x10u)));
            f[2] = mul_s(g.ldf(sp(0x14u)), g.ldf(sp(0x14u)));
            f[1] = mul_s(g.ldf(sp(0x18u)), g.ldf(sp(0x18u)));
            f[0] = add_s(f[0], f[2]);
            f[0] = add_s(f[0], f[1]);
            if (!le_s(f[0], radius2))
                continue;
            const uint32_t target = playerPosition();
            call(rdram, ctx, runtime, 0x1A1768u, {brain, 2u, target});
        }
        setReg(ctx, 2, 0u);
        return retVoid(ctx);
    }
    setReg(ctx, 3, g.ld32(0x6B4608u));
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6B4608u))
    {
        // spread the other members' +0x285C randomly over the current member's range
        const uint32_t count = countMembers();
        uint32_t current = 0xFFFFFFFFu;
        float low = 3.0f, high = 4.0f;
        uint32_t i = 0;
        setReg(ctx, 5, 0u);
        setReg(ctx, 8, count); // t0
        if (count != 0u)
        {
            setReg(ctx, 7, count);
            setReg(ctx, 9, 0x6B4238u); // t1
            for (; i < count; ++i)
            {
                const uint32_t member = g.ld32(group + 0xCu + 4u * i);
                setReg(ctx, 4, member);
                if (member == 0u)
                    continue;
                setReg(ctx, 3, g.ld32(0x6B4250u));
                if (member + 0x40u != g.ld32(0x6B4250u))
                    continue;
                high = g.ldf(member + 0x2824u);
                current = i;
                low = g.ldf(member + 0x2820u);
            }
            setReg(ctx, 5, i);
            setReg(ctx, 6, group + 0xCu + 4u * i);
            setReg(ctx, 2, 0u);
        }
        else
            setReg(ctx, 2, 0u);
        if (count == 0u)
            return retVoid(ctx);
        const float scale = fbits(0x30000000u); // 1 / 2^31
        for (uint32_t j = 0; j < countMembers(); ++j)
        {
            const uint32_t member = g.ld32(group + 0xCu + 4u * j);
            if (member == 0u || j == current)
                continue;
            const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}));
            f[0] = cvtsw(r);
            g.st32(sp(0xC0u), 0u);
            f[2] = sub_s(high, low);
            f[1] = g.ldf(sp(0xC0u));
            f[0] = mul_s(f[0], scale);
            f[0] = mul_s(f[0], f[2]);
            f[0] = add_s(low, f[0]);
            setF(sp(0xC4u), f[0]);
            f[1] = g.ldf(lt_s(f[1], f[0]) ? sp(0xC4u) : sp(0xC0u));
            setF(sp(0xC4u), f[1]);
            const uint32_t spread = member + 0x285Cu;
            f[0] = g.ldf(spread);
            f[0] = g.ldf(lt_s(f[0], f[1]) ? sp(0xC4u) : spread);
            setF(spread, f[0]);
        }
        setReg(ctx, 2, 0u);
        return retVoid(ctx);
    }
    setReg(ctx, 3, g.ld32(0x6F8180u));
    if (id != g.ld32(0x6F8180u))
        return retVoid(ctx);

    // every member faces the player
    {
        const uint32_t players = call(rdram, ctx, runtime, 0x1D8030u, {group, msg, id});
        if ((players != 0u ? g.ld32(players + 0x14u) : 0u) == 0u)
            return retVoid(ctx);
    }
    setReg(ctx, 2, countMembers());
    if (countMembers() == 0u)
        return retVoid(ctx);
    for (uint32_t i = 0; i < countMembers(); ++i)
    {
        const uint32_t slot = group + 0xCu + 4u * i;
        if (g.ld32(slot) == 0u)
            continue;
        const uint32_t target = playerPosition();
        copy12(sp(0u), target, 5, 6);
        const uint32_t member = g.ld32(slot);
        const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {member + 0x40u});
        copy12(sp(0x10u), at, 4, 5);
        // up (0, 1, 0), forward (0, 0, 1), right (1, 0, 0)
        g.st32(sp(0x20u), 0u);
        setF(sp(0x24u), 1.0f);
        g.st32(sp(0x28u), 0u);
        g.st32(sp(0x30u), 0u);
        g.st32(sp(0x34u), 0u);
        setF(sp(0x38u), 1.0f);
        setF(sp(0x40u), 1.0f);
        g.st32(sp(0x44u), 0u);
        g.st32(sp(0x48u), 0u);
        // the direction to the player, flattened (y = 0)
        f[3] = g.ldf(sp(0x10u));
        f[1] = sub_s(g.ldf(sp(0u)), f[3]);
        f[4] = g.ldf(sp(0x14u));
        f[0] = g.ldf(sp(8u));
        f[3] = g.ldf(sp(0x18u));
        f[2] = sub_s(g.ldf(sp(4u)), f[4]);
        setF(sp(0x70u), f[1]);
        f[0] = sub_s(f[0], f[3]);
        setF(sp(0x74u), f[2]);
        setF(sp(0x78u), f[0]);
        copy12(sp(0x60u), sp(0x70u), 2, 3);
        g.st32(sp(0x70u), 0u);
        g.st32(sp(0x74u), 0u);
        setF(sp(0x78u), 1.0f);
        g.st32(sp(0x64u), 0u);
        // normalise it; a zero direction becomes (0, 0, 1)
        const float zero = g.ldf(sp(0x64u));
        f[0] = mul_s(g.ldf(sp(0x60u)), g.ldf(sp(0x60u)));
        f[1] = mul_s(g.ldf(sp(0x68u)), g.ldf(sp(0x68u)));
        f[0] = add_s(f[0], zero);
        f[0] = add_s(f[0], f[1]);
        if (eq_s(f[0], zero))
            copy12(sp(0x60u), sp(0x70u), 6, 7);
        else
        {
            call(rdram, ctx, runtime, 0x1190B0u, {sp(0x60u), sp(0x60u)}); // Dot3
            f[0] = sqrt_s(f[0]);
            f[3] = f[0];
            if (lt_s(zero, f[0]))
                f[3] = div_s(1.0f, f[0]);
            f[0] = g.ldf(sp(0x60u));
            f[1] = g.ldf(sp(0x64u));
            f[2] = g.ldf(sp(0x68u));
            f[0] = mul_s(f[0], f[3]);
            f[1] = mul_s(f[1], f[3]);
            f[2] = mul_s(f[2], f[3]);
            setF(sp(0x60u), f[0]);
            setF(sp(0x64u), f[1]);
            setF(sp(0x68u), f[2]);
        }
        copy12(sp(0x50u), sp(0x60u), 4, 5);
        copy12(sp(0x30u), sp(0x50u), 2, 3);
        // right = up x forward
        {
            const float ux = g.ldf(sp(0x20u)), uy = g.ldf(sp(0x24u)), uz = g.ldf(sp(0x28u));
            const float fx = g.ldf(sp(0x30u)), fy = g.ldf(sp(0x34u)), fz = g.ldf(sp(0x38u));
            f[7] = mul_s(uz, fy);
            f[5] = mul_s(uy, fz);
            f[0] = mul_s(ux, fy);
            f[4] = mul_s(uy, fx);
            f[2] = mul_s(uz, fx);
            f[1] = mul_s(ux, fz);
            f[3] = fx;
            f[6] = fz;
            f[5] = sub_s(f[5], f[7]);
            f[0] = sub_s(f[0], f[4]);
            f[2] = sub_s(f[2], f[1]);
            setF(sp(0x40u), f[5]);
            setF(sp(0x48u), f[0]);
            setF(sp(0x44u), f[2]);
        }
        // the matrix rows at sp +0x80: right, up, forward, position
        copy12(sp(0x90u), sp(0x20u), 6, 7);
        copy12(sp(0xA0u), sp(0x30u), 4, 5);
        copy12(sp(0x80u), sp(0x40u), 2, 3);
        copy12(sp(0xB0u), sp(0x10u), 7, 2);
        const uint32_t self = g.ld32(slot);
        const uint32_t part = self + 0x40u;
        const uint32_t vtable = g.ld32(self + 0x74u);
        const uint32_t fn = g.ld32(vtable + 0x3Cu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 7, part);
        setReg(ctx, 6, fn);
        call(rdram, ctx, runtime, fn,
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x38u))), sp(0x80u), fn, part});
        const uint32_t brain = g.ld32(slot) + 0x1510u;
        if (inAttackMode(brain))
            continue;
        const uint32_t player = playerPosition();
        call(rdram, ctx, runtime, 0x1A1768u, {brain, 2u, player});
    }
    setReg(ctx, 2, 0u);
    retVoid(ctx);
}
