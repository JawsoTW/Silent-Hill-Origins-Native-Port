// 0x249EF8 RwStreamReadInt32(stream, ints, numBytes) (RenderWare, little-endian build: no byte swapping): reads numBytes
// into ints with 0x24D518. When nothing could be read: reports E_RW_READ (0x8000001A, through 0x24A120 _rwerror and
// 0x24A068 RwErrorSet with {1, code} on the stack) and returns NULL; else returns stream. (The three readers 0x249E58 / 0x249EA8 / 0x249EF8 are the same code; named by how many callers each has: 224 here.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249EF8, RwStreamReadInt32, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the error record lives at its bottom, as in the game
    const uint64_t stream = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24D518u);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 2, stream);
        return retVoid(ctx);
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 1);
    g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x8000001Au}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ret(ctx, 0);
}
