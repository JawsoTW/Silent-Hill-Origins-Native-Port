// 0x195780 DeleteArrayAndObject_195780(obj): when obj->+4 holds an array (its element count is at -0x10, the
// elements are 0x38 bytes), destroys the elements from the last to the first (func_10B010 (0x10B010)(element, 0)),
// frees the block (func_202350 (0x202350)(array - 0x10)); then frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x195780, DeleteArrayAndObject_195780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t array = g.ld32(obj + 4);
    setReg(ctx, 2, 0x38);
    if (array != 0)
    {
        const uint32_t count = g.ld32(array - 0x10);
        const uint32_t end = array + count * 0x38u;
        if (array != end)
        {
            uint32_t element = end - 0x38;
            bool more;
            do
            {
                call(rdram, ctx, runtime, 0x10B010u, {element, 0});
                more = g.ld32(obj + 4) != element;
                element -= 0x38;
            } while (more);
        }
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 4) - 0x10});
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
