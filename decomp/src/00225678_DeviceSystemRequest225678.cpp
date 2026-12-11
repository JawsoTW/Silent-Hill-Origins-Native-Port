// 0x225678 DeviceSystemRequest225678(device, request, out, inOut, inInt) (RenderWare _rwDeviceSystemRequest; inInt in
// t0): asks the device first (its system function at +4 (request, out, inOut, inInt)); when that fails, the
// standard answers (a switch over requests 13-18, jump table at 0x6AA7C0): 13 = *out = 1;
// 14 = copies the default name at 0x6AA798 into out with the string-copy hook (engine globals + 0xCC), only when
// inInt is 0; 15 = *out = 0; 16 = success only when inInt is 0; 17 and 18 = success. Failure (any other request, or
// inInt set for 14 / 16) reports error 0x18 (with the request) through 0x24A120 / 0x24A068. Returns the device's
// result when it succeeded, else 1 or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225678, DeviceSystemRequest225678, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t device = arg(ctx, 0), request = arg(ctx, 1), out = arg(ctx, 2), inInt = arg(ctx, 4);
    const uint32_t result = call(rdram, ctx, runtime, g.ld32(device + 4u), {request, out, arg(ctx, 3), inInt});
    if (result != 0)
        return ret(ctx, result);
    bool ok = false;
    switch (request)
    {
    case 13:
        g.st32(out, 1);
        ok = true;
        break;
    case 14:
        if (inInt == 0)
        {
            call(rdram, ctx, runtime, g.ld32(0x731094u), {out, 0x6AA798u});
            ok = true;
        }
        break;
    case 15:
        g.st32(out, 0);
        ok = true;
        break;
    case 16:
        ok = inInt == 0;
        break;
    case 17: case 18:
        ok = true;
        break;
    default:
        break;
    }
    if (ok)
        return ret(ctx, 1);
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x24A120u, {0x18u, request});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
