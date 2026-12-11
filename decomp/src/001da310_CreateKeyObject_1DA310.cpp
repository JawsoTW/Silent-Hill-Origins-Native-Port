// 0x1DA310 CreateKeyObject(a0, a1, a2, owner a3): makes a 0x50-byte key object (alloc 0x2023C0 with 2, then
// InitKeyObj_5C0168 0x2015C8) with +0x3C = 0x6A1B88, +0x18 = 0 and +0x40 = a copy of the current name
// (Global5C0294_206020, DuplicateString 0x206D58). With no name, or a name equal to the string at 0x6A1A90 or
// 0x6A1AA0, +0x48 = 0 and it is attached to the owner (AttachNamed1DA278), the answer going into the slots
// (AddToSlots_6F89E0 0x1D94D0). Otherwise +0x48 = the owner's value (GetValueByKind 0x206100 with 2, zero-extended)
// and it joins the pooled list (ListAddPooled6F8CB0 0x1D9948). Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA310, CreateKeyObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 7);
    const Frame frame(ctx, 0x40);
    const int saves[4][2] = {{17, 0x20}, {16, 0x30}, {18, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 17, owner);

    const uint64_t name = callAt(0x206020u); // Global5C0294_206020
    setReg64(ctx, 16, name);
    bool named = name == 0;
    if (!named)
    {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, 0x6A1A90u);
        named = callAt(0x31287Cu) == 0; // strcmp
    }
    if (!named)
    {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, 0x6A1AA0u);
        named = callAt(0x31287Cu) == 0; // strcmp
    }
    setReg(ctx, 5, 2u);

    uint32_t object;
    if (named)
    {
        setReg(ctx, 4, 0x50u);
        object = static_cast<uint32_t>(callAt(0x2023C0u)); // alloc(0x50, 2)
        setReg64(ctx, 16, reg64(ctx, 2));
        setReg(ctx, 4, object);
        callAt(0x2015C8u); // InitKeyObj_5C0168
        g.st32(object + 0x18u, 0u);
        g.stu64(object + 0x48u, 0u);
        setReg(ctx, 3, 0x6A1B88u);
        g.st32(object + 0x3Cu, 0x6A1B88u);
        setReg64(ctx, 4, callAt(0x206020u)); // Global5C0294_206020
        setReg(ctx, 5, 0u);
        g.st32(object + 0x40u, static_cast<uint32_t>(callAt(0x206D58u))); // DuplicateString
        setReg64(ctx, 5, owner);
        setReg(ctx, 4, object);
        const uint64_t slot = callAt(0x1DA278u); // AttachNamed1DA278
        if (slot != 0)
        {
            setReg64(ctx, 4, slot);
            callAt(0x1D94D0u); // AddToSlots_6F89E0
        }
    }
    else
    {
        setReg64(ctx, 4, owner);
        const uint64_t value = callAt(0x206100u); // GetValueByKind
        setReg(ctx, 5, 2u);
        setReg(ctx, 4, 0x50u);
        setReg64(ctx, 17, value);
        object = static_cast<uint32_t>(callAt(0x2023C0u)); // alloc(0x50, 2)
        setReg64(ctx, 16, reg64(ctx, 2));
        const uint64_t current = callAt(0x206020u); // Global5C0294_206020
        setReg64(ctx, 18, current);
        const uint64_t value32 = value & 0xFFFFFFFFull;
        setReg64(ctx, 17, value32);
        setReg(ctx, 4, object);
        callAt(0x2015C8u); // InitKeyObj_5C0168
        setReg(ctx, 3, 0x6A1B88u);
        setReg64(ctx, 4, current);
        setReg(ctx, 5, 0u);
        g.st32(object + 0x3Cu, 0x6A1B88u);
        g.stu64(object + 0x48u, value32);
        g.st32(object + 0x18u, 0u);
        g.st32(object + 0x40u, static_cast<uint32_t>(callAt(0x206D58u))); // DuplicateString
        setReg(ctx, 4, object);
        callAt(0x1D9948u); // ListAddPooled6F8CB0
    }
    setReg64(ctx, 2, reg64(ctx, 16));
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
