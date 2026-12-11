// 0x139660 OnMessage_139660(obj, msg): the model-parts object's message handler; msg = {id, data}. After
// DoNothing_13C2F0 (0x13C2F0): 0x6B4768 adds a part (Add_13A328 (0x13A328)), 0x6B4770 removes one (Remove_13A448
// (0x13A448)); 0x6B4778 / 0x6B4780 put the clump of the part data names (FindEntryC48_13A2E0 (0x13A2E0)) into the
// scene's world (WorldAddClump25E578_25E578 (0x25E578), when it is in none: GetPluginWord25E7D8_25E7D8 (0x25E7D8)) or
// take it out of its world (WorldRemoveClump25E668_25E668 (0x25E668)); 0x6B4788 copies the part's attach matrix, in
// obj
// space (ToLocalMatrix_139D28 (0x139D28)), to the part's frame (MatrixOptimize24B528_24B528 (0x24B528),
// LinkIntoList731084_2264B8 (0x2264B8)); 0x6B4760 / 0x6B4758 put all hidden parts back / take all parts out (+0x1C8 =
// 0 / 1, a flag word per part at +0x50 + 0xC * i); 0x6B4790 sends the matrix data in obj space (50 lower when +0x1C8
// is
// set) through the handle +0x1CC (NotifyAndRelease_1FF460 (0x1FF460)); 0x6BF8A8 releases all (ReleaseAll_13A538
// (0x13A538)). Leaves v0 as the original does on each way out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x139660, OnMessage_139660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t matrix = frame.at(0), pair = frame.at(0x40);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg + 0), data = g.ld32(msg + 4);
    const uint32_t kScene = 0x33870Cu;
    // the scene's world, 0 when there is none
    auto sceneWorld = [&]() {
        const uint32_t scene = g.ld32(g.ld32(kScene) + 0xC);
        return scene != 0 ? g.ld32(scene + 0x58) : 0u;
    };
    if (id == g.ld32(0x6B4768u))
    {
        call(rdram, ctx, runtime, 0x13A328u, {obj, data});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4770u))
    {
        call(rdram, ctx, runtime, 0x13A448u, {obj, data});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4778u) || id == g.ld32(0x6B4780u))
    {
        const bool add = id == g.ld32(0x6B4778u);
        const uint32_t entry = call(rdram, ctx, runtime, 0x13A2E0u, {obj, data});
        if (entry == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t clump = g.ld32(entry + 4);
        if (clump == 0)
        {
            ret(ctx, entry);
            return;
        }
        const uint32_t inWorld = call(rdram, ctx, runtime, 0x25E7D8u, {clump});
        if (add)
        {
            const uint32_t world = sceneWorld();
            if (inWorld != 0 || world == 0)
            {
                ret(ctx, inWorld != 0 ? inWorld : 0x340000u); // v0: left from a lui when there is no world
                return;
            }
            call(rdram, ctx, runtime, 0x25E578u, {world, clump});
        }
        else
        {
            if (inWorld == 0)
            {
                ret(ctx, 0);
                return;
            }
            call(rdram, ctx, runtime, 0x25E668u, {inWorld, clump});
        }
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4788u))
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x13A2E0u, {obj, data});
        if (entry == 0)
        {
            ret(ctx, 0);
            return;
        }
        // the attach matrix: +0x10 of the attach frame, when there is one
        const uint32_t attach = g.ld32(entry + 0);
        uint32_t from = 0, v0 = 0;
        if (attach != 0)
        {
            const uint32_t attachFrame = g.ld32(attach + 4);
            v0 = attachFrame + 0x10;
            from = attachFrame != 0 ? attachFrame + 0x10 : 0u;
        }
        if (from == 0)
        {
            ret(ctx, v0);
            return;
        }
        call(rdram, ctx, runtime, 0x139D28u, {matrix, obj, from});
        const uint32_t part = g.ld32(entry + 4);
        if (part == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t partFrame = g.ld32(part + 4);
        if (partFrame == 0 || partFrame + 0x10 == 0)
        {
            ret(ctx, part);
            return;
        }
        for (uint32_t o = 0; o < 0x40; o += 4)
            g.st32(partFrame + 0x10 + o, g.ld32(matrix + o));
        setReg64(ctx, 6, g.ld64(matrix + 0x30)); // a2 / a3: left by the copy
        setReg64(ctx, 7, g.ld64(matrix + 0x38));
        call(rdram, ctx, runtime, 0x24B528u, {partFrame + 0x10, 0});
        call(rdram, ctx, runtime, 0x2264B8u, {partFrame});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4760u))
    {
        // put every hidden part (flag set) back into the scene's world
        g.st32(obj + 0x1C8, 0);
        const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x44));
        if (count <= 0)
        {
            ret(ctx, static_cast<uint32_t>(count));
            return;
        }
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x44)); ++i)
        {
            const uint32_t slot = obj + 0x4C + 0xC * i;
            if (g.ld32(slot + 4) == 0)
                continue;
            const uint32_t clump = g.ld32(slot + 0);
            bool added = false;
            if (clump != 0 && call(rdram, ctx, runtime, 0x25E7D8u, {clump}) == 0)
            {
                const uint32_t world = sceneWorld();
                if (world != 0)
                    added = call(rdram, ctx, runtime, 0x25E578u, {world, clump}) != 0;
            }
            if (added)
                g.st32(slot + 4, 0);
        }
        ret(ctx, 0);
        return;
    }
    if (id == g.ld32(0x6B4758u))
    {
        // take every shown part out of its world (flag set when it was)
        g.st32(obj + 0x1C8, 1);
        if (static_cast<int32_t>(g.ld32(obj + 0x44)) <= 0)
        {
            ret(ctx, 1);
            return;
        }
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x44)); ++i)
        {
            const uint32_t slot = obj + 0x4C + 0xC * i;
            if (g.ld32(slot + 4) != 0)
                continue;
            const uint32_t clump = g.ld32(slot + 0);
            bool removed = false;
            if (clump != 0)
            {
                const uint32_t world = call(rdram, ctx, runtime, 0x25E7D8u, {clump});
                if (world != 0)
                    removed = call(rdram, ctx, runtime, 0x25E668u, {world, clump}) != 0;
            }
            if (removed)
                g.st32(slot + 4, 1);
        }
        ret(ctx, 0);
        return;
    }
    if (id == g.ld32(0x6B4790u))
    {
        if (data == 0)
        {
            ret(ctx, 0x6C0000u); // v0: left from a lui
            return;
        }
        call(rdram, ctx, runtime, 0x139D28u, {matrix, obj, data});
        ctx->f[0] = g.ldf(matrix + 0x34);
        if (g.ld32(obj + 0x1C8) != 0)
        {
            ctx->f[0] = FPU_SUB_S(ctx->f[0], 50.0f);
            g.stf(matrix + 0x34, ctx->f[0]);
        }
        const uint32_t handle = g.ld32(obj + 0x1CC);
        g.st32(pair + 0, handle);
        g.st32(pair + 4, matrix);
        if (handle == g.ld32(0x701A70u))
        {
            ret(ctx, 0x700000u); // v0: left from a lui
            return;
        }
        if (g.ld32(handle) == 0)
        {
            ret(ctx, 0);
            return;
        }
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6BF8A8u))
    {
        call(rdram, ctx, runtime, 0x13A538u, {obj});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0x6C0000u); // v0: left from a lui
}
