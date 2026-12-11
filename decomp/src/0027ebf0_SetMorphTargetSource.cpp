// 0x27EBF0 SetMorphTargetSource(object, source): the plugin block at object + gp[-0x7804] is {values, table}; the
// count is 0x27E428(object[0x18]) (asked again on every loop pass, as in the game).
// Without a source it clears the table's +8 slots and its +0 (when there is a table). With one it first makes what
// is missing: the table (count * 8 + 0x18 bytes from *(0x7310D0), flags 0x30122, cleared with 0x3124F4; +0xC = the
// zeroed list after the header, +8 = the pointer list after that) and the values (count * 4 bytes); a failed
// allocation reports {0x122, 0x24A120(0x80000013, size)} to 0x24A068 and returns 0. Then table {+0 source, +4 0},
// and for each i: when i < source[0] and the source's entry {.., value*} at source[4] + i * 8 has a value, slot i
// of +8 = that pointer, of +0xC = 0, and values[i] = the float it points at; otherwise all three are 0.
// Returns the object (0 when the object is 0 after an allocation, as in the game).
// PS2RECOMP-QUIRK: the floats are copied through f0 (the last one is left there as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x27EBF0, SetMorphTargetSource, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // an error at +0 or +0x10
    constexpr uint32_t kFlags = 0x30122u;
    const uint32_t object = arg(ctx, 0), source = arg(ctx, 1);
    const uint32_t block = object + g.ld32(reg(ctx, 28) - 0x7804u);
    auto count = [&] { return call(rdram, ctx, runtime, 0x27E428u, {g.ld32(object + 0x18u)}); };
    // a cleared allocation, or the error report
    auto allocate = [&](uint32_t size, uint32_t errorAt) {
        const uint32_t memory = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, kFlags});
        if (memory == 0)
        {
            g.st32(errorAt, 0x122u);
            g.st32(errorAt + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
            call(rdram, ctx, runtime, 0x24A068u, {errorAt});
            return 0u;
        }
        call(rdram, ctx, runtime, 0x3124F4u, {memory, 0, size});
        return memory;
    };

    if (source == 0)
    {
        if (g.ld32(block + 4u) == 0)
            return ret(ctx, object);
        for (uint32_t i = 0; i < count(); ++i)
            g.st32(g.ld32(g.ld32(block + 4u) + 8u) + i * 4u, 0);
        g.st32(g.ld32(block + 4u), 0);
        return ret(ctx, object);
    }

    if (g.ld32(block + 4u) == 0)
    {
        const uint32_t n = count();
        const uint32_t table = allocate(n * 8u + 0x18u, stackFrame.at(0));
        if (table == 0)
            return ret(ctx, 0);
        g.st32(table + 0xCu, table + 0x18u);
        g.st32(table + 0x8u, table + 0x18u + n * 4u);
        g.st32(object + g.ld32(reg(ctx, 28) - 0x7804u) + 4u, table);
        setReg(ctx, 5, object); // the game tests the object in a1
        if (object == 0)
            return ret(ctx, 0);
    }
    if (g.ld32(block) == 0)
    {
        const uint32_t at = object + g.ld32(reg(ctx, 28) - 0x7804u);
        const uint32_t size = count() << 2;
        const uint32_t values = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, kFlags});
        g.st32(at, values);
        if (values == 0)
        {
            g.st32(stackFrame.at(0x10), 0x122u);
            g.st32(stackFrame.at(0x14), call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
            call(rdram, ctx, runtime, 0x24A068u, {stackFrame.at(0x10)});
            return ret(ctx, 0);
        }
        call(rdram, ctx, runtime, 0x3124F4u, {values, 0, size});
        if (object == 0)
            return ret(ctx, 0);
    }

    const uint32_t table = g.ld32(block + 4u), values = g.ld32(block);
    g.st32(table, source);
    g.st32(table + 4u, 0);
    for (uint32_t i = 0; i < count(); ++i)
    {
        const uint32_t entry = g.ld32(source + 4u) + i * 8u;
        if (i < g.ld32(source))
            setReg(ctx, 5, entry); // left in a1 for 0x27E428
        if (i < g.ld32(source) && g.ld32(entry + 4u) != 0)
        {
            g.st32(g.ld32(table + 8u) + i * 4u, g.ld32(entry + 4u));
            g.st32(g.ld32(table + 0xCu) + i * 4u, 0);
            ctx->f[0] = fbits(g.ld32(g.ld32(entry + 4u)));
            g.st32(values + i * 4u, g.ld32(g.ld32(entry + 4u)));
        }
        else
        {
            g.st32(g.ld32(table + 0xCu) + i * 4u, 0);
            g.st32(g.ld32(table + 8u) + i * 4u, 0);
            g.st32(values + i * 4u, 0);
        }
    }
    return ret(ctx, object);
}
