// 0x326FF0 FindKernelPatchSlots(): after two kernel calls (syscall 0x74 wrappers 0x3270F0) with the pairs at
// 0x687608 / 0x687610, it looks through kernel memory 0x80000000-0x80080000 (0x326FD8, syscall 0x83: find a word from
// the address on) for the two patterns 0x326F98 and 0x326F60, stepping on (from the found address + 4) whichever
// match sits lower, until the first match - 0x20C and the second - 0x168 are the same address; that is stored in
// 0x687600 (the kernel table both are found from).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x326FF0, FindKernelPatchSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    constexpr uint32_t kPairs = 0x687608u, kKernelStart = 0x80000000u, kKernelEnd = 0x80080000u;
    constexpr uint32_t kPatternA = 0x326F98u, kPatternB = 0x326F60u;
    call(rdram, ctx, runtime, 0x3270F0u, {g.ld32(kPairs), g.ld32(kPairs + 4u)});
    call(rdram, ctx, runtime, 0x3270F0u, {g.ld32(kPairs + 8u), g.ld32(kPairs + 0xCu)});
    uint32_t foundA = call(rdram, ctx, runtime, 0x326FD8u, {kKernelStart, kKernelEnd, kPatternA});
    uint32_t foundB = call(rdram, ctx, runtime, 0x326FD8u, {kKernelStart, kKernelEnd, kPatternB});
    uint32_t tableA = foundA - 0x20Cu, tableB = foundB - 0x168u;
    bool stepped = false;
    while (tableA != tableB)
    {
        stepped = true;
        if (tableA < tableB)
        {
            foundA = call(rdram, ctx, runtime, 0x326FD8u, {foundA + 4u, kKernelEnd, kPatternA});
            tableA = foundA - 0x20Cu;
        }
        else
        {
            foundB = call(rdram, ctx, runtime, 0x326FD8u, {foundB + 4u, kKernelEnd, kPatternB});
            tableB = foundB - 0x168u;
        }
    }
    g.st32(0x687600u, tableA);
    // v0: the second find when they met at once, else the loop's last compare (0)
    ret(ctx, stepped ? 0u : foundB);
}
