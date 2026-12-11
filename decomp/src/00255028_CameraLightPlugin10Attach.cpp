// 0x255028 CameraLightPlugin10Attach() (RenderWare plugin attach): registers a 12-byte plugin, id 0x10, on cameras
// (0x2251C0 RwCameraRegisterPlugin with constructor 0x254800, destructor 0x254820, no copy) and on lights (0x2575C8
// RpLightRegisterPlugin with 0x254828, 0x254848, no copy), keeping the offsets at gp-0x7A48 and gp-0x7A44. Returns 1
// when both worked; 0 when the first failed (the second is not tried), else whether the second offset is >= 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255028, CameraLightPlugin10Attach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2251C0u, {0xC, 0x10, 0x254800u, 0x254820u, 0});
    const int64_t cameraOffset = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(reg(ctx, 28) - 0x7A48u, static_cast<uint32_t>(cameraOffset));
    if (cameraOffset < 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2575C8u, {0xC, 0x10, 0x254828u, 0x254848u, 0});
    const int64_t lightOffset = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(reg(ctx, 28) - 0x7A44u, static_cast<uint32_t>(lightOffset));
    setReg(ctx, 3, lightOffset < 0 ? 1 : 0);
    ret(ctx, lightOffset < 0 ? 0 : 1);
}
