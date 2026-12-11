// 0x2087C8 GetSos(cinfo): libjpeg jdmarker get_sos. Needs an SOF first (JERR_SOS_NO_SOF), reads the length and
// the component count (traced, JTRC_SOS; JERR_BAD_LENGTH unless 1-4 and the length fits), then each component's
// id (looked up among the frame's components, JERR_BAD_COMPONENT_ID when missing) and its DC / AC table numbers,
// then Ss, Se and Ah / Al (traced). Resets the restart number and counts the scan. Returns 1, or 0 when the source
// ran dry; the source position is saved back.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2087C8, GetSos, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{19, 0x70}, {16, 0xA0}, {17, 0x90}, {18, 0x80}, {20, 0x60},
                             {21, 0x50}, {22, 0x40}, {23, 0x30}, {30, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
    const auto inputByte = [&](uint32_t &out) {
        if (left == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, g.ld32(src + 0xCu), {}); // fill_input_buffer
            if (reg64(ctx, 2) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        out = g.ld8(next);
        --left;
        ++next;
        return true;
    };
    const auto err = [&]() { return g.ld32(cinfo); };
    const auto errorExit = [&](uint32_t code) {
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err());
        call(rdram, ctx, runtime, g.ld32(err()), {});
    };
    const auto emit = [&]() { // emit_message(cinfo, 1)
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1u);
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {});
    };

    if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0x10u) == 0) // marker->saw_SOF
    {
        setReg(ctx, 5, err());
        g.st32(err() + 0x14u, 0x3Eu); // JERR_SOS_NO_SOF
        call(rdram, ctx, runtime, g.ld32(err()), {});
    }

    uint32_t hi, lo, n;
    if (!inputByte(hi) || !inputByte(lo) || !inputByte(n))
        return ret(ctx, 0u);
    const int64_t length = static_cast<int64_t>(static_cast<int32_t>(hi << 8)) + lo;
    g.st32(frame.at(0), n);
    g.st32(err() + 0x14u, 0x67u); // TRACEMS1(cinfo, 1, JTRC_SOS, n)
    g.st32(err() + 0x18u, n);
    setReg(ctx, 6, g.ld32(err() + 4u));
    emit();

    if (length != static_cast<int64_t>(static_cast<int32_t>(n * 2u + 6u)) || static_cast<int32_t>(n) <= 0 ||
        static_cast<int32_t>(n) >= 5)
        errorExit(0xBu); // JERR_BAD_LENGTH
    g.st32(cinfo + 0x148u, g.ld32(frame.at(0))); // comps_in_scan

    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(frame.at(0))); ++i)
    {
        uint32_t cc, c;
        if (!inputByte(cc) || !inputByte(c))
            return ret(ctx, 0u);
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        const int32_t numComponents = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
        bool found = false;
        for (int32_t ci = 0; ci < numComponents; ++ci, comp += 0x54u)
            if (cc == g.ld32(comp))
            {
                found = true;
                break;
            }
        if (!found)
        {
            g.st32(err() + 0x14u, 5u); // JERR_BAD_COMPONENT_ID
            g.st32(err() + 0x18u, cc);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, err());
            call(rdram, ctx, runtime, g.ld32(err()), {});
        }
        g.st32(cinfo + 0x14Cu + static_cast<uint32_t>(i) * 4u, comp); // cur_comp_info[i]
        g.st32(comp + 0x14u, c >> 4);  // dc_tbl_no
        g.st32(comp + 0x18u, c & 0xFu); // ac_tbl_no
        const uint32_t e = err();
        g.st32(e + 0x18u, cc); // TRACEMS3(cinfo, 1, JTRC_SOS_COMPONENT, cc, dc, ac)
        g.st32(e + 0x1Cu, g.ld32(comp + 0x14u));
        g.st32(e + 0x20u, g.ld32(comp + 0x18u));
        g.st32(err() + 0x14u, 0x68u);
        setReg(ctx, 6, e + 0x18u);
        setReg(ctx, 7, 0x68u);
        emit();
    }

    uint32_t ss, se, c;
    if (!inputByte(ss))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x190u, ss);
    if (!inputByte(se))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x194u, se);
    if (!inputByte(c))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x198u, c >> 4);  // Ah
    g.st32(cinfo + 0x19Cu, c & 0xFu); // Al
    const uint32_t e = err();
    g.st32(e + 0x18u, g.ld32(cinfo + 0x190u)); // TRACEMS4(cinfo, 1, JTRC_SOS_PARAMS, Ss, Se, Ah, Al)
    g.st32(e + 0x1Cu, g.ld32(cinfo + 0x194u));
    g.st32(e + 0x20u, g.ld32(cinfo + 0x198u));
    g.st32(e + 0x24u, g.ld32(cinfo + 0x19Cu));
    g.st32(err() + 0x14u, 0x69u);
    setReg(ctx, 6, e + 0x18u);
    setReg(ctx, 7, e);
    setReg(ctx, 8, 0x69u);
    emit();

    g.st32(g.ld32(cinfo + 0x1B8u) + 0x14u, 0u); // next_restart_num
    g.st32(cinfo + 0x90u, g.ld32(cinfo + 0x90u) + 1u); // input_scan_number
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
