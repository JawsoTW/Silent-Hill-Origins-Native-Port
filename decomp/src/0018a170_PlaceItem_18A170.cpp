// 0x18A170 PlaceItem_18A170(map, item): finds the item's marker by name (item->+0xD8, else FindNameOrDefault_18B6C8
// 0x18B6C8; FindByName2C 0x18B7A0), makes its entry (func_18AC48 0x18AC48)(map, marker, item->+4, 1) and fills it:
// +0x24 / +0x28 = the map position of the item's x / z (GetPart40 0x13C330 on item + 0x40, MapToRange_18B480
// 0x18B480), +0x2C = the angle of the item's facing (the vector at item->+0x80 + 0x30, AngleTo_18B5A0 0x18B5A0), +0x30
// = GetEntryCWordC0 (0x189D90)(item).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18A170, PlaceItem_18A170, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t map = arg(ctx, 0), item = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t pos = frame.at(0), facing = frame.at(0x10), facingCopy = frame.at(0x20), mx = frame.at(0x30),
                   mz = frame.at(0x34);
    uint32_t name = g.ld32(item + 0xD8);
    const uint32_t owner = g.ld32(item + 4);
    if (name == 0)
    {
        name = call(rdram, ctx, runtime, 0x18B6C8u);
        call(rdram, ctx, runtime, 0x18B7A0u, {map, name});
        name = 0; // the name passed on below stays 0 in this case
    }
    else
        call(rdram, ctx, runtime, 0x18B7A0u, {map, name});
    const uint32_t marker = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t entry = call(rdram, ctx, runtime, 0x18AC48u, {map, marker, owner, 1});
    g.st32(mx, 0);
    g.st32(mz, 0);
    const uint32_t part = item + 0x40;
    ctx->f[0] = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {part}));
    g.stf(pos, ctx->f[0]);
    ctx->f[0] = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {part}) + 8);
    g.stf(pos + 4, ctx->f[0]);
    call(rdram, ctx, runtime, 0x18B480u, {map, pos, mx, mz, name});
    g.st32(entry + 0x24, g.ld32(mx));
    g.st32(entry + 0x28, g.ld32(mz));
    const uint32_t matrix = g.ld32(part + 0x40);
    const uint64_t xy = g.ldu64(matrix + 0x30);
    const uint32_t z = g.ld32(matrix + 0x38);
    g.stu64(facing, xy);
    g.st32(facing + 8, z);
    g.stu64(facingCopy, g.ldu64(facing));
    g.st32(facingCopy + 8, g.ld32(facing + 8));
    setReg64(ctx, 2, xy);
    setReg(ctx, 3, z);
    setReg(ctx, 7, z);
    call(rdram, ctx, runtime, 0x18B5A0u, {map, facingCopy, name});
    g.stf(entry + 0x2C, ctx->f[0]);
    g.st32(entry + 0x30, call(rdram, ctx, runtime, 0x189D90u, {item}));
    retVoid(ctx);
}
