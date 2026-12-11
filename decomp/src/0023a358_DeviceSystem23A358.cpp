// 0x23A358 DeviceSystem23A358(request, out, inOut, number): the PS2 device's system entry point, one handler per
// request (jump table at 0x6AB0C0). Returns the handler's answer; requests 13-16, 20, 21 and 23 up give 0, and 22
// writes 6 as a halfword to out and gives 1.
//   0 0x238718 (start: fade tables)   1 0x238A88 (stop)            2 0x239628 (register)        3 0x238A90
//   4 0x238668(out, inOut)            5 0x2384D0(out)              6 0x2384E0(out, number)      7 0x238390(number)
//   8 0x238598                        9 0x238C38                   10 0x238580(out)            11 0x238C40(out, number)
//   12 0x238C10(out)                  17 0x238AE0 (start device)   18 0x238BD0 (stop modules)  19 0x238C00(out)
// The handlers without arguments see the jump table's entry in a0 (the game jumps through a0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23A358, DeviceSystem23A358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t request = reg64(ctx, 4), out = reg64(ctx, 5), inOut = reg64(ctx, 6), number = reg64(ctx, 7);
    // handler(a0, a1) with a0 / a1 as the game sets them (the rest of a0-a3 stay as they came)
    auto handler = [&](uint32_t fn, uint64_t a0, uint64_t a1)
    {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    uint64_t result = 0;
    const uint64_t entry = request < 0x17u ? sext(g.ld32(0x6AB0C0u + 4u * static_cast<uint32_t>(request))) : 0;
    if (request < 0x17u)
        switch (static_cast<uint32_t>(request))
        {
        case 0: result = handler(0x238718u, entry, out); break;
        case 1: result = handler(0x238A88u, entry, out); break;
        case 2: result = handler(0x239628u, entry, out); break;
        case 3: result = handler(0x238A90u, entry, out); break;
        case 4: result = handler(0x238668u, out, inOut); break;
        case 5: result = handler(0x2384D0u, out, out); break;
        case 6: result = handler(0x2384E0u, out, number); break;
        case 7: result = handler(0x238390u, number, out); break;
        case 8: result = handler(0x238598u, entry, out); break;
        case 9: result = handler(0x238C38u, entry, out); break;
        case 10: result = handler(0x238580u, out, out); break;
        case 11: result = handler(0x238C40u, out, number); break;
        case 12: result = handler(0x238C10u, out, out); break;
        case 17: result = handler(0x238AE0u, entry, out); break;
        case 18: result = handler(0x238BD0u, entry, out); break;
        case 19: result = handler(0x238C00u, out, out); break;
        case 22:
            g.st16(static_cast<uint32_t>(out), 6);
            result = 1;
            break;
        default: break; // 13-16, 20, 21
        }
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
