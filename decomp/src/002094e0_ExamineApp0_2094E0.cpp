// 0x2094E0 ExamineApp0(cinfo, data, datalen, remaining): libjpeg jdmarker examine_app0. A JFIF header (14 bytes or
// more) sets saw_JFIF_marker (+0x118), the version (+0x11C / +0x11D), density unit (+0x11E) and densities (+0x120 /
// +0x122), warns about a major version other than 1 (0x77), traces it (0x57), its thumbnail size (0x5A) and a
// thumbnail length that does not match (0x58); a JFXX extension (6 bytes or more) traces its kind (0x6C / 0x6D /
// 0x6E, else 0x59); anything else traces as a plain APP0 (0x4D). Messages go through the error manager's
// emit_message (cinfo +0: +4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2094E0, ExamineApp0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4), datalen = reg64(ctx, 6);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), data = arg(ctx, 1);
    int64_t totallen = static_cast<int64_t>((datalen & 0xFFFFFFFFu) + reg64(ctx, 7));
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const auto err = [&]() { return g.ld32(cinfo); };
    const auto emit = [&](uint32_t level) {
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, level);
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message(cinfo, level)
    };
    const auto byte = [&](uint32_t k) { return g.ld8(data + k); };

    if (datalen >= 14 && byte(0) == 'J' && byte(1) == 'F' && byte(2) == 'I' && byte(3) == 'F' && byte(4) == 0)
    {
        g.st32(cinfo + 0x118u, 1);
        const uint32_t major = byte(5);
        g.st8(cinfo + 0x11Cu, static_cast<uint8_t>(major));
        g.st8(cinfo + 0x11Du, static_cast<uint8_t>(byte(6)));
        g.st8(cinfo + 0x11Eu, static_cast<uint8_t>(byte(7)));
        g.st16(cinfo + 0x120u, static_cast<uint16_t>(byte(9) + (byte(8) << 8)));
        g.st16(cinfo + 0x122u, static_cast<uint16_t>(byte(11) + (byte(10) << 8)));
        if (major != 1)
        {
            g.st32(err() + 0x14u, 0x77); // JWRN_JFIF_MAJOR
            g.st32(err() + 0x18u, g.ld8(cinfo + 0x11Cu));
            const uint32_t e = err();
            g.st32(e + 0x1Cu, g.ld8(cinfo + 0x11Du));
            setReg(ctx, 6, e);
            emit(static_cast<uint32_t>(-1));
        }
        const uint32_t e = err();
        const uint32_t ver = g.ld8(cinfo + 0x11Cu);
        g.st32(e + 0x18u, ver);
        g.st32(e + 0x1Cu, g.ld8(cinfo + 0x11Du));
        g.st32(e + 0x20u, g.ld16(cinfo + 0x120u));
        g.st32(e + 0x24u, g.ld16(cinfo + 0x122u));
        g.st32(e + 0x28u, g.ld8(cinfo + 0x11Eu));
        g.st32(err() + 0x14u, 0x57); // JTRC_JFIF
        setReg(ctx, 6, e + 0x18u);
        setReg(ctx, 7, ver);
        setReg(ctx, 8, 0x57);
        emit(1);
        if ((byte(12) | byte(13)) != 0)
        {
            g.st32(err() + 0x14u, 0x5A); // JTRC_JFIF_THUMBNAIL
            g.st32(err() + 0x18u, byte(12));
            const uint32_t e2 = err();
            g.st32(e2 + 0x1Cu, byte(13));
            setReg(ctx, 6, e2);
            emit(1);
        }
        totallen -= 14;
        call(rdram, ctx, runtime, 0x1F9390u, {byte(12), byte(13)}); // muldi3
        const int64_t thumb = static_cast<int64_t>(reg64(ctx, 2));
        if (totallen == static_cast<int64_t>(static_cast<uint64_t>(thumb) * 3u))
            return ret(ctx, 0x58u); // v0: the code it would have traced
        const uint32_t len = static_cast<uint32_t>(totallen);
        g.st32(err() + 0x14u, 0x58); // JTRC_JFIF_BADTHUMBNAILSIZE
        g.st32(err() + 0x18u, len);
        setReg(ctx, 6, len);
        emit(1);
        return retVoid(ctx);
    }

    const uint32_t len = static_cast<uint32_t>(totallen);
    if (datalen >= 6 && byte(0) == 'J' && byte(1) == 'F' && byte(2) == 'X' && byte(3) == 'X' && byte(4) == 0)
    {
        const int32_t kind = static_cast<int32_t>(byte(5));
        uint32_t code = 0x59; // JTRC_JFIF_EXTENSION
        if (kind == 0x10)
            code = 0x6C; // JTRC_THUMB_JPEG
        else if (kind == 0x11)
            code = 0x6D; // JTRC_THUMB_PALETTE
        else if (kind == 0x13)
            code = 0x6E; // JTRC_THUMB_RGB
        g.st32(err() + 0x14u, code);
        if (code == 0x59)
        {
            g.st32(err() + 0x18u, static_cast<uint32_t>(kind));
            g.st32(err() + 0x1Cu, len);
            setReg(ctx, 6, static_cast<uint32_t>(kind));
            setReg(ctx, 7, len);
        }
        else
        {
            g.st32(err() + 0x18u, len);
            setReg(ctx, 6, len);
        }
        emit(1);
        return retVoid(ctx);
    }
    g.st32(err() + 0x14u, 0x4D); // JTRC_APP0
    g.st32(err() + 0x18u, len);
    setReg(ctx, 6, len);
    emit(1);
    retVoid(ctx);
}
