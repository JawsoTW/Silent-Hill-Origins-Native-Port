// 0x209C68 ReadMarkers(cinfo): libjpeg jdmarker read_markers, with first_marker, get_soi and skip_variable inline.
// Reads markers until a scan starts (SOS: returns 1 when get_sos did), the image ends (EOI, traced: returns 2) or
// the source runs dry (returns 0). Before an SOI the first two bytes must be FF D8 (JERR_NO_SOI); after it markers
// come from next_marker (0x209AD0). SOF0 / SOF1 / SOF2 / SOF9 / SOF10 go to get_sof with their progressive and
// arithmetic flags, other SOFs are JERR_SOF_UNSUPPORTED; DHT, DQT, DRI and SOS go to their readers, APPn and COM to
// the marker reader's handlers (+0x20 + 4n, +0x1C); RSTn and TEM are traced (JTRC_PARMLESS_MARKER), DAC and DNL
// skipped (JTRC_MISC_MARKER, the source's skip_input_data); anything else is JERR_UNKNOWN_MARKER.
// get_soi traces JTRC_SOI, rejects a second SOI (JERR_SOI_DUPLICATE) and resets the arithmetic tables, restart
// interval, colour space and JFIF / Adobe fields.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x209C68, ReadMarkers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{17, 0x50}, {16, 0x60}, {18, 0x40}, {19, 0x30}, {20, 0x20}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto err = [&]() { return g.ld32(cinfo); };
    const auto run = [&](uint32_t fn) {
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    const auto errorExit = [&](uint32_t code, bool withMarker) {
        g.st32(err() + 0x14u, code);
        if (withMarker)
            g.st32(err() + 0x18u, g.ld32(cinfo + 0x1A0u));
        setReg(ctx, 5, err());
        run(g.ld32(err()));
    };
    const auto emit = [&](uint32_t code) { // TRACEMS(cinfo, 1, code)
        g.st32(err() + 0x14u, code);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, err());
        run(g.ld32(err() + 4u));
    };
    const auto getSof = [&](uint32_t progressive, uint32_t arith) {
        setReg(ctx, 5, progressive);
        setReg(ctx, 6, arith);
        return run(0x208380u);
    };
    const uint32_t src = g.ld32(cinfo + 0x18u);

    for (;;)
    {
        if (g.ld32(cinfo + 0x1A0u) == 0) // unread_marker
        {
            if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0xCu) == 0) // !saw_SOI: first_marker
            {
                uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
                uint32_t bytes[2];
                for (uint32_t &b : bytes)
                {
                    if (left == 0)
                    {
                        if (run(g.ld32(src + 0xCu)) == 0) // fill_input_buffer
                            return ret(ctx, 0u);
                        next = g.ld32(src);
                        left = g.ld32(src + 4u);
                    }
                    b = g.ld8(next);
                    --left;
                    ++next;
                }
                if (bytes[0] != 0xFFu || bytes[1] != 0xD8u)
                {
                    g.st32(err() + 0x14u, 0x35u); // JERR_NO_SOI
                    g.st32(err() + 0x18u, bytes[0]);
                    g.st32(err() + 0x1Cu, bytes[1]);
                    setReg(ctx, 5, err());
                    run(g.ld32(err()));
                }
                g.st32(cinfo + 0x1A0u, bytes[1]);
                g.st32(src + 4u, left);
                g.st32(src, next);
            }
            else if (run(0x209AD0u) == 0) // next_marker
                return ret(ctx, 0u);
        }

        const int32_t marker = static_cast<int32_t>(g.ld32(cinfo + 0x1A0u));
        uint64_t ok = 1;
        if (marker == 0xC0 || marker == 0xC1)
            ok = getSof(0u, 0u); // baseline
        else if (marker == 0xC2)
            ok = getSof(1u, 0u); // progressive
        else if (marker == 0xC9)
            ok = getSof(0u, 1u); // arithmetic
        else if (marker == 0xCA)
            ok = getSof(1u, 1u);
        else if ((marker >= 0xC3 && marker <= 0xCF && marker != 0xC4 && marker != 0xCC))
        {
            errorExit(0x3Cu, true); // JERR_SOF_UNSUPPORTED
            g.st32(cinfo + 0x1A0u, 0u);
            continue;
        }
        else if (marker == 0xD8) // get_soi
        {
            emit(0x66u); // JTRC_SOI
            if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0xCu) != 0)
                errorExit(0x3Du, false); // JERR_SOI_DUPLICATE
            for (uint32_t i = 0; i < 16u; ++i)
            {
                g.st8(cinfo + 0xE4u + i, 0u); // arith_dc_L
                g.st8(cinfo + 0xF4u + i, 1u); // arith_dc_U
                g.st8(cinfo + 0x104u + i, 5u); // arith_ac_K
            }
            g.st8(cinfo + 0x11Du, 1u);   // JFIF_minor_version
            g.st16(cinfo + 0x122u, 1u);  // Y_density
            g.st32(cinfo + 0x114u, 0u);  // restart_interval
            g.st32(cinfo + 0x28u, 0u);   // jpeg_color_space = JCS_UNKNOWN
            g.st32(cinfo + 0x12Cu, 0u);  // CCIR601_sampling
            g.st32(cinfo + 0x118u, 0u);  // saw_JFIF_marker
            g.st8(cinfo + 0x11Cu, 1u);   // JFIF_major_version
            g.st8(cinfo + 0x11Eu, 0u);   // density_unit
            g.st16(cinfo + 0x120u, 1u);  // X_density
            g.st32(cinfo + 0x124u, 0u);  // saw_Adobe_marker
            g.st8(cinfo + 0x128u, 0u);   // Adobe_transform
            const uint32_t reader = g.ld32(cinfo + 0x1B8u);
            g.st32(reader + 0xCu, 1u);   // saw_SOI
            // what the reset loop leaves in the argument registers
            setReg(ctx, 5, reader);
            setReg(ctx, 6, cinfo + 0x104u);
            setReg(ctx, 7, cinfo + 0xF4u);
            setReg(ctx, 8, cinfo + 0xE4u);
            setReg(ctx, 9, 5u);
            setReg(ctx, 10, 1u);
            g.st32(cinfo + 0x1A0u, 0u);
            continue;
        }
        else if (marker == 0xDA) // SOS
        {
            if (run(0x2087C8u) == 0)
                return ret(ctx, 0u);
            g.st32(cinfo + 0x1A0u, 0u);
            return ret(ctx, 1u);
        }
        else if (marker == 0xD9) // EOI
        {
            emit(0x55u); // JTRC_EOI
            g.st32(cinfo + 0x1A0u, 0u);
            return ret(ctx, 2u);
        }
        else if (marker == 0xCC || marker == 0xDC) // DAC, DNL: skip_variable
        {
            uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
            uint32_t bytes[2];
            for (uint32_t &b : bytes)
            {
                if (left == 0)
                {
                    if (run(g.ld32(src + 0xCu)) == 0)
                        return ret(ctx, 0u);
                    next = g.ld32(src);
                    left = g.ld32(src + 4u);
                }
                b = g.ld8(next);
                --left;
                ++next;
            }
            const int64_t length = static_cast<int64_t>(static_cast<int32_t>(bytes[0] << 8)) + bytes[1] - 2;
            const uint32_t e = err();
            g.st32(err() + 0x14u, 0x5Bu); // TRACEMS2(cinfo, 1, JTRC_MISC_MARKER, marker, length)
            g.st32(e + 0x18u, g.ld32(cinfo + 0x1A0u));
            g.st32(err() + 0x1Cu, static_cast<uint32_t>(length));
            setReg(ctx, 5, 1u);
            setReg(ctx, 6, err());
            setReg(ctx, 7, static_cast<uint32_t>(length));
            run(g.ld32(err() + 4u));
            g.st32(src + 4u, left);
            g.st32(src, next);
            if (length > 0)
            {
                setReg64(ctx, 5, static_cast<uint64_t>(length));
                run(g.ld32(g.ld32(cinfo + 0x18u) + 0x10u)); // skip_input_data
            }
            ok = 1;
        }
        else if (marker == 0xC4)
            ok = run(0x208BB0u); // get_dht
        else if (marker == 0xDB)
            ok = run(0x209018u); // get_dqt
        else if (marker == 0xDD)
            ok = run(0x209368u); // get_dri
        else if (marker >= 0xE0 && marker <= 0xEF) // APPn
            ok = run(g.ld32(g.ld32(cinfo + 0x1B8u) + 0x20u + static_cast<uint32_t>(marker - 0xE0) * 4u));
        else if (marker == 0xFE) // COM
            ok = run(g.ld32(g.ld32(cinfo + 0x1B8u) + 0x1Cu));
        else if (marker == 0x01 || (marker >= 0xD0 && marker <= 0xD7)) // TEM, RSTn
        {
            const uint32_t e = err();
            g.st32(e + 0x14u, 0x5Cu); // TRACEMS1(cinfo, 1, JTRC_PARMLESS_MARKER, marker)
            g.st32(err() + 0x18u, g.ld32(cinfo + 0x1A0u));
            setReg(ctx, 5, 1u);
            setReg(ctx, 6, err());
            run(g.ld32(err() + 4u));
            g.st32(cinfo + 0x1A0u, 0u);
            continue;
        }
        else
        {
            errorExit(0x44u, true); // JERR_UNKNOWN_MARKER
            g.st32(cinfo + 0x1A0u, 0u);
            continue;
        }
        if (ok == 0)
            return ret(ctx, 0u);
        g.st32(cinfo + 0x1A0u, 0u);
    }
}
