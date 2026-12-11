// 0x19CD28 ReadPluginChunks(owner, stream, size): reads the plug-in chunks of a stream section (0xC-byte headers
// {type, size, version}, RwStreamReadInt32 0x249EF8) after InitKeyObj (0x2015C8) and the name 0x69A6A8 at +0x3C.
// Types 0x29 / 0x2A open and close a nesting level (skipped); the loop runs while size is left or a level is open.
// Any other type is looked up in the plug-in list [0x6F8170] (FindInListById 0x200C08); types 0x2B / 0xA04 / 0xA0A
// first check the plug-in's version against the list's +0x18 / +0x1C / +0x20 (reporting a mismatch through
// VarArgsStub107A18 and then ignoring the plug-in). Type 0x23, unknown and ignored ones are skipped; else the
// plug-in's reader (vtable +0x28 / +0x2C) makes an entry (+0x38 the plug-in, +0x24 the bytes it took from the
// three counters at 0x5C0278 / 0x5C0280 / 0x5C0284, also added to the plug-in's +0xC and [0x5C0160], +0x1C the chunk
// size) and its name (vtable +0x18 / +0x1C) is copied into +0x14 through the string hooks at [0x7310BC] / [0x731094].
// The entries go on the stack, 4 bytes each from sp (past 32 they run over the header and the saved registers, as in
// the game), then into a table of {count, entries, 0} (+0x18 of the owner), each entry's +0x20 counted up.
// Returns owner.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19CD28, ReadPluginChunks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 1);
    uint32_t left = arg(ctx, 2); // signed, as the game's s7
    const Frame frame(ctx, 0x140);
    const uint32_t sp = frame.at(0), header = frame.at(0x80), ownerAt = frame.at(0x90), depthAt = frame.at(0x94);
    const int saves[10][2] = {{16, 0x130}, {21, 0xE0}, {22, 0xD0}, {23, 0xC0}, {30, 0xB0},
                              {17, 0x120}, {18, 0x110}, {19, 0x100}, {20, 0xF0}, {31, 0xA0}};
    g.st32(ownerAt, arg(ctx, 0));
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    const auto args = [&](std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kSkip = 0x24D880u, kCounterA = 0x5C0278u, kCounterB = 0x5C0280u, kCounterC = 0x5C0284u;
    constexpr uint32_t kStrings = 0x73108Cu;

    callAt(0x2015C8u); // InitKeyObj_5C0168 (owner, stream, size)
    g.st32(g.ld32(ownerAt) + 0x3Cu, 0x69A6A8u);
    args({0xCu, 2u});
    const uint32_t table = callAt(0x2023C0u);
    g.st32(depthAt, 0u);
    g.st32(table + 4u, 0u);
    g.st32(table, 0u);
    g.st32(table + 8u, 0u);
    uint32_t entries = 0; // fp

    const auto skip = [&]() {
        args({stream, g.ld32(header + 4u)});
        callAt(kSkip); // StreamSkip24D880
    };
    const auto positive = [&]() { return static_cast<int32_t>(left) > 0; };
    if (positive())
        do
        {
            args({stream, header, 0xCu});
            callAt(0x249EF8u); // RwStreamReadInt32
            const uint32_t type = g.ld32(header);
            if (type == 0x29u || type == 0x2Au) // a nesting level opens or closes
            {
                g.st32(depthAt, (g.ld32(depthAt) + (type == 0x29u ? 1u : 0xFFFFFFFFu)) & 0xFFu);
                skip();
            }
            else
            {
                const uint32_t plugins = g.ld32(0x6F8170u);
                args({plugins, type});
                uint32_t plugin = callAt(0x200C08u); // FindInListById
                uint32_t slot = 0;
                if (type == 0xA04u)
                    slot = callAt(0x1DDB60u); // GetSlotAt33E688
                else if (type == 0x2Bu)
                    slot = 0x686290u;
                else if (type == 0xA0Au)
                    slot = callAt(0x1EE0D0u); // GetSlotAt33E7C0
                const uint32_t version = slot != 0 ? g.ld32(g.ld32(slot + 0x10u) + 8u) : 0u;
                if (version != 0) // the version the list expects
                {
                    uint32_t expected = 0, what = 0x69A460u;
                    if (type == 0xA04u)
                        expected = g.ld32(plugins + 0x1Cu), what = 0x69A470u;
                    else if (type == 0x2Bu)
                        expected = g.ld32(plugins + 0x18u), what = 0x69A468u;
                    else if (type == 0xA0Au)
                        expected = g.ld32(plugins + 0x20u), what = 0x69A478u;
                    if (expected != version)
                    {
                        args({0x69A480u, what, expected, version});
                        plugin = 0;
                        callAt(0x107A18u); // VarArgsStub107A18
                    }
                }
                if (g.ld32(header) == 0x23u)
                    plugin = 0;
                if (plugin == 0)
                    skip();
                else // the plug-in reads its entry
                {
                    const uint32_t vtable = g.ld32(plugin + 0x10u);
                    const uint32_t a0 = g.ld32(kCounterA), b0 = g.ld32(kCounterB), c0 = g.ld32(kCounterC);
                    args({plugin + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x28u)))),
                          0u, 0u, stream, 0u});
                    const uint32_t entry = callAt(g.ld32(vtable + 0x2Cu));
                    const uint32_t at = sp + entries * 4u;
                    g.st32(at, entry);
                    g.st32(entry + 0x38u, plugin);
                    int32_t used = static_cast<int32_t>((g.ld32(kCounterA) - a0) + (g.ld32(kCounterC) - c0) + (g.ld32(kCounterB) - b0));
                    const uint32_t notNegative = used > -1 ? 1u : 0u; // left in a2
                    if (used < 0)
                        used = 0;
                    g.st32(plugin + 0xCu, g.ld32(plugin + 0xCu) + static_cast<uint32_t>(used));
                    g.st32(0x5C0160u, g.ld32(0x5C0160u) + static_cast<uint32_t>(used));
                    g.st32(g.ld32(at) + 0x24u, static_cast<uint32_t>(used));
                    g.st32(g.ld32(at) + 0x1Cu, g.ld32(header + 4u));
                    const uint32_t vt = g.ld32(plugin + 0x10u);
                    setReg(ctx, 5, g.ld32(at));
                    setReg(ctx, 6, notNegative);
                    setReg(ctx, 4, plugin + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u)))));
                    const uint32_t name = callAt(g.ld32(vt + 0x1Cu));
                    const uint32_t made = g.ld32(at);
                    setReg(ctx, 4, g.ld32(made + 0x14u));
                    callAt(0x2022E0u); // OperatorDelete
                    bool copied = false;
                    if (name != 0)
                    {
                        setReg(ctx, 4, name);
                        if (callAt(g.ld32(kStrings + 0x30u)) != 0) // strlen
                        {
                            setReg(ctx, 4, name);
                            const uint32_t len = callAt(g.ld32(kStrings + 0x30u));
                            args({len + 1u, 2u});
                            const uint32_t copy = callAt(0x2023C0u);
                            g.st32(made + 0x14u, copy);
                            args({copy, name});
                            callAt(g.ld32(kStrings + 8u)); // strcpy
                            copied = true;
                        }
                    }
                    if (!copied)
                        g.st32(made + 0x14u, 0u);
                    entries = (entries + 1u) & 0xFFu;
                }
            }
            left -= g.ld32(header + 4u) + 0xCu;
        } while (positive() || g.ld32(depthAt) != 0);

    if (entries != 0) // the table of entries
    {
        g.st32(table, entries);
        args({entries << 2, 2u});
        g.st32(table + 4u, callAt(0x202490u));
        for (uint32_t k = 0; k < entries; ++k)
        {
            g.st32(g.ld32(table + 4u) + k * 4u, g.ld32(sp + k * 4u));
            const uint32_t e = g.ld32(g.ld32(table + 4u) + k * 4u);
            g.st32(e + 0x20u, g.ld32(e + 0x20u) + 1u);
        }
    }
    const uint32_t owner = g.ld32(ownerAt);
    g.st32(owner + 0x18u, table);
    finish(owner);
}
