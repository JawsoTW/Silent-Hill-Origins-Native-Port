// 0x1FF0E8 ReleaseAllEntries_702898(): for each of the count (word 0x5C0128, re-read every step) 16-byte entries at
// 0x702898 {+0 used, +4 handle}: a used entry whose handle is not the null handle (word 0x701A70) and whose handle
// points at a non-zero word goes to 0x1FF460(&entry->handle). Then the count is cleared. v0 is left as the game's
// loop leaves it: the count when it was 0 or less, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF0E8, ReleaseAllEntries_702898, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    constexpr uint32_t kCount = 0x5C0128u, kEntries = 0x702898u, kNullHandle = 0x701A70u;
    const int32_t count = static_cast<int32_t>(g.ld32(kCount));
    uint32_t result = static_cast<uint32_t>(count);
    if (count > 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(kCount)); ++i)
        {
            const uint32_t entry = kEntries + static_cast<uint32_t>(i) * 0x10u;
            const uint32_t handle = g.ld32(entry + 0x4u);
            if (g.ld32(entry) != 0 && handle != g.ld32(kNullHandle) && g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {entry + 0x4u});
        }
        result = 0;
    }
    g.st32(kCount, 0);
    ret(ctx, result);
}
