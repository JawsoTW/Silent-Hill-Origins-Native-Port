// Hand-written game functions 0x229620 to 0x22E120 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x229620 LookupSmallTable
//   0x229650 SendKeyedMessage
//   0x2296D8 QuantizeImage2296D8
//   0x2297D0 ImagesMakeSharedPalette2297D0
//   0x2299D8 ImageReadMaskedSized2299D8
//   0x229CF8 TextureRead229CF8
//   0x229F70 TextureReadMipmaps229F70
//   0x22A4F8 Dispatch229F70Or229CF8
//   0x22A4F8 TextureReadAny22A4F8
//   0x22A548 RasterSetFromImageMipmaps22A548
//   0x22A820 TextureDestroyInternal
//   0x22A8D0 StringsEqualNoCase
//   0x22A958 FindInRegistry22A958
//   0x22A9E8 SetModuleWord18_22A9E8
//   0x22AA10 SetModuleWord14_22AA10
//   0x22AA38 SetSlotField1C
//   0x22AA58 GetSlotField1C
//   0x22AA78 SetSlotField20
//   0x22AA98 GetModuleWord20_22AA98
//   0x22AAC8 NewRegistryNode22AAC8
//   0x22ABB0 RwTexDictionaryDestroy
//   0x22AC58 RwTexDictionaryForAllTextures
//   0x22ACC8 RwTexDictionaryForAllTexDictionaries
//   0x22AD40 RwTextureCreate
//   0x22ADD0 RwTextureDestroy
//   0x22AE08 RwTextureSetName
//   0x22AEA8 RwTextureSetMaskName
//   0x22AF48 MoveToListFront
//   0x22AFA0 UnlinkIfLinked4
//   0x22AFD8 RwTexDictionaryFindNamedTexture
//   0x22B050 SetSlotField10
//   0x22B070 GetSlotField10
//   0x22B090 ModuleHook30
//   0x22B0D8 FindOrCreateNamed22B0D8
//   0x22B1E8 PrintTo5C0448
//   0x22B248 SetModuleWord2C_22B248
//   0x22B270 SetModuleWord30_22B270
//   0x22B298 CallDeviceSlot2C
//   0x22B2D0 CloseTextureModule22B2D0
//   0x22B420 OpenTextureModule22B420
//   0x22B5A8 RwObjectHasFrameSetFrame
//   0x22B618 UnlinkIfOwned
//   0x22B648 ScaleXZ
//   0x22B680 UnscaleXZ
//   0x22B6B8 Clear25_RetObj
//   0x22B6E0 AddColorSample22B6E0
//   0x22B868 AddWeightedColor22B868
//   0x22B9B8 SumAndProjectError
//   0x22BB08 DiffAndProjectError
//   0x22BC38 AverageColor22BC38
//   0x22BD50 ClearSixteenWords
//   0x22BD80 Expand4Bytes
//   0x22BE00 InsertTrieNode22BE00
//   0x22BEF0 AccumulateImageColors22BEF0
//   0x22C0A8 MarkColorTreeBox22C0A8
//   0x22C270 Call22C0A8WithEmptyRecord
//   0x22C2A8 FillColorTreeBox22C2A8
//   0x22C4E0 Call22C2A8AfterSetup
//   0x22C548 SearchClosestStep22C548
//   0x22C6E0 PickNearestOfFour22C6E0
//   0x22C858 ColorTreeAdd22C858
//   0x22C990 CountTreeLeaves
//   0x22CA10 PaletteTreeAssignIndices
//   0x22CAB8 TrieNodeLookup
//   0x22CB00 PaletteQuantize22CB00
//   0x22CDD0 ImageToPaletteIndices22CDD0
//   0x22D1C0 PalQuantInit22D1C0
//   0x22D2A8 FreeTreeNode22D2A8
//   0x22D348 DestroyPool4000
//   0x22D380 FlushPendingQueue22D380
//   0x22D460 RunGsCommandList
//   0x22DA28 VblankHandler22DA28
//   0x22DCD8 SetByteGp7BFC
//   0x22DCE8 FlushPacketBuffer
//   0x22E120 SwapPacketBuffers22E120

// ===== 0x229620 LookupSmallTable (was 00229620_LookupSmallTable.cpp) =====
// 0x229620 LookupSmallTable(n): for n (low byte) from 1 to 15 returns the signed byte at 0x6AA7E0 + n, else 0.
#include "ps2x_decomp.h"
namespace fn_00229620 {
PS2X_DECOMP(0x229620, LookupSmallTable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0) & 0xFFu;
    setReg(ctx, 4, n);
    if (n - 1u >= 0xFu)
        return ret(ctx, 0);
    return ret(ctx, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(0x6AA7E0u + n)))));
}
} // namespace fn_00229620

// ===== 0x229650 SendKeyedMessage (was 00229650_SendKeyedMessage.cpp) =====
// 0x229650 SendKeyedMessage(first, second, key): builds the 3-byte string {'m', 0x229620(key & 0xFF), 0} on the
// stack. If the middle byte is not 0, sends first, then second when it is a non-empty string, through the hook at
// engine globals + 0xD4 (0x73109C) as hook(text, tag). Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00229650 {
PS2X_DECOMP(0x229650, SendKeyedMessage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t first = arg(ctx, 0), second = arg(ctx, 1);
    const uint32_t tag = stackFrame.at(0);
    g.st8(tag, 0x6D);
    const uint32_t c = call(rdram, ctx, runtime, 0x229620u, {arg(ctx, 2) & 0xFF});
    g.st8(tag + 2, 0);
    g.st8(tag + 1, static_cast<uint8_t>(c));
    setReg(ctx, 3, c << 24);
    if ((c & 0xFF) == 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xD4), {first, tag});
    if (second != 0 && g.ld8(second) != 0)
        call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xD4), {second, tag});
    ret(ctx, 1);
}
} // namespace fn_00229650

// ===== 0x2296D8 QuantizeImage2296D8 (was 002296d8_QuantizeImage2296D8.cpp) =====
// 0x2296D8 QuantizeImage(holder, depth): with a work image on the stack (0x22D1C0 prepares it; 0 = return 0)
// builds a palette of 1 << depth colours for the image *holder (0x22BEF0 with scale 1.0, then 0x22CB00 into the
// palette at sp+0), makes a new image of the same size at that depth (0x226DB0(width +4, height +8, depth) and
// 0x226EC8 for its pixels; NULL = return 0), fills its pixels (0x22CDD0), copies the 4 << depth byte palette in
// (0x1D7F70 memcpy), destroys the old image (0x226E58) and stores the new one in *holder. Returns 1.
#include "ps2x_decomp.h"
namespace fn_002296d8 {
PS2X_DECOMP(0x2296D8, QuantizeImage2296D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x4460); // the game's stack frame: callees see the same stack addresses
    const uint32_t holder = arg(ctx, 0);
    const uint64_t depth = reg64(ctx, 5);
    const uint32_t palette = stackFrame.at(0), work = stackFrame.at(0x400);
    if (call(rdram, ctx, runtime, 0x22D1C0u, {work}) == 0)
        return ret(ctx, 0);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x22BEF0u, {work, g.ld32(holder)});
    const uint32_t colours = static_cast<uint32_t>(uint64_t{1} << (depth & 63u)); // dsllv, then the low word
    call(rdram, ctx, runtime, 0x22CB00u, {palette, colours, work});
    const uint32_t old = g.ld32(holder);
    setReg64(ctx, 6, depth);
    const uint32_t image = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(old + 4u), g.ld32(old + 8u)});
    if (image == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x226EC8u, {image});
    call(rdram, ctx, runtime, 0x22CDD0u,
         {g.ld32(image + 0x14u), g.ld32(image + 0x10u), g.ld32(image + 0xCu), 0, work, g.ld32(holder)});
    const uint32_t bytes = static_cast<uint32_t>(uint64_t{4} << (depth & 63u));
    call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(image + 0x18u), palette, bytes});
    call(rdram, ctx, runtime, 0x226E58u, {g.ld32(holder)});
    g.st32(holder, image);
    call(rdram, ctx, runtime, 0x22D348u, {work});
    return ret(ctx, 1);
}
} // namespace fn_002296d8

// ===== 0x2297D0 ImagesMakeSharedPalette2297D0 (was 002297d0_ImagesMakeSharedPalette2297D0.cpp) =====
// 0x2297D0 ImagesMakeSharedPalette2297D0(palette, keep, images, count, depth): gives count images one palette of
// 1 << depth entries. When every image already has a palette (+0x18) equal to the first one's (compared word by
// word), that palette is copied out (4 << first image's depth +0xC bytes) and 1 returned. Otherwise a quantizer
// on the stack (0x22D1C0, 0 = return 0) takes every image (0x22BEF0, weight 1.0), makes the palette (0x22CB00),
// and each image is replaced in the array by a new depth-bit image (0x226DB0 / 0x226EC8, matched by 0x22CDD0)
// using it; the old ones are destroyed (0x226E58) except keep. A failed image create returns 0 there; else the
// quantizer is freed (0x22D348) and 1 returned. The scan's "no match" marks the index 0x40 and then moves on,
// so it ends at 0x41 (a count of exactly 0x41 would count as a match, as in the game).
#include "ps2x_decomp.h"
#include <bit>
#include <cstring>
namespace fn_002297d0 {
PS2X_DECOMP(0x2297D0, ImagesMakeSharedPalette2297D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40A0);
    std::memcpy(mem(rdram, frame.at(0x4080)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x4050)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x4040)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x4030)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x4020)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x4090)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x4070)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x4060)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x4010), reg64(ctx, 31));
    const uint32_t palette = arg(ctx, 0), keep = arg(ctx, 1), images = arg(ctx, 2);
    const int32_t count = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t depth = arg(ctx, 4);
    const uint32_t quantizer = frame.at(0);

    // the scan leaves a1-a3 / t0 / t1 as below; the quantizer calls see them (and fakes hash them in the tests)
    uint64_t a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9);
    if (g.ld32(g.ld32(images) + 0x18u) != 0)
    {
        const int32_t entries = static_cast<int32_t>(1u << (depth & 31u));
        t1 = static_cast<uint64_t>(static_cast<int64_t>(entries));
        int32_t i = 1;
        while (i < count)
        {
            const uint32_t first = g.ld32(g.ld32(images) + 0x18u);
            const uint32_t other = g.ld32(g.ld32(images + 4u * static_cast<uint32_t>(i)) + 0x18u);
            t0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(first)));
            a3 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(other)));
            if (first == 0 || other == 0)
            {
                i = 0x40;
                break;
            }
            int32_t j = 0;
            a2 = 0;
            for (; j < entries; ++j)
            {
                if (j > 0)
                    a1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(other + 4u * static_cast<uint32_t>(j))));
                if (g.ld32(first + 4u * static_cast<uint32_t>(j)) != g.ld32(other + 4u * static_cast<uint32_t>(j)))
                {
                    i = 0x40;
                    break;
                }
                a2 = static_cast<uint64_t>(j + 1);
            }
            ++i;
        }
        a2 = 4; // the delay slot of the final test sets up the copy's 4 << depth
        if (i == count)
        {
            const uint32_t image = g.ld32(images);
            const uint32_t bytes = static_cast<uint32_t>(4ull << (g.ld32(image + 0xCu) & 63u));
            call(rdram, ctx, runtime, 0x1D7F70u, {palette, g.ld32(image + 0x18u), bytes});
            return ret(ctx, 1);
        }
    }
    setReg64(ctx, 5, a1);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, t1);

    if (call(rdram, ctx, runtime, 0x22D1C0u, {quantizer}) == 0)
        return ret(ctx, 0);
    for (int32_t k = 0; k < count; ++k)
    {
        ctx->f[12] = std::bit_cast<float>(0x3F800000u);
        call(rdram, ctx, runtime, 0x22BEF0u, {quantizer, g.ld32(images + 4u * static_cast<uint32_t>(k))});
    }
    call(rdram, ctx, runtime, 0x22CB00u, {palette, 1u << (depth & 31u), quantizer});
    for (int32_t k = 0; k < count; ++k)
    {
        const uint32_t at = images + 4u * static_cast<uint32_t>(k);
        const uint32_t image = g.ld32(at);
        const uint32_t made = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(image + 4u), g.ld32(image + 8u), depth});
        if (made == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x226EC8u, {made});
        setReg(ctx, 8, quantizer);
        setReg(ctx, 9, image);
        call(rdram, ctx, runtime, 0x22CDD0u, {g.ld32(made + 0x14u), g.ld32(made + 0x10u), g.ld32(made + 0xCu), 0});
        g.st32(made + 0x18u, palette);
        g.st32(at, made);
        if (image != keep)
            call(rdram, ctx, runtime, 0x226E58u, {image});
    }
    call(rdram, ctx, runtime, 0x22D348u, {quantizer});
    return ret(ctx, 1);
}
} // namespace fn_002297d0

// ===== 0x2299D8 ImageReadMaskedSized2299D8 (was 002299d8_ImageReadMaskedSized2299D8.cpp) =====
// 0x2299D8 ImageReadMaskedSized2299D8(name, mask, format, width, height, a, b) (RenderWare: reads an image and
// its mask, then brings it to the size and depth a raster needs). RwEngine's string calls are at 0x730FC8: +0xD0
// strncpy, +0xF4 strlen, +0xD4 strcat.
//   - name and (when there is one, not empty) mask are copied to 0x100-byte buffers. A string of 0x100 or more
//     sets error 0x8000001E (0x24A120 / 0x24A068, with the string, 0x100, 0xFF and its last byte) and is cut at
//     0xFF. Each gets the default extension, 0x2278C8, appended when there is one.
//   - 0x227AA0(name, mask) reads the image; none returns 0.
//   - With *width or *height 0, 0x228200(image, format, width, height, a, b) picks the size; a failure frees the
//     image, sets error 0x80000009 and returns 0.
//   - An image already *width x *height is returned as it is. Otherwise a non-32-bit image is first copied into
//     a new 32-bit one (0x226DB0 / 0x226EC8 / 0x227DF8), then resampled into a new *width x *height 32-bit image
//     (0x228F60); the old ones are freed (0x226E58). A 4- or 8-bit original is quantised back to that depth
//     (0x2296D8(&image, depth)). Any failed create or pixel alloc frees what is held and returns 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002299d8 {
PS2X_DECOMP(0x2299D8, ImageReadMaskedSized2299D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x2B0);
    static const uint32_t kSave[8] = {0x2A0, 0x290, 0x280, 0x270, 0x260, 0x250, 0x240, 0x230}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x220), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x220)));
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // a call with its arguments as whole 64-bit registers (the game copies them with daddu)
    auto invoke = [&](uint32_t fn, std::initializer_list<uint64_t> args)
    {
        int r = 4;
        for (uint64_t a : args)
            setReg64(ctx, r++, a);
        return call(rdram, ctx, runtime, fn);
    };
    const uint32_t engine = 0x730FC8u;
    const uint64_t name = reg64(ctx, 4), mask = reg64(ctx, 5), format = reg64(ctx, 6);
    const uint64_t widthAt = reg64(ctx, 7), heightAt = reg64(ctx, 8), extraA = reg64(ctx, 9), extraB = reg64(ctx, 10);
    const uint32_t width = static_cast<uint32_t>(widthAt), height = static_cast<uint32_t>(heightAt);
    // the s registers hold what the game keeps in them, since callees save them where later stack reads see them
    setReg64(ctx, 16, name);
    setReg64(ctx, 17, mask);
    setReg64(ctx, 19, widthAt);
    setReg64(ctx, 20, heightAt);
    setReg64(ctx, 21, extraA);
    setReg64(ctx, 22, extraB);
    setReg64(ctx, 23, format);
    setReg64(ctx, 18, sext(engine));
    const uint32_t nameBuf = frame.at(0), maskBuf = frame.at(0x100), error = frame.at(0x200), imageAt = frame.at(0x210);
    auto setError = [&](uint32_t code)
    {
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    auto copyName = [&](uint32_t buf, uint64_t from) // strncpy, a too-long name is an error, then the extension
    {
        invoke(g.ld32(engine + 0xD0u), {sext(buf), from, 0x100});
        invoke(g.ld32(engine + 0xF4u), {from});
        if (reg64(ctx, 2) >= 0x100u) // sltiu: all 64 bits
        {
            g.st32(error, 1);
            setReg64(ctx, 8, sext(static_cast<uint32_t>(static_cast<int8_t>(g.ld8(static_cast<uint32_t>(from) + 0xFFu)))));
            g.st32(error + 4u, invoke(0x24A120u, {sext(0x8000001Eu), from, 0x100, 0xFF}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            g.st8(buf + 0xFFu, 0);
        }
        return invoke(0x2278C8u, {from});
    };
    auto destroy = [&](uint32_t image) { call(rdram, ctx, runtime, 0x226E58u, {image}); };

    if (const uint32_t ext = copyName(nameBuf, name); ext != 0)
        call(rdram, ctx, runtime, g.ld32(engine + 0xD4u), {nameBuf, ext});
    g.st8(maskBuf, 0);
    setReg64(ctx, 16, sext(maskBuf));
    if (mask != 0 && g.ld8(static_cast<uint32_t>(mask)) != 0)
        if (const uint32_t ext = copyName(maskBuf, mask); ext != 0)
            call(rdram, ctx, runtime, g.ld32(engine + 0xD4u), {maskBuf, ext});

    uint32_t image = call(rdram, ctx, runtime, 0x227AA0u, {nameBuf, maskBuf});
    g.st32(imageAt, image);
    if (image == 0)
        return finish(0);
    if (g.ld32(width) != 0)
        setReg64(ctx, 16, sext(image));
    if (g.ld32(width) == 0 || g.ld32(height) == 0)
    {
        setReg64(ctx, 8, extraA);
        setReg64(ctx, 9, extraB);
        const uint32_t sized = invoke(0x228200u, {sext(image), format, widthAt, heightAt});
        setReg64(ctx, 16, sext(g.ld32(imageAt)));
        if (sized == 0)
        {
            destroy(g.ld32(imageAt));
            setError(0x80000009u);
            return finish(0);
        }
    }
    image = g.ld32(imageAt);
    setReg64(ctx, 16, sext(image));
    if (g.ld32(image + 4u) == g.ld32(width) && g.ld32(image + 8u) == g.ld32(height))
        return finish(g.ld32(imageAt));

    const uint32_t depth = g.ld32(image + 0xCu);
    setReg64(ctx, 17, sext(depth));
    if (depth != 0x20u) // to 32 bits first, at the same size
    {
        const uint32_t wide = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(image + 4u), g.ld32(image + 8u), 0x20});
        g.st32(imageAt, wide);
        if (wide == 0)
        {
            destroy(image);
            return finish(0);
        }
        if (call(rdram, ctx, runtime, 0x226EC8u, {wide}) == 0)
        {
            destroy(g.ld32(imageAt));
            destroy(image);
            return finish(0);
        }
        call(rdram, ctx, runtime, 0x227DF8u, {wide, image});
        destroy(image);
    }
    const uint32_t sized = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(width), g.ld32(height), 0x20});
    setReg64(ctx, 16, sext(sized));
    if (sized == 0)
    {
        destroy(g.ld32(imageAt));
        return finish(0);
    }
    const uint32_t allocated = call(rdram, ctx, runtime, 0x226EC8u, {sized});
    setReg(ctx, 5, g.ld32(imageAt)); // a1 (a delay-slot load), seen by the destroy below
    if (allocated == 0)
    {
        destroy(sized);
        destroy(g.ld32(imageAt));
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x228F60u, {sized, g.ld32(imageAt)});
    destroy(g.ld32(imageAt));
    g.st32(imageAt, sized);
    if (depth == 4u || depth == 8u)
        call(rdram, ctx, runtime, 0x2296D8u, {imageAt, depth});
    finish(g.ld32(imageAt));
}
} // namespace fn_002299d8

// ===== 0x229CF8 TextureRead229CF8 (was 00229cf8_TextureRead229CF8.cpp) =====
// 0x229CF8 TextureRead229CF8(name, mask) (RenderWare's RwTextureRead: makes a texture from image files). The
// names go to 0x100-byte buffers as in 0x2299D8 (strncpy / strlen at 0x730FC8 + 0xD0 / 0xF4; one of 0x100 or more
// sets error 0x8000001E and is cut at 0xFF), the mask only when there is one and it is not empty. 0x22B090(name,
// mask, 0, 4) is called and what it returns is not used. Then:
//   - 0x2299D8(name, mask, 4, &w, &h, &depth, &flags) reads the image (w, h zero first); none returns 0.
//   - 0x2286C0(w, h, depth, flags) makes the raster; none frees the image and returns 0.
//   - A palettised raster (+0x23 << 8 & 0x6000) gets the image quantised with a palette in a 0x400-byte stack
//     buffer: 0x2297D0(buffer, 0, &image, 1, 4 for PAL4 (0x4000) / 8 for PAL8), the image's +0x18 pointed at it.
//   - 0x227E98(image), then 0x228198(raster, image) fills the raster; a failure destroys both (0x228388 /
//     0x226E58) and returns 0. The image is freed either way.
//   - 0x22AD40(raster) makes the texture (none: the raster goes, returns 0), 0x22AE08 sets its name and 0x22AEA8
//     its mask name (the mask, or "" at 0x6B3448 without one). Returns the texture.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00229cf8 {
PS2X_DECOMP(0x229CF8, TextureRead229CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x690);
    static const uint32_t kSave[5] = {0x680, 0x670, 0x660, 0x650, 0x640}; // s0-s4
    for (int i = 0; i < 5; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x630), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 5; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x630)));
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    auto invoke = [&](uint32_t fn, std::initializer_list<uint64_t> args) // arguments as whole 64-bit registers
    {
        int r = 4;
        for (uint64_t a : args)
            setReg64(ctx, r++, a);
        return call(rdram, ctx, runtime, fn);
    };
    const uint32_t engine = 0x730FC8u;
    const uint64_t name = reg64(ctx, 4), mask = reg64(ctx, 5);
    const uint32_t palette = frame.at(0), nameBuf = frame.at(0x400), maskBuf = frame.at(0x500), error = frame.at(0x600);
    const uint32_t sizes = frame.at(0x610), imageAt = frame.at(0x620);
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    setReg64(ctx, 18, mask);
    setReg64(ctx, 19, name);
    setReg64(ctx, 17, sext(engine));
    setReg64(ctx, 20, sext(nameBuf));
    auto copyName = [&](uint32_t buf, uint64_t from)
    {
        invoke(g.ld32(engine + 0xD0u), {sext(buf), from, 0x100});
        invoke(g.ld32(engine + 0xF4u), {from});
        if (reg64(ctx, 2) >= 0x100u) // sltiu: all 64 bits
        {
            g.st32(error, 1);
            setReg64(ctx, 8, sext(static_cast<uint32_t>(static_cast<int8_t>(g.ld8(static_cast<uint32_t>(from) + 0xFFu)))));
            g.st32(error + 4u, invoke(0x24A120u, {sext(0x8000001Eu), from, 0x100, 0xFF}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            g.st8(buf + 0xFFu, 0);
        }
    };

    copyName(nameBuf, name);
    g.st8(maskBuf, 0);
    setReg64(ctx, 16, sext(maskBuf));
    if (mask != 0 && g.ld8(static_cast<uint32_t>(mask)) != 0)
        copyName(maskBuf, mask);
    call(rdram, ctx, runtime, 0x22B090u, {nameBuf, maskBuf, 0, 4});

    g.st32(sizes, 0);
    g.st32(sizes + 4u, 0);
    setReg(ctx, 8, sizes + 4u);
    setReg(ctx, 9, sizes + 8u);
    setReg(ctx, 10, sizes + 12u);
    const uint32_t image = call(rdram, ctx, runtime, 0x2299D8u, {nameBuf, maskBuf, 4, sizes});
    g.st32(imageAt, image);
    if (image == 0)
        return finish(0);
    const uint32_t raster =
        call(rdram, ctx, runtime, 0x2286C0u, {g.ld32(sizes), g.ld32(sizes + 4u), g.ld32(sizes + 8u), g.ld32(sizes + 12u)});
    setReg64(ctx, 17, sext(raster));
    if (raster == 0)
    {
        call(rdram, ctx, runtime, 0x226E58u, {g.ld32(imageAt)});
        return finish(0);
    }
    const uint32_t format = static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8;
    if ((format & 0x6000u) != 0) // PAL4 / PAL8: quantise with the palette on the stack
    {
        setReg(ctx, 8, (format & 0x4000u) ? 4u : 8u);
        call(rdram, ctx, runtime, 0x2297D0u, {palette, 0, imageAt, 1});
        g.st32(g.ld32(imageAt) + 0x18u, palette);
    }
    call(rdram, ctx, runtime, 0x227E98u, {g.ld32(imageAt)});
    if (call(rdram, ctx, runtime, 0x228198u, {raster, g.ld32(imageAt)}) == 0)
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        call(rdram, ctx, runtime, 0x226E58u, {g.ld32(imageAt)});
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x226E58u, {g.ld32(imageAt)});
    const uint32_t texture = call(rdram, ctx, runtime, 0x22AD40u, {raster});
    setReg64(ctx, 16, sext(texture));
    setReg64(ctx, 5, name); // a1 (a delay-slot copy), seen by the raster destroy too
    if (texture == 0)
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        return finish(0);
    }
    invoke(0x22AE08u, {sext(texture), name});
    if (mask != 0)
        invoke(0x22AEA8u, {sext(texture), mask});
    else
        call(rdram, ctx, runtime, 0x22AEA8u, {texture, 0x6B3448u});
    finish(texture);
}
} // namespace fn_00229cf8

// ===== 0x229F70 TextureReadMipmaps229F70 (was 00229f70_TextureReadMipmaps229F70.cpp) =====
// 0x229F70 TextureReadMipmaps229F70(name, mask) (RenderWare's texture read when the texture module's mipmapping is
// on, *(0x6B3EA0) + 0x730FC8 + 0x1C). Like 0x229CF8 (names into 0x100-byte buffers, error 0x8000001E for one of
// 0x100 or more, the mask only when there is one and it is not empty), with the raster format 4, 0x8004 (mipmap)
// or 0x9004 (also automipmap, +0x20 set):
//   - 0x22B090(name, mask, 0, format); 0x2299D8 reads level 0 into images[0] (none: returns 0) and 0x2286C0 makes
//     the raster (none: the image goes, returns 0).
//   - No mipmap flag (0x8000) in the raster flags: gamma (0x227E98), 0x228198(raster, image), as 0x229CF8 does.
//     Automipmap (0x1000) skips the gamma. A failure destroys the raster and image and returns 0.
//   - Otherwise every further level i of 0x228568(raster) is read too: the names again, 0x22B090(name, mask, i,
//     format), the level's size and format taken from the raster (locked with 0x2287C8(raster, i, 5) and
//     0x2282C0) into 0x2299D8. A missing level frees the levels read so far and the raster; returns 0. Then a
//     palettised raster has all levels quantised together with a palette on the stack (0x2297D0(palette, 0,
//     images, levels, 4 / 8)) and only images[0] gamma corrected; otherwise each is gamma corrected. Each level is
//     locked and filled (0x228198) and unlocked; a lock failing just drops that image, a fill failing frees the
//     rest (that level stays locked) and the raster, returning 0.
//   - Last the texture: 0x22AD40(raster) (none: the raster goes), 0x22AE08 name, 0x22AEA8 mask name (or "" at
//     0x6B3448). Returns the texture.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00229f70 {
PS2X_DECOMP(0x229F70, TextureReadMipmaps229F70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x710);
    static const uint32_t kSave[9] = {0x700, 0x6F0, 0x6E0, 0x6D0, 0x6C0, 0x6B0, 0x6A0, 0x690, 0x680}; // s0-s7, fp
    auto saved = [](int i) { return i < 8 ? 16 + i : 30; };
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[saved(i)], 16);
    st<uint64_t>(rdram, frame.at(0x670), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[saved(i)], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x670)));
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    auto invoke = [&](uint32_t fn, std::initializer_list<uint64_t> args) // arguments as whole 64-bit registers
    {
        int r = 4;
        for (uint64_t a : args)
            setReg64(ctx, r++, a);
        return call(rdram, ctx, runtime, fn);
    };
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    const uint32_t engine = 0x730FC8u;
    const uint64_t name = reg64(ctx, 4), mask = reg64(ctx, 5);
    const uint32_t images = frame.at(0), palette = frame.at(0x40), nameBuf = frame.at(0x440), maskBuf = frame.at(0x540);
    const uint32_t error = frame.at(0x640), sizes = frame.at(0x650), formatAt = frame.at(0x660);
    setReg64(ctx, 19, mask);
    setReg64(ctx, 20, name);
    s(0, engine);
    auto copyName = [&](uint32_t buf, uint64_t from)
    {
        invoke(g.ld32(engine + 0xD0u), {sext(buf), from, 0x100});
        invoke(g.ld32(engine + 0xF4u), {from});
        if (reg64(ctx, 2) >= 0x100u) // sltiu: all 64 bits
        {
            g.st32(error, 1);
            setReg64(ctx, 8, sext(static_cast<uint32_t>(static_cast<int8_t>(g.ld8(static_cast<uint32_t>(from) + 0xFFu)))));
            g.st32(error + 4u, invoke(0x24A120u, {sext(0x8000001Eu), from, 0x100, 0xFF}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            g.st8(buf + 0xFFu, 0);
        }
    };
    auto copyNames = [&]()
    {
        copyName(nameBuf, name);
        g.st8(maskBuf, 0);
        if (mask != 0 && g.ld8(static_cast<uint32_t>(mask)) != 0)
            copyName(maskBuf, mask);
    };
    auto destroy = [&](uint32_t image) { call(rdram, ctx, runtime, 0x226E58u, {image}); };
    auto readImage = [&](uint32_t at)
    {
        setReg(ctx, 8, sizes + 4u);
        setReg(ctx, 9, sizes + 8u);
        setReg(ctx, 10, sizes + 12u);
        const uint32_t image = call(rdram, ctx, runtime, 0x2299D8u, {nameBuf, maskBuf, g.ld32(formatAt), sizes});
        g.st32(at, image);
        return image;
    };

    s(1, 0x730000u);
    copyName(nameBuf, name);
    g.st8(maskBuf, 0);
    s(6, maskBuf);
    if (mask != 0 && g.ld8(static_cast<uint32_t>(mask)) != 0)
        copyName(maskBuf, mask);

    const uint32_t module = g.ld32(0x6B3EA0u) + engine;
    g.st32(formatAt, 4);
    if (g.ld32(module + 0x1Cu) != 0)
        g.st32(formatAt, g.ld32(module + 0x20u) != 0 ? 0x9004u : 0x8004u);
    call(rdram, ctx, runtime, 0x22B090u, {nameBuf, maskBuf, 0, g.ld32(formatAt)});
    g.st32(sizes, 0);
    g.st32(sizes + 4u, 0);
    if (readImage(images) == 0)
        return finish(0);
    const uint32_t raster =
        call(rdram, ctx, runtime, 0x2286C0u, {g.ld32(sizes), g.ld32(sizes + 4u), g.ld32(sizes + 8u), g.ld32(sizes + 12u)});
    s(2, raster);
    auto dropRaster = [&]()
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        return finish(0);
    };
    if (raster == 0)
    {
        destroy(g.ld32(images));
        return finish(0);
    }
    const uint32_t flags = g.ld32(sizes + 12u);
    bool fill = (flags & 0x8000u) == 0, gamma = true; // one level, filled below
    if (!fill && (flags & 0x1000u) != 0)
    {
        fill = true;
        gamma = false;
    }
    if (fill)
    {
        if (gamma)
            call(rdram, ctx, runtime, 0x227E98u, {g.ld32(images)});
        if (call(rdram, ctx, runtime, 0x228198u, {raster, g.ld32(images)}) == 0)
        {
            call(rdram, ctx, runtime, 0x228388u, {raster});
            destroy(g.ld32(images));
            return finish(0);
        }
        destroy(g.ld32(images));
    }
    else
    {
        setReg64(ctx, 5, sext(g.ld32(images)));
        s(1, 1);
        const int32_t levels = static_cast<int32_t>(call(rdram, ctx, runtime, 0x228568u, {raster}));
        const uint64_t levels64 = reg64(ctx, 2);
        setReg64(ctx, 21, levels64);
        if (levels > 1)
            s(7, engine);
        for (int32_t i = 1; i < levels; ++i)
        {
            setReg64(ctx, 30, sext(images + 4u * static_cast<uint32_t>(i)));
            copyNames();
            s(0, static_cast<uint32_t>(i) & 0xFFu);
            call(rdram, ctx, runtime, 0x22B090u, {nameBuf, maskBuf, static_cast<uint32_t>(i) & 0xFFu, g.ld32(formatAt)});
            call(rdram, ctx, runtime, 0x2287C8u, {raster, static_cast<uint32_t>(i) & 0xFFu, 5});
            g.st32(sizes, g.ld32(raster + 0xCu));
            g.st32(sizes + 4u, g.ld32(raster + 0x10u));
            g.st32(sizes + 8u, g.ld32(raster + 0x14u));
            g.st32(sizes + 12u, (static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8) | g.ld8(raster + 0x20u));
            call(rdram, ctx, runtime, 0x2282C0u, {raster});
            if (readImage(images + 4u * static_cast<uint32_t>(i)) == 0)
            {
                for (int32_t k = i - 1; k >= 0; --k) // the levels read so far
                {
                    s(1, static_cast<uint32_t>(k - 1));
                    s(0, images + 4u * static_cast<uint32_t>(k) - 4u);
                    destroy(g.ld32(images + 4u * static_cast<uint32_t>(k)));
                }
                return dropRaster();
            }
            s(1, static_cast<uint32_t>(i + 1));
        }

        const uint32_t format = static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8;
        if ((format & 0x6000u) != 0) // palettised: all levels share a palette; only level 0 gets the gamma
        {
            setReg64(ctx, 7, levels64);
            setReg(ctx, 8, (format & 0x4000u) ? 4u : 8u);
            call(rdram, ctx, runtime, 0x2297D0u, {palette, 0, images});
            call(rdram, ctx, runtime, 0x227E98u, {g.ld32(images)});
        }
        else
            for (int32_t k = 0; k < levels; ++k)
            {
                s(1, static_cast<uint32_t>(levels - k - 1));
                s(0, images + 4u * static_cast<uint32_t>(k) + 4u);
                call(rdram, ctx, runtime, 0x227E98u, {g.ld32(images + 4u * static_cast<uint32_t>(k))});
            }
        s(1, 0);
        s(0, images);
        for (int32_t i = 0; i < levels; ++i)
        {
            const uint32_t at = images + 4u * static_cast<uint32_t>(i);
            if (call(rdram, ctx, runtime, 0x2287C8u, {raster, static_cast<uint32_t>(i) & 0xFFu, 5}) != 0)
            {
                if (call(rdram, ctx, runtime, 0x228198u, {raster, g.ld32(at)}) == 0)
                {
                    for (int32_t k = i; k < levels; ++k) // the rest go; this level stays locked
                    {
                        s(1, static_cast<uint32_t>(levels - k - 1));
                        s(0, images + 4u * static_cast<uint32_t>(k) + 4u);
                        destroy(g.ld32(images + 4u * static_cast<uint32_t>(k)));
                    }
                    return dropRaster();
                }
                call(rdram, ctx, runtime, 0x2282C0u, {raster});
            }
            s(1, static_cast<uint32_t>(i + 1));
            s(0, at + 4u);
            destroy(g.ld32(at));
        }
    }

    const uint32_t texture = call(rdram, ctx, runtime, 0x22AD40u, {raster});
    s(0, texture);
    setReg64(ctx, 5, name); // a1 (a delay-slot copy), seen by the raster destroy too
    if (texture == 0)
        return dropRaster();
    invoke(0x22AE08u, {sext(texture), name});
    if (mask != 0)
        invoke(0x22AEA8u, {sext(texture), mask});
    else
        call(rdram, ctx, runtime, 0x22AEA8u, {texture, 0x6B3448u});
    finish(texture);
}
} // namespace fn_00229f70

// ===== 0x22A4F8 Dispatch229F70Or229CF8 (was 0022a4f8_Dispatch229F70Or229CF8.cpp) =====
// 0x22A4F8 Dispatch229F70Or229CF8(...): 0x229F70 when the engine block the offset at 0x6B3EA0 picks (0x730FC8 +
// offset) has its +0x1C set, else 0x229CF8; the arguments go through as given and the result comes back.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022a4f8 {
PS2X_DECOMP(0x22A4F8, Dispatch229F70Or229CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    const uint32_t mode = g.ld32(block + 0x1Cu);
    setReg(ctx, 2, block);
    setReg(ctx, 3, mode);
    call(rdram, ctx, runtime, mode != 0 ? 0x229F70u : 0x229CF8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022a4f8

// ===== 0x22A4F8 TextureReadAny22A4F8 (was 0022a4f8_TextureReadAny22A4F8.cpp) =====
// Placeholder with no code (decomp cleanup thread, 2026-11-19): this address was written twice, by batch 0757 here and
// earlier in 0022a4f8_Dispatch229F70Or229CF8.cpp, which stays. Both registered the same address. The removed copy is in
// decomp/removed/0022a4f8_TextureReadAny22A4F8.cpp. The file stays only because BATCHES.txt is append only and a 0757 line names it.
namespace fn_0022a4f8 {
} // namespace fn_0022a4f8

// ===== 0x22A548 RasterSetFromImageMipmaps22A548 (was 0022a548_RasterSetFromImageMipmaps22A548.cpp) =====
// 0x22A548 RasterSetFromImageMipmaps22A548(raster, image) (fills every mip level of a raster from one image; with
// no image, level 0 of the raster itself is the source). The source is made 32-bit at the raster's size first
// (0x226DB0 / 0x226EC8 and 0x228130(new, raster) for no image, 0x227DF8(new, image) for a non-32-bit one; a 32-bit
// image is used as it is); a failure returns 0 (a created image whose pixels failed is not freed).
// The raster's automipmap bit (+0x23 & 0x10) is cleared while this runs and put back at the end. For each further
// level i of 0x228568(raster): the level is locked (0x2287C8(raster, i, 2)) and images[i] = 0x229160(images[i - 1],
// level width, height) shrinks the one before, then it is unlocked (0x2282C0). A lock or shrink failing frees the
// images made so far (never the caller's) and returns 0.
// Then a palettised raster has all levels quantised together, with the caller's image passed too (0x2297D0(palette,
// image, images, levels, 4 for PAL4 / 8 for PAL8)) and only images[0] gamma corrected; when that quantise fails
// images[0] is freed and it returns 0 (with levels <= 0 it goes on). Otherwise each level is gamma corrected
// (0x227E98). Last each level is locked (0x2287C8(raster, i, 5)), filled (0x228198, result not used) and unlocked,
// and its image freed unless it is the caller's (a level that does not lock is only freed). Returns raster.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022a548 {
PS2X_DECOMP(0x22A548, RasterSetFromImageMipmaps22A548, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x4B0);
    static const uint32_t kSave[6] = {0x4A0, 0x490, 0x480, 0x470, 0x460, 0x450}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x440), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 6; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x440)));
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    const uint32_t raster = reg(ctx, 4);
    const uint64_t image64 = reg64(ctx, 5);
    const uint32_t image = static_cast<uint32_t>(image64);
    const uint32_t images = frame.at(0), palette = frame.at(0x40);
    auto at = [&](int32_t i) { return images + 4u * static_cast<uint32_t>(i); };
    auto isCallers = [&](uint32_t p) { return sext(p) == image64; }; // beq on all 64 bits
    auto destroy = [&](uint32_t p) { call(rdram, ctx, runtime, 0x226E58u, {p}); };
    setReg64(ctx, 18, sext(raster));
    setReg64(ctx, 20, image64);

    const uint32_t w = g.ld32(raster + 0xCu), h = g.ld32(raster + 0x10u);
    if (image64 == 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x226DB0u, {w, h, 0x20});
        g.st32(images, made);
        if (made == 0 || call(rdram, ctx, runtime, 0x226EC8u, {made}) == 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x228130u, {g.ld32(images), raster});
    }
    else if (g.ld32(image + 0xCu) == 0x20u)
        g.st32(images, image);
    else
    {
        setReg(ctx, 4, w);
        setReg(ctx, 5, h);
        const uint32_t made = call(rdram, ctx, runtime, 0x226DB0u, {w, h, 0x20});
        g.st32(images, made);
        if (made == 0 || call(rdram, ctx, runtime, 0x226EC8u, {made}) == 0)
            return finish(0);
        setReg64(ctx, 5, image64);
        call(rdram, ctx, runtime, 0x227DF8u, {g.ld32(images)});
    }
    if (g.ld32(images) == 0)
        return finish(0);

    s(1, 1);
    const uint8_t automip = g.ld8(raster + 0x23u) & 0x10u;
    s(5, automip);
    g.st8(raster + 0x23u, static_cast<uint8_t>(g.ld8(raster + 0x23u) & ~automip));
    auto restoreFlag = [&]() { g.st8(raster + 0x23u, static_cast<uint8_t>(g.ld8(raster + 0x23u) | automip)); };
    const int32_t levels = static_cast<int32_t>(call(rdram, ctx, runtime, 0x228568u, {raster}));
    const uint64_t levels64 = reg64(ctx, 2);
    setReg64(ctx, 19, levels64);

    for (int32_t i = 1; i < levels; ++i) // each level shrinks the one before
    {
        s(0, at(i));
        g.st32(at(i), 0);
        if (call(rdram, ctx, runtime, 0x2287C8u, {raster, static_cast<uint32_t>(i) & 0xFFu, 2}) != 0)
        {
            g.st32(at(i), call(rdram, ctx, runtime, 0x229160u,
                               {g.ld32(at(i - 1)), g.ld32(raster + 0xCu), g.ld32(raster + 0x10u)}));
            call(rdram, ctx, runtime, 0x2282C0u, {raster});
        }
        if (g.ld32(at(i)) == 0)
        {
            for (int32_t k = i - 1; k >= 0; --k)
            {
                s(1, static_cast<uint32_t>(k - 1));
                s(0, at(k));
                if (!isCallers(g.ld32(at(k))))
                    destroy(g.ld32(at(k)));
            }
            restoreFlag();
            return finish(0);
        }
        s(1, static_cast<uint32_t>(i + 1));
    }

    const uint32_t format = static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8;
    if ((format & 0x6000u) != 0) // palettised: one palette for all levels; only level 0 gets the gamma
    {
        setReg64(ctx, 5, image64);
        setReg64(ctx, 7, levels64);
        setReg(ctx, 8, (format & 0x4000u) ? 4u : 8u);
        setReg(ctx, 4, palette);
        setReg(ctx, 6, images);
        if (call(rdram, ctx, runtime, 0x2297D0u) == 0 && levels > 0)
        {
            if (!isCallers(g.ld32(images)))
                destroy(g.ld32(images));
            restoreFlag();
            return finish(0);
        }
        call(rdram, ctx, runtime, 0x227E98u, {g.ld32(images)});
    }
    else
        for (int32_t k = 0; k < levels; ++k)
        {
            s(1, static_cast<uint32_t>(levels - k - 1));
            s(0, at(k + 1));
            call(rdram, ctx, runtime, 0x227E98u, {g.ld32(at(k))});
        }

    s(1, 0);
    s(0, images);
    for (int32_t i = 0; i < levels; ++i)
    {
        if (call(rdram, ctx, runtime, 0x2287C8u, {raster, static_cast<uint32_t>(i) & 0xFFu, 5}) != 0)
        {
            call(rdram, ctx, runtime, 0x228198u, {raster, g.ld32(at(i))});
            call(rdram, ctx, runtime, 0x2282C0u, {raster});
        }
        s(1, static_cast<uint32_t>(i + 1));
        if (!isCallers(g.ld32(at(i))))
            destroy(g.ld32(at(i)));
        s(0, at(i + 1));
    }
    restoreFlag();
    finish(raster);
}
} // namespace fn_0022a548

// ===== 0x22A820 TextureDestroyInternal (was 0022a820_TextureDestroyInternal.cpp) =====
// 0x22A820 TextureDestroyInternal(texture) (RenderWare): destroys a texture outright. Holds an extra reference
// (refCount +0x54) while it tears down its plugin data (0x24E5F8 on the texture registry 0x5C0448), takes it out
// of its dictionary (+4; link next +8, prev +0xC) and destroys its raster (+0, 0x228388 RwRasterDestroy) and clears
// it, then drops that reference and gives the texture back to the texture free list (module at RwEngineInstance +
// the offset in 0x6B3EA0, free list +8) through memoryFuncs freeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022a820 {
PS2X_DECOMP(0x22A820, TextureDestroyInternal, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kTextureRegistry = 0x5C0448u;
    const uint64_t texture = reg64(ctx, 4);
    const uint32_t t = static_cast<uint32_t>(texture);
    g.st32(t + 0x54u, g.ld32(t + 0x54u) + 1u);
    setReg64(ctx, 5, texture);
    call(rdram, ctx, runtime, 0x24E5F8u, {kTextureRegistry});
    if (g.ld32(t + 4u) != 0)
    {
        g.st32(g.ld32(t + 0xCu), g.ld32(t + 8u));
        g.st32(g.ld32(t + 8u) + 4u, g.ld32(t + 0xCu));
    }
    const uint32_t raster = g.ld32(t);
    if (raster != 0)
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        g.st32(t, 0);
    }
    g.st32(t + 0x54u, g.ld32(t + 0x54u) - 1u);
    const uint32_t freeList = g.ld32(g.ld32(kModuleOffset) + rw_engine::kGlobals + 8u);
    setReg64(ctx, 5, texture);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList});
    return ret(ctx, 1);
}
} // namespace fn_0022a820

// ===== 0x22A8D0 StringsEqualNoCase (was 0022a8d0_StringsEqualNoCase.cpp) =====
// 0x22A8D0 StringsEqualNoCase(a, b): compares two strings ignoring case (ASCII a-z folded to upper case, chars as
// signed bytes). Returns 1 when they are equal, else 0.
#include "ps2x_decomp.h"
namespace fn_0022a8d0 {
PS2X_DECOMP(0x22A8D0, StringsEqualNoCase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    auto upper = [](int32_t c) { return static_cast<uint32_t>(c - 0x61) < 0x1A ? static_cast<int32_t>(static_cast<int8_t>(c - 0x20)) : c; };
    for (;;)
    {
        const int32_t ca = static_cast<int8_t>(g.ld8(a));
        if (ca == 0)
            break;
        const int32_t cb = static_cast<int8_t>(g.ld8(b));
        if (cb == 0)
            break;
        ++a;
        if (upper(ca) != upper(cb))
            return ret(ctx, 0);
        ++b;
    }
    ret(ctx, static_cast<int8_t>(g.ld8(a)) == static_cast<int8_t>(g.ld8(b)) ? 1 : 0);
}
} // namespace fn_0022a8d0

// ===== 0x22A958 FindInRegistry22A958 (was 0022a958_FindInRegistry22A958.cpp) =====
// 0x22A958 FindInRegistry22A958(key): searches the registry in the engine-globals block at the offset in 0x6B3EA0.
// If its +0x10 shortcut is set, returns 0x22AFD8(shortcut, key). Otherwise walks the circular list headed at the
// block (links 0x10 bytes into each entry) and returns the first non-zero 0x22AFD8(entry, key), else 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022a958 {
PS2X_DECOMP(0x22A958, FindInRegistry22A958, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t key = arg(ctx, 0);
    const uint32_t head = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    const uint32_t shortcut = g.ld32(head + 0x10);
    if (shortcut != 0)
    {
        call(rdram, ctx, runtime, 0x22AFD8u, {shortcut, key});
        ctx->pc = reg(ctx, 31);
        return;
    }
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        call(rdram, ctx, runtime, 0x22AFD8u, {link - 0x10, key});
        if (reg64(ctx, 2) != 0)
        {
            ctx->pc = reg(ctx, 31);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_0022a958

// ===== 0x22A9E8 SetModuleWord18_22A9E8 (was 0022a9e8_SetModuleWord18_22A9E8.cpp) =====
// 0x22A9E8 SetModuleWord18_22A9E8(value): stores value at +0x18 of the module block at engine globals
// (0x730FC8) + *0x6B3EA0. Returns 1.
#include "ps2x_decomp.h"
namespace fn_0022a9e8 {
PS2X_DECOMP(0x22A9E8, SetModuleWord18_22A9E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(g.ld32(0x6B3EA0u) + 0x730FC8u + 0x18u, reg(ctx, 4));
    return ret(ctx, 1);
}
} // namespace fn_0022a9e8

// ===== 0x22AA10 SetModuleWord14_22AA10 (was 0022aa10_SetModuleWord14_22AA10.cpp) =====
// 0x22AA10 SetModuleWord14_22AA10(value): stores value at +0x14 of the module block at engine globals
// (0x730FC8) + *0x6B3EA0. Returns 1.
#include "ps2x_decomp.h"
namespace fn_0022aa10 {
PS2X_DECOMP(0x22AA10, SetModuleWord14_22AA10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(g.ld32(0x6B3EA0u) + 0x730FC8u + 0x14u, reg(ctx, 4));
    return ret(ctx, 1);
}
} // namespace fn_0022aa10

// ===== 0x22AA38 SetSlotField1C (was 0022aa38_SetSlotField1C.cpp) =====
// 0x22AA38 SetSlotField1C(value): +0x1C of the slot at 0x730FC8 + the offset at 0x6B3EA0 = value; returns 1.
#include "ps2x_decomp.h"
namespace fn_0022aa38 {
PS2X_DECOMP(0x22AA38, SetSlotField1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x730FC8u + g.ld32(0x6B3EA0u) + 0x1C, arg(ctx, 0));
    ret(ctx, 1);
}
} // namespace fn_0022aa38

// ===== 0x22AA58 GetSlotField1C (was 0022aa58_GetSlotField1C.cpp) =====
// 0x22AA58 GetSlotField1C(): the word +0x1C of the slot (block 0x730FC8) at the offset held at 0x6B3EA0 (see
// SetSlotField1C).
#include "ps2x_decomp.h"
namespace fn_0022aa58 {
PS2X_DECOMP(0x22AA58, GetSlotField1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x730FE4u + g.ld32(0x6B3EA0u)));
}
} // namespace fn_0022aa58

// ===== 0x22AA78 SetSlotField20 (was 0022aa78_SetSlotField20.cpp) =====
// 0x22AA78 SetSlotField20(value): +0x20 of the slot at 0x730FC8 + the offset at 0x6B3EA0 = value; returns 1.
#include "ps2x_decomp.h"
namespace fn_0022aa78 {
PS2X_DECOMP(0x22AA78, SetSlotField20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x730FC8u + g.ld32(0x6B3EA0u) + 0x20, arg(ctx, 0));
    ret(ctx, 1);
}
} // namespace fn_0022aa78

// ===== 0x22AA98 GetModuleWord20_22AA98 (was 0022aa98_GetModuleWord20_22AA98.cpp) =====
// 0x22AA98 GetModuleWord20_22AA98(): the word at +0x20 of the module block at engine globals (0x730FC8) + *0x6B3EA0.
#include "ps2x_decomp.h"
namespace fn_0022aa98 {
PS2X_DECOMP(0x22AA98, GetModuleWord20_22AA98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(g.ld32(0x6B3EA0u) + 0x730FC8u + 0x20u));
}
} // namespace fn_0022aa98

// ===== 0x22AAC8 NewRegistryNode22AAC8 (was 0022aac8_NewRegistryNode22AAC8.cpp) =====
// 0x22AAC8 NewRegistryNode(): takes a node from the free list at the engine globals offset *0x6B3EA0 (+0xC;
// RwFreeListAlloc, hint 0x30016). Sets type 6, clears bytes 1..3 and +4, links it at the front of the list there
// (link at node+0x10), makes node+8 an empty list and announces it (0x24E560(0x5C0460, node, ...)). Returns the
// node, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022aac8 {
PS2X_DECOMP(0x22AAC8, NewRegistryNode22AAC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const auto head = [&] { return g.ld32(0x6B3EA0u) + rw_engine::kGlobals; };
    const uint32_t node = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc),
                               {g.ld32(head() + 0xCu), 0x30016u});
    if (node == 0)
        return ret(ctx, 0);
    g.st8(node + 1u, 0);
    g.st8(node, 6);
    g.st8(node + 2u, 0);
    g.st8(node + 3u, 0);
    g.st32(node + 4u, 0);
    const uint32_t link = node + 0x10u, children = node + 8u;
    g.st32(node + 0x10u, g.ld32(head()));
    g.st32(node + 0x14u, head());
    const uint32_t first = g.ld32(head());
    g.st32(first + 4u, link);
    g.st32(head(), link);
    g.st32(node + 0xCu, children);
    g.st32(node + 8u, children);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C0460u, node, first, link, children});
    return ret(ctx, node);
}
} // namespace fn_0022aac8

// ===== 0x22ABB0 RwTexDictionaryDestroy (was 0022abb0_RwTexDictionaryDestroy.cpp) =====
// 0x22ABB0 RwTexDictionaryDestroy(dict) (RenderWare): stops it being the current dictionary (module +0x10, module
// at RwEngineInstance + the offset in 0x6B3EA0) if it is, destroys all its textures (0x22AC58
// RwTexDictionaryForAllTextures with the callback 0x22ADD0), tears down its plugin data (0x24E5F8 on the dictionary
// registry 0x5C0460), takes it off the module's list (link next +0x10, prev +0x14) and gives it back to the
// dictionary free list (module +0xC) through memoryFuncs freeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022abb0 {
PS2X_DECOMP(0x22ABB0, RwTexDictionaryDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kDictRegistry = 0x5C0460u;
    const uint64_t dict = reg64(ctx, 4);
    const uint32_t d = static_cast<uint32_t>(dict);
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 2, module);
    setReg(ctx, 3, g.ld32(module + 0x10u));
    if (g.ld32(module + 0x10u) == d)
        g.st32(module + 0x10u, 0);
    setReg64(ctx, 4, dict);
    call(rdram, ctx, runtime, 0x22AC58u, {d, 0x22ADD0u, 0u});
    setReg64(ctx, 5, dict);
    call(rdram, ctx, runtime, 0x24E5F8u, {kDictRegistry});
    g.st32(g.ld32(d + 0x14u), g.ld32(d + 0x10u));
    g.st32(g.ld32(d + 0x10u) + 4u, g.ld32(d + 0x14u));
    const uint32_t freeList = g.ld32(g.ld32(kModuleOffset) + rw_engine::kGlobals + 0xCu);
    setReg64(ctx, 5, dict);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList});
    return ret(ctx, 1);
}
} // namespace fn_0022abb0

// ===== 0x22AC58 RwTexDictionaryForAllTextures (was 0022ac58_RwTexDictionaryForAllTextures.cpp) =====
// 0x22AC58 RwTexDictionaryForAllTextures(dict, callBack, data) (RenderWare): calls callBack(texture, data) for each
// texture on the dictionary's list (head at dict+8; a texture's link is at texture+8, next read before each call),
// stopping when it returns NULL. Returns dict.
#include "ps2x_decomp.h"
namespace fn_0022ac58 {
PS2X_DECOMP(0x22AC58, RwTexDictionaryForAllTextures, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t dict = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(dict) + 8u;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        setReg(ctx, 4, link - 8u);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    setReg64(ctx, 2, dict);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022ac58

// ===== 0x22ACC8 RwTexDictionaryForAllTexDictionaries (was 0022acc8_RwTexDictionaryForAllTexDictionaries.cpp) =====
// 0x22ACC8 RwTexDictionaryForAllTexDictionaries(callBack, data) (RenderWare): calls callBack(dict, data) for each
// texture dictionary on the texture module's list (head at the start of the module globals, offset at 0x6B3EA0; a
// dictionary's link is at dict+0x10, next read before each call), stopping when it returns NULL. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022acc8 {
PS2X_DECOMP(0x22ACC8, RwTexDictionaryForAllTexDictionaries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t callBack = reg64(ctx, 4), data = reg64(ctx, 5);
    const uint32_t head = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        setReg(ctx, 4, link - 0x10u);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    ret(ctx, 1);
}
} // namespace fn_0022acc8

// ===== 0x22AD40 RwTextureCreate (was 0022ad40_RwTextureCreate.cpp) =====
// 0x22AD40 RwTextureCreate(raster) (RenderWare): takes a texture from the texture module's free list (module at
// RwEngineInstance + the offset in 0x6B3EA0, free list at +8; memoryFuncs freeListAlloc with hint 0x30006). If
// that works: raster (+0) = raster, dict (+4) = NULL, empty name (+0x10) and mask (+0x30), filterAddressing (+0x50)
// = 0x1101, refCount (+0x54) = 1, then its plugin data is set up (0x24E560 RwPluginRegistryInitObject on the
// texture registry 0x5C0448). Returns the texture or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022ad40 {
PS2X_DECOMP(0x22AD40, RwTextureCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kTextureRegistry = 0x5C0448u;
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module + 8u), 0x30006u});
    const uint64_t texture = reg64(ctx, 2);
    if (texture == 0)
        return ret(ctx, 0);
    const uint32_t t = static_cast<uint32_t>(texture);
    g.st32(t + 0u, static_cast<uint32_t>(raster));
    g.st32(t + 4u, 0);
    g.st8(t + 0x10u, 0);
    g.st8(t + 0x30u, 0);
    g.st32(t + 0x54u, 1);
    g.st32(t + 0x50u, 0x1101u);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, 0x1101u);
    setReg64(ctx, 5, texture);
    call(rdram, ctx, runtime, 0x24E560u, {kTextureRegistry});
    setReg64(ctx, 2, texture);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022ad40

// ===== 0x22ADD0 RwTextureDestroy (was 0022add0_RwTextureDestroy.cpp) =====
// 0x22ADD0 RwTextureDestroy(texture) (RenderWare): drops one reference (refCount at +0x54). While references are
// left returns TRUE (1); at the last one the texture really goes (0x22A820) and its result is returned.
#include "ps2x_decomp.h"
namespace fn_0022add0 {
PS2X_DECOMP(0x22ADD0, RwTextureDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t texture = arg(ctx, 0);
    const uint32_t refCount = g.ld32(texture + 0x54) - 1;
    g.st32(texture + 0x54, refCount);
    if (static_cast<int32_t>(refCount) > 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, 0x22A820u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022add0

// ===== 0x22AE08 RwTextureSetName (was 0022ae08_RwTextureSetName.cpp) =====
// 0x22AE08 RwTextureSetName(texture, name) (RenderWare): copies up to 0x20 characters of name into the texture's
// name (+0x10) with stringFuncs rwstrncpy. If name is 0x20 characters or longer (stringFuncs rwstrlen), reports
// error 0x8000001E (0x24A120 with name, 0x20, 0x1F, name[0x1F]; then 0x24A068 RwError on an error record {1, code}
// on the stack) and ends the stored name at +0x2F. Returns texture.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022ae08 {
PS2X_DECOMP(0x22AE08, RwTextureSetName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kStrncpy = rw_engine::kGlobals + 0xD0u; // stringFuncs.rwstrncpy
    const uint64_t texture = reg64(ctx, 4), name = reg64(ctx, 5);
    const uint32_t t = static_cast<uint32_t>(texture), n = static_cast<uint32_t>(name);
    setReg(ctx, 4, t + 0x10u);
    setReg(ctx, 6, 0x20u);
    call(rdram, ctx, runtime, g.ld32(kStrncpy));
    setReg64(ctx, 4, name);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kStrlen));
    if (reg64(ctx, 2) < 0x20u)
    {
        setReg64(ctx, 2, texture);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t errorRecord = stackFrame.at(0);
    g.st32(errorRecord, 1);
    setReg64(ctx, 5, name);
    call(rdram, ctx, runtime, 0x24A120u,
         {0x8000001Eu, n, 0x20u, 0x1Fu, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(n + 0x1Fu))))});
    g.st32(errorRecord + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {errorRecord});
    g.st8(t + 0x2Fu, 0);
    setReg64(ctx, 2, texture);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022ae08

// ===== 0x22AEA8 RwTextureSetMaskName (was 0022aea8_RwTextureSetMaskName.cpp) =====
// 0x22AEA8 RwTextureSetMaskName(texture, name) (RenderWare): copies up to 0x20 characters of name into the texture's
// mask name (+0x30) with stringFuncs rwstrncpy. If name is 0x20 characters or longer (stringFuncs rwstrlen), reports
// error 0x8000001E (0x24A120 with name, 0x20, 0x1F, name[0x1F]; then 0x24A068 RwError on an error record {1, code}
// on the stack) and ends the stored mask name at +0x4F. Returns texture.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022aea8 {
PS2X_DECOMP(0x22AEA8, RwTextureSetMaskName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kStrncpy = rw_engine::kGlobals + 0xD0u; // stringFuncs.rwstrncpy
    const uint64_t texture = reg64(ctx, 4), name = reg64(ctx, 5);
    const uint32_t t = static_cast<uint32_t>(texture), n = static_cast<uint32_t>(name);
    setReg(ctx, 4, t + 0x30u);
    setReg(ctx, 6, 0x20u);
    call(rdram, ctx, runtime, g.ld32(kStrncpy));
    setReg64(ctx, 4, name);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kStrlen));
    if (reg64(ctx, 2) < 0x20u)
    {
        setReg64(ctx, 2, texture);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t errorRecord = stackFrame.at(0);
    g.st32(errorRecord, 1);
    setReg64(ctx, 5, name);
    call(rdram, ctx, runtime, 0x24A120u,
         {0x8000001Eu, n, 0x20u, 0x1Fu, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(n + 0x1Fu))))});
    g.st32(errorRecord + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {errorRecord});
    g.st8(t + 0x4Fu, 0);
    setReg64(ctx, 2, texture);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022aea8

// ===== 0x22AF48 MoveToListFront (was 0022af48_MoveToListFront.cpp) =====
// 0x22AF48 MoveToListFront(list, node): takes node out of the list it is in (node->+4 = its list; links at node+8:
// next +8, address of the previous link's next field +0xC) and puts it first in list (head link at list+8).
// Returns node.
#include "ps2x_decomp.h"
namespace fn_0022af48 {
PS2X_DECOMP(0x22AF48, MoveToListFront, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    if (g.ld32(node + 4) != 0)
    {
        const uint32_t next = g.ld32(node + 8);
        g.st32(g.ld32(node + 0xC), next);
        const uint32_t n = g.ld32(node + 8);
        g.st32(n + 4, g.ld32(node + 0xC));
    }
    g.st32(node + 4, list);
    const uint32_t first = g.ld32(list + 8);
    g.st32(node + 0xC, list + 8);
    g.st32(node + 8, first);
    g.st32(g.ld32(list + 8) + 4, node + 8);
    g.st32(list + 8, node + 8);
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_0022af48

// ===== 0x22AFA0 UnlinkIfLinked4 (was 0022afa0_UnlinkIfLinked4.cpp) =====
// 0x22AFA0 UnlinkIfLinked4(node): when node+4 is set: clears it and takes node out of its list (+8 next, +0xC the
// link pointing at it); returns node.
#include "ps2x_decomp.h"
namespace fn_0022afa0 {
PS2X_DECOMP(0x22AFA0, UnlinkIfLinked4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    if (g.ld32(node + 4) != 0)
    {
        const uint32_t next = g.ld32(node + 8), link = g.ld32(node + 0xC);
        g.st32(node + 4, 0);
        g.st32(link, next);
        const uint32_t next2 = g.ld32(node + 8), link2 = g.ld32(node + 0xC);
        g.st32(next2 + 4, link2);
    }
    setReg64(ctx, 2, reg64(ctx, 4)); // returns node (the whole register)
    retVoid(ctx);
}
} // namespace fn_0022afa0

// ===== 0x22AFD8 RwTexDictionaryFindNamedTexture (was 0022afd8_RwTexDictionaryFindNamedTexture.cpp) =====
// 0x22AFD8 RwTexDictionaryFindNamedTexture(dict, name) (RenderWare): returns the first texture on the dictionary's
// list (head at dict+8, a texture's link at texture+8) whose name (texture+0x10) matches name (0x22A8D0 returns
// nonzero), or NULL.
#include "ps2x_decomp.h"
namespace fn_0022afd8 {
PS2X_DECOMP(0x22AFD8, RwTexDictionaryFindNamedTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t name = reg64(ctx, 5);
    const uint32_t head = arg(ctx, 0) + 8u;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t texture = link - 8u, textureName = link + 8u;
        setReg(ctx, 4, textureName);
        if (textureName == 0) // the game checks; only a link at -8 gets here
            continue;
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x22A8D0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, texture);
    }
    ret(ctx, 0);
}
} // namespace fn_0022afd8

// ===== 0x22B050 SetSlotField10 (was 0022b050_SetSlotField10.cpp) =====
// 0x22B050 SetSlotField10(value): the word +0x10 of the slot (block 0x730FC8) at the offset held at 0x6B3EA0 = value;
// returns value.
#include "ps2x_decomp.h"
namespace fn_0022b050 {
PS2X_DECOMP(0x22B050, SetSlotField10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = 0x730FC8u + g.ld32(0x6B3EA0u);
    g.st32(t1 + 0x10, value);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns value (the whole register)
    retVoid(ctx);
}
} // namespace fn_0022b050

// ===== 0x22B070 GetSlotField10 (was 0022b070_GetSlotField10.cpp) =====
// 0x22B070 GetSlotField10(): the word +0x10 of the slot (block 0x730FC8) at the offset held at 0x6B3EA0.
#include "ps2x_decomp.h"
namespace fn_0022b070 {
PS2X_DECOMP(0x22B070, GetSlotField10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x730FD8u + g.ld32(0x6B3EA0u)));
}
} // namespace fn_0022b070

// ===== 0x22B090 ModuleHook30 (was 0022b090_ModuleHook30.cpp) =====
// 0x22B090 ModuleHook30(a, b, flag): if the module (offset into RwEngineInstance at 0x6B3EA0) has a hook at +0x30,
// calls it with (a, b, flag & 0xFF) and returns what it returns; otherwise returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022b090 {
PS2X_DECOMP(0x22B090, ModuleHook30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t moduleGlobals = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    const uint32_t hook = g.ld32(moduleGlobals + 0x30u);
    setReg(ctx, 3, moduleGlobals);
    setReg64(ctx, 6, reg64(ctx, 6) & 0xFF);
    if (hook == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, hook);
    call(rdram, ctx, runtime, hook);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022b090

// ===== 0x22B0D8 FindOrCreateNamed22B0D8 (was 0022b0d8_FindOrCreateNamed22B0D8.cpp) =====
// 0x22B0D8 FindOrCreateNamed22B0D8(name, extra) (RenderWare named resource, e.g. a texture): the find function in
// the engine's module table (engine globals + the word at 0x6B3EA0, +0x18) is asked first; a hit gets its reference
// count (+0x54) raised. Otherwise the module's create (offset gp-0x71D0, +0x14) (name, extra) makes one; it goes
// into the current dictionary (that module's +0x10, 0x22AF48(dictionary, object)) when there is one. Failure
// reports error 0x16 with the name and extra (or the string at 0x6B3450 without one) and gives NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0022b0d8 {
PS2X_DECOMP(0x22B0D8, FindOrCreateNamed22B0D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t name = arg(ctx, 0), extra = arg(ctx, 1), gl = rw_engine::kGlobals, gp = reg(ctx, 28);
    const uint32_t found = call(rdram, ctx, runtime, g.ld32(gl + g.ld32(0x6B3EA0u) + 0x18u), {name, extra});
    if (found != 0)
    {
        g.st32(found + 0x54u, g.ld32(found + 0x54u) + 1u);
        return ret(ctx, found);
    }
    const uint32_t made = call(rdram, ctx, runtime, g.ld32(gl + g.ld32(gp - 0x71D0u) + 0x14u), {name, extra});
    if (made != 0)
    {
        const uint32_t dictionary = g.ld32(gl + g.ld32(gp - 0x71D0u) + 0x10u);
        if (dictionary != 0)
            call(rdram, ctx, runtime, 0x22AF48u, {dictionary, made});
        return ret(ctx, made);
    }
    const uint32_t error = frame.at(0);
    g.st32(error, 1);
    setReg(ctx, 2, 1);
    g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x16, name, extra != 0 ? extra : 0x6B3450u}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
} // namespace fn_0022b0d8

// ===== 0x22B1E8 PrintTo5C0448 (was 0022b1e8_PrintTo5C0448.cpp) =====
// 0x22B1E8 PrintTo5C0448(a, b, c, d, e): 0x24E278(0x5C0448, a, b, c, d) (the arguments moved up one register).
#include "ps2x_decomp.h"
namespace fn_0022b1e8 {
PS2X_DECOMP(0x22B1E8, PrintTo5C0448, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7), e = reg64(ctx, 8);
    setReg64(ctx, 2, a);
    setReg64(ctx, 3, b);
    setReg64(ctx, 10, c);
    setReg64(ctx, 11, d);
    setReg64(ctx, 9, e);
    setReg(ctx, 4, 0x5C0448u);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, d);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022b1e8

// ===== 0x22B248 SetModuleWord2C_22B248 (was 0022b248_SetModuleWord2C_22B248.cpp) =====
// 0x22B248 SetModuleWord2C_22B248(value): stores value at +0x2C of the module block at engine globals
// (0x730FC8) + *0x6B3EA0. Returns 1.
#include "ps2x_decomp.h"
namespace fn_0022b248 {
PS2X_DECOMP(0x22B248, SetModuleWord2C_22B248, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(g.ld32(0x6B3EA0u) + 0x730FC8u + 0x2Cu, reg(ctx, 4));
    return ret(ctx, 1);
}
} // namespace fn_0022b248

// ===== 0x22B270 SetModuleWord30_22B270 (was 0022b270_SetModuleWord30_22B270.cpp) =====
// 0x22B270 SetModuleWord30_22B270(value): stores value at +0x30 of the module block at engine globals
// (0x730FC8) + *0x6B3EA0. Returns 1.
#include "ps2x_decomp.h"
namespace fn_0022b270 {
PS2X_DECOMP(0x22B270, SetModuleWord30_22B270, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(g.ld32(0x6B3EA0u) + 0x730FC8u + 0x30u, reg(ctx, 4));
    return ret(ctx, 1);
}
} // namespace fn_0022b270

// ===== 0x22B298 CallDeviceSlot2C (was 0022b298_CallDeviceSlot2C.cpp) =====
// 0x22B298 CallDeviceSlot2C(...): calls the function at +0x2C of the engine block the offset at 0x6B3EA0 picks
// (0x730FC8 + offset), with the arguments as given; returns 1 when it gives non-zero.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022b298 {
PS2X_DECOMP(0x22B298, CallDeviceSlot2C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    const uint32_t fn = g.ld32(block + 0x2Cu);
    setReg(ctx, 3, block);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    return ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_0022b298

// ===== 0x22B2D0 CloseTextureModule22B2D0 (was 0022b2d0_CloseTextureModule22B2D0.cpp) =====
// 0x22B2D0 CloseTextureModule22B2D0(instance, offset, size): the texture module's close callback (RenderWare's
// _rwTextureClose). The module block sits at the engine instance (0x730FC8) + the offset in 0x6B3EA0 (the game also
// reads that word as gp - 0x71D0):
//   +0x24 a buffer the module keeps (freed with memoryFuncs free, then +0x24 and the halfword +0x28 cleared),
//   +0x08 the texture free list, +0x0C the dictionary free list, +0x00 the dictionary list (links at dict + 0x10).
// With both free lists made, it looks for the current dictionary (gp - 0x7C30) on the list and destroys it
// (0x22ABB0 RwTexDictionaryDestroy) and clears the current one. Then it destroys both free lists (0x24C418) and
// clears them, counts the close (-1 at 0x6B3EA4) and returns instance.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0022b2d0 {
PS2X_DECOMP(0x22B2D0, CloseTextureModule22B2D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kOpenCount = 0x6B3EA4u;
    const uint32_t moduleOffsetGp = gp - 0x71D0u; // the same word, as the game reaches it through gp
    const uint32_t currentDict = gp - 0x7C30u;
    const uint64_t instance = reg64(ctx, 4);
    setReg64(ctx, 16, rw_engine::kGlobals);
    setReg64(ctx, 17, instance);
    setReg64(ctx, 18, 0x730000u);
    auto module = [&](uint32_t offsetAddr) { return rw_engine::kGlobals + g.ld32(offsetAddr); };

    // free the module's buffer
    uint32_t m = module(kModuleOffset);
    const uint32_t buffer = g.ld32(m + 0x24u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {buffer});
        m = module(kModuleOffset);
        g.st16(m + 0x28u, 0);
        g.st32(m + 0x24u, 0);
    }

    m = module(kModuleOffset);
    setReg(ctx, 5, m);
    uint32_t next = m; // the module block the free lists are taken from
    if (g.ld32(m + 0x8u) != 0)
    {
        bool viaGp = true;
        if (g.ld32(m + 0xCu) != 0)
        {
            viaGp = false;
            // look for the current dictionary on the module's list and destroy it
            for (uint32_t link = g.ld32(m); link != m; link = g.ld32(link))
            {
                const uint32_t dict = link - 0x10u;
                setReg(ctx, 4, dict);
                if (dict == g.ld32(currentDict))
                {
                    setReg(ctx, 3, g.ld32(link));
                    call(rdram, ctx, runtime, 0x22ABB0u, {});
                    g.st32(currentDict, 0);
                    break;
                }
            }
        }
        next = module(viaGp ? moduleOffsetGp : kModuleOffset);
        const uint32_t textureList = g.ld32(next + 0x8u);
        setReg(ctx, 4, textureList);
        if (textureList != 0)
        {
            call(rdram, ctx, runtime, 0x24C418u, {});
            g.st32(module(kModuleOffset) + 0x8u, 0);
            next = module(kModuleOffset);
        }
        else
            next = module(moduleOffsetGp);
    }

    const uint32_t dictList = g.ld32(next + 0xCu);
    setReg(ctx, 4, dictList);
    if (dictList != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {});
        g.st32(module(kModuleOffset) + 0xCu, 0);
    }

    const uint32_t count = g.ld32(kOpenCount) - 1u;
    g.st32(kOpenCount, count);
    setReg(ctx, 3, count);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, instance);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022b2d0

// ===== 0x22B420 OpenTextureModule22B420 (was 0022b420_OpenTextureModule22B420.cpp) =====
// 0x22B420 OpenTextureModule22B420(instance, offset): the texture module's open callback (RenderWare's
// _rwTextureOpen). Keeps its offset at 0x6B3EA0 (module block = engine instance 0x730FC8 + offset) and makes the
// two free lists (0x24C338 RwFreeListCreateAndPreallocateSpace, alignment 4):
//   +0x08 textures: entry size at 0x5C0448, gp - 0x7C18 per block, gp - 0x7C14 preallocated in 0x702E20, flags 0x40006
//   +0x0C dictionaries: entry size at 0x5C0460, gp - 0x7C10 per block, gp - 0x7C0C preallocated in 0x702E48, 0x40408
// Then makes the dictionary list empty (+0x00 / +0x04 point at the block), counts the open (+1 at 0x6B3EA4) and
// creates a dictionary (0x22AAC8) that becomes the current one (gp - 0x7C30 and +0x10). With it, clears +0x1C / +0x20,
// installs the default texture find and read callbacks (0x22A9E8, 0x22AA10, 0x22B248, 0x22B270 with 0x22A958,
// 0x22A4F8, 0x22A548, 0x229650), clears +0x24 and the halfword +0x28 and returns instance.
// Fails with 0, destroying (0x24C418) and clearing whatever free lists it made.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0022b420 {
PS2X_DECOMP(0x22B420, OpenTextureModule22B420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kOpenCount = 0x6B3EA4u;
    const uint32_t gp = reg(ctx, 28);
    const uint64_t instance = reg64(ctx, 4);
    g.st32(kModuleOffset, reg(ctx, 5));
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    setReg64(ctx, 17, instance);
    auto module = [&] { return rw_engine::kGlobals + g.ld32(kModuleOffset); };
    uint64_t result = 0;

    const uint32_t textureList = call(rdram, ctx, runtime, 0x24C338u,
        {g.ld32(0x5C0448u), g.ld32(gp - 0x7C18u), 4u, g.ld32(gp - 0x7C14u), 0x702E20u, 0x40006u});
    uint32_t m = module();
    g.st32(m + 0x8u, textureList);
    setReg64(ctx, 16, rw_engine::kGlobals);
    if (textureList == 0)
    {
        setReg(ctx, 4, m);
        setReg(ctx, 3, 0x730000u);
    }
    else
    {
        const uint32_t dictList = call(rdram, ctx, runtime, 0x24C338u,
            {g.ld32(0x5C0460u), g.ld32(gp - 0x7C10u), 4u, g.ld32(gp - 0x7C0Cu), 0x702E48u, 0x40408u});
        m = module();
        g.st32(m + 0xCu, dictList);
        bool freeDictList = false;
        if (dictList != 0)
        {
            g.st32(m + 0x4u, m); // empty dictionary list
            g.st32(m + 0x0u, m);
            g.st32(kOpenCount, g.ld32(kOpenCount) + 1u);
            setReg(ctx, 3, m);
            const uint32_t dict = call(rdram, ctx, runtime, 0x22AAC8u, {});
            m = module();
            g.st32(gp - 0x7C30u, dict);
            g.st32(m + 0x10u, dict);
            setReg(ctx, 3, m);
            if (dict != 0)
            {
                g.st32(m + 0x20u, 0);
                g.st32(m + 0x1Cu, 0);
                call(rdram, ctx, runtime, 0x22A9E8u, {0x22A958u});
                call(rdram, ctx, runtime, 0x22AA10u, {0x22A4F8u});
                call(rdram, ctx, runtime, 0x22B248u, {0x22A548u});
                call(rdram, ctx, runtime, 0x22B270u, {0x229650u});
                m = module();
                g.st16(m + 0x28u, 0);
                g.st32(m + 0x24u, 0);
                setReg(ctx, 3, m);
                result = instance;
            }
            else
                freeDictList = true;
        }
        if (result == 0)
        {
            if (freeDictList)
            {
                call(rdram, ctx, runtime, 0x24C418u, {g.ld32(m + 0xCu)});
                m = module();
                setReg(ctx, 4, g.ld32(m + 0x8u));
                g.st32(m + 0xCu, 0);
            }
            else
                setReg(ctx, 4, g.ld32(m + 0x8u));
            call(rdram, ctx, runtime, 0x24C418u, {});
            m = module();
            g.st32(m + 0x8u, 0);
            setReg(ctx, 3, m);
        }
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022b420

// ===== 0x22B5A8 RwObjectHasFrameSetFrame (was 0022b5a8_RwObjectHasFrameSetFrame.cpp) =====
// 0x22B5A8 _rwObjectHasFrameSetFrame(object, frame) (RenderWare): moves an object (atomic, light, camera) to another
// frame. If it had a frame (object->parent, +4), its link (+8: next, +0xC: prev) comes out of that frame's object
// list; then parent = frame and, when frame is not NULL, the link goes to the front of frame->objectList (+0x90) and
// 0x2264B8 RwFrameUpdateObjects(frame). v0 as the game leaves it (the old parent, or the link's prev pointer).
#include "ps2x_decomp.h"
namespace fn_0022b5a8 {
namespace
{
    enum : uint32_t
    {
        kParent = 0x4,     // RwObject.parent: the frame
        kLinkNext = 0x8,   // RwObjectHasFrame.lFrame (RwLLLink)
        kLinkPrev = 0xC,
        kObjectList = 0x90 // RwFrame.objectList (RwLinkList: its link.next is the first object)
    };
}

PS2X_DECOMP(0x22B5A8, RwObjectHasFrameSetFrame, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), frame = arg(ctx, 1);
    const uint32_t link = object + kLinkNext;
    uint32_t v0 = g.ld32(object + kParent);
    if (v0 != 0) // rwLinkListRemoveLLLink: prev->next = next; next->prev = prev
    {
        g.st32(g.ld32(link + 4), g.ld32(link));
        const uint32_t next = g.ld32(link);
        v0 = g.ld32(link + 4);
        g.st32(next + 4, v0);
    }
    g.st32(object + kParent, frame);
    if (frame == 0)
        return ret(ctx, v0);
    // rwLinkListAddLLLink: at the front of the frame's object list
    const uint32_t list = frame + kObjectList;
    const uint32_t first = g.ld32(list);
    g.st32(link + 4, list);
    g.st32(link, first);
    g.st32(g.ld32(list) + 4, link);
    g.st32(list, link);
    call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022b5a8

// ===== 0x22B618 UnlinkIfOwned (was 0022b618_UnlinkIfOwned.cpp) =====
// 0x22B618 UnlinkIfOwned(object) (RenderWare): if the object has an owner (+4), takes it off the owner's list (link
// next +8, prev +0xC). v0 is left as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_0022b618 {
PS2X_DECOMP(0x22B618, UnlinkIfOwned, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    setReg64(ctx, 5, object);
    setReg(ctx, 2, g.ld32(o + 4u));
    if (reg64(ctx, 2) != 0)
    {
        g.st32(g.ld32(o + 0xCu), g.ld32(o + 8u));
        setReg(ctx, 4, g.ld32(o + 0xCu));
        setReg(ctx, 2, g.ld32(o + 8u));
        g.st32(g.ld32(o + 8u) + 4u, g.ld32(o + 0xCu));
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022b618

// ===== 0x22B648 ScaleXZ (was 0022b648_ScaleXZ.cpp) =====
// 0x22B648 ScaleXZ(v): v.x *= 0.50937 (0x3F02660D) and v.z *= 0.19421 (0x3E46DE6B), both read first. f0 = new x.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0022b648 {
PS2X_DECOMP(0x22B648, ScaleXZ, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const float x = g.ldf(v), z = g.ldf(v + 8);
    const float nx = mul_s(x, fbits(0x3F02660Du)), nz = mul_s(z, fbits(0x3E46DE6Bu));
    g.stf(v, nx);
    g.stf(v + 8, nz);
    ctx->f[0] = nx;
    retVoid(ctx);
}
} // namespace fn_0022b648

// ===== 0x22B680 UnscaleXZ (was 0022b680_UnscaleXZ.cpp) =====
// 0x22B680 UnscaleXZ(v): the inverse of 0x22B648 ScaleXZ: v.x /= 0x3F02660D, v.z /= 0x3E46DE6B. f0 = new x.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0022b680 {
PS2X_DECOMP(0x22B680, UnscaleXZ, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const float x = g.ldf(v), z = g.ldf(v + 8);
    const float nx = div_s(x, fbits(0x3F02660Du)), nz = div_s(z, fbits(0x3E46DE6Bu));
    g.stf(v, nx);
    g.stf(v + 8, nz);
    ctx->f[0] = nx;
    retVoid(ctx);
}
} // namespace fn_0022b680

// ===== 0x22B6B8 Clear25_RetObj (was 0022b6b8_Clear25_RetObj.cpp) =====
// 0x22B6B8 Clear25_RetObj(obj): zeroes 6 words (+0 to +0x14) and the byte +0x18; returns obj.
#include "ps2x_decomp.h"
namespace fn_0022b6b8 {
PS2X_DECOMP(0x22B6B8, Clear25_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st8(obj + 0x18, 0);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0022b6b8

// ===== 0x22B6E0 AddColorSample22B6E0 (was 0022b6e0_AddColorSample22B6E0.cpp) =====
// 0x22B6E0 AddColorSample22B6E0(accum, rgba, weight): one step of a colour sum (+0 total weight, +4..+0x10 the RGBA
// sums, +0x14 the weighted squared lengths). The colour's bytes are cut to the low 8 - [gp-0x7C08] bits, turned into
// 0..1 floats (/ 255) and passed through 0x22B648; then weight goes to +0, weight times the squared length to
// +0x14 and weight times each channel to the sums. Gives back whatever 0x22B648 left in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0022b6e0 {
PS2X_DECOMP(0x22B6E0, AddColorSample22B6E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (0x22B648 gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    g.stf(frame.at(0x40), ctx->f[20]);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t accum = arg(ctx, 0), rgba = arg(ctx, 1);
    const float weight = ctx->f[12];
    const uint32_t mask = ((1u << ((8u - g.ld32(reg(ctx, 28) - 0x7C08u)) & 31u)) - 1u) & 0xFFu;
    const uint32_t blueByte = g.ld8(rgba + 2u);
    const uint32_t r = g.ld8(rgba) & mask, gr = g.ld8(rgba + 1u) & mask, b = blueByte & mask,
                   a = g.ld8(rgba + 3u) & mask;
    const uint32_t bytes = frame.at(0x10);
    g.st8(bytes, static_cast<uint8_t>(r));
    g.st8(bytes + 1u, static_cast<uint8_t>(gr));
    g.st8(bytes + 2u, static_cast<uint8_t>(b));
    g.st8(bytes + 3u, static_cast<uint8_t>(a));
    const float k = fbits(0x3B808081u); // 1 / 255
    const uint32_t colour = frame.at(0);
    ctx->f[4] = mul_s(cvtsw(static_cast<int32_t>(r)), k);
    ctx->f[1] = mul_s(cvtsw(static_cast<int32_t>(gr)), k);
    ctx->f[0] = mul_s(cvtsw(static_cast<int32_t>(a)), k);
    ctx->f[3] = mul_s(cvtsw(static_cast<int32_t>(b)), k);
    ctx->f[2] = k;
    ctx->f[20] = weight;
    g.stf(colour, ctx->f[4]);
    g.stf(colour + 4u, ctx->f[1]);
    g.stf(colour + 0xCu, ctx->f[0]);
    g.stf(colour + 8u, ctx->f[3]);
    // the registers the game leaves for the call
    setReg64(ctx, 2, a);
    setReg64(ctx, 3, b);
    setReg64(ctx, 6, r);
    setReg64(ctx, 7, a);
    setReg64(ctx, 8, blueByte);
    call(rdram, ctx, runtime, 0x22B648u, {colour});
    const uint64_t v0 = reg64(ctx, 2); // what 0x22B648 leaves
    float c[4];
    for (uint32_t i = 0; i < 4; ++i)
        c[i] = g.ldf(colour + 4u * i);
    const float lengthSq = add_s(add_s(add_s(mul_s(c[0], c[0]), mul_s(c[1], c[1])), mul_s(c[2], c[2])),
                                 mul_s(c[3], c[3]));
    const float total = g.ldf(accum), spread = g.ldf(accum + 0x14u);
    g.stf(accum, add_s(total, weight));
    g.stf(accum + 0x14u, add_s(spread, mul_s(weight, lengthSq)));
    float scaled[4];
    for (uint32_t i = 0; i < 4; ++i)
        scaled[i] = mul_s(c[i], weight);
    g.stf(colour, scaled[0]);
    g.stf(colour + 0xCu, scaled[3]);
    g.stf(colour + 4u, scaled[1]);
    g.stf(colour + 8u, scaled[2]);
    float sums[4];
    for (uint32_t i = 0; i < 4; ++i)
        sums[i] = add_s(g.ldf(accum + 4u + 4u * i), scaled[i]);
    for (uint32_t i = 0; i < 4; ++i)
        g.stf(accum + 4u + 4u * i, sums[i]);
    ctx->f[0] = sums[0];
    ctx->f[3] = sums[1];
    ctx->f[1] = sums[2];
    ctx->f[2] = sums[3];
    ctx->f[4] = scaled[2];
    ctx->f[5] = scaled[3];
    ctx->f[6] = scaled[1];
    ctx->f[7] = mul_s(c[1], c[1]);
    ctx->f[8] = mul_s(c[2], c[2]);
    ctx->f[9] = mul_s(c[3], c[3]);
    ctx->f[20] = g.ldf(frame.at(0x40));
    return ret(ctx, static_cast<uint32_t>(v0));
}
} // namespace fn_0022b6e0

// ===== 0x22B868 AddWeightedColor22B868 (was 0022b868_AddWeightedColor22B868.cpp) =====
// 0x22B868 AddWeightedColor22B868(accum, rgba): one step of a weighted colour sum (+0 weight, +4..+0x10 the RGBA
// sums, +0x14 what is left): the left-over drops by the sums' squared length over the weight (not below 0), the
// colour's bytes go to 0..1 floats (/ 255), through 0x22B648, and weight times each is added to the sums.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0022b868 {
PS2X_DECOMP(0x22B868, AddWeightedColor22B868, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (0x22B648 gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t accum = arg(ctx, 0), rgba = arg(ctx, 1);
    const float r = g.ldf(accum + 4u), gr = g.ldf(accum + 8u), b = g.ldf(accum + 0xCu), a = g.ldf(accum + 0x10u);
    const float lengthSq = add_s(add_s(add_s(mul_s(r, r), mul_s(gr, gr)), mul_s(b, b)), mul_s(a, a));
    const float left = sub_s(g.ldf(accum + 0x14u), div_s(lengthSq, g.ldf(accum)));
    g.stf(accum + 0x14u, lt_s(left, 0.0f) ? 0.0f : left);
    const float k = fbits(0x3B808081u); // 1 / 255
    const uint32_t colour = frame.at(0);
    ctx->f[4] = mul_s(cvtsw(g.ld8(rgba + 3u)), k);
    ctx->f[2] = mul_s(cvtsw(g.ld8(rgba)), k);
    ctx->f[3] = mul_s(cvtsw(g.ld8(rgba + 1u)), k);
    ctx->f[1] = mul_s(cvtsw(g.ld8(rgba + 2u)), k);
    ctx->f[0] = k;
    ctx->f[5] = g.ldf(accum);
    ctx->f[6] = 0.0f;
    g.stf(colour + 0xCu, ctx->f[4]);
    g.stf(colour, ctx->f[2]);
    g.stf(colour + 4u, ctx->f[3]);
    g.stf(colour + 8u, ctx->f[1]);
    setReg(ctx, 2, g.ld8(rgba + 3u));
    call(rdram, ctx, runtime, 0x22B648u, {colour});
    const uint32_t v0 = reg(ctx, 2); // what 0x22B648 leaves
    const float weight = g.ldf(accum);
    float scaled[4];
    for (uint32_t i = 0; i < 4; ++i)
        scaled[i] = mul_s(g.ldf(colour + 4u * i), weight);
    for (uint32_t i = 0; i < 4; ++i)
        g.stf(colour + 4u * i, scaled[i]);
    float sums[4];
    for (uint32_t i = 0; i < 4; ++i)
        sums[i] = add_s(g.ldf(accum + 4u + 4u * i), scaled[i]);
    for (uint32_t i = 0; i < 4; ++i)
        g.stf(accum + 4u + 4u * i, sums[i]);
    ctx->f[0] = sums[0];
    ctx->f[3] = sums[1];
    ctx->f[1] = sums[2];
    ctx->f[2] = sums[3];
    ctx->f[4] = scaled[1];
    ctx->f[5] = scaled[2];
    ctx->f[6] = scaled[3];
    return ret(ctx, v0);
}
} // namespace fn_0022b868

// ===== 0x22B9B8 SumAndProjectError (was 0022b9b8_SumAndProjectError.cpp) =====
// 0x22B9B8 SumAndProjectError(out, a, b): out[5] = a[5] + b[5], plus (when a[0] > 0 and b[0] > 0) the squared
// distance between a[1..4] / a[0] and b[1..4] / b[0], divided by 1/a[0] + 1/b[0]; then out[1..4] and out[0] = a + b.
// f0 = out[0]. The counterpart of 0x22BB08.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0022b9b8 {
PS2X_DECOMP(0x22B9B8, SumAndProjectError, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float s5 = add_s(g.ldf(a + 0x14), g.ldf(b + 0x14));
    g.stf(out + 0x14, s5);
    const float a0 = g.ldf(a);
    if (lt_s(0.0f, a0))
    {
        const float b0 = g.ldf(b);
        if (lt_s(0.0f, b0))
        {
            const float kb = div_s(1.0f, b0), ka = div_s(1.0f, a0);
            float sum = 0.0f;
            for (uint32_t i = 1; i < 5; ++i)
            {
                const float e = sub_s(mul_s(g.ldf(a + i * 4), ka), mul_s(g.ldf(b + i * 4), kb));
                sum = i == 1 ? mul_s(e, e) : add_s(sum, mul_s(e, e));
            }
            g.stf(out + 0x14, add_s(s5, div_s(sum, add_s(ka, kb))));
        }
    }
    for (uint32_t i = 1; i < 5; ++i)
        g.stf(out + i * 4, add_s(g.ldf(a + i * 4), g.ldf(b + i * 4)));
    const float s0 = add_s(g.ldf(a), g.ldf(b));
    g.stf(out, s0);
    ctx->f[0] = s0;
    retVoid(ctx);
}
} // namespace fn_0022b9b8

// ===== 0x22BB08 DiffAndProjectError (was 0022bb08_DiffAndProjectError.cpp) =====
// 0x22BB08 DiffAndProjectError(out, a, b): out = a - b (6 floats). Then, when out[0] > 0 and b[0] > 0, out[5] -=
// the squared distance between b[1..4] / b[0] and out[1..4] / out[0], divided by 1/b[0] + 1/out[0]. f0 as the
// original leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0022bb08 {
PS2X_DECOMP(0x22BB08, DiffAndProjectError, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    float d[6];
    for (uint32_t i = 0; i < 6; ++i)
    {
        const float bi = g.ldf(b + i * 4);
        d[i] = sub_s(g.ldf(a + i * 4), bi);
        g.stf(out + i * 4, d[i]);
        ctx->f[0] = bi;
    }
    if (!lt_s(0.0f, d[0]))
        return retVoid(ctx);
    const float b0 = g.ldf(b);
    ctx->f[0] = b0;
    if (!lt_s(0.0f, b0))
        return retVoid(ctx);
    const float kd = div_s(1.0f, d[0]), kb = div_s(1.0f, b0);
    float sum = 0.0f;
    for (uint32_t i = 1; i < 5; ++i)
    {
        const float e = sub_s(mul_s(g.ldf(b + i * 4), kb), mul_s(d[i], kd));
        sum = i == 1 ? mul_s(e, e) : add_s(sum, mul_s(e, e));
    }
    const float r = sub_s(d[5], div_s(sum, add_s(kb, kd)));
    g.stf(out + 0x14, r);
    ctx->f[0] = r;
    retVoid(ctx);
}
} // namespace fn_0022bb08

// ===== 0x22BC38 AverageColor22BC38 (was 0022bc38_AverageColor22BC38.cpp) =====
// 0x22BC38 AverageColor22BC38(out, sum) (RenderWare palette quantizer): sum = {weight, r, g, b, a} floats. Divides
// the four channels by the weight into a colour on the stack {r, g, b, a}, lets 0x22B680 adjust it in place, then
// scales each channel by 255.99 (bits 0x437FFD71), converts it to an integer (cvt.w.s) and stores it as out's RGBA
// bytes, 255 for anything >= 255 (smaller values, negative ones too, keep their low byte).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0022bc38 {
PS2X_DECOMP(0x22BC38, AverageColor22BC38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the callee is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t out = arg(ctx, 0), sum = arg(ctx, 1), colour = frame.at(0);
    const float inv = div_s(fbits(0x3F800000u), g.ldf(sum));
    const float a = mul_s(g.ldf(sum + 0x10u), inv), r = mul_s(g.ldf(sum + 4u), inv);
    const float gr = mul_s(g.ldf(sum + 8u), inv), b = mul_s(g.ldf(sum + 0xCu), inv);
    g.stf(colour + 0xCu, a);
    g.stf(colour + 0u, r);
    g.stf(colour + 4u, gr);
    g.stf(colour + 8u, b);
    ctx->f[0] = inv;
    ctx->f[1] = r;
    ctx->f[2] = gr;
    ctx->f[3] = b;
    ctx->f[4] = a;
    call(rdram, ctx, runtime, 0x22B680u, {colour});
    const float scale = fbits(0x437FFD71u);
    ctx->f[2] = mul_s(g.ldf(colour + 0u), scale);
    ctx->f[3] = mul_s(g.ldf(colour + 4u), scale);
    ctx->f[1] = mul_s(g.ldf(colour + 8u), scale);
    ctx->f[4] = mul_s(g.ldf(colour + 0xCu), scale);
    const int32_t channel[4] = {cvtws(ctx->f[2]), cvtws(ctx->f[3]), cvtws(ctx->f[1]), cvtws(ctx->f[4])};
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(frame.at(0x10u + 4u * i), static_cast<uint32_t>(channel[i]));
    std::memcpy(&ctx->f[0], &channel[3], 4);
    setReg(ctx, 4, 0xFF);
    setReg(ctx, 3, channel[0] < 0xFF ? 1 : 0);
    uint32_t v0 = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st8(out + i, 0xFF);
        v0 = channel[i] < 0xFF ? 1u : 0u;
        if (v0)
        {
            v0 = g.ld8(frame.at(0x10u + 4u * i));
            g.st8(out + i, static_cast<uint8_t>(v0));
        }
    }
    return ret(ctx, v0);
}
} // namespace fn_0022bc38

// ===== 0x22BD50 ClearSixteenWords (was 0022bd50_ClearSixteenWords.cpp) =====
// 0x22BD50 ClearSixteenWords(block): zeroes the 16 words at block+0..+0x3C (last first) and returns block.
#include "ps2x_decomp.h"
namespace fn_0022bd50 {
PS2X_DECOMP(0x22BD50, ClearSixteenWords, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t block = reg64(ctx, 4);
    for (int32_t i = 15; i >= 0; --i)
        g.st32(static_cast<uint32_t>(block) + 4u * static_cast<uint32_t>(i), 0);
    setReg(ctx, 5, 0xFFFFFFFFu);
    setReg(ctx, 3, static_cast<uint32_t>(block) - 4u);
    setReg64(ctx, 2, block);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022bd50

// ===== 0x22BD80 Expand4Bytes (was 0022bd80_Expand4Bytes.cpp) =====
// 0x22BD80 Expand4Bytes(p): looks up each of the 4 bytes at p (shifted right by 8 - the value at gp-0x7C08) in the
// 64-bit table at 0x702E70 and merges them: (t[b0] << 3) | (t[b1] << 2) | (t[b2] << 1) | t[b3]. 64-bit result.
#include "ps2x_decomp.h"
namespace fn_0022bd80 {
PS2X_DECOMP(0x22BD80, Expand4Bytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint32_t shift = (8u - g.ld32(reg(ctx, 28) - 0x7C08u)) & 31u;
    auto t = [&](uint32_t i) { return g.ld64(0x702E70u + ((g.ld8(p + i) >> shift) << 3)); };
    setReg64(ctx, 2, (t(0) << 3) | (t(1) << 2) | (t(2) << 1) | t(3));
    retVoid(ctx);
}
} // namespace fn_0022bd80

// ===== 0x22BE00 InsertTrieNode22BE00 (was 0022be00_InsertTrieNode22BE00.cpp) =====
// 0x22BE00 InsertTrieNode(owner, node, key, depth): walks depth levels of a 16-way tree, one key nibble per level
// (low nibble first; children at node+0x1C). A missing child is taken from owner's free list (+0x4004;
// RwFreeListAlloc, hint 0x30411) and its children cleared (0x22BD50); a new last-level node also gets
// 0x22B6B8. Returns the node reached.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022be00 {
PS2X_DECOMP(0x22BE00, InsertTrieNode22BE00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint32_t owner = arg(ctx, 0);
    uint32_t node = arg(ctx, 1);
    uint64_t key = reg64(ctx, 6), depth = reg64(ctx, 7);
    while (depth != 0) {
        const uint32_t nibble = static_cast<uint32_t>(key) & 0xFu;
        const uint32_t children = node + 0x1Cu;
        const uint32_t slot = children + (nibble << 2);
        if (g.ld32(slot) == 0) {
            const uint32_t child = call(rdram, ctx, runtime,
                                        g.ld32(rw_engine::kFreeListAlloc),
                                        {g.ld32(owner + 0x4004u), 0x30411u});
            g.st32(slot, child);
            call(rdram, ctx, runtime, 0x22BD50u, {child + 0x1Cu});
            if (depth == 1)
                call(rdram, ctx, runtime, 0x22B6B8u, {child});
        }
        key >>= 4;
        depth = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(depth) - 1u)));
        node = g.ld32(children + (nibble << 2));
    }
    return ret(ctx, node);
}
} // namespace fn_0022be00

// ===== 0x22BEF0 AccumulateImageColors22BEF0 (was 0022bef0_AccumulateImageColors22BEF0.cpp) =====
// 0x22BEF0 AccumulateImageColors22BEF0(tree, image, f12 weight): adds every pixel of an image (+4 width, +8 height,
// +0xC depth, +0x10 stride, +0x14 pixels, +0x18 palette) to the colour tree used for palette building: for 4- and
// 8-bit images the byte picks a palette colour, for 32-bit ones the pixel is the colour; each colour goes through
// 0x22BD80, finds its node with 0x22BE00(tree, [tree+0x4000], that, [gp-0x7C08]) and is added there with
// 0x22B6E0(node, colour, weight). Other depths do nothing. (v0 is left as the game leaves it.)
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022bef0 {
PS2X_DECOMP(0x22BEF0, AccumulateImageColors22BEF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tree = arg(ctx, 0), image = arg(ctx, 1), gp = reg(ctx, 28);
    const float weight = ctx->f[12];
    Frame frame(ctx, 0xC0);
    const int saved[] = {21, 23, 16, 17, 18, 19, 20, 22, 30};
    const uint32_t at[] = {0x50, 0x30, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x40, 0x20};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    g.stf(frame.at(0xB0), ctx->f[20]);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const float savedF20 = ctx->f[20];
    ctx->f[20] = weight;
    g.st32(frame.at(0), g.ld32(image + 0x10u));
    const uint32_t depth = g.ld32(image + 0xCu), palette = g.ld32(image + 0x18u);
    uint32_t row = g.ld32(image + 0x14u), rows = g.ld32(image + 8u);
    auto addColour = [&](uint32_t colour)
    {
        const uint32_t key = call(rdram, ctx, runtime, 0x22BD80u, {colour});
        const uint32_t node = call(rdram, ctx, runtime, 0x22BE00u, {tree, g.ld32(tree + 0x4000u), key, g.ld32(gp - 0x7C08u)});
        ctx->f[12] = ctx->f[20];
        call(rdram, ctx, runtime, 0x22B6E0u, {node, colour});
    };
    uint32_t v0;
    if (depth == 4 || depth == 8 || depth == 32)
    {
        for (; rows != 0; --rows)
        {
            const uint32_t next = row + g.ld32(frame.at(0));
            uint32_t pixel = row;
            for (uint32_t columns = g.ld32(image + 4u); columns != 0; --columns)
            {
                if (depth == 32)
                {
                    addColour(pixel);
                    pixel += 4u;
                }
                else
                    addColour(palette + (static_cast<uint32_t>(g.ld8(pixel++)) << 2));
            }
            row = next;
        }
        v0 = 0;
    }
    else
        v0 = static_cast<int32_t>(depth) < 9 ? 4u : 0x20u; // the constant of the last depth test
    ctx->f[20] = savedF20;
    return ret(ctx, v0);
}
} // namespace fn_0022bef0

// ===== 0x22C0A8 MarkColorTreeBox22C0A8 (was 0022c0a8_MarkColorTreeBox22C0A8.cpp) =====
// 0x22C0A8 MarkColorTreeBox22C0A8(node, cell, level, box, value): walks a 16-way colour tree (4 channels, one bit
// each per level). The cell (4 ints at cell) spans 1 << level in every channel. If node is NULL, or the cell does
// not overlap the box (mins at box+0 ... +0xC, maxes at +0x10 ... +0x1C, compared strictly), nothing happens;
// on overlap a leaf (level 0) gets value in its byte at +0x18, and any other node recurses into its 16 children
// (+0x1C, child i takes the half cell picked by bits 3, 2, 1, 0 of i for channels 0 ... 3).
// v0 is left as the game leaves it (the last value it computed).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022c0a8 {
PS2X_DECOMP(0x22C0A8, MarkColorTreeBox22C0A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));

    const uint32_t node = arg(ctx, 0), cell = arg(ctx, 1), box = arg(ctx, 3);
    const uint32_t level = arg(ctx, 2);
    const uint64_t value = reg64(ctx, 8);
    const bool leaf = reg64(ctx, 6) == 0;
    if (node == 0)
        return retVoid(ctx);

    const uint32_t size = 1u << (level & 31);
    uint32_t lo[4], hi[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        lo[i] = g.ld32(cell + 4u * i);
        hi[i] = lo[i] + size;
        g.st32(frame.at(4u * i), lo[i]);
        g.st32(frame.at(0x10u + 4u * i), hi[i]);
    }
    for (uint32_t i = 0; i < 4; ++i)
        if (static_cast<int32_t>(hi[i] - g.ld32(box + 4u * i)) <= 0)
            return ret(ctx, hi[3]);
    const uint32_t boxMax0 = g.ld32(box + 0x10u);
    for (uint32_t i = 0; i < 4; ++i)
        if (static_cast<int32_t>(lo[i] - g.ld32(box + 0x10u + 4u * i)) >= 0)
            return ret(ctx, boxMax0);
    if (leaf)
    {
        g.st8(node + 0x18u, static_cast<uint8_t>(value));
        return ret(ctx, boxMax0);
    }
    const uint32_t childLevel = level - 1u;
    const uint32_t child = frame.at(0x20);
    for (uint32_t i = 0; i < 16; ++i)
    {
        for (uint32_t c = 0; c < 4; ++c)
            g.st32(child + 4u * c, g.ld32(cell + 4u * c) + (((i >> (3 - c)) & 1u) << (childLevel & 31)));
        setReg64(ctx, 8, value);
        setReg(ctx, 9, g.ld32(child + 0xCu));
        call(rdram, ctx, runtime, 0x22C0A8u, {g.ld32(node + 0x1Cu + 4u * i), child, childLevel, box});
    }
    return ret(ctx, 0);
}
} // namespace fn_0022c0a8

// ===== 0x22C270 Call22C0A8WithEmptyRecord (was 0022c270_Call22C0A8WithEmptyRecord.cpp) =====
// 0x22C270 Call22C0A8WithEmptyRecord(a, b, c): 0x22C0A8(a, &record, the word at gp-0x7C08, b, c), record a cleared
// 16-byte stack record. Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_0022c270 {
PS2X_DECOMP(0x22C270, Call22C0A8WithEmptyRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t record = stackFrame.at(0);
    g.st64(stackFrame.at(0x10), reg64(ctx, 31)); // the saved ra right after the record, as the game leaves it
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(record + i * 4, 0);
    const uint64_t b = reg64(ctx, 5), c = reg64(ctx, 6);
    setReg64(ctx, 8, c);
    setReg64(ctx, 7, b);
    setReg(ctx, 6, g.ld32(reg(ctx, 28) - 0x7C08u));
    setReg(ctx, 5, record);
    call(rdram, ctx, runtime, 0x22C0A8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022c270

// ===== 0x22C2A8 FillColorTreeBox22C2A8 (was 0022c2a8_FillColorTreeBox22C2A8.cpp) =====
// 0x22C2A8 FillColorTreeBox22C2A8(node, cell, level, box, value): like 0x22C0A8 for the 16-way colour tree, but a
// cell that lies wholly inside the box (mins at box+0 ... +0xC, maxes at +0x10 ... +0x1C, inclusive) is handed to
// 0x22B9B8(value, value, node) and not walked further; a cell that only overlaps recurses into its 16 children
// while level > 0. Nothing happens for a NULL node or a cell outside the box.
// v0 is left as the game leaves it (the last difference it computed, or the callee's result).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022c2a8 {
PS2X_DECOMP(0x22C2A8, FillColorTreeBox22C2A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xD0);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[30], 16);
    std::memcpy(mem(rdram, frame.at(0xC0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[23], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));

    const uint32_t node = arg(ctx, 0), cell = arg(ctx, 1), box = arg(ctx, 3);
    const uint32_t level = arg(ctx, 2);
    const int64_t level64 = static_cast<int64_t>(reg64(ctx, 6));
    const uint64_t value = reg64(ctx, 8);
    if (node == 0)
        return retVoid(ctx);

    const uint32_t size = 1u << (level & 31);
    uint32_t lo[4], hi[4], boxMin[4], boxMax[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        lo[i] = g.ld32(cell + 4u * i);
        hi[i] = lo[i] + size;
        boxMin[i] = g.ld32(box + 4u * i);
        g.st32(frame.at(4u * i), lo[i]);
        g.st32(frame.at(0x10u + 4u * i), hi[i]);
    }
    for (uint32_t i = 0; i < 4; ++i)
        if (static_cast<int32_t>(hi[i] - boxMin[i]) <= 0)
            return ret(ctx, hi[3] - boxMin[3]);
    for (uint32_t i = 0; i < 4; ++i)
        boxMax[i] = g.ld32(box + 0x10u + 4u * i);
    for (uint32_t i = 0; i < 4; ++i)
        if (static_cast<int32_t>(lo[i] - boxMax[i]) >= 0)
            return ret(ctx, lo[3] - boxMax[3]);

    // wholly inside?
    uint32_t last = lo[3] - boxMin[3];
    bool inside = true;
    for (uint32_t i = 0; i < 4 && inside; ++i)
        inside = static_cast<int32_t>(lo[i] - boxMin[i]) >= 0;
    if (inside)
    {
        last = boxMax[3] - hi[3];
        for (uint32_t i = 0; i < 4 && inside; ++i)
            inside = static_cast<int32_t>(boxMax[i] - hi[i]) >= 0;
    }
    if (inside)
    {
        setReg(ctx, 7, lo[2]);
        setReg64(ctx, 8, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(lo[1]))));
        setReg64(ctx, 9, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(lo[0]))));
        setReg64(ctx, 2, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(last))));
        setReg64(ctx, 4, value);
        setReg64(ctx, 5, value);
        setReg(ctx, 6, node);
        call(rdram, ctx, runtime, 0x22B9B8u);
        return retVoid(ctx);
    }
    if (level64 <= 0)
        return ret(ctx, last);
    const uint32_t childLevel = level - 1u;
    const uint32_t child = frame.at(0x20);
    for (uint32_t i = 0; i < 16; ++i)
    {
        for (uint32_t c = 0; c < 4; ++c)
            g.st32(child + 4u * c, g.ld32(cell + 4u * c) + (((i >> (3 - c)) & 1u) << (childLevel & 31)));
        setReg64(ctx, 8, value);
        setReg(ctx, 9, g.ld32(child + 0xCu));
        call(rdram, ctx, runtime, 0x22C2A8u, {g.ld32(node + 0x1Cu + 4u * i), child, childLevel, box});
    }
    return ret(ctx, 0);
}
} // namespace fn_0022c2a8

// ===== 0x22C4E0 Call22C2A8AfterSetup (was 0022c4e0_Call22C2A8AfterSetup.cpp) =====
// 0x22C4E0 Call22C2A8AfterSetup(a, b, c): 0x22B6B8(a, b, c); then 0x22C2A8(b, &record, the word at gp-0x7C08, c, a),
// record a cleared 16-byte stack record. Returns a (the whole register).
#include "ps2x_decomp.h"
namespace fn_0022c4e0 {
PS2X_DECOMP(0x22C4E0, Call22C2A8AfterSetup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6);
    const uint32_t record = stackFrame.at(0);
    g.st64(stackFrame.at(0x10), reg64(ctx, 31)); // the saved ra right after the record, as the game leaves it
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(record + i * 4, 0);
    call(rdram, ctx, runtime, 0x22B6B8u);
    setReg(ctx, 6, g.ld32(reg(ctx, 28) - 0x7C08u));
    setReg64(ctx, 4, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, a);
    setReg(ctx, 5, record);
    call(rdram, ctx, runtime, 0x22C2A8u);
    setReg64(ctx, 2, a);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022c4e0

// ===== 0x22C548 SearchClosestStep22C548 (was 0022c548_SearchClosestStep22C548.cpp) =====
// 0x22C548 SearchClosestStep22C548(context, record, index, out, limits): a binary search over record word index
// (low bound) .. word index + 4 (high bound) on a local copy of the 32-byte record. Each step puts the middle value
// in the copy, builds a candidate from it (0x22C4E0(sp+0x20, context, copy)) and measures it (0x22BB08(sp+0x40,
// limits, candidate)); a zero first float of either result moves the low / high bound, otherwise a distance sum
// (+0x14 of both) below the best so far (starting at limits+0x14) is kept in out[index], and the bound moves toward
// the smaller of the two. Returns the best distance in f0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0022c548 {
PS2X_DECOMP(0x22C548, SearchClosestStep22C548, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t context = arg(ctx, 0), record = arg(ctx, 1), index = arg(ctx, 2), out = arg(ctx, 3),
                   limits = arg(ctx, 4);
    Frame frame(ctx, 0x100);
    const int saved[] = {21, 23, 16, 17, 18, 19, 20, 22};
    const uint32_t at[] = {0x90, 0x70, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x80};
    for (int i = 0; i < 8; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    g.stf(frame.at(0xF8), ctx->f[21]);
    g.stf(frame.at(0xF0), ctx->f[20]);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    float best = g.ldf(limits + 0x14u);
    const uint32_t slot = 4u * index;
    int32_t low = static_cast<int32_t>(g.ld32(record + slot)), high = static_cast<int32_t>(g.ld32(record + slot + 0x10u));
    const uint32_t copy = frame.at(0), candidate = frame.at(0x20), measure = frame.at(0x40);
    uint64_t words[4];
    for (uint32_t i = 0; i < 4; ++i)
        words[i] = g.ldu64(record + 8u * i);
    for (uint32_t i = 0; i < 4; ++i)
        g.st64(copy + 8u * i, words[i]);
    setReg64(ctx, 8, words[2]); // t0 / t1 still hold the last two copied doublewords
    setReg64(ctx, 9, words[3]);
    if (high - low < 2)
    {
        ctx->f[0] = best;
        return ret(ctx, 1);
    }
    ctx->f[20] = best;
    while (high - low >= 2)
    {
        const int32_t mid = low + ((high - low) >> 1);
        g.st32(copy + 0x10u + slot, static_cast<uint32_t>(mid));
        call(rdram, ctx, runtime, 0x22C4E0u, {candidate, context, copy});
        call(rdram, ctx, runtime, 0x22BB08u, {measure, limits, candidate});
        ctx->f[21] = 0.0f;
        if (eq_s(g.ldf(candidate), 0.0f))
        {
            low = mid;
            continue;
        }
        if (eq_s(g.ldf(measure), 0.0f))
        {
            high = mid;
            continue;
        }
        const float sum = add_s(g.ldf(candidate + 0x14u), g.ldf(measure + 0x14u));
        if (lt_s(sum, best))
        {
            g.st32(out + slot, g.ld32(copy + 0x10u + slot));
            best = sum;
            ctx->f[20] = best;
        }
        if (lt_s(g.ldf(candidate + 0x14u), g.ldf(measure + 0x14u)))
            low = mid;
        else
            high = mid;
    }
    ctx->f[0] = best;
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    return ret(ctx, static_cast<uint32_t>((high - low) >> 1)); // the loop test's delay slot already halved it
}
} // namespace fn_0022c548

// ===== 0x22C6E0 PickNearestOfFour22C6E0 (was 0022c6e0_PickNearestOfFour22C6E0.cpp) =====
// 0x22C6E0 PickNearestOfFour22C6E0(a0, limits, src, dst): asks 0x22C548 for four distances (index 0-3, with a byte
// scratch at sp+0x10 and the limits pointer in t0), keeps the first smallest one and, when it is below the float at
// limits+0x14, copies the 32-byte record src to dst (unaligned), then writes the chosen index's scratch byte into
// dst word i and src word 4+i. Returns 1 then, else 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0022c6e0 {
PS2X_DECOMP(0x22C6E0, PickNearestOfFour22C6E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4), limits = reg64(ctx, 5), src = reg64(ctx, 6), dst = reg64(ctx, 7);
    Frame frame(ctx, 0x80);
    // the game's own frame holds what its prologue saved (0x22C548 gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t scratch = frame.at(0x10);
    float distance[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, src);
        setReg64(ctx, 6, i);
        setReg64(ctx, 7, scratch);
        setReg64(ctx, 8, limits);
        call(rdram, ctx, runtime, 0x22C548u, {});
        distance[i] = ctx->f[0];
        g.stf(frame.at(4 * i), distance[i]);
    }
    uint32_t best = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        ctx->f[1] = g.ldf(frame.at(4 * i));
        ctx->f[0] = g.ldf(frame.at(4 * best));
        if (lt_s(ctx->f[1], ctx->f[0]))
            best = i;
    }
    const uint32_t lim = static_cast<uint32_t>(limits), s = static_cast<uint32_t>(src), d = static_cast<uint32_t>(dst);
    ctx->f[0] = g.ldf(lim + 0x14u);
    ctx->f[1] = g.ldf(frame.at(4 * best));
    if (!lt_s(ctx->f[1], ctx->f[0]))
        return ret(ctx, 0);
    const uint32_t chosen = g.ld8(scratch + 4 * best);
    uint64_t record[4];
    for (uint32_t i = 0; i < 4; ++i)
        record[i] = g.ldu64(s + 8 * i);
    for (uint32_t i = 0; i < 4; ++i)
        g.stu64(d + 8 * i, record[i]);
    g.st32(d + 4 * best, chosen);
    g.st32(s + 4 * best + 0x10u, chosen);
    return ret(ctx, 1);
}
} // namespace fn_0022c6e0

// ===== 0x22C858 ColorTreeAdd22C858 (was 0022c858_ColorTreeAdd22C858.cpp) =====
// 0x22C858 ColorTreeAdd22C858(node, rgba, depth): with a node and depth > 0, the node's sums are cleared
// (0x22B6B8) and each of its 16 children (+0x1C) is visited with the colour moved by one step per bit of the
// child's index (bit 3 to red, 2 green, 1 blue, 0 alpha; the step is 1 << (depth - (global gp-0x7C08 - 7)),
// bytes wrap) and depth - 1; each child that gives a node back is merged into this one (0x22B9B8). At depth 0
// or below the colour is added to the node (0x22B868). Gives the node (0 when there is none).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022c858 {
PS2X_DECOMP(0x22C858, ColorTreeAdd22C858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    // the game's s0-s6 are kept in the registers too (the callees save them where later reads can see them);
    // the caller's values come back from the frame on return
    struct Restore
    {
        uint8_t *rdram;
        R5900Context *ctx;
        uint32_t base;
        ~Restore()
        {
            static const uint32_t kAt[7] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20};
            for (int i = 0; i < 7; ++i)
                std::memcpy(&ctx->r[16 + i], ps2x_decomp::mem(rdram, base + kAt[i]), 16);
        }
    } restoreSaved{rdram, ctx, frame.at(0)};
    auto keep = [&](int s, uint32_t v) { setReg(ctx, 16 + s, v); };
    const uint32_t node = arg(ctx, 0), rgba = arg(ctx, 1);
    const int32_t depth = static_cast<int32_t>(arg(ctx, 2));
    keep(0, rgba);
    keep(3, node);
    keep(4, static_cast<uint32_t>(depth));
    keep(5, 0);
    if (node == 0)
        return ret(ctx, 0);
    keep(5, node);
    if (depth <= 0)
    {
        call(rdram, ctx, runtime, 0x22B868u, {node, rgba});
        return ret(ctx, node);
    }

    keep(1, 0);
    call(rdram, ctx, runtime, 0x22B6B8u, {node});
    keep(6, static_cast<uint32_t>(depth - 1));
    const uint32_t shifted = frame.at(0);
    for (uint32_t i = 0; i < 16u; ++i)
    {
        keep(1, i);
        keep(2, node + 0x1Cu + 4u * i);
        const uint32_t shift = (static_cast<uint32_t>(depth) - (g.ld32(reg(ctx, 28) - 0x7C08u) - 7u)) & 31u;
        const uint32_t r = g.ld8(rgba) + (((i >> 3) & 1u) << shift);
        const uint32_t gr = g.ld8(rgba + 1u) + (((i >> 2) & 1u) << shift);
        const uint32_t b = g.ld8(rgba + 2u) + (((i >> 1) & 1u) << shift);
        const uint32_t a = g.ld8(rgba + 3u) + ((i & 1u) << shift);
        g.st8(shifted, static_cast<uint8_t>(r));
        g.st8(shifted + 1u, static_cast<uint8_t>(gr));
        g.st8(shifted + 2u, static_cast<uint8_t>(b));
        g.st8(shifted + 3u, static_cast<uint8_t>(a));
        // a3 / t0-t2 hold the moved bytes (a callee's fake sees them)
        const uint32_t child = call(rdram, ctx, runtime, 0x22C858u,
                                    {g.ld32(node + 0x1Cu + 4u * i), shifted, static_cast<uint32_t>(depth - 1), r, a, gr, b});
        if (child != 0)
            call(rdram, ctx, runtime, 0x22B9B8u, {node, node, child});
    }
    return ret(ctx, node);
}
} // namespace fn_0022c858

// ===== 0x22C990 CountTreeLeaves (was 0022c990_CountTreeLeaves.cpp) =====
// 0x22C990 CountTreeLeaves(node, depth): counts the leaves of a 16-way tree. A NULL node counts 0; at depth <= 0 a
// node counts 1; otherwise the sum over its 16 children (the words at node+0x1C..+0x58) at depth - 1.
#include "ps2x_decomp.h"
namespace fn_0022c990 {
PS2X_DECOMP(0x22C990, CountTreeLeaves, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint32_t node = arg(ctx, 0);
    const int64_t depth = static_cast<int64_t>(reg64(ctx, 5));
    if (node == 0)
        return ret(ctx, 0);
    if (depth <= 0)
        return ret(ctx, 1);
    const uint32_t childDepth = static_cast<uint32_t>(depth) - 1;
    uint32_t total = 0;
    for (uint32_t i = 0; i < 16; ++i)
        total += call(rdram, ctx, runtime, 0x22C990u, {g.ld32(node + 0x1C + i * 4), childDepth});
    ret(ctx, total);
}
} // namespace fn_0022c990

// ===== 0x22CA10 PaletteTreeAssignIndices (was 0022ca10_PaletteTreeAssignIndices.cpp) =====
// 0x22CA10 PaletteTreeAssignIndices(node, palette, index, depth) (RenderWare palette quantizer): gives each node at
// the given depth below node (16 children at +0x1C) the next palette index: at depth 0 (or below) the node's
// colour goes into palette entry index (0x22BC38(palette + index*4, node)), the node remembers its index (byte
// +0x18) and index + 1 is returned; deeper, the children are done in order. A NULL node returns index unchanged.
#include "ps2x_decomp.h"
namespace fn_0022ca10 {
PS2X_DECOMP(0x22CA10, PaletteTreeAssignIndices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t node = arg(ctx, 0);
    const uint64_t palette = reg64(ctx, 5);
    uint64_t index = reg64(ctx, 6);
    const int64_t depth = static_cast<int64_t>(reg64(ctx, 7));
    if (node == 0)
    {
        setReg64(ctx, 2, index);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (depth > 0)
    {
        for (uint32_t child = node + 0x1Cu, left = 16; left != 0; child += 4u, --left)
        {
            setReg(ctx, 4, g.ld32(child));
            setReg64(ctx, 5, palette);
            setReg64(ctx, 6, index);
            setReg(ctx, 7, static_cast<uint32_t>(depth) - 1u);
            call(rdram, ctx, runtime, 0x22CA10u);
            index = reg64(ctx, 2);
        }
        setReg64(ctx, 2, index);
        ctx->pc = reg(ctx, 31);
        return;
    }
    setReg(ctx, 4, static_cast<uint32_t>(palette) + (static_cast<uint32_t>(index) << 2));
    setReg(ctx, 5, node);
    call(rdram, ctx, runtime, 0x22BC38u);
    g.st8(node + 0x18u, static_cast<uint8_t>(index));
    return ret(ctx, static_cast<uint32_t>(index) + 1u);
}
} // namespace fn_0022ca10

// ===== 0x22CAB8 TrieNodeLookup (was 0022cab8_TrieNodeLookup.cpp) =====
// 0x22CAB8 TrieNodeLookup(node, key, depth): walks down a 16-way tree one nibble of key at a time (lowest nibble
// first; children at +0x1C, 16 words) for depth levels and returns the byte at +0x18 of the node it ends on.
// The game does this by calling itself once per level; this is the same walk as a loop.
#include "ps2x_decomp.h"
namespace fn_0022cab8 {
PS2X_DECOMP(0x22CAB8, TrieNodeLookup, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t node = arg(ctx, 0);
    uint64_t key = reg64(ctx, 5);
    uint64_t depth = reg64(ctx, 6); // the first test is on the whole register, then it counts down in 32 bits
    while (depth != 0)
    {
        node = g.ld32(node + 0x1Cu + static_cast<uint32_t>(key & 0xF) * 4u);
        key >>= 4;
        depth = sext(static_cast<uint32_t>(depth) - 1u);
    }
    ret(ctx, g.ld8(node + 0x18u));
}
} // namespace fn_0022cab8

// ===== 0x22CB00 PaletteQuantize22CB00 (was 0022cb00_PaletteQuantize22CB00.cpp) =====
// 0x22CB00 PaletteQuantize22CB00(palette, count, quant) (RenderWare's palette quantiser: picks up to count colours
// for the colour tree at quant + 0x4000, the tree depth at gp - 0x7C08). A zero colour is added to the tree
// (0x22C858(tree, &zero, depth)) and the count palette entries are cleared. When the tree has no more than count
// leaves (0x22C990), they are numbered straight into the palette (0x22CA10(tree, palette, 0, depth)) and that
// leaf count is returned.
// Otherwise boxes are cut (median cut): box 0 (quant + 0, 0x20 bytes: four minimums 0, four sizes 1 << depth) gets
// its stats (0x22C4E0(quant + 0x2400 + 0x1C * i, tree, box)), its error at +0x14 of those stats copied to the
// error list at quant + 0x2000. Then for each new box i from 1 up to count: the box with the largest error so far
// (the first of equals, only errors above 0) is split into itself and box i (0x22C6E0); both get new stats and
// errors. A box that would not split gets error 0 and the same i is tried again; when no box has an error above 0 the
// cutting stops. Each box is then turned into its palette colour (0x22C270(tree, box, i), 0x22BC38(&palette[i],
// stats)). Returns count.
// PS2RECOMP-QUIRK: the error compare (c.lt.s) follows IEEE rules as PS2Recomp does (NaN never larger, denormals
// not 0); the EE FPU has no NaN / denormals.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022cb00 {
PS2X_DECOMP(0x22CB00, PaletteQuantize22CB00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kSave[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7, fp
    auto saved = [](int i) { return i < 8 ? 16 + i : 30; };
    const uint32_t palette = reg(ctx, 4), quant = reg(ctx, 6);
    const uint32_t zero = frame.at(0), paletteAt = frame.at(0x10), countAt = frame.at(0x14), resultAt = frame.at(0x18);
    g.st32(countAt, reg(ctx, 5));
    g.st32(paletteAt, palette);
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[saved(i)], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    setReg64(ctx, 18, reg64(ctx, 6));
    const uint32_t gp = reg(ctx, 28);
    auto depth = [&]() { return g.ld32(gp - 0x7C08u); };
    auto tree = [&]() { return g.ld32(quant + 0x4000u); };
    auto count = [&]() { return static_cast<int32_t>(g.ld32(countAt)); };
    const uint32_t errors = quant + 0x2000u, stats = quant + 0x2400u;
    auto box = [&](int32_t i) { return quant + 32u * static_cast<uint32_t>(i); };
    auto statsOf = [&](int32_t i) { return stats + 0x1Cu * static_cast<uint32_t>(i); };

    call(rdram, ctx, runtime, 0x3124F4u, {zero, 0, 4});
    call(rdram, ctx, runtime, 0x22C858u, {tree(), zero, depth()});
    if (count() > 0)
    {
        uint32_t p = g.ld32(paletteAt);
        for (int32_t n = count(); n != 0; --n, p += 4u)
            for (uint32_t k = 0; k < 4; ++k)
                g.st8(p + k, 0);
        s(1, 0);
    }
    g.st32(resultAt, g.ld32(countAt));
    const int32_t leaves = static_cast<int32_t>(call(rdram, ctx, runtime, 0x22C990u, {tree(), depth()}));
    if (!(static_cast<int32_t>(g.ld32(resultAt)) < leaves)) // room for every leaf
    {
        g.st32(resultAt, static_cast<uint32_t>(leaves));
        call(rdram, ctx, runtime, 0x22CA10u, {tree(), g.ld32(paletteAt), 0, depth()});
    }
    else
    {
        g.st32(quant, 0);
        for (uint32_t k = 1; k < 4; ++k)
            g.st32(quant + 4u * k, 0);
        for (uint32_t k = 0; k < 4; ++k)
            g.st32(quant + 0x10u + 4u * k, 1u << (depth() & 31u));
        s(1, 1);
        setReg(ctx, 7, 1u << (depth() & 31u)); // a3: what the last sllv left
        call(rdram, ctx, runtime, 0x22C4E0u, {stats, tree(), quant});
        float f0;
        std::memcpy(&f0, &rdram[stats + 0x14u], 4);
        ctx->f[0] = f0;
        std::memcpy(&rdram[errors], &f0, 4);

        int32_t i = 1;
        if (i < static_cast<int32_t>(g.ld32(resultAt)))
        {
            g.st32(frame.at(0x1C), stats + 0x14u);
            setReg64(ctx, 30, sext(errors));
            for (;;)
            {
                s(5, 0xFFFFFFFFu);
                int32_t worst = -1; // the first box with the largest error above 0
                float most = 0.0f;
                for (int32_t k = 0; k < i; ++k)
                {
                    float e;
                    std::memcpy(&e, &rdram[errors + 4u * static_cast<uint32_t>(k)], 4);
                    ctx->f[0] = e;
                    if (most < e)
                    {
                        most = e;
                        worst = k;
                    }
                }
                ctx->f[1] = most;
                s(5, static_cast<uint32_t>(worst));
                s(7, 0x1C);
                if (worst == -1)
                    break;
                s(3, box(worst));
                s(6, 0x1Cu * static_cast<uint32_t>(worst));
                s(4, box(i));
                s(0, statsOf(worst));
                if (call(rdram, ctx, runtime, 0x22C6E0u, {tree(), statsOf(worst), box(worst), box(i)}) == 0)
                {
                    g.st32(errors + 4u * static_cast<uint32_t>(worst), 0); // will not split: try i again
                    --i;
                    s(1, static_cast<uint32_t>(i));
                }
                else
                {
                    call(rdram, ctx, runtime, 0x22C4E0u, {statsOf(worst), tree(), box(worst)});
                    s(0, 0x1Cu * static_cast<uint32_t>(i));
                    call(rdram, ctx, runtime, 0x22C4E0u, {statsOf(i), tree(), box(i)});
                    float e;
                    std::memcpy(&e, &rdram[statsOf(worst) + 0x14u], 4);
                    std::memcpy(&rdram[errors + 4u * static_cast<uint32_t>(worst)], &e, 4);
                    s(0, statsOf(i) + 0x14u);
                    std::memcpy(&e, &rdram[statsOf(i) + 0x14u], 4);
                    ctx->f[0] = e;
                    std::memcpy(&rdram[errors + 4u * static_cast<uint32_t>(i)], &e, 4);
                }
                ++i;
                s(1, static_cast<uint32_t>(i));
                if (!(i < count()))
                    break;
            }
            s(5, 0xFFFFFFFFu);
        }

        s(1, 0);
        if (count() > 0)
        {
            uint32_t entry = g.ld32(paletteAt);
            for (int32_t k = 0; k < count(); ++k, entry += 4u)
            {
                s(4, entry);
                s(3, statsOf(k));
                s(0, box(k) + 0x20u);
                call(rdram, ctx, runtime, 0x22C270u, {tree(), box(k), static_cast<uint32_t>(k)});
                s(1, static_cast<uint32_t>(k + 1));
                call(rdram, ctx, runtime, 0x22BC38u, {entry, statsOf(k)});
                s(3, statsOf(k + 1));
            }
        }
    }
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[saved(i)], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    setReg(ctx, 2, g.ld32(resultAt));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022cb00

// ===== 0x22CDD0 ImageToPaletteIndices22CDD0 (was 0022cdd0_ImageToPaletteIndices22CDD0.cpp) =====
// 0x22CDD0 ImageToPaletteIndices22CDD0(dst, dstStride, dstDepth, one, quant, image) (RenderWare's quantiser: turns
// an image's pixels into palette indices). Each pixel's colour (0x22BD80, from the image's palette at +0x18 for an
// 8- or 4-bit image, one byte per pixel either way, or from the 32-bit pixel) is looked up in the colour tree
// (0x22CAB8(*(quant + 0x4000), colour, depth at gp - 0x7C08)). With dstDepth 4 and one == 1 the indices are packed
// two to a byte (even pixels the low nibble, odd ones the high nibble, the other nibble kept); otherwise one byte
// each. Image: +4 width, +8 height, +0xC depth, +0x10 stride, +0x14 pixels. Rows go from the image's pixels and dst,
// each moving on by its stride. A source depth other than 4 / 8 / 32 does nothing.
// v0 is what the game leaves there: -1 for no rows; after rows 0 (packed) or the last index (bytes), or a stride
// when the last row is empty; for an unknown depth 1, 4 or 0x20 (the compare left in it).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022cdd0 {
PS2X_DECOMP(0x22CDD0, ImageToPaletteIndices22CDD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kSave[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7, fp
    auto saved = [](int i) { return i < 8 ? 16 + i : 30; };
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[saved(i)], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[saved(i)], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    uint32_t dst = reg(ctx, 4);
    const uint32_t dstStride = reg(ctx, 5), dstDepth = reg(ctx, 6), one = reg(ctx, 7), quant = reg(ctx, 8);
    const uint64_t image64 = reg64(ctx, 9);
    const uint32_t image = static_cast<uint32_t>(image64);
    const uint32_t gp = reg(ctx, 28);
    setReg64(ctx, 30, image64);
    const uint32_t srcStride = g.ld32(image + 0x10u);
    g.st32(frame.at(0), dstStride);
    g.st32(frame.at(8), srcStride);
    g.st32(frame.at(4), quant);
    uint32_t src = g.ld32(image + 0x14u);

    const bool packed = dstDepth == 4u && one == 1u;
    const int32_t depth = static_cast<int32_t>(g.ld32(image + 0xCu));
    bool indexed;
    if (depth == 8)
        indexed = true;
    else if (depth < 9)
    {
        if (depth != 4)
            return finish(packed ? 1u : 4u);
        indexed = true;
    }
    else
    {
        if (depth != 0x20)
            return finish(0x20u);
        indexed = false;
    }

    const uint32_t palette = g.ld32(image + 0x18u);
    if (indexed)
        g.st32(frame.at(packed ? 0xCu : 0x10u), palette);
    uint32_t rowsLeft = g.ld32(image + 8u) - 1u;
    if (rowsLeft == 0xFFFFFFFFu)
        return finish(~0ull);
    s(7, 0xFFFFFFFFu);
    uint64_t v0 = 0;
    for (;;)
    {
        const uint32_t width = g.ld32(image + 4u);
        s(6, rowsLeft - 1u);
        s(5, src + srcStride);
        s(4, dst + dstStride);
        s(3, src);
        s(0, dst);
        v0 = indexed ? srcStride : dstStride; // what an empty row leaves in v0
        uint32_t from = src, to = dst;
        auto lookup = [&](uint32_t colourAt) // the colour, then its index
        {
            const uint64_t colour = (call(rdram, ctx, runtime, 0x22BD80u, {colourAt}), reg64(ctx, 2));
            if (!indexed)
                s(3, from);
            setReg64(ctx, 5, colour);
            setReg(ctx, 6, g.ld32(gp - 0x7C08u));
            setReg(ctx, 4, g.ld32(g.ld32(frame.at(4)) + 0x4000u));
            call(rdram, ctx, runtime, 0x22CAB8u);
            return reg64(ctx, 2);
        };
        if (packed)
        {
            s(1, width);
            s(2, 0);
            for (uint32_t n = 0; n < width; ++n)
            {
                uint32_t colourAt;
                if (indexed)
                {
                    colourAt = g.ld32(frame.at(0xC)) + 4u * g.ld8(from);
                    s(3, ++from);
                }
                else
                {
                    colourAt = from;
                    from += 4u;
                }
                const uint32_t index = static_cast<uint32_t>(lookup(colourAt));
                const uint8_t old = g.ld8(to);
                if (n & 1u)
                {
                    g.st8(to, static_cast<uint8_t>((old & 0xFu) | ((index & 0xFu) << 4)));
                    s(0, ++to);
                }
                else
                    g.st8(to, static_cast<uint8_t>((old & 0xF0u) | (index & 0xFu)));
                s(2, n + 1u);
                v0 = 0;
            }
        }
        else
        {
            uint32_t left = width - 1u;
            s(1, left);
            if (left != 0xFFFFFFFFu)
                s(2, 0xFFFFFFFFu);
            while (left != 0xFFFFFFFFu)
            {
                s(1, --left);
                uint32_t colourAt;
                if (indexed)
                {
                    colourAt = g.ld32(frame.at(0x10)) + 4u * g.ld8(from);
                    s(3, ++from);
                }
                else
                {
                    colourAt = from;
                    from += 4u;
                }
                v0 = lookup(colourAt);
                g.st8(to, static_cast<uint8_t>(v0));
                s(0, ++to);
            }
        }
        src += srcStride;
        dst += dstStride;
        if (rowsLeft-- == 0)
            break;
    }
    finish(v0);
}
} // namespace fn_0022cdd0

// ===== 0x22D1C0 PalQuantInit22D1C0 (was 0022d1c0_PalQuantInit22D1C0.cpp) =====
// 0x22D1C0 PalQuantInit22D1C0(pq) (RenderWare palette quantizer init): with depth = the word at gp-0x7C08, fills the
// 1 << depth doublewords at 0x702E70: entry i gets, for each set bit b of i (b below depth), bit 4 * (depth - 1 - b)
// (shift amounts taken mod 32, as sllv does; each value sign-extended as the game's 32-bit ORs are). Then creates
// the node free list (0x24C310 RwFreeListCreate(0x5C, 0x400, 4, hint 0x30411)) at pq+0x4004, takes the root node from
// it (RwFreeListAlloc) into pq+0x4000 and clears the root's children (0x22BD50(root + 0x1C)). Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022d1c0 {
PS2X_DECOMP(0x22D1C0, PalQuantInit22D1C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t pq = arg(ctx, 0);
    const uint32_t depth = g.ld32(reg(ctx, 28) - 0x7C08u);
    const auto sllv1 = [](uint32_t shift) {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(1u << (shift & 31u))));
    };
    const uint64_t count = sllv1(depth); // compared unsigned against the 64-bit index, as sltu does
    for (uint64_t i = 0; i < count; ++i)
    {
        uint64_t spread = 0;
        for (uint32_t bit = 0; depth != 0 && bit < depth; ++bit)
            if (i & sllv1(bit))
                spread |= sllv1((depth - (bit + 1)) << 2);
        g.st64(0x702E70u + static_cast<uint32_t>(i) * 8u, spread);
    }
    const uint32_t freeList = call(rdram, ctx, runtime, 0x24C310u, {0x5Cu, 0x400u, 4u, 0x30411u});
    g.st32(pq + 0x4004u, freeList);
    const uint32_t root = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {freeList, 0x30411u});
    g.st32(pq + 0x4000u, root);
    call(rdram, ctx, runtime, 0x22BD50u, {root + 0x1Cu});
    return ret(ctx, 1);
}
} // namespace fn_0022d1c0

// ===== 0x22D2A8 FreeTreeNode22D2A8 (was 0022d2a8_FreeTreeNode22D2A8.cpp) =====
// 0x22D2A8 FreeTreeNode22D2A8(owner, node, depth) (16-way tree): frees a node and, above depth 0, its 16 children
// (+0x1C..) first, each one level down; nodes go back to the owner's free list (+0x4004, RwFreeListFree). NULL
// does nothing.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0022d2a8 {
PS2X_DECOMP(0x22D2A8, FreeTreeNode22D2A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t owner = arg(ctx, 0), node = arg(ctx, 1);
    const int32_t depth = static_cast<int32_t>(arg(ctx, 2));
    if (node == 0)
        return retVoid(ctx);
    if (depth > 0)
    {
        for (uint32_t i = 0; i < 16; ++i)
            call(rdram, ctx, runtime, 0x22D2A8u, {owner, g.ld32(node + 0x1Cu + 4u * i), static_cast<uint32_t>(depth - 1)});
    }
    const uint32_t freed = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(owner + 0x4004u), node});
    return ret(ctx, freed);
}
} // namespace fn_0022d2a8

// ===== 0x22D348 DestroyPool4000 (was 0022d348_DestroyPool4000.cpp) =====
// 0x22D348 DestroyPool4000(owner): 0x22D2A8(owner, owner->word_4000, the word at gp-0x7C08), clears word_4000, then
// destroys the free list at owner+0x4004 (0x24C418 RwFreeListDestroy). Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_0022d348 {
PS2X_DECOMP(0x22D348, DestroyPool4000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t owner = arg(ctx, 0);
    setReg(ctx, 6, g.ld32(reg(ctx, 28) - 0x7C08u));
    setReg(ctx, 5, g.ld32(owner + 0x4000u));
    call(rdram, ctx, runtime, 0x22D2A8u);
    const uint32_t freeList = g.ld32(owner + 0x4004u);
    g.st32(owner + 0x4000u, 0);
    call(rdram, ctx, runtime, 0x24C418u, {freeList});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022d348

// ===== 0x22D380 FlushPendingQueue22D380 (was 0022d380_FlushPendingQueue22D380.cpp) =====
// 0x22D380 FlushPendingQueue(): ring of entry pointers at *0x6B3F0C, read index 0x6B3F10, write index 0x6B3F12
// (both cleared first), size at gp-0x7BFA. For each queued entry it takes the pending count at +4 (cleared)
// and sends it in pieces of at most 0xFFFF via 0x22E3E0(entry, piece << 12 | 0x42). Pieces after the first
// look the entry up through the ring pointer at gp-0x7164, as the game does. Returns the last index test value.
#include "ps2x_decomp.h"
namespace fn_0022d380 {
PS2X_DECOMP(0x22D380, FlushPendingQueue22D380, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    uint32_t index = g.ld16(0x6B3F10u);
    const uint32_t last = g.ld16(0x6B3F12u);
    if (index == last) {
        ctx->pc = reg(ctx, 31); // v0 is left as it came in
        return;
    }
    g.st16(0x6B3F10u, 0);
    g.st16(0x6B3F12u, 0);
    const uint32_t gp = reg(ctx, 28);
    uint32_t test;
    do {
        const uint32_t offset = index << 2;
        const uint32_t entry = g.ld32(offset + g.ld32(0x6B3F0Cu));
        int32_t pending = static_cast<int32_t>(g.ld32(entry + 4u));
        g.st32(entry + 4u, 0);
        uint32_t ring = g.ld32(0x6B3F0Cu);
        while (pending > 0) {
            const int32_t piece = pending > 0xFFFF ? 0xFFFF : pending;
            const uint32_t target = g.ld32(offset + ring);
            pending -= 0xFFFF;
            call(rdram, ctx, runtime, 0x22E3E0u, {target, (static_cast<uint32_t>(piece) << 12) | 0x42u});
            ring = g.ld32(gp - 0x7164u);
        }
        index = (index + 1u) & 0xFFFFu;
        test = index ^ g.ld16(gp - 0x7BFAu);
        if (test == 0)
            index = 0;
    } while (index != last);
    return ret(ctx, test);
}
} // namespace fn_0022d380

// ===== 0x22D460 RunGsCommandList (was 0022d460_RunGsCommandList.cpp) =====
// 0x22D460 RunGsCommandList(mode): runs the queued GS transfer commands {word0 (kind in the low byte), word1} from
// the current one *0x6B3F00 up to the end, until a transfer is in flight. Called with mode -1 from normal code and
// with 0 / 1 / 2 from the DMA interrupt (then it uses the library's gp *0x6B3F14, puts the caller's back and turns
// interrupts on after; 1 and 2 also count one finished transfer off the in-flight count, byte *0x6B3EF8).
// Nothing runs while transfers are in flight, at the end (gp-0x716C, = 0x6B3F04) or while paused (*0x6B415C).
// The kinds:
//  0x01 / 0x02: a VIF1 (0x10009000) / GIF (0x1000A000) DMA of word1: a chain (word0 & 0x300: TADR = word1, CHCR
//       0x101 / 0x100 | (word0 & 0x1300) >> 6) or a normal one (MADR = word1, QWC = (word0 & 0x0FFFF000) >> 12);
//       0x02 first waits until no channel / path is busy and clears GIF mode. One more in flight.
//  0x21: both at once after the wait: a GIF tag {0x06008000} into the GIF FIFO, then (once GIF path 3 is masked,
//       GIF_STAT bit 1) GIF chain from the next command's word1 and, once the GIF FIFO has data, VIF1 chain from
//       this one's word1; uses two commands, two in flight.
//  0x40 / 0x41: pause with word1 as the resume command (*0x6B3EFC), count down *0x6B415D; 0x40 clears the flag at
//       gp-0x6F40, 0x41 sets the one at 0x6B4130.
//  0x42: a counter at word1 goes down by (word0 & 0x0FFFF000) >> 12, or by 1 when that is 0.
//  0x4F: a callback word1(interrupt?) whose 0 result puts one transfer in flight (so the list waits for it).
//  0x7F: jump: the next command is word1.  Others (0x43 included): skipped.
// Returns -1.
#include "ps2x_decomp.h"
#include <chrono> // port 5535
#include <cstdio>

// port 9610 (ps2_memory.cpp): a transfer that ends inside the CHCR write isn't counted in flight (GS front end off)
void ps2xKickBegin9610(void);
uint32_t ps2xKickEnd9610(uint32_t causes);

namespace ps2x_decomp
{
    // port 5534 (ps2x_decomp.cpp): pollStop that also works inside an interrupt handler (this runs from the vblank one)
    void pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt);
}

// port 5535 (12-03, log only): with all hand-written code (and 5534) the vblank handler still spun here forever with
// the clock running. When one wait or the command loop goes on for over 2 s this says which, with the registers
// it reads, the queue (current / end / in flight / paused) and the command words; again every 5 s while it lasts.
static bool say5535(const char *where, uint64_t spins)
{
    static std::chrono::steady_clock::time_point s_last{};
    const auto now = std::chrono::steady_clock::now();
    if (s_last.time_since_epoch().count() != 0 && now - s_last < std::chrono::seconds(5))
        return false;
    s_last = now;
    std::fprintf(stderr, "[decomp] port 5535: RunGsCommandList stuck in %s (%llu turns): ", where, static_cast<unsigned long long>(spins));
    return true;
}

PS2X_DECOMP(0x22D460, RunGsCommandList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0); // the caller's gp at +0, the GIF tag at +0x10, mode / 1 kept at +0x20 / +0x30
    const uint32_t mode = arg(ctx, 0);
    constexpr uint32_t kInFlight = 0x6B3EF8u, kCurrent = 0x6B3F00u, kPaused = 0x6B415Cu;
    // DMA / GIF / VIF1 registers
    constexpr uint32_t kVif1Chcr = 0x10009000u, kVif1Madr = 0x10009010u, kVif1Qwc = 0x10009020u, kVif1Tadr = 0x10009030u;
    constexpr uint32_t kGifChcr = 0x1000A000u, kGifMadr = 0x1000A010u, kGifQwc = 0x1000A020u, kGifTadr = 0x1000A030u;
    constexpr uint32_t kGifMode = 0x10003010u, kGifStat = 0x10003020u, kVif1Stat = 0x10003C00u, kGifFifo = 0x10005000u;

    g.st32(frame.at(0), 0);
    if (mode != 0xFFFFFFFFu)
    {
        g.st32(frame.at(0), reg(ctx, 28));
        setReg(ctx, 28, g.ld32(0x6B3F14u)); // the library's gp
    }
    const uint32_t gp = reg(ctx, 28);
    auto finish = [&] {
        if (mode != 0xFFFFFFFFu)
        {
            setReg(ctx, 28, g.ld32(frame.at(0)));
            ctx->cop0_status |= 0x10000u; // sync; ei
        }
        ret(ctx, 0xFFFFFFFFu);
    };
    if (mode - 1 < 2 && g.ld8(kInFlight) != 0)
        g.st8(kInFlight, static_cast<uint8_t>(g.ld8(kInFlight) - 1));
    if (g.ld8(kInFlight) != 0 || g.ld32(kCurrent) == g.ld32(0x6B3F04u) || g.ld8(kPaused) != 0)
        return finish();

    const uint64_t tag[2] = {0x06008000u, 0}; // pcpyld: a GIF tag, PATH3 image mode
    g.st64(frame.at(0x10u), tag[0]);
    g.st64(frame.at(0x18u), tag[1]);
    // waits until VIF1 / GIF DMA, the VIF1 FIFO and VU1 are idle and GIF paths 1-2 are not busy; leaves the registers
    // as the game's loop does
    auto waitIdle = [&] {
        const auto start5535 = std::chrono::steady_clock::now();
        uint64_t spins5535 = 0;
        for (;;)
        {
            if ((++spins5535 & 0xFFFFu) == 0 && std::chrono::steady_clock::now() - start5535 > std::chrono::seconds(2) &&
                say5535("the wait for idle", spins5535))
                std::fprintf(stderr, "VIF1_CHCR %08x GIF_CHCR %08x VIF1_STAT %08x VPU_STAT %08x GIF_STAT %08x\n",
                             g.ld32(kVif1Chcr), g.ld32(kGifChcr), g.ld32(kVif1Stat), ctx->vu0_vpu_stat, g.ld32(kGifStat));
            uint32_t busy = (g.ld32(kVif1Chcr) >> 8) & 1;
            if (g.ld32(kGifChcr) & 0x100u)
                busy |= 2;
            if (g.ld32(kVif1Stat) & 0x1F000003u)
                busy |= 4;
            if (ctx->vu0_vpu_stat & 0x100u)
                busy |= 8;
            if ((g.ld32(kGifStat) & 0xC00u) == 0 && busy == 0)
                break;
            pollStopAnyDepth(rdram, ctx, runtime); // port 5534: the clock and the DMA / GS ends go on meanwhile
        }
        setReg(ctx, 4, 0); // a0-a2 as the loop leaves them, a3 / t0-t3 the registers' addresses
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, kGifStat);
        setReg(ctx, 8, 0x1F000003u);
        setReg(ctx, 9, kVif1Stat);
        setReg(ctx, 10, kGifChcr);
        setReg(ctx, 11, kVif1Chcr);
    };
    // a DMA of a command's word1 on a channel (chain or normal by word0)
    auto startDma = [&](uint32_t command, uint32_t chcr, uint32_t madr, uint32_t qwc, uint32_t tadr, uint32_t direction) {
        const uint32_t word0 = g.ld32(command);
        if (word0 & 0x300u)
        {
            g.st32(tadr, g.ld32(command + 4u));
            g.st32(qwc, 0);
            g.st32(chcr, ((g.ld32(command) & 0x1300u) >> 6) | direction);
        }
        else
        {
            setReg(ctx, 4, g.ld32(command + 4u));
            setReg(ctx, 5, direction);
            g.st32(madr, g.ld32(command + 4u));
            g.st32(qwc, (g.ld32(command) & 0x0FFFF000u) >> 12);
            g.st32(chcr, direction);
        }
    };

    uint32_t command = g.ld32(kCurrent);
    setReg(ctx, 6, command); // a2 (a callback sees it)
    const auto start5535 = std::chrono::steady_clock::now();
    uint64_t turns5535 = 0;
    for (;;)
    {
        if ((++turns5535 & 0xFFFFu) == 0 && std::chrono::steady_clock::now() - start5535 > std::chrono::seconds(2) &&
            say5535("the command loop", turns5535))
            std::fprintf(stderr, "command %08x: %08x %08x %08x %08x, end %08x, in flight %u, paused %u\n", command,
                         g.ld32(command), g.ld32(command + 4u), g.ld32(command + 8u), g.ld32(command + 0xCu),
                         g.ld32(gp - 0x716Cu), g.ld8(kInFlight), g.ld8(kPaused));
        const uint32_t word0 = g.ld32(command);
        uint32_t next = g.ld32(gp - 0x7170u) + 8u; // the current command (gp-relative), + 8
        switch (word0 & 0xFFu)
        {
        case 0x21:
        {
            waitIdle();
            runtime->Store128(rdram, ctx, kGifFifo, _mm_set_epi64x(static_cast<int64_t>(tag[1]), static_cast<int64_t>(tag[0])));
            for (uint64_t spins5535 = 0; (g.ld32(kGifStat) & 2u) == 0; ++spins5535)
            {
                if ((spins5535 & 0xFFFFFu) == 0xFFFFFu && say5535("the wait for PATH3 masked", spins5535))
                    std::fprintf(stderr, "GIF_STAT %08x GIF_CHCR %08x VIF1_CHCR %08x\n", g.ld32(kGifStat), g.ld32(kGifChcr), g.ld32(kVif1Chcr));
                pollStopAnyDepth(rdram, ctx, runtime); // port 5534; until PATH3 is masked
            }
            g.st32(kGifMode, 4);
            const uint32_t at = g.ld32(kCurrent);
            g.st32(kGifTadr, g.ld32(at + 0xCu));
            g.st32(kGifQwc, 0);
            ps2xKickBegin9610(); // port 9610
            g.st32(kGifChcr, 0x104u);
            const uint32_t gifDone9610 = ps2xKickEnd9610(4u);
            g.st32(kVif1Tadr, g.ld32(at + 4u));
            g.st32(kVif1Qwc, 0);
            for (uint64_t spins5535 = 0; (g.ld32(kGifStat) & 0x1F000000u) == 0; ++spins5535)
            {
                if ((spins5535 & 0xFFFFFu) == 0xFFFFFu && say5535("the wait for GIF FIFO data", spins5535))
                    std::fprintf(stderr, "GIF_STAT %08x GIF_CHCR %08x VIF1_CHCR %08x\n", g.ld32(kGifStat), g.ld32(kGifChcr), g.ld32(kVif1Chcr));
                pollStopAnyDepth(rdram, ctx, runtime); // port 5534; until the GIF FIFO has data (GIF_STAT FQC)
            }
            ps2xKickBegin9610(); // port 9610
            g.st32(kVif1Chcr, 0x145u);
            const uint32_t done9610 = gifDone9610 | ps2xKickEnd9610(2u);
            const uint32_t after = g.ld32(kCurrent) + 8u;
            const uint8_t inFlight = static_cast<uint8_t>(g.ld8(kInFlight) + 2 - ((done9610 >> 1) & 1u) - ((done9610 >> 2) & 1u));
            g.st32(kCurrent, after);
            g.st8(kInFlight, inFlight);
            next = g.ld32(gp - 0x7170u) + 8u;
            break;
        }
        case 0x02:
            waitIdle();
            g.st32(kGifMode, 0);
            setReg(ctx, 6, g.ld32(kCurrent));
            ps2xKickBegin9610(); // port 9610
            startDma(g.ld32(kCurrent), kGifChcr, kGifMadr, kGifQwc, kGifTadr, 0x100u);
            if (ps2xKickEnd9610(4u) == 0u)
                g.st8(kInFlight, static_cast<uint8_t>(g.ld8(kInFlight) + 1));
            next = g.ld32(gp - 0x7170u) + 8u;
            break;
        case 0x01:
            ps2xKickBegin9610(); // port 9610
            startDma(command, kVif1Chcr, kVif1Madr, kVif1Qwc, kVif1Tadr, 0x101u);
            if (ps2xKickEnd9610(2u) == 0u)
                g.st8(kInFlight, static_cast<uint8_t>(g.ld8(kInFlight) + 1));
            next = g.ld32(gp - 0x7170u) + 8u;
            break;
        case 0x40:
        case 0x41:
        {
            const uint32_t resume = g.ld32(command + 4u);
            g.st8(kPaused, 1);
            g.st32(0x6B3EFCu, resume);
            const uint8_t count = g.ld8(0x6B415Du);
            if ((word0 & 0xFFu) == 0x40)
                g.st8(gp - 0x6F40u, 0);
            else
                g.st8(0x6B4130u, 1);
            g.st8(0x6B415Du, static_cast<uint8_t>(count - 1));
            next = g.ld32(gp - 0x7170u) + 8u;
            break;
        }
        case 0x42:
        {
            const uint32_t by = (word0 & 0x0FFFF000u) >> 12;
            const uint32_t counter = g.ld32(command + 4u);
            setReg(ctx, 4, counter);
            g.st32(counter, g.ld32(counter) - (by != 0 ? by : 1u));
            next = g.ld32(kCurrent) + 8u;
            break;
        }
        case 0x43:
            next = g.ld32(kCurrent) + 8u;
            break;
        case 0x4F:
        {
            const uint32_t result = call(rdram, ctx, runtime, g.ld32(command + 4u), {mode != 0xFFFFFFFFu ? 1u : 0u});
            g.st8(kInFlight, result == 0 ? 1 : 0);
            next = g.ld32(kCurrent) + 8u;
            break;
        }
        case 0x7F:
            next = g.ld32(command + 4u);
            break;
        default:
            break;
        }
        g.st32(kCurrent, next);
        if (g.ld8(kInFlight) != 0)
            return finish();
        command = g.ld32(kCurrent);
        setReg(ctx, 6, command);
        if (command == g.ld32(gp - 0x716Cu) || g.ld8(kPaused) != 0)
            return finish();
    }
}

// ===== 0x22DA28 VblankHandler22DA28 (was 0022da28_VblankHandler22DA28.cpp) =====
// 0x22DA28 VblankHandler22DA28(cause): the GS driver's interrupt handler (installed by 0x22FC60). Runs with the
// driver's gp (the word at 0x6B3F14), puts the caller's back and enables interrupts (ei) before returning 0.
//   Each call first counts frames in the byte at 0x6B3F09 while below the byte at gp - 0x7BFC (not past 0xFE);
//   below that limit it does nothing else.
//   Otherwise, for cause 2 with a buffer swap pending (byte 0x6B415C, cleared; the frame count restarts at 1): reads
//   the field bit from CSR (0x12001000 bit 13), sets the display registers through 0x294A80 with the record at
//   +0x350 / +0 (+0x28 for buffer 1, byte 0x6B4130) of the driver block (0x6B3EFC) and writes DISPFB / DISPLAY
//   (0x12000070 / 0x12000080) from block +0x3B0 / +0x340 (field set / not; buffer 1) or +0x3A0 / +0x330 (buffer 0).
//   With byte 0x6B4131 set it notes the field in 0x6B4132 (0 when set, else 1) and puts the other field (bit 3) into
//   the frame registers of the drawn buffer (+0x1F4 / +0x274 for buffer 1, +0x84 / +0x104 for buffer 0).
//   Then starts the next DMA chain from block +0x3C0 + 4 * (field | buffer) on channel 2 (TADR, QWC 0, CHCR 0x104)
//   and counts it (byte 0x6B3EF8), or with none calls 0x22D460(-1).
// The game reads the buffer byte 0x6B4130 also as gp - 0x6F40 on some paths (the same byte); the code keeps both.
#include "ps2x_decomp.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

// port 9612 (12-17 1:03 AM CT, native graphics list step 5: "let's continue with step 5"). The vblank's own GS
// chain (the display flip's field registers, below) was counted in flight like 9610's list transfers, so the paused
// list only went on once the emulated DMA-end interrupt ran the runner (0x22D460, mode 2). Our transfer ends inside
// the CHCR write: with the GS front end off it is now not counted, and the list goes on at once the way the game
// itself does when there is no chain (0x22D460(-1)). PS2X_9612_OFF=1: counted as before. Uses 9610's helpers
// (ps2_memory.cpp), so it is also off with PS2X_9610_OFF=1 or the GS front end on.
void ps2xKickBegin9610(void);
uint32_t ps2xKickEnd9610(uint32_t causes);
static int on9612(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = std::getenv("PS2X_9612_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
        std::fprintf(stderr, "[gs] port 9612: the vblank's GS chain finishes in its own turn, the list goes on at once (PS2X_9612_OFF=1: off)%s\n",
                     s_on ? "" : " - OFF");
    }
    return s_on;
}

PS2X_DECOMP(0x22DA28, VblankHandler22DA28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    for (int i = 0; i < 3; ++i) // s0 at 0x30, s1 0x20, s2 0x10
        std::memcpy(&rdram[frame.at(0x10u * (3 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kFrames = 0x6B3F09u, kSwap = 0x6B415Cu, kBuffer = 0x6B4130u;
    const uint64_t callerGp = reg64(ctx, 28);
    setReg64(ctx, 18, callerGp);
    const uint32_t gp = g.ld32(0x6B3F14u);
    setReg(ctx, 28, gp);
    const uint32_t bufferGp = gp - 0x6F40u; // the byte at 0x6B4130 as the game also reaches it through gp
    auto finish = [&] {
        setReg64(ctx, 28, callerGp);
        ctx->cop0_status |= 0x10000u; // ei
        for (int i = 0; i < 3; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (3 - i))], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg(ctx, 2, 0);
        ctx->pc = reg(ctx, 31);
    };

    const uint32_t frames = g.ld8(kFrames), limit = g.ld8(gp - 0x7BFCu);
    setReg(ctx, 5, frames);
    setReg(ctx, 3, limit);
    if (frames < limit)
    {
        if (limit < 0xFFu)
            g.st8(kFrames, static_cast<uint8_t>(frames + 1u));
        return finish();
    }
    setReg(ctx, 2, 2);
    if (reg64(ctx, 4) != 2 || g.ld8(kSwap) == 0)
        return finish();
    g.st8(kSwap, 0);
    g.st8(kFrames, 1);

    // the field (CSR bit 13) and the display registers
    const uint32_t block = g.ld32(0x6B3EFCu);
    setReg(ctx, 16, block);
    setReg(ctx, 3, 0x12001000u);
    const uint64_t csr = g.ld64(0x12001000u);
    const uint32_t field = static_cast<uint32_t>(csr >> 12) & 2u;
    setReg(ctx, 17, field);
    setReg(ctx, 2, 0x28);
    const uint32_t buffer1 = g.ld8(kBuffer) & 1u;
    const uint32_t offset = buffer1 * 0x28u;
    ctx->lo = sext(offset);
    ctx->hi = 0;
    uint32_t buffer;
    if (field != 0)
    {
        call(rdram, ctx, runtime, 0x294A80u, {block + offset + 0x350u});
        buffer = g.ld8(bufferGp);
    }
    else
    {
        setReg(ctx, 3, offset);
        call(rdram, ctx, runtime, 0x294A80u, {offset + block});
        buffer = g.ld8(kBuffer);
    }
    const uint32_t regs = buffer != 0 ? (field != 0 ? 0x3B0u : 0x340u) : (field != 0 ? 0x3A0u : 0x330u);
    const uint64_t dispfb = g.ld64(block + regs);
    g.st64(0x12000070u, dispfb);
    const uint64_t display = g.ld64(block + regs + 8u);
    g.st64(0x12000080u, display);
    setReg64(ctx, 4, dispfb);
    setReg(ctx, 3, 0x12000080u);

    // the field for the next frame
    uint32_t bufferNow;
    if (g.ld8(0x6B4131u) == 0)
        bufferNow = g.ld8(bufferGp);
    else
    {
        uint32_t b;
        if (field != 0)
        {
            g.st8(0x6B4132u, 0);
            b = g.ld8(bufferGp);
        }
        else
        {
            g.st8(0x6B4132u, 1);
            b = g.ld8(kBuffer);
        }
        const uint32_t other = (field ^ 2u) << 2; // bit 3: the other field
        const uint32_t r1 = b != 0 ? 0x1F4u : 0x84u, r2 = b != 0 ? 0x274u : 0x104u;
        const uint32_t w1 = (g.ld32(block + r1) & 0xFFFFFFF7u) | other;
        const uint32_t w2 = (g.ld32(block + r2) & 0xFFFFFFF7u) | other;
        g.st32(block + r1, w1);
        g.st32(block + r2, w2);
        setReg(ctx, 3, other);
        setReg(ctx, 4, w2);
        setReg(ctx, 5, w1);
        bufferNow = g.ld8(kBuffer);
    }

    // the next DMA chain on channel 2
    const uint32_t slot = block + ((field | (bufferNow & 1u)) << 2);
    const uint32_t chain = g.ld32(slot + 0x3C0u);
    setReg(ctx, 3, chain);
    if (chain != 0)
    {
        const bool native9612 = on9612() != 0;
        if (native9612)
            ps2xKickBegin9610(); // port 9612
        g.st32(0x1000A030u, chain); // D2_TADR
        g.st32(0x1000A020u, 0);     // D2_QWC
        g.st32(0x1000A000u, 0x104); // D2_CHCR: chain mode, start
        if (native9612 && ps2xKickEnd9610(4u) != 0u) // port 9612: it ended in the write: not in flight, the list goes on
            call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
        else
        {
            g.st8(0x6B3EF8u, static_cast<uint8_t>(g.ld8(0x6B3EF8u) + 1u));
            setReg(ctx, 4, 0x1000A020u);
            setReg(ctx, 3, 0x1000A000u);
        }
    }
    else
        call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
    finish();
}

// ===== 0x22DCD8 SetByteGp7BFC (was 0022dcd8_SetByteGp7BFC.cpp) =====
// 0x22DCD8 SetByteGp7BFC(value): stores the low byte of value at gp-0x7BFC. v0 is left as it came in.
#include "ps2x_decomp.h"
namespace fn_0022dcd8 {
PS2X_DECOMP(0x22DCD8, SetByteGp7BFC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st8(reg(ctx, 28) - 0x7BFCu, static_cast<uint8_t>(reg(ctx, 4)));
    retVoid(ctx);
}
} // namespace fn_0022dcd8

// ===== 0x22DCE8 FlushPacketBuffer (was 0022dce8_FlushPacketBuffer.cpp) =====
// 0x22DCE8 FlushPacketBuffer(): ends the frame's double-buffered GS packet (a scratchpad half at *0x6B3EA8, written
// up to *0x6B412C) and sends it to main RAM, then moves the chain bookkeeping on. With nothing open (*0x6B3EF4 == 0)
// it only runs the queued kicks (0x22D380, when *0x6B3F10 != *0x6B3F12).
//  - an open packet that was started as a chain (state < 0): its tag at *0x6B3EF0 (uncached, | 0x20000000) gets the
//    qword count {0x10000000 | n, 0x50000000 | n} (n = the packet's qwords - 1); an empty one is taken back off the
//    RAM end *0x6B3EAC (-16). The open mark is cleared and the sign bit of the state taken off.
//  - the packet's end: with the open tag *(gp-0x6F10) / *0x6B4160 set (and *(gp-0x717C) not 0x102) a DMA END tag
//    {0x70000000, 0} goes there and a 4-qword trailer at the buffer (a DMA END tag for 3 qwords with GIF data, then
//    the register writes 0xE / 0x7F, then the VIF codes 0x13000000 FLUSHA / 0x06000000); else just one END tag
//    {0x70000000, 0 or 0x06000000}. The buffer's write end (gp-0x6F44) is set after the trailer.
//  - when the buffer holds anything, it goes by DMA channel 8 (scratchpad -> RAM: 0x1000D000; a busy channel is first
//    held with D_PCR 0x100 and waited for) from the half's start to the RAM end, which moves on; the halves swap.
//  - the chain lists: the last record (*0x6B3EBC) is closed with {0x1121 tag at *(gp-0x71B4), next 0x122} when
//    *(gp-0x71BC) is set, else its first word = the state; its second word = *0x6B3EB0. The new frame's record
//    pointers move on from *0x6B3EE4 / *0x6B3EE8 / *0x6B3EEC / *0x6B3EF4, which are cleared.
// Then the queued kicks run (0x22D380) as above.
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
namespace fn_0022dce8 {
PS2X_DECOMP(0x22DCE8, FlushPacketBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kBufStart = 0x6B3EA8u, kRamEnd = 0x6B3EACu, kOpenTag = 0x6B3EF0u, kState = 0x6B3EF4u;
    constexpr uint32_t kBufEnd = 0x6B412Cu, kEndTag = 0x6B4160u, kKickHead = 0x6B3F10u, kKickTail = 0x6B3F12u;
    auto st128 = [&](uint32_t addr, uint64_t lo, uint64_t hi) {
        addr &= ~0xFu;
        if (PS2Runtime::isSpecialAddress(addr))
            runtime->Store128(rdram, ctx, addr, _mm_set_epi64x(static_cast<int64_t>(hi), static_cast<int64_t>(lo)));
        else
        {
            std::memcpy(rdram + (ps2xRamOff9711(addr)), &lo, 8);
            std::memcpy(rdram + (ps2xRamOff9711(addr + 8u)), &hi, 8);
        }
    };
    auto runKicks = [&](uint16_t head, uint16_t tail) {
        if (head == tail)
            return ret(ctx, tail);
        call(rdram, ctx, runtime, 0x22D380u);
        retVoid(ctx);
    };

    const int32_t state = static_cast<int32_t>(g.ld32(kState));
    if (state == 0)
        return runKicks(g.ld16(kKickHead), g.ld16(kKickTail));
    uint32_t endTag = g.ld32(gp - 0x6F10u);
    if (state < 0)
    {
        const uint32_t start = g.ld32(kBufStart), ramEnd = g.ld32(kRamEnd), open = g.ld32(kOpenTag);
        const uint32_t qwords = ((ramEnd - open) + (g.ld32(kBufEnd) - start)) >> 4;
        const uint32_t n = qwords - 1;
        if (n != 0)
            st128(open | 0x20000000u, n | 0x10000000u, static_cast<uint64_t>(n | 0x50000000u) << 32);
        else
            g.st32(kRamEnd, ramEnd - 0x10u);
        setReg(ctx, 5, ramEnd); // a1 / a2 as the game leaves them (the kick code's callee sees them)
        setReg(ctx, 6, open);
        g.st32(kOpenTag, 0);
        g.st32(kState, g.ld32(kState) & 0x7FFFFFFFu);
        endTag = g.ld32(kEndTag);
    }
    if (endTag != 0)
        setReg(ctx, 8, 0); // t0
    if (endTag != 0 && g.ld32(gp - 0x717Cu) != 0x102u)
    {
        setReg(ctx, 6, 0x13000000u); // a2 / a3: the trailer's words
        setReg(ctx, 7, 0x06000000u);
        st128(endTag, 0x70000000u, 0); // END
        const uint32_t at = g.ld32(kBufEnd);
        st128(at, 0x70000003u, 0x5000000211000000ull);       // DMA END, 3 qwords; GIF tag data
        g.st32(kBufEnd, at + 0x10u);
        st128(at + 0x10u, 0x1000000000008001ull, 0xEu);       // a register write (0xE)
        g.st32(kBufEnd, at + 0x20u);
        st128(at + 0x20u, 0, 0x7Fu);                          // and 0x7F
        g.st32(kBufEnd, at + 0x30u);
        st128(at + 0x30u, 0x13000000u, 0x06000000u);          // VIF codes: FLUSHA, MSKPATH3 0
        g.st32(gp - 0x6F44u, at + 0x40u);
    }
    else
    {
        const uint32_t at = g.ld32(kBufEnd);
        st128(at, 0x70000000u, endTag != 0 ? 0u : 0x06000000u);
        g.st32(kBufEnd, at + 0x10u);
    }
    g.st32(0x6B4164u, 0);
    const uint32_t bufEnd = g.ld32(kBufEnd);
    const uint32_t bytes = bufEnd != 0 ? bufEnd - g.ld32(kBufStart) : 0u;
    setReg(ctx, 9, bytes); // t1
    if (bytes != 0)
    {
        if (g.ld32(0x1000D000u) & 0x100u)
        {
            g.st32(0x1000E020u, 0x100u); // D_PCR: hold channel 8; sync; sync.p
            // PS2RECOMP-QUIRK: the game then waits (bc0f) until the channel stops; PS2Recomp never takes bc0f, so
            // there is no wait here (no state changes either way).
        }
        g.st32(0x1000E010u, 0x100u); // D_STAT: clear channel 8
        const uint32_t start = g.ld32(kBufStart), ramEnd = g.ld32(kRamEnd);
        if (ps2x_pkt_12408::halvesInRam()) // port 12408: the halves are in main RAM: copied, no scratchpad DMA
            ps2x_pkt_12408::copyHalf(g, start, ramEnd, bytes);
        else
        {
            g.st32(0x1000D080u, start);       // SADR
            g.st32(0x1000D010u, ramEnd);      // MADR
            g.st32(0x1000D020u, bytes >> 4);  // QWC
            g.st32(0x1000D000u, 0x100u);      // CHCR: start
        }
        setReg(ctx, 6, 0x100u);           // a2 / a3 / t0 as the game leaves them
        setReg(ctx, 7, ramEnd);
        setReg(ctx, 8, start);
        uint32_t newRamEnd = g.ld32(kRamEnd);
        const uint32_t tag = g.ld32(0x6B4164u); // (always 0 here: cleared above)
        if (tag != 0)
        {
            if (ps2x_pkt_12408::insideHalves(tag))
            {
                g.st32(0x6B4164u, (ramEnd + (tag - start)) | 0x20000000u);
                newRamEnd = g.ld32(kRamEnd);
            }
            else
                newRamEnd = g.ld32(gp - 0x71C4u);
        }
        const uint32_t other = g.ld32(kBufStart) ^ 0x2000u;
        g.st32(kRamEnd, newRamEnd + bytes);
        g.st32(kBufEnd, other);
        g.st32(kBufStart, other);
    }
    if (const uint32_t closeWith = g.ld32(0x6B3EB8u))
    {
        uint32_t second;
        if (g.ld32(gp - 0x71BCu) != 0)
        {
            g.st32(g.ld32(gp - 0x71B4u), 0x1121u);
            g.st32(g.ld32(0x6B3EBCu) + 4u, g.ld32(0x6B3EB0u));
            const uint32_t record = g.ld32(0x6B3EBCu);
            g.st32(0x6B3EBCu, record + 8u);
            g.st32(record + 8u, 0x122u);
            second = g.ld32(gp - 0x71BCu);
        }
        else
        {
            g.st32(g.ld32(0x6B3EBCu), closeWith);
            second = g.ld32(0x6B3EB0u);
        }
        g.st32(g.ld32(0x6B3EBCu) + 4u, second);
    }
    const uint32_t records = g.ld32(0x6B3EE4u), firstWord = g.ld32(0x6B3EE8u), third = g.ld32(0x6B3EECu);
    const uint32_t newState = g.ld32(kState);
    g.st32(0x6B3EBCu, records);
    g.st32(0x6B3EB0u, firstWord);
    g.st32(0x6B3EB8u, newState);
    g.st32(0x6B3EB4u, third);
    g.st32(gp - 0x718Cu, records + 8u);
    if (third != 0)
        g.st32(0x6B3EE4u, records + 0x10u);
    setReg(ctx, 4, third); // a0 / a1
    setReg(ctx, 5, records + 8u);
    const uint16_t head = g.ld16(kKickHead), tail = g.ld16(kKickTail);
    g.st32(kEndTag, 0);
    g.st32(kBufEnd, 0);
    g.st32(0x6B3EE8u, 0);
    g.st32(0x6B3EECu, 0);
    g.st32(gp - 0x717Cu, 0);
    runKicks(head, tail);
}
} // namespace fn_0022dce8

// ===== 0x22E120 SwapPacketBuffers22E120 (was 0022e120_SwapPacketBuffers22E120.cpp) =====
// 0x22E120 SwapPacketBuffers22E120(): the PS2 driver's frame turn ("let the GS drain"). Sends what is queued
// (0x22DCE8), closes an open DMA chain (as 0x22FD98), then waits for the GS to finish the other buffer: until the
// DMA list it was given (0x6B3F00) is the one it reached (0x6B3F04) and no handler runs (0x6B3EF8), calling the wait
// hook (gp - 0x7C00, if set) each turn with (still waiting, end - minimum of the packet buffer).
//   - With interrupts off it hands the GS this frame's list: 0x6B3F04 = the list end (0x6B3EE4), 0x6B3F00 = the
//     current buffer (0x6B3EC0[*(0x6B3ECC)]).
//   - It switches to the other buffer (0x6B3ECC ^= 1): the list starts there (0x6B3EE4, limit + 0x78 at 0x6B3EE0),
//     the block area after 0x80 bytes (0x6B3EDC), the end at buffer + size (0x6B3EC8, to 0x6B3ED0 / 0x6B3ED8), and
//     no packet open (0x6B412C, 0x6B4160).
//   - Writes the new buffer back from the data cache (0x321CC0 SyncDCache) and, interrupts off, starts the DMA
//     (0x22D460(-1)).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022e120 {
PS2X_DECOMP(0x22E120, SwapPacketBuffers22E120, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    call(rdram, ctx, runtime, 0x22DCE8u, {});

    const uint32_t chainAddr = 0x6B3EB0u, chainAddr2 = 0x6B3EB4u, chainFirst = 0x6B3EB8u, lastTag = 0x6B3EBCu;
    if (g.ld32(chainFirst) != 0) // close the open chain
    {
        if ((g.ld32(0x1000D000u) & 0x100u) != 0) // a running scratchpad-to-RAM DMA: CPCOND0 follows it
            g.st32(0x1000E020u, 0x100);
        // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
        const uint32_t tagAt = g.ld32(gp - 0x71B4u); // the game's gp - 0x71B4 is 0x6B3EBC
        if (g.ld32(chainAddr2) != 0)
        {
            g.st32(tagAt, 0x1121);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
            const uint32_t last = g.ld32(lastTag);
            g.st32(lastTag, last + 8u);
            g.st32(last + 8u, 0x122);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr2));
        }
        else
        {
            g.st32(g.ld32(lastTag), g.ld32(chainFirst));
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
        }
        g.st32(chainAddr, 0);
        g.st32(chainAddr2, 0);
        g.st32(chainFirst, 0);
        g.st32(lastTag, 0);
    }

    const uint32_t buffers = 0x6B3EC0u, current = 0x6B3ECCu, size = 0x6B3EC8u;
    const uint32_t given = 0x6B3F00u, reached = 0x6B3F04u, handlerBusy = 0x6B3EF8u;
    const uint32_t spare = g.ld32(0x6B3ED8u) - g.ld32(0x6B3EDCu);
    setReg64(ctx, 17, buffers); // s1 / s2 (callees save them)
    setReg64(ctx, 18, sext(spare));
    for (;;) // wait for the GS
    {
        const uint32_t waiting = (g.ld32(given) != g.ld32(reached) || g.ld8(handlerBusy) != 0) ? 1u : 0u;
        setReg64(ctx, 16, waiting);
        setReg64(ctx, 4, waiting);
        if (const uint32_t hook = g.ld32(gp - 0x7C00u); hook != 0)
            call(rdram, ctx, runtime, hook, {waiting, spare});
        else if (waiting != 0)
            pollStop(rdram, ctx, runtime); // port 5507: the DMA-end handler gets its turn (the stall at start without it)
        setReg64(ctx, 16, 0x10000);
        if (waiting == 0)
            break;
    }
    ctx->cop0_status &= ~0x10000u; // di (it waits until Status shows interrupts off)
    g.st32(reached, g.ld32(0x6B3EE4u));
    g.st32(given, g.ld32(buffers + 4u * g.ld8(current)));
    ctx->cop0_status |= 0x10000u; // ei

    const uint8_t next = static_cast<uint8_t>(g.ld8(current) ^ 1u);
    g.st8(current, next);
    const uint32_t buffer = g.ld32(buffers + 4u * next), bufferSize = g.ld32(size);
    g.st32(0x6B3EDCu, buffer + 0x80u);
    g.st32(0x6B3EE0u, buffer + 0x78u);
    g.st32(0x6B3ED0u, buffer + bufferSize);
    g.st32(0x6B3EE4u, buffer);
    g.st32(0x6B3ED8u, buffer + bufferSize);
    g.st32(0x6B412Cu, 0);
    g.st32(0x6B4160u, 0);
    const uint32_t start = g.ld32(buffers + 4u * g.ld8(current));
    setReg64(ctx, 6, sext(buffer)); // a2 as the game leaves it
    call(rdram, ctx, runtime, 0x321CC0u, {start, start + bufferSize - 1u}); // SyncDCache
    ctx->cop0_status &= ~0x10000u; // di
    call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
    ctx->cop0_status |= 0x10000u; // ei
    for (int i = 0; i < 3; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022e120
