// 0x15D088 StartList_15D088(obj, name, flag, extra): for an obj with a first word and no list yet (+4), fills a
// 0x20-byte descriptor on the stack (zeroed by memset (0x3124F4); hooks 0x15CF88 (+0), 0x15D010 (+4), 0x15D068 (+8)
// and 0x15CF80 (+0xC); obj at +0x1C) and starts the list StartOrGetList_165AB8 (0x165AB8)(the manager at 0x338668,
// obj->+0, name, &desc, mode, 0), mode = (flag != 0) | (extra ? 0x10 : 0). When the list is set up (+0x20) obj+4 =
// list->+0 and it returns 1; otherwise 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15D088, StartList_15D088, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5), flag = reg64(ctx, 6), extra = reg64(ctx, 7);
    const Frame frame(ctx, 0x60);
    if (name == 0 || g.ld32(obj) == 0 || g.ld32(obj + 4) != 0)
        return ret(ctx, 0u);
    uint32_t mode = flag != 0 ? 1 : 0;
    if (extra != 0)
        mode = (mode | 0x10) & 0xFFFF;
    const uint32_t desc = frame.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {desc, 0, 0x20});
    g.st32(desc + 4, 0x15D010u);
    g.st32(desc + 0xC, 0x15CF80u);
    g.st32(desc + 0, 0x15CF88u);
    g.st32(desc + 8, 0x15D068u);
    g.st32(desc + 0x1C, obj);
    setReg(ctx, 4, g.ld32(0x338668u));
    setReg(ctx, 5, g.ld32(obj));
    setReg64(ctx, 6, name);
    setReg(ctx, 7, desc);
    setReg(ctx, 8, mode);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x165AB8u);
    const uint32_t list = reg(ctx, 2);
    if (g.ld32(list + 0x20) == 0)
        return ret(ctx, 0u);
    g.st32(obj + 4, g.ld32(list));
    ret(ctx, 1u);
}
