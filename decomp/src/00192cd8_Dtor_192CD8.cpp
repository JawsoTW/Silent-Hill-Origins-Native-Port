// 0x192CD8 Dtor_192CD8(obj, flags): an object's destructor. Sets the vtables (+0x34 = 0x6998E0, +0x3C = 0x699928),
// releases from its ref list (+0x38, ReleaseRef) the globals 0x6F8880, 0x6F8898 and 0x6CBDB8..0x6CBDE8 (clearing
// the last seven with 0x1FEB08), then its 23 own refs (+0x74..+0x12C, kept in a stack table) and +0x134, clearing
// each, then 0x6CBDA8 (released and cleared). Its refs are destroyed (DeletingDtor_1FEFB0(.., 2)) in reverse order
// of declaration, +0xDC among them, and the base destructor Destroy_13C210(obj, flags) finishes; returns what it
// leaves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x192CD8, Dtor_192CD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x100);
    const uint32_t refs = obj + 0x38, last = obj + 0x134;
    // the own refs in the order the stack table keeps them
    static const uint32_t kOwn[23] = {0x74, 0x7C, 0x84, 0x8C, 0x94, 0x9C, 0xA4, 0xAC, 0xB4, 0xBC, 0xC4, 0xCC,
                                      0xE4, 0xEC, 0xF4, 0xFC, 0x104, 0x10C, 0x114, 0x11C, 0xD4, 0x124, 0x12C};
    const auto release = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEC30u, {refs, ref}); }; // ReleaseRef
    const auto clear = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEB08u, {ref}); };
    const auto destroy = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2}); }; // DeletingDtor_1FEFB0

    g.st32(frame.at(0), flags);
    for (uint32_t k = 0; k < 23; ++k)
        g.st32(frame.at(4 + 4 * k), obj + kOwn[k]);
    g.st32(obj + 0x34, 0x6998E0u);
    g.st32(obj + 0x3C, 0x699928u);
    release(0x6F8880u);
    release(0x6F8898u);
    for (uint32_t global = 0x6CBDB8u; global <= 0x6CBDE8u; global += 8)
        release(global);
    for (uint32_t global = 0x6CBDB8u; global <= 0x6CBDE8u; global += 8)
        clear(global);
    for (uint32_t k = 0; k < 23; ++k)
        release(obj + kOwn[k]);
    release(last);
    for (uint32_t k = 0; k < 23; ++k)
        clear(obj + kOwn[k]);
    clear(last);
    release(0x6CBDA8u);
    clear(0x6CBDA8u);

    destroy(last);
    for (const uint32_t off : {0x12Cu, 0x124u, 0x11Cu, 0x114u, 0x10Cu, 0x104u, 0xFCu, 0xF4u, 0xECu, 0xE4u, 0xDCu,
                               0xD4u, 0xCCu, 0xC4u, 0xBCu, 0xB4u, 0xACu, 0xA4u, 0x9Cu, 0x94u, 0x8Cu, 0x84u, 0x7Cu, 0x74u})
        destroy(obj + off);
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, flags})), retVoid(ctx)); // Destroy_13C210
}
