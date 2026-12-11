// 0x2B1B88 StepPhysicsWorld_2B1B88(world): one physics step. world: +0 dt, +0x20 the last row index, +0x2C the
// object list it builds, +0x30 position rows (12 bytes), +0x34 orientation rows (16), +0x38 box rows (32), +0x3C
// dt rows (4), +0x40 the u16 first row per group, +0x70 -> -> the body set (+0x10 its integrate block, +0x44 the
// group count), +0x74 / +0x78 the object list and count, +0xC8 / +0xD4 islands (0x28 bytes: +0 objects, +0xC
// count, +0x18 flags). Clears the group rows; for each island not flagged 3, gives each visible object
// (IsWorldLinkVisible_2B19A8) whose parts (+0xC u16) still fit before +0x20 its rows from 1 on (by its group,
// +0x20 u16); keeps the objects with rows; copies each part body's position (record +0x30) and orientation into
// the rows with dt; IntegrateBodies_2BE530; calls each awake island object's +0x20 and +0x1C methods (flag 1 =
// asleep); then for each kept object places each part (PlaceOnLink_2B1820), boxes it (BoxAroundSegment_2B42E0),
// writes its record (rotation from the orientation: 2 / |q|^2, flag 3 at +0xC, the position at +0x30) and
// orientation, joins the boxes (BoxUnion_2B4168), calls its +0x20 method and SetItemBit_2AD1F8 (+0x24, the object,
// the box); then GatherBodyPairs_2ACCB8 (count to world +0x84), CollidePairList_2CB858, BeginAndRunEffect_2D2E08,
// and for each kept object IntegrateBodyOrientation_2BE220 per part (with the object's first dt row for all of
// them) and its +0x20 / +0x1C methods. v0 = world. The argument registers the callees see (a3 and t2 too) are left
// as the game leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B1B88, StepPhysicsWorld_2B1B88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0);
    const uint64_t world64 = reg64(ctx, 4);
    const Frame frame(ctx, 0x160);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    auto madd = [&](uint32_t a, uint32_t b) { // after an mtlo of the row base
        const uint64_t hiLo = static_cast<uint64_t>(static_cast<uint32_t>(ctx->hi)) << 32;
        const uint64_t acc = hiLo | static_cast<uint32_t>(ctx->lo);
        setLoHi(acc + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    auto method = [&](uint32_t obj, uint32_t slot) { // obj->vtable[slot](obj)
        const uint32_t vtable = g.ld32(obj), fn = g.ld32(vtable + slot);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {obj});
    };
    auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t a = g.ldu64(from);
        const uint32_t b = g.ld32(from + 8);
        g.stu64(to, a);
        g.st32(to + 8, b);
    };
    auto copy16 = [&](uint32_t to, uint32_t from) {
        const uint64_t a = g.ldu64(from), b = g.ldu64(from + 8);
        g.stu64(to, a);
        g.stu64(to + 8, b);
    };
    auto island = [&](uint32_t i) { return g.ld32(world + 0xD4) + 0x28 * i; };
    auto partBody = [&](uint32_t obj, uint32_t k) { return g.ld32(g.ld32(obj + 0x10) + 0xC * k + 4); };
    // a body's record tables: +0 the 64-byte records, +0x10 the 16-byte ones
    auto bodyRecords = [&](uint32_t body) { return g.ld32(g.ld32(body) + 0x10); };
    const uint32_t marks = g.ld32(world + 0x40);
    g.st32(at(0x8C), marks);
    for (const uint32_t o : {0x7Cu, 0x80u, 0x84u, 0x88u, 0x70u})
        g.st32(at(o), 0);
    g.st32(at(0x74), 1); // the next free row
    const uint32_t groups = g.ld32(g.ld32(g.ld32(world + 0x70)) + 0x44);
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(at(0x8C)), 0, groups * 2});
    setReg(ctx, 7, g.ld32(world + 0x74)); // a3, which the visibility test sees
    g.st32(at(0x78), g.ld32(world + 0x74));
    // rows for the visible objects of each island not flagged 3
    for (uint32_t i = 0; i < g.ld32(world + 0xC8); ++i)
    {
        setReg(ctx, 10, 0x28); // t2
        const uint32_t e = mult(i, 0x28) + g.ld32(world + 0xD4);
        if (g.ld32(e + 0x18) & 3)
            continue;
        g.st32(at(0x78), g.ld32(e));
        if (g.ld32(e + 0xC) == 0)
            continue;
        mult(i, 0x28);
        uint32_t list = g.ld32(e);
        for (uint32_t k = 0; k < g.ld32(island(i) + 0xC); ++k, list += 4)
        {
            if (call(rdram, ctx, runtime, 0x2B19A8u, {world, g.ld32(list)}) != 0)
            {
                const uint32_t obj = g.ld32(list), next = g.ld32(at(0x74)), parts = g.ld16(obj + 0xC);
                if (!(g.ld32(world + 0x20) < parts + next - 1))
                {
                    g.st32(at(0x70), g.ld32(at(0x70)) + 1);
                    g.st16(g.ld32(at(0x8C)) + 2 * g.ld16(obj + 0x20), static_cast<uint16_t>(next));
                    g.st32(at(0x74), parts + next);
                }
            }
            g.st32(at(0x78), g.ld32(at(0x78)) + 4);
        }
    }
    if (g.ld32(world + 0xC8) != 0)
        setReg(ctx, 10, 0x28);
    if (g.ld32(at(0x70)) != 0)
    {
        for (const uint32_t o : {0x2Cu, 0x30u, 0x34u, 0x38u, 0x3Cu})
            g.st32(at(0x78 + o - 0x2C), g.ld32(world + o));
        // keep the objects that got rows (a count with the top bit set would run on: the game's loop is unrolled by 4)
        const uint32_t count = g.ld32(world + 0x78), from = g.ld32(world + 0x74);
        uint32_t out = g.ld32(at(0x78));
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t obj = g.ld32(from + 4 * i);
            if (g.ld16(g.ld32(at(0x8C)) + 2 * g.ld16(obj + 0x20)) != 0)
            {
                g.st32(out, obj);
                out += 4;
            }
        }
        // each kept object's part bodies into its rows: position, orientation, dt
        for (uint32_t j = 0; j < g.ld32(at(0x70));)
        {
            const uint32_t slotAt = 4 * j + g.ld32(at(0x78));
            g.st32(at(0x98), ++j);
            const uint32_t obj0 = g.ld32(slotAt);
            const uint32_t parts = g.ld16(obj0 + 0xC), row = g.ld16(g.ld32(at(0x8C)) + 2 * g.ld16(obj0 + 0x20));
            if (parts == 0)
                continue;
            ctx->lo = sext(g.ld32(at(0x7C)));
            const uint32_t pos = madd(row, 0xC), dt = 4 * row + g.ld32(at(0x88)), turn = 16 * row + g.ld32(at(0x80));
            for (uint32_t k = 0; k < parts; ++k)
            {
                const uint32_t body = partBody(g.ld32(slotAt), k);
                copy12(pos + 0xC * k, g.ld32(bodyRecords(body)) + (g.ld32(body + 4) << 6) + 0x30);
                copy16(turn + 0x10 * k, g.ld32(bodyRecords(body) + 0x10) + (g.ld32(body + 4) << 4));
                g.stf(dt + 4 * k, g.ldf(world));
            }
        }
    }
    // integrate the bodies
    {
        const uint32_t block = g.ld32(g.ld32(g.ld32(world + 0x70)) + 0x10);
        setReg64(ctx, 8, g.ldu64(block + 0x18));
        setReg64(ctx, 4, g.ldu64(block + 0x0));
        setReg64(ctx, 5, g.ldu64(block + 0x10));
        setReg64(ctx, 6, g.ldu64(block + 0x8));
        setReg64(ctx, 7, g.ldu64(block + 0x50));
        ctx->f[12] = g.ldf(world);
        call(rdram, ctx, runtime, 0x2BE530u);
    }
    // the awake islands' objects: their +0x20 and +0x1C methods
    if (g.ld32(world + 0xC8) != 0)
    {
        mult(0, 0x28);
        for (uint32_t i = 0; i < g.ld32(world + 0xC8);)
        {
            const uint32_t e = static_cast<uint32_t>(ctx->lo) + g.ld32(world + 0xD4);
            g.st32(at(0x98), i + 1);
            if (!(g.ld32(e + 0x18) & 1) && g.ld32(e + 0xC) != 0)
            {
                mult(i, 0x28);
                for (uint32_t k = 0; k < g.ld32(island(i) + 0xC); ++k)
                {
                    const uint32_t obj = g.ld32(g.ld32(island(i)) + 4 * k);
                    method(obj, 0x20);
                    method(obj, 0x1C);
                }
            }
            i = g.ld32(at(0x98));
            if (i < g.ld32(world + 0xC8))
                mult(i, 0x28);
        }
    }
    if (g.ld32(at(0x70)) == 0)
    {
        setReg64(ctx, 2, world64);
        retVoid(ctx);
        return;
    }
    // place each kept object's parts: box them, write their records, join the boxes (at sp +0)
    for (uint32_t j = 0; j < g.ld32(at(0x70));)
    {
        g.st32(at(0x9C), 4 * j);
        const uint32_t slotAt = 4 * j + g.ld32(at(0x78));
        g.st32(at(0x98), ++j);
        const uint32_t obj0 = g.ld32(slotAt);
        const uint32_t parts = g.ld16(obj0 + 0xC), row = g.ld16(g.ld32(at(0x8C)) + 2 * g.ld16(obj0 + 0x20));
        if (parts != 0)
        {
            ctx->lo = sext(g.ld32(at(0x7C)));
            g.st32(at(0x90), slotAt);
            uint32_t pos = madd(row, 0xC);
            uint32_t box = 32 * row + g.ld32(at(0x84));
            g.st32(at(0x94), at(0x20));
            g.st32(at(0xA0), 0);
            uint32_t turn = 16 * row + g.ld32(at(0x80));
            uint32_t placed = 0;
            for (uint32_t k = 0; k < parts; ++k, box += 0x20, pos += 0xC, turn += 0x10)
            {
                if (call(rdram, ctx, runtime, 0x2B1820u, {g.ld32(g.ld32(at(0x90))), k, g.ld32(at(0x94))}) != 0)
                {
                    ctx->f[12] = g.ldf(at(0x2C));
                    call(rdram, ctx, runtime, 0x2B42E0u, {box, pos, g.ld32(at(0x94))});
                    setReg(ctx, 10, g.ld32(at(0xA0)));
                    const uint32_t body = g.ld32(g.ld32(g.ld32(g.ld32(at(0x90))) + 0x10) + g.ld32(at(0xA0)) + 4);
                    // the rotation: s = 2 / |q|^2, then the products the game keeps at sp +0x30..+0x68
                    const float x = g.ldf(turn), y = g.ldf(turn + 4), z = g.ldf(turn + 8), w = g.ldf(turn + 0xC);
                    const float xyz2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
                    const float len2 = FPU_ADD_S(FPU_MUL_S(w, w), xyz2);
                    const float s = FPU_DIV_S(2.0f, len2);
                    const float xs = FPU_MUL_S(x, s), ys = FPU_MUL_S(y, s), zs = FPU_MUL_S(z, s);
                    g.stf(at(0x30), xs);
                    g.stf(at(0x34), ys);
                    g.stf(at(0x38), zs);
                    g.stf(at(0x40), FPU_MUL_S(xs, w));
                    g.stf(at(0x44), FPU_MUL_S(ys, w));
                    g.stf(at(0x48), FPU_MUL_S(zs, w));
                    const uint32_t records = g.ld32(bodyRecords(body));
                    const uint32_t rec = (g.ld32(body + 4) << 6) + records;
                    g.stf(at(0x50), FPU_MUL_S(x, xs));
                    g.stf(at(0x54), FPU_MUL_S(y, ys));
                    g.stf(at(0x58), FPU_MUL_S(z, zs));
                    const float yyzz = FPU_ADD_S(g.ldf(at(0x54)), g.ldf(at(0x58)));
                    g.stf(at(0x60), FPU_MUL_S(y, zs));
                    g.stf(at(0x64), FPU_MUL_S(z, xs));
                    g.stf(at(0x68), FPU_MUL_S(x, ys));
                    auto sp = [&](uint32_t o) { return g.ldf(at(o)); };
                    g.stf(rec + 0x0, FPU_SUB_S(1.0f, yyzz));
                    g.stf(rec + 0x4, FPU_ADD_S(sp(0x68), sp(0x48)));
                    g.stf(rec + 0x8, FPU_SUB_S(sp(0x64), sp(0x44)));
                    g.stf(rec + 0x10, FPU_SUB_S(sp(0x68), sp(0x48)));
                    g.stf(rec + 0x14, FPU_SUB_S(1.0f, FPU_ADD_S(sp(0x58), sp(0x50))));
                    g.stf(rec + 0x18, FPU_ADD_S(sp(0x60), sp(0x40)));
                    g.stf(rec + 0x20, FPU_ADD_S(sp(0x64), sp(0x44)));
                    g.st32(rec + 0xC, 3);
                    g.stf(rec + 0x24, FPU_SUB_S(sp(0x60), sp(0x40)));
                    g.st32(rec + 0x30, 0);
                    g.st32(rec + 0x34, 0);
                    g.st32(rec + 0x38, 0);
                    g.stf(rec + 0x28, FPU_SUB_S(1.0f, FPU_ADD_S(sp(0x50), sp(0x54))));
                    ++placed;
                    setReg(ctx, 5, 1); // a1, as the game leaves it when no join follows
                    copy12((g.ld32(body + 4) << 6) + records + 0x30, pos);
                    const uint64_t q0 = g.ldu64(turn), q1 = g.ldu64(turn + 8);
                    setReg64(ctx, 10, q0); // t2 / t4 keep the orientation's halves
                    setReg64(ctx, 12, q1);
                    const uint32_t to = g.ld32(bodyRecords(body) + 0x10) + (g.ld32(body + 4) << 4);
                    g.stu64(to, q0);
                    g.stu64(to + 8, q1);
                    if (placed == 1)
                        for (uint32_t o = 0; o < 0x20; o += 8)
                            g.st64(at(o), g.ld64((box & ~0xFu) + (o & 0x10) + (o & 8)));
                    else
                        call(rdram, ctx, runtime, 0x2B4168u, {at(0), at(0), box});
                }
                g.st32(at(0xA0), g.ld32(at(0xA0)) + 0xC);
                setReg(ctx, 6, g.ld32(at(0xA0))); // a2
            }
        }
        else
            setReg(ctx, 5, g.ld32(at(0x8C))); // a1 still holds the group rows
        const uint32_t slot = g.ld32(at(0x9C)) + g.ld32(at(0x78));
        setReg(ctx, 7, g.ld32(at(0x9C)));
        setReg(ctx, 10, g.ld32(at(0x78)));
        method(g.ld32(slot), 0x20);
        const uint32_t obj = g.ld32(slot);
        call(rdram, ctx, runtime, 0x2AD1F8u, {g.ld32(obj + 0x24), obj, at(0)});
    }
    // pairs, contacts, effects
    {
        const uint32_t bodies = g.ld32(g.ld32(world + 0x70));
        const uint32_t kept = g.ld32(at(0x78)), keptCount = g.ld32(at(0x70));
        const uint32_t pairs = call(rdram, ctx, runtime, 0x2ACCB8u,
                                    {bodies, kept, keptCount, g.ld32(world + 0x80), g.ld32(world + 0x88), 0xF});
        g.st32(world + 0x84, pairs);
        auto rows = [&](uint32_t o) { return g.ld32(at(o)); };
        const uint32_t list = g.ld32(world + 0x80);
        call(rdram, ctx, runtime, 0x2CB858u, {world, list, pairs, rows(0x8C), rows(0x84), rows(0x88), rows(0x74)});
        call(rdram, ctx, runtime, 0x2D2E08u,
             {world, rows(0x78), rows(0x70), rows(0x8C), rows(0x84), rows(0x88), rows(0x74)});
    }
    // turn each kept object's part bodies (all with the object's first dt row), then its +0x20 / +0x1C methods
    for (uint32_t j = 0; j < g.ld32(at(0x70));)
    {
        g.st32(at(0x9C), 4 * j);
        const uint32_t slotAt = 4 * j + g.ld32(at(0x78));
        g.st32(at(0x98), ++j);
        const uint32_t obj0 = g.ld32(slotAt);
        const uint32_t parts = g.ld16(obj0 + 0xC), row = g.ld16(g.ld32(at(0x8C)) + 2 * g.ld16(obj0 + 0x20));
        const uint32_t dt = 4 * row + g.ld32(at(0x88));
        for (uint32_t k = 0; k < parts; ++k)
        {
            const uint32_t body = partBody(g.ld32(slotAt), k);
            ctx->f[12] = g.ldf(dt);
            call(rdram, ctx, runtime, 0x2BE220u, {g.ld32(g.ld32(g.ld32(world + 0x70)) + 0x10), g.ld32(body + 4)});
        }
        const uint32_t slot = g.ld32(at(0x9C)) + g.ld32(at(0x78));
        if (parts == 0)
            setReg(ctx, 5, obj0); // a1 still holds the object
        setReg(ctx, 7, g.ld32(at(0x9C)));
        setReg(ctx, 10, g.ld32(at(0x78)));
        method(g.ld32(slot), 0x20);
        method(g.ld32(slot), 0x1C);
    }
    setReg64(ctx, 2, world64);
    retVoid(ctx);
}
