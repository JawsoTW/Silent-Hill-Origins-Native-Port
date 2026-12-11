// 0x1FA348 ExecuteCfaInsn(p, state, info, pc): gcc 2.95 frame.c execute_cfa_insn, one DWARF call-frame instruction
// for the exception unwinder. advance_loc / set_loc / advance_loc1-4 move *pc; offset / offset_extended mark a
// register saved at offset * data_align, restore_extended unmarks it, register saves it in another register;
// def_cfa / def_cfa_register / def_cfa_offset set the CFA, remember_state / restore_state push and pop a copy of the
// state (0x2F8 bytes, Malloc / Free), GNU_window_save marks r16-r31 saved at 4 * (r - 16), GNU_args_size sets
// args_size; nop / undefined / same_value do nothing and anything else calls abort (0x314EA8). Returns the next p.
// The state: cfa_offset +8, args_size +0x10, reg_or_offset[] +0x18 (8 bytes each), cfa_reg +0x298 (16-bit),
// saved[] +0x29C, saved_state +0x2F0; the info: code_align +8, data_align +0xC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FA348, ExecuteCfaInsn, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 1), info = arg(ctx, 2), pc = arg(ctx, 3);
    const Frame frame(ctx, 0x50);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t offsetAt = frame.at(0), regAt = frame.at(4), reg2At = frame.at(8); // the locals
    constexpr uint32_t kSaved = 0x29Cu, kRegOrOffset = 0x18u;
    constexpr uint8_t kUnsaved = 0, kSavedOffset = 1, kSavedReg = 2;

    // mult rd, rs, rt: rd = lo = low word of the 32 x 32 product, hi = high word
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t prod = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(prod));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(prod) >> 32));
        return static_cast<uint32_t>(prod);
    };
    uint32_t p = arg(ctx, 0);
    const auto uleb = [&](uint32_t to) { // decode_uleb128 (0x1F9B48)
        call(rdram, ctx, runtime, 0x1F9B48u, {p, to});
        p = static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto ld32u = [&](uint32_t a) { // lwl / lwr: an unaligned word
        return static_cast<uint32_t>(g.ld8(a)) | static_cast<uint32_t>(g.ld8(a + 1u)) << 8 |
               static_cast<uint32_t>(g.ld8(a + 2u)) << 16 | static_cast<uint32_t>(g.ld8(a + 3u)) << 24;
    };
    const auto setOffset = [&]() { // reg_or_offset[reg] = offset * data_align, saved[reg] = REG_SAVED_OFFSET
        const uint32_t offset = mult(g.ld32(offsetAt), g.ld32(info + 0xCu));
        const uint32_t reg = g.ld32(regAt);
        g.st8(state + kSaved + reg, kSavedOffset);
        g.st32(offsetAt, offset);
        g.st64(state + kRegOrOffset + reg * 8u, sext(offset));
    };

    const uint32_t insn = g.ld8(p);
    ++p;
    if ((insn & 0x40u) != 0) // DW_CFA_advance_loc
    {
        const uint32_t delta = mult(insn & 0x3Fu, g.ld32(info + 8u));
        g.st32(pc, g.ld32(pc) + delta);
    }
    else if ((insn & 0x80u) != 0) // DW_CFA_offset
    {
        g.st32(regAt, insn & 0x3Fu);
        uleb(offsetAt);
        setOffset();
    }
    else if ((insn & 0xC0u) != 0) // DW_CFA_restore (never reached, as in the game)
    {
        g.st32(regAt, insn & 0x3Fu);
        g.st8(state + kSaved + (insn & 0x3Fu), kUnsaved);
    }
    else
        switch (insn)
        {
        case 0x00: // DW_CFA_nop
        case 0x07: // DW_CFA_undefined
        case 0x08: // DW_CFA_same_value
            break;
        case 0x01: // DW_CFA_set_loc
            g.st32(pc, ld32u(p));
            p += 4u;
            break;
        case 0x02: // DW_CFA_advance_loc1
            g.st32(pc, g.ld32(pc) + g.ld8(p));
            p += 1u;
            break;
        case 0x03: // DW_CFA_advance_loc2
            g.st32(pc, g.ld32(pc) + (static_cast<uint32_t>(g.ld8(p)) | static_cast<uint32_t>(g.ld8(p + 1u)) << 8));
            p += 2u;
            break;
        case 0x04: // DW_CFA_advance_loc4
            g.st32(pc, g.ld32(pc) + ld32u(p));
            p += 4u;
            break;
        case 0x05: // DW_CFA_offset_extended
            uleb(regAt);
            uleb(offsetAt);
            setOffset();
            break;
        case 0x06: // DW_CFA_restore_extended
            uleb(regAt);
            g.st8(state + kSaved + g.ld32(regAt), kUnsaved);
            break;
        case 0x09: // DW_CFA_register
        {
            uleb(regAt);
            uleb(reg2At);
            const uint32_t reg = g.ld32(regAt);
            g.st8(state + kSaved + reg, kSavedReg);
            g.st64(state + kRegOrOffset + reg * 8u, g.ld32(reg2At)); // zero-extended
            break;
        }
        case 0x0A: // DW_CFA_remember_state
        {
            call(rdram, ctx, runtime, 0x3151C8u, {0x2F8u}); // Malloc
            const uint32_t copy = static_cast<uint32_t>(reg64(ctx, 2));
            for (uint32_t k = 0; k < 0x2F8u; k += 8u)
                g.st64(copy + k, g.ld64(state + k));
            g.st32(state + 0x2F0u, copy);
            break;
        }
        case 0x0B: // DW_CFA_restore_state
        {
            const uint32_t save = g.ld32(state + 0x2F0u);
            for (uint32_t k = 0; k < 0x2F8u; k += 8u)
                g.st64(state + k, g.ld64(save + k));
            // the registers the 32-byte copy loop leaves, which Free sees
            setReg(ctx, 5, state + 0x2E0u);
            setReg(ctx, 6, save + 0x2E0u);
            setReg64(ctx, 7, g.ld64(save + 0x2D0u));
            setReg64(ctx, 8, g.ld64(save + 0x2D8u));
            setReg64(ctx, 9, g.ld64(save + 0x2E0u));
            setReg(ctx, 4, save);
            call(rdram, ctx, runtime, 0x315218u, {}); // Free
            break;
        }
        case 0x0C: // DW_CFA_def_cfa
            uleb(regAt);
            uleb(offsetAt);
            g.st16(state + 0x298u, static_cast<uint16_t>(g.ld32(regAt)));
            g.st64(state + 8u, sext(g.ld32(offsetAt)));
            break;
        case 0x0D: // DW_CFA_def_cfa_register
            uleb(regAt);
            g.st16(state + 0x298u, static_cast<uint16_t>(g.ld32(regAt)));
            break;
        case 0x0E: // DW_CFA_def_cfa_offset
            uleb(offsetAt);
            g.st64(state + 8u, sext(g.ld32(offsetAt)));
            break;
        case 0x2D: // DW_CFA_GNU_window_save
            for (uint32_t reg = 16; reg < 32; ++reg)
            {
                g.st8(state + kSaved + reg, kSavedOffset);
                g.st32(regAt, reg + 1u);
                g.st64(state + kRegOrOffset + reg * 8u, (reg - 16u) * 4u);
            }
            break;
        case 0x2E: // DW_CFA_GNU_args_size
            uleb(offsetAt);
            g.st64(state + 0x10u, sext(g.ld32(offsetAt)));
            break;
        default:
            // abort() sees a0 = the jump table's default target (or still the caller's p when insn is past the table)
            if (insn < 0x2Fu)
                setReg(ctx, 4, 0x1FA6BCu);
            call(rdram, ctx, runtime, 0x314EA8u, {});
            break;
        }
    ret(ctx, p);
}
