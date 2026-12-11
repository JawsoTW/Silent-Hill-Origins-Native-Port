// 0x205ED0 FindFileId(name): when the word at 0x5C0288 is set, tries 0x2731A0(name, "rb") (open); an open file's
// first word (read as the low half of a 64-bit load) is the id and the file is closed with 0x273290. Without a
// non-zero id there, looks the name up with 0x204FC8(0x2056C8(), name, 0) and returns the entry's +8, else -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205ED0, FindFileId, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t name = arg(ctx, 0);
    constexpr uint32_t kOpenFilesFirst = 0x5C0288u, kModeRb = 0x6A3EB0u;
    int32_t id = 0;
    if (g.ld32(kOpenFilesFirst) != 0)
    {
        const uint32_t file = call(rdram, ctx, runtime, 0x2731A0u, {name, kModeRb});
        if (file != 0)
        {
            id = static_cast<int32_t>(g.ld32(file));
            call(rdram, ctx, runtime, 0x273290u, {file});
        }
    }
    if (id != 0)
    {
        ret(ctx, static_cast<uint32_t>(id));
        return;
    }
    const uint32_t table = call(rdram, ctx, runtime, 0x2056C8u, {});
    const uint32_t entry = call(rdram, ctx, runtime, 0x204FC8u, {table, name, 0u});
    ret(ctx, entry != 0 ? g.ld32(entry + 0x8u) : 0xFFFFFFFFu);
}
