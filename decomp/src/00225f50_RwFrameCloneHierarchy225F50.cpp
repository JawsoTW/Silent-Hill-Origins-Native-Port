// 0x225F50 RwFrameCloneHierarchy225F50(frame, root) (RenderWare _rwFrameCloneAndLinkClones): a copy of frame and,
// recursively, of all its children, from the frame free list (the module offset at 0x6B3E88, the RwFreeList alloc hook
// at 0x7310E0, hint 0x3000E). Each copy gets the object header (4 bytes) and the modelling matrix (0x10..0x4F), an empty
// object list at 0x90, no parent, and root (the first copy when root is NULL) at 0xA0; the original's 0xA0 points at
// its copy. Children are linked in reverse order (each new one goes at the head of 0x98, next at 0x9C). If a child
// cannot be made the copy so far is freed with 0x226498 RwFrameDestroyHierarchy and NULL is returned. Last, the frame
// plugins (registry 0x5C0400) are initialised (0x24E560) and copied (0x24E658).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x225F50, RwFrameCloneHierarchy225F50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    struct Restore // s0-s3 come back from the frame on every way out
    {
        R5900Context *ctx;
        uint8_t *rdram;
        uint32_t at;
        ~Restore()
        {
            for (int i = 0; i < 4; ++i)
                std::memcpy(&ctx->r[16 + i], &rdram[ps2xRamOff9711(at + 0x40u - 0x10u * static_cast<uint32_t>(i))], 16);
        }
    };
    for (int i = 0; i < 4; ++i) // sq s0 0x40, s1 0x30, s2 0x20, s3 0x10
        std::memcpy(&rdram[frame.at(0x40u - 0x10u * static_cast<uint32_t>(i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    Restore restore{ctx, rdram, frame.at(0)};

    const uint32_t src = reg(ctx, 4);
    const uint64_t srcv = reg64(ctx, 4);
    const uint64_t rootIn = reg64(ctx, 5);
    const uint32_t module = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    setReg(ctx, 6, rw_engine::kGlobals);
    const uint32_t copy = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module), 0x3000E});
    const uint64_t copyv = reg64(ctx, 2);
    const uint64_t root = rootIn != 0 ? rootIn : copyv; // movz in the delay slot
    setReg64(ctx, 17, copyv);
    setReg64(ctx, 19, root);
    if (copyv == 0)
        return ret(ctx, 0);

    for (uint32_t i = 0; i < 4; ++i) // type, subType, flags, privateFlags
        g.st8(copy + i, g.ld8(src + i));
    g.st32(copy + 0x94u, copy + 0x90u);
    g.st32(copy + 0x90u, copy + 0x90u);
    g.st32(copy + 0x04u, 0);
    // the modelling matrix, in the game's order (lq / sq use the address with its low 4 bits clear)
    auto lq = [&](uint32_t a, uint64_t q[2]) { q[0] = ld<uint64_t>(rdram, a & ~15u); q[1] = ld<uint64_t>(rdram, (a & ~15u) + 8u); };
    auto sq = [&](uint32_t a, const uint64_t q[2]) { st<uint64_t>(rdram, a & ~15u, q[0]); st<uint64_t>(rdram, (a & ~15u) + 8u, q[1]); };
    uint64_t q[2];
    for (uint32_t o = 0x10; o < 0x40; o += 0x10)
    {
        lq(src + o, q);
        sq(copy + o, q);
    }
    lq(src + 0x40u, q);
    g.st32(copy + 0x98u, 0);
    sq(copy + 0x40u, q);
    g.st32(copy + 0x9Cu, 0);
    g.st32(copy + 0xA0u, static_cast<uint32_t>(root));
    g.st32(src + 0xA0u, copy);

    for (uint32_t child = g.ld32(src + 0x98u); child != 0; child = g.ld32(child + 0x9Cu))
    {
        setReg(ctx, 16, child);
        setReg64(ctx, 5, root);
        const uint32_t childCopy = call(rdram, ctx, runtime, 0x225F50u, {child});
        setReg64(ctx, 3, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
        {
            call(rdram, ctx, runtime, 0x226498u, {copy});
            return ret(ctx, 0);
        }
        g.st32(childCopy + 0x9Cu, g.ld32(copy + 0x98u));
        g.st32(copy + 0x98u, childCopy);
        g.st32(childCopy + 0x04u, copy);
    }
    setReg(ctx, 16, 0x5C0400u);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C0400u, copy});
    setReg64(ctx, 6, srcv);
    call(rdram, ctx, runtime, 0x24E658u, {0x5C0400u, copy});
    setReg64(ctx, 2, copyv);
    ctx->pc = reg(ctx, 31);
}
