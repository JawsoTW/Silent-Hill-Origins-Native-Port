// 0x1FCC98 RegisterDottedName(name): adds name to the name registry (the map that 0x1FCBC8 gives: find 0x1FD888,
// insert 0x1FDCC0; a found node's value at +0x14, end = the map's +0). A copy of the name is made (new[] tagged
// 0x202490(strlen + 1, 2), copied by the hook *0x731094); the part before the first '.' is looked up, and a new
// 0x60-byte entry (new 0x202160) gets at +0 the word the found entry starts with (address 0 is read when nothing
// is found), +4/+8/+0xC/+0x50 zero. The (copy, entry) pair is inserted, the copy looked up again and the found
// entry's +8 set to the copy (address 8 when not found). Returns that entry (0 when not found).
// (The game also has a strdup of the prefix after the copy loop, behind a test of the stack pointer: never run.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FCC98, RegisterDottedName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x470);
    const uint32_t name = arg(ctx, 0);
    const uint32_t prefix = frame.at(0), found = frame.at(0x200), pair = frame.at(0x210);
    const uint32_t prefixKey = frame.at(0x400), copyKey = frame.at(0x404);
    const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {call(rdram, ctx, runtime, 0x312AE0u, {name}) + 1u, 2u});
    call(rdram, ctx, runtime, g.ld32(0x731094u), {copy, name}); // strcpy
    uint32_t in = name, out = prefix;
    while (g.ld8(in) != 0 && g.ld8(in) != '.')
        g.st8(out++, g.ld8(in++));
    g.st8(out, 0);
    g.st32(prefixKey, prefix);
    auto value = [&](uint32_t map) { // the value of the found node, or 0 at the end
        const uint32_t end = g.ld32(map), node = g.ld32(found);
        g.st32(pair, end);
        return end == node ? 0u : g.ld32(node + 0x14u);
    };
    call(rdram, ctx, runtime, 0x1FD888u, {found, call(rdram, ctx, runtime, 0x1FCBC8u, {}), prefixKey});
    const uint32_t parentWord = g.ld32(value(call(rdram, ctx, runtime, 0x1FCBC8u, {})));
    const uint32_t entry = call(rdram, ctx, runtime, 0x202160u, {0x60u});
    g.st32(entry, parentWord);
    g.st32(entry + 4u, 0);
    g.st32(entry + 8u, 0);
    g.st32(entry + 0x50u, 0);
    g.st32(entry + 0xCu, 0);
    const uint32_t map = call(rdram, ctx, runtime, 0x1FCBC8u, {});
    g.st32(pair + 4u, entry);
    g.st32(pair + 0x10u, copy);
    g.st32(pair + 0x14u, entry);
    g.st32(pair, copy);
    call(rdram, ctx, runtime, 0x1FDCC0u, {found, map, pair}); // insert (copy, entry)
    g.st32(copyKey, copy);
    call(rdram, ctx, runtime, 0x1FD888u, {found, call(rdram, ctx, runtime, 0x1FCBC8u, {}), copyKey});
    const uint32_t added = value(call(rdram, ctx, runtime, 0x1FCBC8u, {}));
    g.st32(added + 8u, copy);
    ret(ctx, added);
}
