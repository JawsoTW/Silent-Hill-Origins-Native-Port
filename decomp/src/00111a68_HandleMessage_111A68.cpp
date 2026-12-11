// 0x111A68 HandleMessage_111A68(obj, msg): by the id *msg: obj->+0x60 -> func_113D00 (0x113D00)(obj->+0x4C,
// obj, 0) and func_1FF098 (0x1FF098)(obj + 0x38, &{*0x6B46C0, obj + 0x84}, 0); obj->+0x68 -> func_113D00(obj->+0x4C,
// obj, 1); obj->+0x70 -> *msg->+4 = obj when that pointer is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111A68, HandleMessage_111A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x60))
    {
        call(rdram, ctx, runtime, 0x113D00u, {g.ld32(obj + 0x4C), obj, 0});
        g.st32(frame.at(4), obj + 0x84);
        g.st32(frame.at(0), g.ld32(0x6B46C0u));
        call(rdram, ctx, runtime, 0x1FF098u, {obj + 0x38, frame.at(0), 0});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x68))
    {
        call(rdram, ctx, runtime, 0x113D00u, {g.ld32(obj + 0x4C), obj, 1});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x70));
    if (id == g.ld32(obj + 0x70) && g.ld32(msg + 4) != 0)
        g.st32(g.ld32(msg + 4), obj);
    retVoid(ctx);
}
