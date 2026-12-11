// 0x1FA780 FrameStateFor(pc, state): libgcc frame_state_for (the old DWARF2 unwinder). Finds the FDE for pc, reads
// its CIE's augmentation (0x1FA240 into the info on the stack), clears a 0x2F8-byte frame state, takes the return
// column and code alignment from the info, runs the CIE's initial instructions, skips the FDE's 'z' augmentation
// data, then runs the FDE's instructions while pc is at or past the location they reach (from pc_begin +8), and
// copies the first 0x2F0 bytes of the state out. Returns state, or 0 with no FDE or a bad CIE.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FA780, FrameStateFor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pc = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x3C0);
    const int saves[9][2] = {{22, 0x390}, {23, 0x3A0}, {18, 0x350}, {31, 0x3B0}, {21, 0x380},
                             {20, 0x370}, {19, 0x360}, {17, 0x340}, {16, 0x330}};
    for (const auto &sv : saves)
        st<uint64_t>(rdram, frame.at(static_cast<uint32_t>(sv[1])), reg64(ctx, sv[0]));

    const uint32_t fde = call(rdram, ctx, runtime, 0x1FA158u, {pc}); // find_fde
    if (fde == 0)
        return ret(ctx, 0u);
    const uint32_t info = frame.at(0), fs = frame.at(0x20);
    uint32_t p = call(rdram, ctx, runtime, 0x1FA240u, {fde, info}); // extract_cie_info
    if (p == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x3124F4u, {fs, 0u, 0x2F8u}); // memset
    const uint32_t cie = fde - (g.ld32(fde + 4u) - 4u);
    g.st16(fs + 0x29Au, g.ld16(info + 0x10u)); // retaddr_column
    const uint32_t codeAlign = g.ld32(info + 4u);
    g.st32(fs + 4u, codeAlign);
    setReg(ctx, 5, codeAlign);

    // the CIE's initial instructions
    uint32_t end = cie + g.ld32(cie) + 4u;
    while (p < end)
        p = call(rdram, ctx, runtime, 0x1FA348u, {p, fs, info, 0u}); // execute_cfa_insn

    p = fde + 0x10u;
    if (static_cast<int8_t>(g.ld8(g.ld32(info))) == 'z')
    {
        const uint32_t lenAt = frame.at(0x320);
        p = call(rdram, ctx, runtime, 0x1F9B48u, {p, lenAt}) + g.ld32(lenAt); // read_uleb128
    }
    end = fde + g.ld32(fde) + 4u;
    const uint32_t locAt = frame.at(0x324);
    const uint32_t pcBegin = g.ld32(fde + 8u);
    g.st32(locAt, pcBegin);
    if (p < end && !(pc < pcBegin))
    {
        do
            p = call(rdram, ctx, runtime, 0x1FA348u, {p, fs, info, locAt});
        while (p < end && !(pc < g.ld32(locAt)));
    }
    for (uint32_t k = 0; k < 0x2F0u; k += 8u)
        g.st64(out + k, g.ld64(fs + k));
    ret(ctx, out);
}
