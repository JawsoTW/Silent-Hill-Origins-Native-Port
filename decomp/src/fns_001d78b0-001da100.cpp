// Hand-written game functions 0x1D78B0 to 0x1DA100 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1D78B0 InitGame_1D78B0
//   0x1D7DD8 ShutdownGameSystems
//   0x1D7E98 ShowGroup6F88F0
//   0x1D7F70 MemCopy1D7F70
//   0x1D8030 Addr6F8948
//   0x1D8048 ReleaseHolder6F88F0_1D8048
//   0x1D8098 SendPending6F88F0Mode1
//   0x1D80F8 SendPending6F88F8Mode0
//   0x1D8158 ShutdownCalls1D8158
//   0x1D8188 TestBit339D90
//   0x1D81A0 SetFlag339D90
//   0x1D8240 StartupCalls1D8240
//   0x1D8290 DestroyTexDictionary_1D8290
//   0x1D82B8 Global339D94_1D82B8
//   0x1D82C8 SetMode_339D94
//   0x1D8300 Call1D7E98On
//   0x1D8320 Call1D7E98Off
//   0x1D8340 ResetPad_1D8340
//   0x1D8458 Pause_1D8458
//   0x1D8590 ShowGroup6F8978
//   0x1D8660 Global6F89DC_1D8660
//   0x1D8670 SetGlobal6F89DC_1D8670
//   0x1D8680 Nothing_1D8680
//   0x1D8688 InitLists6F8978
//   0x1D8718 SetGlobal339D98_1D8718
//   0x1D8728 Global339D9C_1D8728
//   0x1D8738 Push_6F89C8
//   0x1D8778 Update6F89DC
//   0x1D87D8 Call1D8458IfEnabled
//   0x1D8800 Global339DA0_1D8800
//   0x1D8810 SetMode339DA0
//   0x1D8890 SetFlag_339DA4
//   0x1D88A0 Call1D8590On
//   0x1D88C0 Call1D8590Off
//   0x1D88E0 RunInitTable6A1978
//   0x1D8968 Find205110Then206A58
//   0x1D89A0 Check2278F8Table6A19E0
//   0x1D8A10 LoadStage_1D8A10
//   0x1D8BB8 PickVideoMode_1D8BB8
//   0x1D8EA0 TimerOverflowHandler_1D8EA0
//   0x1D8EF8 StartTickTimer_1D8EF8
//   0x1D8F70 ReadTicks_1D8F70
//   0x1D9038 InitLights_1D9038
//   0x1D91A0 StopAllSounds6F8A68
//   0x1D9270 InitSound6F8A64
//   0x1D9358 OpenDevice_7310D0
//   0x1D93D8 Enter339DD0
//   0x1D9448 RemoveFromList6F89E0
//   0x1D94D0 AddToSlots_6F89E0
//   0x1D9508 StepToward339DD8
//   0x1D9598 StepVolume6A0
//   0x1D9638 FindInList6F89E0
//   0x1D96B8 FindIn6F89E0By2DD1E8
//   0x1D9728 FindIn6F89E0
//   0x1D9760 TakeFreeSlot6F8A68
//   0x1D97A8 ReleaseSlot6F8A68
//   0x1D9810 Call2E1E70OnSlots6F8A68
//   0x1D9860 StepLevel58
//   0x1D9908 Global6F8A64
//   0x1D9918 Global6F8A60
//   0x1D9928 Addr_339DD8
//   0x1D9940 Nothing_1D9940
//   0x1D9948 ListAddPooled6F8CB0
//   0x1D9A00 RefreshModels_1D9A00
//   0x1D9C18 FreeBlock6A1B88
//   0x1D9CE0 CreateBlockHeap6F8CB4
//   0x1D9DB0 LoadNamedAsset_1D9DB0
//   0x1D9F88 ResetBlockRing6F8CB0
//   0x1DA070 Dtor69AC60
//   0x1DA0A0 Addr6A1A38
//   0x1DA0B0 Return809_1DA0B0
//   0x1DA0B8 Dtor69AC60_2
//   0x1DA0E8 Return0_1DA0E8
//   0x1DA0F0 Addr6A1A48
//   0x1DA100 ReturnD00_1DA100

// ===== 0x1D78B0 InitGame_1D78B0 (was 001d78b0_InitGame_1D78B0.cpp) =====
// 0x1D78B0 InitGame(a, b): the game's start-up sequence. Makes the material (MakeMaterial_1DA8A0 with a, b) and stores
// it (SetGlobal6F89DC_1D8670), walks the texture dictionaries (0x1D8290), resets the message, file and debug systems,
// sets the two tables 0x6A1780 / 88 (SetTable702D28). With the camera (Global6F89DC_1D8660) it shows the boot image:
// when the file 0x6A1768 / 0x6A1778 is found and opened (FindFile_1F3040, OpenFile_205110) and gives an image
// (0x206A58), a 32-bit raster of its size (RasterCreate2286C0 with 0x500) is filled from it and drawn into the
// camera's raster (+0x60) and shown twice, then destroyed with the image. Then it loads the packages 0x6A1790 / 98,
// sets [0x5BFF08] = 0x1D8048, registers the chunk readers, sounds, lists and the four message handlers 0x70B / 0x70C
// / 0x700 / 0x71D (MapInsert_702C98), sets eight reference strings (RefSetString_1FE690), creates the singletons
// (and, when Enter339DD0 0x1D93D8 allows, the 0x13F8-byte object [0x3382F0]), the 0x34-byte object [0x338654], the
// sound and draw systems (InitDraw_1E4230 with a, b), and loads the current entry's file and 0x6A1718 / 20 / 30
// (LoadFile_2052A8, each result's +0x24 = 1), the resource 0x6A1740 (Call1F0B78 on its first word). In mode 5
// (GetWord_33EAC4) it sets mode 1 and swaps the words 0x339D78 / 0x339D7C. Finally [0x339D94] = 1 and
// SetByteGp7BFC(2). Returns what the last call returned.
#include "ps2x_decomp.h"
namespace fn_001d78b0 {
PS2X_DECOMP(0x1D78B0, InitGame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const Frame frame(ctx, 0x170);
    const uint32_t sp = frame.at(0);
    const int saves[7][2] = {{20, 0x120}, {21, 0x110}, {19, 0x130}, {16, 0x160}, {17, 0x150}, {18, 0x140}, {31, 0x100}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto callWith = [&](uint32_t fn, std::initializer_list<uint32_t> v) { args(v); return callAt(fn); };

    const uint32_t material = callAt(0x1DA8A0u); // MakeMaterial_1DA8A0 (a, b)
    callWith(0x1D8670u, {material});            // SetGlobal6F89DC_1D8670
    callWith(0x22ACC8u, {0x1D8290u, 0u});       // RwTexDictionaryForAllTexDictionaries
    callAt(0x206A48u);                          // Nothing_206A48
    callWith(0x1FEFF8u, {0u, 0u});              // RegisterDeleteMessages
    callAt(0x1FF8D8u);                          // Call200148_712
    callAt(0x2058F8u);                          // Reset702D28_1FE690
    callWith(0x205D50u, {0u, 0x6A1780u});       // SetTable702D28
    callWith(0x205D50u, {1u, 0x6A1788u});
    callAt(0x1F6088u);                          // Call205B10_5BEB14
    callAt(0x1F3310u);                          // LoadDebugConfig
    const uint32_t camera = callAt(0x1D8660u);  // Global6F89DC_1D8660

    // the boot image
    const uint32_t path = callWith(0x1F3040u, {0x6A1768u, sp, 0x6A1778u, 0u}); // FindFile_1F3040
    if (path != 0)
    {
        const uint32_t file = callWith(0x205110u, {path, 0u, 0u}); // OpenFile_205110
        if (file != 0)
        {
            const uint32_t image = callWith(0x206A58u, {file});
            callWith(0x205F98u, {file}); // RegisterAndRefresh
            setReg(ctx, 7, 0x500u);
            if (image != 0)
            {
                const uint32_t raster = callWith(0x2286C0u, {g.ld32(image + 4u), g.ld32(image + 8u), 0x20u, 0x500u});
                callWith(0x228198u, {raster, image}); // RwRasterSetFromImage
                const uint32_t target = g.ld32(camera + 0x60u);
                for (int k = 0; k < 2; ++k)
                {
                    callWith(0x228400u, {target});        // RwRasterPushContext
                    callWith(0x228300u, {raster, 0u, 0u}); // RwRasterRenderFast
                    callAt(0x2284F8u);                    // RwRasterPopContext
                    callWith(0x2250A8u, {camera, 0u, 0u}); // RwCameraShowRaster
                }
                callWith(0x228388u, {raster}); // RwRasterDestroy
                callWith(0x226E58u, {image});  // RwImageDestroy
            }
        }
    }

    callWith(0x205950u, {0x6A1790u}); // FindOrLoadPackage
    callWith(0x205950u, {0x6A1798u});
    g.st32(0x5BFF08u, 0x1D8048u);
    for (uint32_t fn : {0x1FC1D8u, 0x1FFAA0u, 0x2017F8u, 0x201C60u, 0x1D72B8u, 0x1D7648u, 0x1D75D8u, 0x1D8688u,
                        0x1D8680u, 0x1D87D8u, 0x1D87D8u})
        callAt(fn); // chunk readers, reader 7FF, lists, sounds, ...
    const uint32_t handlers[4][2] = {{0x70Bu, 0x1D8098u}, {0x70Cu, 0x1D80F8u}, {0x700u, 0x1D8158u}, {0x71Du, 0x1D8240u}};
    for (const auto &h : handlers)
        callWith(0x200148u, {h[0], h[1]}); // MapInsert_702C98
    const uint32_t refs[8][3] = {{0x6F88F0u, 0x6A17A0u, 0u},        {0x6F88F8u, 0x6A17B0u, 0u},
                                 {0x6F8910u, 0x6A17C0u, 0x6A17D0u}, {0x6F8918u, 0x6A17E0u, 0x6A17D0u},
                                 {0x6F8900u, 0x6A17F8u, 0u},        {0x6F8908u, 0x6A1808u, 0u},
                                 {0x6F86C8u, 0x6A1818u, 0x6A1828u}, {0x6F86D0u, 0x6A1830u, 0x6A1828u}};
    for (const auto &r : refs)
        callWith(0x1FE690u, {r[0], r[1], r[2]}); // RefSetString_1FE690
    for (uint32_t fn : {0x204AD0u, 0x17AF70u, 0x113A78u, 0x199288u, 0x1A4770u, 0x180D50u})
        callAt(fn); // singletons
    if (callAt(0x1D93D8u) != 0) // Enter339DD0
    {
        const uint32_t block = callWith(0x202160u, {0x13F8u});
        const uint32_t obj = callWith(0x10BCA8u, {block}); // Construct_10BCA8
        g.st32(0x3382F0u, obj);
        callWith(0x10E340u, {obj});                // Open_10E340
        callWith(0x10E398u, {g.ld32(0x3382F0u)}); // SetFieldCOnce
    }
    for (uint32_t fn : {0x1F4970u, 0x17CE68u, 0x1884C8u, 0x18B228u, 0x1901F0u, 0x150228u, 0x162D60u, 0x102D98u})
        callAt(fn);
    const uint32_t block = callWith(0x2023C0u, {0x34u, 2u});
    g.st32(0x338654u, callWith(0x1619A8u, {block})); // Construct_1619A8
    callAt(0x158698u);                               // CreateSingleton_158698
    callWith(0x196660u, {5u});                       // ClearFields_196660
    callAt(0x1B2350u);                               // CreateGlobal_1B2350
    callAt(0x1D5B98u);                               // InitSound_1D5B98
    callWith(0x1D2D68u, {0x6A1840u});                // Replace339B64With206D58
    callAt(0x1ECB90u);                               // InitBlockPool33E7A8
    callAt(0x1EF8A0u);                               // Create6B4120
    callAt(0x1709E8u);                               // InitIds_1709E8
    callWith(0x1E4230u, {a, b});                     // InitDraw_1E4230
    callAt(0x1461D8u);                               // MakeRamps_1461D8
    const uint32_t entry = callAt(0x1F35A0u);        // CurEntry14_33EA30
    uint32_t loaded = callWith(0x2052A8u, {g.ld32(entry + 8u), 0u, 0u}); // LoadFile_2052A8
    for (uint32_t name : {0x6A1718u, 0x6A1720u, 0x6A1730u})
    {
        g.st32(loaded + 0x24u, 1u);
        loaded = callWith(0x2052A8u, {name, 0u, 0u});
    }
    g.st32(loaded + 0x24u, 1u);
    const uint32_t res = callWith(0x1B44D0u, {0x6A1740u}); // FindResource_1B44D0
    if (res != 0)
        callWith(0x1EFF68u, {g.ld32(res)}); // Call1F0B78
    callAt(0x1B3398u);                       // LoadAll_1B3398
    if (static_cast<int32_t>(callAt(0x1F3580u)) == 5) // GetWord_33EAC4
    {
        callWith(0x1F3760u, {1u}); // SetMode33EAEC
        const uint32_t x = g.ld32(0x339D78u), y = g.ld32(0x339D7Cu);
        setReg(ctx, 3, x);
        setReg(ctx, 4, y);
        g.st32(0x339D7Cu, x);
        g.st32(0x339D78u, y);
    }
    callAt(0x1F6048u); // DestroySingleton_5BEB14
    g.st32(0x339D94u, 1u);
    callWith(0x22DCD8u, {2u}); // SetByteGp7BFC
    return finish();
}
} // namespace fn_001d78b0

// ===== 0x1D7DD8 ShutdownGameSystems (was 001d7dd8_ShutdownGameSystems.cpp) =====
// 0x1D7DD8 ShutdownGameSystems(): makes the pending send of the object at 0x6F8900, then 0x1D6C08(), 0x1F0E88(),
// 0x167358(), 0x1D87D8(), 0x1D2EB0(0), 0x216EC0(), 0x1D76E0(), 0x2043B0(), then the pending send of the object at
// 0x6F8908. (A send: if the object is not the one at 0x701A70 and its first word is set, 0x1FF460(&{obj, 0}, obj)
// with the record on the stack: 0x40-byte frame, return address at +0x20, s0 at +0x30.)
#include "ps2x_decomp.h"
namespace fn_001d7dd8 {
PS2X_DECOMP(0x1D7DD8, ShutdownGameSystems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x30), s0[0]);
    g.st64(f.at(0x38), s0[1]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const auto send = [&](uint32_t from)
    {
        const uint32_t obj = g.ld32(from);
        const uint32_t none = g.ld32(0x701A70u);
        setReg(ctx, 2, 0x700000u);
        setReg(ctx, 3, none);
        setReg(ctx, 4, obj);
        if (obj == none)
            return;
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        if (first == 0)
            return;
        g.st32(f.at(0), obj);
        g.st32(f.at(4), 0);
        setReg(ctx, 4, f.at(0));
        call(rdram, ctx, runtime, 0x1FF460u);
    };
    send(0x6F8900u);
    for (const uint32_t fn : {0x1D6C08u, 0x1F0E88u, 0x167358u, 0x1D87D8u})
        call(rdram, ctx, runtime, fn);
    call(rdram, ctx, runtime, 0x1D2EB0u, {0u});
    for (const uint32_t fn : {0x216EC0u, 0x1D76E0u, 0x2043B0u})
        call(rdram, ctx, runtime, fn);
    send(0x6F8908u);
    retVoid(ctx);
}
} // namespace fn_001d7dd8

// ===== 0x1D7E98 ShowGroup6F88F0 (was 001d7e98_ShowGroup6F88F0.cpp) =====
// 0x1D7E98 ShowGroup6F88F0(on, id): only for id 0xFFFF: when on is set, 0x1FEF98(entry) for the 6 entries 8 bytes apart from
// 0x6F88F0 (first to last); when it is 0, 0x1FEFB0(entry, 2) for them from last to first. 0x10-byte frame, return
// address at +0.
#include "ps2x_decomp.h"
namespace fn_001d7e98 {
PS2X_DECOMP(0x1D7E98, ShowGroup6F88F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t on = reg64(ctx, 4), id = reg64(ctx, 5);
    Frame f(ctx, 0x10);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 2, 0xFFFFu);
    if (id != 0xFFFFu)
        return retVoid(ctx);
    if (on != 0)
    {
        for (uint32_t i = 0; i < 6; ++i)
            call(rdram, ctx, runtime, 0x1FEF98u, {0x6F88F0u + i * 8u});
    }
    else
    {
        for (uint32_t i = 6; i-- > 0;)
            call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F88F0u + i * 8u, 2u});
    }
    retVoid(ctx);
}
} // namespace fn_001d7e98

// ===== 0x1D7F70 MemCopy1D7F70 (was 001d7f70_MemCopy1D7F70.cpp) =====
// 0x1D7F70 MemCopy1D7F70(dst, src, n): copies n bytes from src to dst. When dst, src and n are all multiples of 4 it
// copies words, 16 bytes at a time while it can, then one word at a time; otherwise byte by byte. Returns dst (whole
// register).
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version
namespace fn_001d7f70 {
PS2X_DECOMP(0x1D7F70, MemCopy1D7F70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        shoMemCopy9903(&sg, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2));
        setReg64(ctx, 2, reg64(ctx, 4)); // (the whole register, as before)
        return retVoid(ctx);
    }
    const Guest g{rdram, ctx, runtime};
    const uint64_t dst64 = reg64(ctx, 4), n64 = reg64(ctx, 6);
    uint32_t dst = static_cast<uint32_t>(dst64), src = arg(ctx, 1);
    if ((dst & 3u) + (src & 3u) + (static_cast<uint32_t>(n64) & 3u) != 0)
    {
        if (n64 != 0)
        {
            uint32_t left = static_cast<uint32_t>(n64);
            do
            {
                g.st8(dst++, g.ld8(src++));
            } while (--left != 0);
        }
        setReg64(ctx, 2, dst64);
        retVoid(ctx);
        return;
    }
    int32_t words = static_cast<int32_t>(static_cast<uint32_t>(n64) >> 2);
    if (words >= 4)
    {
        do
        {
            for (uint32_t i = 0; i < 16; i += 4)
                g.st32(dst + i, g.ld32(src + i));
            words -= 4;
            src += 16;
            dst += 16;
        } while (words >= 4);
    }
    while (words > 0)
    {
        g.st32(dst, g.ld32(src));
        --words;
        src += 4;
        dst += 4;
    }
    setReg64(ctx, 2, dst64);
    retVoid(ctx);
}
} // namespace fn_001d7f70

// ===== 0x1D8030 Addr6F8948 (was 001d8030_Addr6F8948.cpp) =====
// 0x1D8030 Addr6F8948(): returns the address 0x6F8948 (a global table).
#include "ps2x_decomp.h"
namespace fn_001d8030 {
PS2X_DECOMP(0x1D8030, Addr6F8948, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6F8948u);
}
} // namespace fn_001d8030

// ===== 0x1D8048 ReleaseHolder6F88F0_1D8048 (was 001d8048_ReleaseHolder6F88F0_1D8048.cpp) =====
// 0x1D8048 ReleaseHolder6F88F0_1D8048(): when the flag at 0x339D8C is set, lets go of the holder at 0x6F88F0: unless
// it is the shared one at 0x701A70 or empty, NotifyAndRelease(&{holder, 0}).
// (Its funcs2 start 0x1D8040 is the previous function's last stack fixup.)
#include "ps2x_decomp.h"
namespace fn_001d8048 {
PS2X_DECOMP(0x1D8048, ReleaseHolder6F88F0_1D8048, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    setReg(ctx, 2, 0x340000u);
    const uint32_t on = g.ld32(0x339D8Cu);
    setReg(ctx, 3, on);
    if (on != 0)
    {
        setReg(ctx, 2, 0x700000u);
        setReg(ctx, 4, 0x700000u);
        const uint32_t holder = g.ld32(0x6F88F0u);
        const uint32_t shared = g.ld32(0x701A70u);
        setReg(ctx, 5, holder);
        setReg(ctx, 3, shared);
        if (holder != shared)
        {
            setReg(ctx, 2, g.ld32(holder));
            setReg(ctx, 4, sp);
            if (g.ld32(holder) != 0)
            {
                g.st32(sp, holder);
                g.st32(sp + 4u, 0u);
                call(rdram, ctx, runtime, 0x1FF460u, {}); // NotifyAndRelease(&{holder, 0})
            }
        }
    }
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx);
}
} // namespace fn_001d8048

// ===== 0x1D8098 SendPending6F88F0Mode1 (was 001d8098_SendPending6F88F0Mode1.cpp) =====
// 0x1D8098 SendPending6F88F0Mode1(): if the object at 0x6F88F0 is not the one at 0x701A70 and its first word is set,
// 0x1FF460(&{obj, 0}, obj) with the record on the stack (0x20-byte frame, return address at +0x10); then 0x339D8C =
// 1, 0x1D8718(1) and 0x1D7608(1).
#include "ps2x_decomp.h"
namespace fn_001d8098 {
PS2X_DECOMP(0x1D8098, SendPending6F88F0Mode1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6F88F0u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            setReg(ctx, 4, f.at(0));
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    g.st32(0x339D8Cu, 1u);
    call(rdram, ctx, runtime, 0x1D8718u, {1u});
    call(rdram, ctx, runtime, 0x1D7608u, {1u});
    retVoid(ctx);
}
} // namespace fn_001d8098

// ===== 0x1D80F8 SendPending6F88F8Mode0 (was 001d80f8_SendPending6F88F8Mode0.cpp) =====
// 0x1D80F8 SendPending6F88F8Mode0(): if the object at 0x6F88F8 is not the one at 0x701A70 and its first word is set,
// 0x1FF460(&{obj, 0}, obj) with the record on the stack (0x20-byte frame, return address at +0x10); then 0x339D8C =
// 0, 0x1D8718(0) and 0x1D7608(0).
#include "ps2x_decomp.h"
namespace fn_001d80f8 {
PS2X_DECOMP(0x1D80F8, SendPending6F88F8Mode0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6F88F8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            setReg(ctx, 4, f.at(0));
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    g.st32(0x339D8Cu, 0u);
    call(rdram, ctx, runtime, 0x1D8718u, {0u});
    call(rdram, ctx, runtime, 0x1D7608u, {0u});
    retVoid(ctx);
}
} // namespace fn_001d80f8

// ===== 0x1D8158 ShutdownCalls1D8158 (was 001d8158_ShutdownCalls1D8158.cpp) =====
// 0x1D8158 ShutdownCalls1D8158(): 0x1FF298(0x701A78), 0x204108(0), then 0x2012A0 (with the registers as that call left
// them).
#include "ps2x_decomp.h"
namespace fn_001d8158 {
PS2X_DECOMP(0x1D8158, ShutdownCalls1D8158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FF298u, {0x701A78u});
    call(rdram, ctx, runtime, 0x204108u, {0u});
    call(rdram, ctx, runtime, 0x2012A0u);
    retVoid(ctx);
}
} // namespace fn_001d8158

// ===== 0x1D8188 TestBit339D90 (was 001d8188_TestBit339D90.cpp) =====
// 0x1D8188 TestBit339D90(value): bit n of the word at 0x339D90.
#include "ps2x_decomp.h"
namespace fn_001d8188 {
PS2X_DECOMP(0x1D8188, TestBit339D90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, (g.ld32(0x339D90u) >> (value & 31)) & 1);
}
} // namespace fn_001d8188

// ===== 0x1D81A0 SetFlag339D90 (was 001d81a0_SetFlag339D90.cpp) =====
// 0x1D81A0 SetFlag339D90(bit, on): sets or clears bit `bit` of the flags at 0x339D90; then the mode at 0x339C74 =
// flag 1 ? (flag 4 ? 3 : 1) : (flag 8 ? 2 : 4), or 0 while flag 2 is set. Returns flags & 2.
#include "ps2x_decomp.h"
namespace fn_001d81a0 {
PS2X_DECOMP(0x1D81A0, SetFlag339D90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mask = 1u << (arg(ctx, 0) & 31u);
    uint32_t flags = g.ld32(0x339D90u);
    flags = reg64(ctx, 5) != 0 ? (flags | mask) : (flags & ~mask);
    g.st32(0x339D90u, flags);
    flags = g.ld32(0x339D90u);
    uint32_t mode;
    if (flags & 1u)
        mode = (flags & 4u) ? 3u : 1u;
    else
        mode = (flags & 8u) ? 2u : 4u;
    g.st32(0x339C74u, mode);
    const uint32_t paused = g.ld32(0x339D90u) & 2u;
    if (paused != 0)
        g.st32(0x339C74u, 0);
    ret(ctx, paused);
}
} // namespace fn_001d81a0

// ===== 0x1D8240 StartupCalls1D8240 (was 001d8240_StartupCalls1D8240.cpp) =====
// 0x1D8240 StartupCalls1D8240(): 0x202140(0), 0x1FD0E0(1), 0x204108(1), then 0x1FF298(0x701A78).
#include "ps2x_decomp.h"
namespace fn_001d8240 {
PS2X_DECOMP(0x1D8240, StartupCalls1D8240, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x202140u, {0u});
    call(rdram, ctx, runtime, 0x1FD0E0u, {1u});
    call(rdram, ctx, runtime, 0x204108u, {1u});
    call(rdram, ctx, runtime, 0x1FF298u, {0x701A78u});
    retVoid(ctx);
}
} // namespace fn_001d8240

// ===== 0x1D8290 DestroyTexDictionary_1D8290 (was 001d8290_DestroyTexDictionary_1D8290.cpp) =====
// 0x1D8290 DestroyTexDictionary_1D8290(dict): RwTexDictionaryDestroy(dict), returning dict.
// (Its funcs2 start 0x1D8278 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"
namespace fn_001d8290 {
PS2X_DECOMP(0x1D8290, DestroyTexDictionary_1D8290, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t dict = reg64(ctx, 4);
    setReg64(ctx, 16, dict);
    call(rdram, ctx, runtime, 0x22ABB0u, {}); // RwTexDictionaryDestroy(dict)
    setReg64(ctx, 2, dict);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    retVoid(ctx);
}
} // namespace fn_001d8290

// ===== 0x1D82B8 Global339D94_1D82B8 (was 001d82b8_Global339D94_1D82B8.cpp) =====
// 0x1D82B8 Global339D94_1D82B8(): the word at 0x339D94.
#include "ps2x_decomp.h"
namespace fn_001d82b8 {
PS2X_DECOMP(0x1D82B8, Global339D94_1D82B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339D94u));
}
} // namespace fn_001d82b8

// ===== 0x1D82C8 SetMode_339D94 (was 001d82c8_SetMode_339D94.cpp) =====
// 0x1D82C8 SetMode_339D94(on): the word at 0x339D94 = on, then 0x22DCD8(2 when on is not 0, else 0).
#include "ps2x_decomp.h"
namespace fn_001d82c8 {
PS2X_DECOMP(0x1D82C8, SetMode_339D94, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339D94u, arg(ctx, 0));
    call(rdram, ctx, runtime, 0x22DCD8u, {reg64(ctx, 4) != 0 ? 2u : 0u});
    retVoid(ctx);
}
} // namespace fn_001d82c8

// ===== 0x1D8300 Call1D7E98On (was 001d8300_Call1D7E98On.cpp) =====
// 0x1D8300 Call1D7E98On(): 0x1D7E98(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d8300 {
PS2X_DECOMP(0x1D8300, Call1D7E98On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D7E98u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d8300

// ===== 0x1D8320 Call1D7E98Off (was 001d8320_Call1D7E98Off.cpp) =====
// 0x1D8320 Call1D7E98Off(): 0x1D7E98(0, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d8320 {
PS2X_DECOMP(0x1D8320, Call1D7E98Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D7E98u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d8320

// ===== 0x1D8340 ResetPad_1D8340 (was 001d8340_ResetPad_1D8340.cpp) =====
// 0x1D8340 ResetPad_1D8340(): the setter *0x730FE8 gets (10, 5) and (11, 6); 0x2312A8(2, *0x6F89BC) and 0x2312A8(3,
// *0x6F89C0); then the setter gets (7, 2), (9, 2), (14, 0), (6, 1), (8, 1), (1, 0), (2, 1), (12, 1), (20, 2), (21,
// 1) and (14, 0).
#include "ps2x_decomp.h"
namespace fn_001d8340 {
PS2X_DECOMP(0x1D8340, ResetPad_1D8340, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static const uint32_t kFirst[2][2] = {{10, 5}, {11, 6}};
    static const uint32_t kThen[11][2] = {{7, 2}, {9, 2}, {14, 0}, {6, 1}, {8, 1}, {1, 0}, {2, 1}, {12, 1}, {20, 2}, {21, 1}, {14, 0}};
    auto set = [&](const uint32_t (&p)[2])
    {
        const uint32_t fn = g.ld32(0x730FE8u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {p[0], p[1]});
    };
    for (const auto &p : kFirst)
        set(p);
    setReg(ctx, 3, 0x700000u);
    call(rdram, ctx, runtime, 0x2312A8u, {2, g.ld32(0x6F89BCu)});
    setReg(ctx, 3, 0x700000u);
    call(rdram, ctx, runtime, 0x2312A8u, {3, g.ld32(0x6F89C0u)});
    for (const auto &p : kThen)
        set(p);
    retVoid(ctx);
}
} // namespace fn_001d8340

// ===== 0x1D8458 Pause_1D8458 (was 001d8458_Pause_1D8458.cpp) =====
// 0x1D8458 Pause_1D8458(): when pausing is allowed (*0x339D98) for the player 0x1D8030(): counts the pause
// (*0x339D9C), gives the player the state *0x6F89DC (+0xC, 0x143268(player, it, 0x340000)), plays *0x6F8978
// through 0x1FF460({sound, player}) unless it is already playing or empty, stops the *0x339DA8 effects listed at
// 0x6F89C8 (0x1E45A8) and clears that count, plays *0x6F8998 the same way, then 0x1E4798(player) and 0x1D8778().
#include "ps2x_decomp.h"
namespace fn_001d8458 {
PS2X_DECOMP(0x1D8458, Pause_1D8458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x90);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        g.st64(f.at(0x80u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x88u), q[1]);
        g.st64(f.at(0x70u), q[2]);
        g.st64(f.at(0x78u), q[3]);
        g.st64(f.at(0x60u), q[4]);
        g.st64(f.at(0x68u), q[5]);
        g.st64(f.at(0x50u), q[6]);
        g.st64(f.at(0x58u), q[7]);
        g.st64(f.at(0x40u), q[8]);
        g.st64(f.at(0x48u), q[9]);
        g.st64(f.at(0x30u), q[10]);
        g.st64(f.at(0x38u), q[11]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    const uint32_t player = call(rdram, ctx, runtime, 0x1D8030u, {});
    if (g.ld32(0x339D98u) == 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    const uint32_t req = f.at(0x10u);
    auto play = [&](uint32_t sound)
    {
        g.st32(req, sound);
        g.st32(req + 4u, player);
        if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {req});
    };
    g.st32(0x339D9Cu, g.ld32(0x339D9Cu) + 1u);
    const uint32_t state = g.ld32(0x6F89DCu);
    g.st32(player + 0xCu, state);
    call(rdram, ctx, runtime, 0x143268u, {player, state, 0x340000u});
    play(g.ld32(0x6F8978u));
    const int32_t n = static_cast<int32_t>(g.ld32(0x339DA8u));
    if (n != 0)
    {
        if (n > 0)
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(0x339DA8u)); ++i)
                call(rdram, ctx, runtime, 0x1E45A8u, {g.ld32(0x6F89C8u + static_cast<uint32_t>(i) * 4u)});
        g.st32(0x339DA8u, 0);
    }
    play(g.ld32(0x6F8998u));
    call(rdram, ctx, runtime, 0x1E4798u, {player});
    call(rdram, ctx, runtime, 0x1D8778u, {});
    retVoid(ctx);
}
} // namespace fn_001d8458

// ===== 0x1D8590 ShowGroup6F8978 (was 001d8590_ShowGroup6F8978.cpp) =====
// 0x1D8590 ShowGroup6F8978(on, id): only for id 0xFFFF: when on is set, 0x1FEF98(entry) for the 6 entries 8 bytes apart from
// 0x6F8978 (first to last); when it is 0, 0x1FEFB0(entry, 2) for them from last to first. 0x10-byte frame, return
// address at +0.
#include "ps2x_decomp.h"
namespace fn_001d8590 {
PS2X_DECOMP(0x1D8590, ShowGroup6F8978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t on = reg64(ctx, 4), id = reg64(ctx, 5);
    Frame f(ctx, 0x10);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 2, 0xFFFFu);
    if (id != 0xFFFFu)
        return retVoid(ctx);
    if (on != 0)
    {
        for (uint32_t i = 0; i < 6; ++i)
            call(rdram, ctx, runtime, 0x1FEF98u, {0x6F8978u + i * 8u});
    }
    else
    {
        for (uint32_t i = 6; i-- > 0;)
            call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F8978u + i * 8u, 2u});
    }
    retVoid(ctx);
}
} // namespace fn_001d8590

// ===== 0x1D8660 Global6F89DC_1D8660 (was 001d8660_Global6F89DC_1D8660.cpp) =====
// 0x1D8660 Global6F89DC_1D8660(): the word at 0x6F89DC.
#include "ps2x_decomp.h"
namespace fn_001d8660 {
PS2X_DECOMP(0x1D8660, Global6F89DC_1D8660, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x6F89DCu));
}
} // namespace fn_001d8660

// ===== 0x1D8670 SetGlobal6F89DC_1D8670 (was 001d8670_SetGlobal6F89DC_1D8670.cpp) =====
// 0x1D8670 SetGlobal6F89DC_1D8670(value): the word at 0x6F89DC = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001d8670 {
PS2X_DECOMP(0x1D8670, SetGlobal6F89DC_1D8670, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x6F89DCu, value);
    ret(ctx, 0x700000u);
}
} // namespace fn_001d8670

// ===== 0x1D8680 Nothing_1D8680 (was 001d8680_Nothing_1D8680.cpp) =====
// 0x1D8680 Nothing_1D8680(): does nothing.
#include "ps2x_decomp.h"
namespace fn_001d8680 {
PS2X_DECOMP(0x1D8680, Nothing_1D8680, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001d8680

// ===== 0x1D8688 InitLists6F8978 (was 001d8688_InitLists6F8978.cpp) =====
// 0x1D8688 InitLists6F8978(): 0x1FE690(list, name, 0x6A18F8) for the lists at 0x6F8978 (name 0x6A18E8), 0x6F8980
// (0x6A1908) and 0x6F8998 (0x6A1928); then 0x2314C0(2, 0x6F89BC) and 0x2314C0(3, 0x6F89C0).
#include "ps2x_decomp.h"
namespace fn_001d8688 {
PS2X_DECOMP(0x1D8688, InitLists6F8978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8978u, 0x6A18E8u, 0x6A18F8u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8980u, 0x6A1908u, 0x6A18F8u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8998u, 0x6A1928u, 0x6A18F8u});
    call(rdram, ctx, runtime, 0x2314C0u, {2u, 0x6F89BCu});
    call(rdram, ctx, runtime, 0x2314C0u, {3u, 0x6F89C0u});
    retVoid(ctx);
}
} // namespace fn_001d8688

// ===== 0x1D8718 SetGlobal339D98_1D8718 (was 001d8718_SetGlobal339D98_1D8718.cpp) =====
// 0x1D8718 SetGlobal339D98_1D8718(value): the word at 0x339D98 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001d8718 {
PS2X_DECOMP(0x1D8718, SetGlobal339D98_1D8718, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x339D98u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_001d8718

// ===== 0x1D8728 Global339D9C_1D8728 (was 001d8728_Global339D9C_1D8728.cpp) =====
// 0x1D8728 Global339D9C_1D8728(): the word at 0x339D9C.
#include "ps2x_decomp.h"
namespace fn_001d8728 {
PS2X_DECOMP(0x1D8728, Global339D9C_1D8728, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339D9Cu));
}
} // namespace fn_001d8728

// ===== 0x1D8738 Push_6F89C8 (was 001d8738_Push_6F89C8.cpp) =====
// 0x1D8738 Push_6F89C8(v): when the count at 0x339DA8 is below 5, v goes to the 5-word table at 0x6F89C8 at that
// count, which goes up by 1. v0 is left as 0x6F89C8, or 0 when full, as in the game.
#include "ps2x_decomp.h"
namespace fn_001d8738 {
PS2X_DECOMP(0x1D8738, Push_6F89C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t n = static_cast<int32_t>(g.ld32(0x339DA8u));
    if (n >= 5)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(0x339DA8u, static_cast<uint32_t>(n + 1));
    g.st32(0x6F89C8u + static_cast<uint32_t>(n) * 4u, arg(ctx, 0));
    ret(ctx, 0x6F89C8u);
}
} // namespace fn_001d8738

// ===== 0x1D8778 Update6F89DC (was 001d8778_Update6F89DC.cpp) =====
// 0x1D8778 Update6F89DC(...): only when the word at 0x339DA0 is set (else returns 0x340000, as the game's code leaves
// v0) and there is an object at 0x6F89DC (else returns 0): r = 0x113B28(...); the word at 0x339DA4 is cleared if set;
// then 0x2250A8(object, 0, r != 0).
#include "ps2x_decomp.h"
namespace fn_001d8778 {
PS2X_DECOMP(0x1D8778, Update6F89DC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t on = g.ld32(0x339DA0u);
    setReg(ctx, 3, on);
    if (on == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    if (g.ld32(0x6F89DCu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x113B28u);
    setReg(ctx, 6, reg64(ctx, 2) != 0 ? 1u : 0u);
    setReg(ctx, 3, 0x340000u);
    if (g.ld32(0x339DA4u) != 0)
        g.st32(0x339DA4u, 0);
    setReg(ctx, 4, g.ld32(0x6F89DCu));
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x2250A8u);
    retVoid(ctx);
}
} // namespace fn_001d8778

// ===== 0x1D87D8 Call1D8458IfEnabled (was 001d87d8_Call1D8458IfEnabled.cpp) =====
// 0x1D87D8 Call1D8458IfEnabled(...): 0x1D8458(...) when the word at 0x339DA0 is not 0. v0 is left as 0x340000
// otherwise, as in the game.
#include "ps2x_decomp.h"
namespace fn_001d87d8 {
PS2X_DECOMP(0x1D87D8, Call1D8458IfEnabled, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x339DA0u) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x1D8458u);
    retVoid(ctx);
}
} // namespace fn_001d87d8

// ===== 0x1D8800 Global339DA0_1D8800 (was 001d8800_Global339DA0_1D8800.cpp) =====
// 0x1D8800 Global339DA0_1D8800(): the word at 0x339DA0.
#include "ps2x_decomp.h"
namespace fn_001d8800 {
PS2X_DECOMP(0x1D8800, Global339DA0_1D8800, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339DA0u));
}
} // namespace fn_001d8800

// ===== 0x1D8810 SetMode339DA0 (was 001d8810_SetMode339DA0.cpp) =====
// 0x1D8810 SetMode339DA0(mode): if mode is not the word at 0x339DA0 (whole register compare): mode 0 ->
// 0x22E120(0), 0x22E120(), 0x294DC0(0, 0), 0x23A4C8(); any other -> 0x294DC0(0, 0), 0x23A508(); then 0x339DA0 = mode.
#include "ps2x_decomp.h"
namespace fn_001d8810 {
PS2X_DECOMP(0x1D8810, SetMode339DA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mode = reg64(ctx, 4);
    const uint32_t cur = g.ld32(0x339DA0u);
    setReg(ctx, 2, cur);
    setReg(ctx, 3, 0x340000u);
    if (mode == static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(cur))))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, 0);
    if (mode == 0)
    {
        call(rdram, ctx, runtime, 0x22E120u);
        call(rdram, ctx, runtime, 0x22E120u);
        call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
        call(rdram, ctx, runtime, 0x23A4C8u);
    }
    else
    {
        call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
        call(rdram, ctx, runtime, 0x23A508u);
    }
    g.st32(0x339DA0u, static_cast<uint32_t>(mode));
    retVoid(ctx);
}
} // namespace fn_001d8810

// ===== 0x1D8890 SetFlag_339DA4 (was 001d8890_SetFlag_339DA4.cpp) =====
// 0x1D8890 SetFlag_339DA4(): the word at 0x339DA4 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_001d8890 {
PS2X_DECOMP(0x1D8890, SetFlag_339DA4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339DA4u, 1);
    ret(ctx, 1);
}
} // namespace fn_001d8890

// ===== 0x1D88A0 Call1D8590On (was 001d88a0_Call1D8590On.cpp) =====
// 0x1D88A0 Call1D8590On(): 0x1D8590(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d88a0 {
PS2X_DECOMP(0x1D88A0, Call1D8590On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D8590u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d88a0

// ===== 0x1D88C0 Call1D8590Off (was 001d88c0_Call1D8590Off.cpp) =====
// 0x1D88C0 Call1D8590Off(): 0x1D8590(0, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d88c0 {
PS2X_DECOMP(0x1D88C0, Call1D8590Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D8590u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d88c0

// ===== 0x1D88E0 RunInitTable6A1978 (was 001d88e0_RunInitTable6A1978.cpp) =====
// 0x1D88E0 RunInitTable6A1978(): returns 0 if 0x275CC0() gives 0. Else 0x265038(7), 0x1F63B0(), then calls each of the
// 22 functions listed at 0x6A1978; 0x1F6508(). Returns 1 if every one of them returned non-zero, else 0.
#include "ps2x_decomp.h"
namespace fn_001d88e0 {
PS2X_DECOMP(0x1D88E0, RunInitTable6A1978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x275CC0u);
    setReg(ctx, 4, 7);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x265038u);
    call(rdram, ctx, runtime, 0x1F63B0u);
    uint32_t allOk = 1;
    for (uint32_t i = 0; i < 22; ++i)
    {
        const uint32_t fn = g.ld32(0x6A1978u + i * 4u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn);
        if (reg64(ctx, 2) == 0)
            allOk = 0;
    }
    call(rdram, ctx, runtime, 0x1F6508u);
    ret(ctx, allOk);
}
} // namespace fn_001d88e0

// ===== 0x1D8968 Find205110Then206A58 (was 001d8968_Find205110Then206A58.cpp) =====
// 0x1D8968 Find205110Then206A58(key): p = 0x205110(key, 0, 1); 0 if p is 0 (whole register), else 0x206A58(p).
#include "ps2x_decomp.h"
namespace fn_001d8968 {
PS2X_DECOMP(0x1D8968, Find205110Then206A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x205110u);
    const uint64_t p = reg64(ctx, 2);
    if (p == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, p);
    call(rdram, ctx, runtime, 0x206A58u);
    retVoid(ctx);
}
} // namespace fn_001d8968

// ===== 0x1D89A0 Check2278F8Table6A19E0 (was 001d89a0_Check2278F8Table6A19E0.cpp) =====
// 0x1D89A0 Check2278F8Table6A19E0(): for the 2 entries {a, b, c} (12 bytes each) of the table at 0x6A19E0,
// 0x2278F8(c, a, b); returns 1 if none returned 0, else 0.
#include "ps2x_decomp.h"
namespace fn_001d89a0 {
PS2X_DECOMP(0x1D89A0, Check2278F8Table6A19E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t ok = 1;
    for (uint32_t e = 0x6A19E0u; e < 0x6A19F8u; e += 0xCu)
    {
        call(rdram, ctx, runtime, 0x2278F8u, {g.ld32(e + 8u), g.ld32(e), g.ld32(e + 4u)});
        if (reg64(ctx, 2) == 0)
            ok = 0;
    }
    ret(ctx, ok);
}
} // namespace fn_001d89a0

// ===== 0x1D8A10 LoadStage_1D8A10 (was 001d8a10_LoadStage_1D8A10.cpp) =====
// 0x1D8A10 LoadStage_1D8A10(?, name, mode, pos, arg, slot): loads a stage (name 0x339DB0 when none): 0x1D8EF8(),
// the pools 0x225DD0(0x100, 3) / 0x254F28(0x200, 1) / 0x257B48(0x200, 1), then the steps 0x225C98(name, 0,
// mode), 0x1D88E0(), 0x225B80(&slot), 0x1D8BB8(pos, pos+4, +8, +0xC, arg), 0x225A70(), the sound bank
// 0x24A378(*0x6862A0, 0x3C, *0x686294) and 0x1D9358(), 0x2734F0(-1), 0x1F6168(), 0x1D89A0() and finally
// 0x1D78B0(pos+0, pos+4, arg). A failed step undoes the later stages (0x2259E8, 0x225B20, 0x225C50); 0x167350()
// and 0x140D98() always end it. Returns 1 when all steps passed.
#include "ps2x_decomp.h"
namespace fn_001d8a10 {
PS2X_DECOMP(0x1D8A10, LoadStage_1D8A10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t named = reg64(ctx, 5);
    const uint32_t mode = arg(ctx, 2), pos = arg(ctx, 3), extra = arg(ctx, 4), slot = arg(ctx, 5);
    const uint32_t name = named == 0 ? 0x339DB0u : arg(ctx, 1);
    Frame f(ctx, 0x80);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x225B80 sees next to the slot
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t offs[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
    }
    uint32_t loaded = 0;
    call(rdram, ctx, runtime, 0x1D8EF8u, {});
    call(rdram, ctx, runtime, 0x225DD0u, {0x100u, 3});
    call(rdram, ctx, runtime, 0x254F28u, {0x200u, 1});
    call(rdram, ctx, runtime, 0x257B48u, {0x200u, 1});
    if (named == 0)
        setReg(ctx, 4, name);
    if (call(rdram, ctx, runtime, 0x225C98u, {name, 0, mode}) != 0)
    {
        int undo = 2; // 2: undo from 0x225C50 only, 1: from 0x225B20 on
        if (call(rdram, ctx, runtime, 0x1D88E0u, {}) != 0)
        {
            g.st32(f.at(0), slot);
            const bool slotOk = call(rdram, ctx, runtime, 0x225B80u, {f.at(0)}) != 0;
            setReg(ctx, 4, pos);
            if (slotOk && call(rdram, ctx, runtime, 0x1D8BB8u, {pos, pos + 4u, g.ld32(pos + 8u), g.ld32(pos + 0xCu), extra}) != 0 &&
                call(rdram, ctx, runtime, 0x225A70u, {}) != 0)
            {
                const uint32_t bank = 0x686290u;
                call(rdram, ctx, runtime, 0x24A378u, {g.ld32(bank + 0x10u), 0x3Cu, g.ld32(bank + 4u)});
                g.st32(g.ld32(bank + 0x10u) + 4u, 0);
                call(rdram, ctx, runtime, 0x1D9358u, {});
                undo = 1;
                if (call(rdram, ctx, runtime, 0x2734F0u, {0xFFFFFFFFu}) != 0 && call(rdram, ctx, runtime, 0x1F6168u, {}) != 0)
                {
                    const bool ready = call(rdram, ctx, runtime, 0x1D89A0u, {}) != 0;
                    setReg(ctx, 6, extra);
                    if (ready)
                    {
                        call(rdram, ctx, runtime, 0x1D78B0u, {g.ld32(pos), g.ld32(pos + 4u), extra});
                        loaded = 1;
                    }
                    else
                        call(rdram, ctx, runtime, 0x2259E8u, {});
                }
            }
        }
        if (loaded == 0 && undo == 1)
            call(rdram, ctx, runtime, 0x225B20u, {});
        if (loaded == 0)
            call(rdram, ctx, runtime, 0x225C50u, {});
    }
    call(rdram, ctx, runtime, 0x167350u, {});
    call(rdram, ctx, runtime, 0x140D98u, {});
    ret(ctx, loaded);
}
} // namespace fn_001d8a10

// ===== 0x1D8BB8 PickVideoMode_1D8BB8 (was 001d8bb8_PickVideoMode_1D8BB8.cpp) =====
// 0x1D8BB8 PickVideoMode_1D8BB8(width*, height*, depth, kind, t0 = flag): with flag 0x20 it first calls
// 0x231570(1). It walks every display (0x225800 count, 0x225890 select) and each of its modes (0x2258C8 count,
// 0x225908 into a 0x18-byte record: width, height, depth, kind, ...) and keeps the best one by score: +1 for the
// wanted depth, +2 each for a width / height above the wanted one, +4 each for an exact width / height, +16 for the
// wanted kind; a tie goes to the smaller area. With a best mode it selects it (0x225890 display, 0x225990 mode),
// writes its size back when bit 0 of its kind is set, reads the display info (0x225840 into the stack) and returns
// 1; with no mode at all it returns 0.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001d8bb8 {
PS2X_DECOMP(0x1D8BB8, PickVideoMode_1D8BB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t widthPtr = arg(ctx, 0), heightPtr = arg(ctx, 1), depth = arg(ctx, 2), kind = arg(ctx, 3);
    const uint64_t flag = reg64(ctx, 8);
    Frame f(ctx, 0x140);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x130u, 0x120u, 0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u, 0xC0u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0xB0u), q[16]);
        g.st64(f.at(0xB8u), q[17]);
        g.st64(f.at(0xA0u), reg64(ctx, 31));
    }
    const uint32_t best = f.at(0x0u), mode = f.at(0x20u), locals = f.at(0x90u);
    g.st32(locals + 0x0u, widthPtr);
    g.st32(locals + 0x4u, heightPtr);
    g.st32(locals + 0x8u, 0); // the result
    if (flag == 0x20u)
        call(rdram, ctx, runtime, 0x231570u, {1});
    g.st32(locals + 0xCu, call(rdram, ctx, runtime, 0x225800u, {}));
    int32_t bestMode = -1, bestDisplay = -1;
    for (int32_t display = 0; display < static_cast<int32_t>(g.ld32(locals + 0xCu)); ++display)
    {
        call(rdram, ctx, runtime, 0x225890u, {static_cast<uint32_t>(display)});
        const int32_t modes = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2258C8u, {}));
        for (int32_t m = 0; m < modes; ++m)
        {
            call(rdram, ctx, runtime, 0x225908u, {mode, static_cast<uint32_t>(m)});
            bool take = bestMode < 0;
            if (!take)
            {
                const uint32_t wantW = g.ld32(g.ld32(locals + 0x0u)), wantH = g.ld32(g.ld32(locals + 0x4u));
                const uint32_t newW = g.ld32(mode + 0x0u), newH = g.ld32(mode + 0x4u);
                const uint32_t oldW = g.ld32(best + 0x0u), oldH = g.ld32(best + 0x4u);
                auto score = [&](uint32_t rec, uint32_t w, uint32_t h)
                {
                    uint32_t s = g.ld32(rec + 0x8u) == depth ? 1u : 0u;
                    if (static_cast<int32_t>(wantW) < static_cast<int32_t>(w)) s += 2;
                    if (static_cast<int32_t>(wantH) < static_cast<int32_t>(h)) s += 2;
                    if (w == wantW) s += 4;
                    if (h == wantH) s += 4;
                    if (g.ld32(rec + 0xCu) == kind) s += 16;
                    return s;
                };
                const uint32_t newScore = score(mode, newW, newH), oldScore = score(best, oldW, oldH);
                // a1 .. t3 keep the comparison's working values
                setReg(ctx, 5, g.ld32(mode + 0xCu) ^ kind);
                setReg(ctx, 6, newH ^ wantH);
                setReg(ctx, 7, oldW ^ wantW);
                setReg(ctx, 8, oldH ^ wantH);
                setReg(ctx, 9, oldScore);
                setReg(ctx, 10, newScore);
                setReg(ctx, 11, oldH);
                if (oldScore < newScore)
                    take = true;
                else if (oldScore == newScore &&
                         static_cast<int32_t>(newW * newH) < static_cast<int32_t>(oldW * oldH))
                    take = true;
                if (take && oldScore < newScore)
                {
                    for (uint32_t k = 0; k < 0x18u; k += 8)
                        g.st64(best + k, g.ld64(mode + k));
                    setReg64(ctx, 5, g.ld64(mode + 0x10u)); // a1 keeps the record's last 8 bytes
                    bestDisplay = display;
                    bestMode = m;
                    continue;
                }
            }
            if (take)
            {
                for (uint32_t k = 0; k < 0x18u; k += 8)
                    g.st64(best + k, g.ld64(mode + k));
                bestDisplay = display;
                bestMode = m;
            }
        }
    }
    if (bestMode < 0)
    {
        ret(ctx, g.ld32(locals + 0x8u));
        return;
    }
    call(rdram, ctx, runtime, 0x225890u, {static_cast<uint32_t>(bestDisplay)});
    call(rdram, ctx, runtime, 0x225990u, {static_cast<uint32_t>(bestMode)});
    if ((g.ld32(best + 0xCu) & 1u) != 0)
    {
        const uint32_t w = g.ld32(best + 0x0u), h = g.ld32(best + 0x4u);
        g.st32(g.ld32(locals + 0x0u), w);
        g.st32(g.ld32(locals + 0x4u), h);
    }
    call(rdram, ctx, runtime, 0x225840u, {f.at(0x40u), static_cast<uint32_t>(bestDisplay)});
    g.st32(locals + 0x8u, 1);
    ret(ctx, g.ld32(locals + 0x8u));
}
} // namespace fn_001d8bb8

// ===== 0x1D8EA0 TimerOverflowHandler_1D8EA0 (was 001d8ea0_TimerOverflowHandler_1D8EA0.cpp) =====
// 0x1D8EA0 TimerOverflowHandler_1D8EA0(cause): the INTC handler for timer 0 (cause 9, added by 0x1D8EF8): when T0_MODE
// (0x10000010) shows an overflow (bit 0x800), writes the bit back to clear it and adds 0x10000 to the 64-bit tick
// count at 0x339DC8. Then sync; ei; returns 0.
// Tested in the kit with the hardware model (HWMODEL=1, decomp-0900/JUMPOUT.md): register reads and writes and
// ei are compared, 4,000 cases match, mutants caught. Not yet run in the game.

// port 5506: not checked in the game (flag Calls, though it calls nothing): the checker runs the recompiled one
// first, which clears the timer's overflow bit in the hardware register (the snapshot puts back RAM, not registers),
// so this one always saw no overflow there: a false MISMATCH (0x339DC8 not counted up).
#include "ps2x_decomp.h"
namespace fn_001d8ea0 {
PS2X_DECOMP(0x1D8EA0, TimerOverflowHandler_1D8EA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kT0Mode = 0x10000010u;
    constexpr uint32_t kTicks = 0x339DC8u;
    setReg(ctx, 2, 0x10000000u);
    if (arg(ctx, 0) == 9u)
    {
        setReg(ctx, 2, kT0Mode);
        const uint32_t overflow = g.ld32(kT0Mode) & 0x800u;
        setReg(ctx, 3, overflow);
        if (overflow != 0)
        {
            const uint32_t mode = g.ld32(kT0Mode) | 0x800u; // write 1 to clear the overflow flag
            setReg(ctx, 3, mode);
            g.st32(kT0Mode, mode);
            setReg(ctx, 4, 0x340000u);
            setReg(ctx, 5, 0x10000u);
            const uint64_t ticks = g.ld64(kTicks) + 0x10000u;
            setReg64(ctx, 2, ticks);
            g.st64(kTicks, ticks);
        }
    }
    ctx->cop0_status |= 0x10000u; // ei
    ret(ctx, 0u);
}
} // namespace fn_001d8ea0

// ===== 0x1D8EF8 StartTickTimer_1D8EF8 (was 001d8ef8_StartTickTimer_1D8EF8.cpp) =====
// 0x1D8EF8 StartTickTimer_1D8EF8(): adds 0x1D8EA0 as the INTC handler for timer 0 (0x321000 AddIntcHandler(9,
// 0x1D8EA0, 0); the id goes to 0x339DC0), clears T0_COUNT, T0_COMP and T0_HOLD, sets T0_MODE = 0x281 (bus clock / 256,
// count enabled, overflow interrupt on) and enables the interrupt (0x321DC0 EnableIntc(9)). 0x10-byte frame: ra +0.
// Tested in the kit with the hardware model (HWMODEL=1, decomp-0900/JUMPOUT.md): register reads and writes and
// ei are compared, 4,000 cases match, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001d8ef8 {
PS2X_DECOMP(0x1D8EF8, StartTickTimer_1D8EF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    g.st32(0x339DC0u, call(rdram, ctx, runtime, 0x321000u, {9u, 0x1D8EA0u, 0u})); // AddIntcHandler
    g.st32(0x10000000u, 0u); // T0_COUNT
    g.st32(0x10000020u, 0u); // T0_COMP
    g.st32(0x10000030u, 0u); // T0_HOLD
    g.st32(0x10000010u, 0x281u); // T0_MODE
    setReg(ctx, 2, 0x281u);
    setReg(ctx, 3, 0x10000010u);
    setReg(ctx, 5, 0x10000000u);
    setReg(ctx, 4, 9u);
    call(rdram, ctx, runtime, 0x321DC0u); // EnableIntc(9)
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_001d8ef8

// ===== 0x1D8F70 ReadTicks_1D8F70 (was 001d8f70_ReadTicks_1D8F70.cpp) =====
// 0x1D8F70 ReadTicks_1D8F70(): the time in ticks: (the 64-bit overflow count at 0x339DC8 | T0_COUNT's low 16 bits),
// read twice so that an overflow between the two reads is caught (the second pair is used then), scaled as the game
// does (bits 10-41, as a sign-extended word) and divided by 9 (divu). Returns the quotient.
// Tested in the kit with the hardware model (HWMODEL=1, decomp-0900/JUMPOUT.md): register reads and writes and
// ei are compared, 4,000 cases match, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001d8f70 {
PS2X_DECOMP(0x1D8F70, ReadTicks_1D8F70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTicks = 0x339DC8u;
    constexpr uint32_t kT0Count = 0x10000000u;
    const uint64_t high1 = g.ld64(kTicks);
    const uint64_t count1 = g.ld32(kT0Count);
    const uint64_t high2 = g.ld64(kTicks);
    const uint64_t count2 = g.ld32(kT0Count);
    setReg64(ctx, 6, high1);
    setReg64(ctx, 4, high2);
    setReg64(ctx, 5, count2);
    const uint64_t ticks = high2 | ((high1 != high2 ? count2 : count1) & 0xFFFFu);
    const uint32_t scaled = static_cast<uint32_t>(static_cast<uint64_t>(static_cast<int64_t>(ticks << 22) >> 32));
    const uint32_t q = scaled / 9u, r = scaled % 9u;
    ctx->lo = sext(q);
    ctx->hi = sext(r);
    setReg64(ctx, 3, ctx->lo);
    setReg64(ctx, 2, ctx->lo);
    retVoid(ctx);
}
} // namespace fn_001d8f70

// ===== 0x1D9038 InitLights_1D9038 (was 001d9038_InitLights_1D9038.cpp) =====
// 0x1D9038 InitLights_1D9038(): fills the 15 handles at 0x6F8C68 with 0x2ECC38(*0x6F8A64, 0, 2, 0, 0) and hands them
// to 0x2DFB18(*0x6F8A64, 0x6F8C68, 15); makes the 64 lights at 0x6F8A68 (8 bytes apart) with 0x2E1D30(0, 0, 0, 0,
// 0): +0x58 = 1.0, +0x5C = 0, and when they have a node (+0x48) 0x2D9D48(node, 5, 1) with f12 = 1.0 and
// 0x2D9D48(node, 10, 1) with f12 = 0. When *0x3382F0 is set, *0x3382F4 = 1 and the handle *0x6B4320 goes through
// 0x1FF460 unless it is the global *0x701A70 or empty.
#include "ps2x_decomp.h"
namespace fn_001d9038 {
PS2X_DECOMP(0x1D9038, InitLights_1D9038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x70);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[18], 32);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
    }
    const uint32_t kScene = 0x6F8A64u, kHandles = 0x6F8C68u, kLights = 0x6F8A68u;
    for (uint32_t i = 0; i < 15; ++i)
        g.st32(kHandles + i * 4u, call(rdram, ctx, runtime, 0x2ECC38u, {g.ld32(kScene), 0, 2, 0, 0}));
    call(rdram, ctx, runtime, 0x2DFB18u, {g.ld32(kScene), kHandles, 15});
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t slot = kLights + i * 8u;
        const uint32_t light = call(rdram, ctx, runtime, 0x2E1D30u, {0, 0, 0, 0, 0});
        g.st32(slot, light);
        g.stf(light + 0x58u, 1.0f);
        if (g.ld32(g.ld32(slot) + 0x48u) != 0)
        {
            ctx->f[12] = 1.0f;
            call(rdram, ctx, runtime, 0x2D9D48u, {g.ld32(g.ld32(slot) + 0x48u), 5, 1});
        }
        else
            setReg(ctx, 5, 5);
        g.st32(g.ld32(slot) + 0x5Cu, 0);
        if (g.ld32(g.ld32(slot) + 0x48u) != 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x2D9D48u, {g.ld32(g.ld32(slot) + 0x48u), 10, 1});
        }
        else
            setReg(ctx, 5, 10);
    }
    if (g.ld32(0x3382F0u) == 0)
    {
        ret(ctx, 0x6B0000u);
        return;
    }
    const uint32_t handle = g.ld32(0x6B4320u);
    g.st32(0x3382F4u, 1);
    setReg(ctx, 5, g.ld32(0x701A70u));
    setReg(ctx, 6, handle);
    if (handle == g.ld32(0x701A70u))
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(handle) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0), handle);
    g.st32(f.at(4u), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    retVoid(ctx);
}
} // namespace fn_001d9038

// ===== 0x1D91A0 StopAllSounds6F8A68 (was 001d91a0_StopAllSounds6F8A68.cpp) =====
// 0x1D91A0 StopAllSounds6F8A68(): 0x2DA708(handle, 0, 0) for each of the 64 handles at 0x6F8A68 (8 bytes apart, the
// word after each cleared), 0x2E0460(), 0x2DA708(handle, 0, 0) for the 15 handles at 0x6F8C68 (4 bytes apart); then,
// when the word at 0x3382F0 is set, clears the word at 0x3382F4 and releases the handle in the word at 0x6B4318 (unless
// it is the empty handle in the word at 0x701A70 or its first word is 0: 0x1FF460(&{handle, 0}) on the stack; 0x40-byte
// frame, return address at +0x10, s1 at +0x20, s0 at +0x30).
#include "ps2x_decomp.h"
namespace fn_001d91a0 {
PS2X_DECOMP(0x1D91A0, StopAllSounds6F8A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t p = 0x6F8A68u + i * 8u;
        setReg(ctx, 16, p);
        setReg(ctx, 17, i + 1);
        call(rdram, ctx, runtime, 0x2DA708u, {g.ld32(p), 0u, 0u});
        g.st32(p + 4u, 0);
    }
    setReg(ctx, 17, 0);
    call(rdram, ctx, runtime, 0x2E0460u);
    for (uint32_t i = 0; i < 15; ++i)
    {
        const uint32_t p = 0x6F8C68u + i * 4u;
        setReg(ctx, 16, p);
        setReg(ctx, 17, i + 1);
        setReg(ctx, 2, 0x700000u);
        call(rdram, ctx, runtime, 0x2DA708u, {g.ld32(p), 0u, 0u});
    }
    setReg(ctx, 2, 0x6B0000u);
    if (g.ld32(0x3382F0u) != 0)
    {
        const uint32_t handle = g.ld32(0x6B4318u);
        const uint32_t empty = g.ld32(0x701A70u);
        g.st32(0x3382F4u, 0);
        setReg(ctx, 2, empty);
        if (handle == empty)
        {
            std::memcpy(&ctx->r[16], s, 32);
            return retVoid(ctx);
        }
        const uint32_t first = g.ld32(handle);
        setReg(ctx, 2, first);
        if (first != 0)
        {
            g.st32(f.at(0), handle);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), handle});
        }
    }
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
} // namespace fn_001d91a0

// ===== 0x1D9270 InitSound6F8A64 (was 001d9270_InitSound6F8A64.cpp) =====
// 0x1D9270 InitSound6F8A64(): clears the sound tables (0x200 bytes at 0x6F8A68, 0x80 at 0x6F89E0, 0x3C at 0x6F8C68),
// 0x6F8A64 = 0x2EB630(0, 6, 0, 0), 0x2EB7C8(0x274A70()), 0x6F8A60 = 0x2E2D00(4, 0, 0) (also stored at +0x1418 of the
// 0x6F8A64 object), then sets up the stream at 0x7080E0: 0x2E0B40(it), 0x2E09C0(12, 0x80, 0, 0, it, 0x40804),
// 0x2E0600(it, 0x40804). Returns 1. 0x20-byte frame: return address at +0, s0 at +0x10.
#include "ps2x_decomp.h"
namespace fn_001d9270 {
PS2X_DECOMP(0x1D9270, InitSound6F8A64, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 16, 0x700000u);
    call(rdram, ctx, runtime, 0x3124F4u, {0x6F8A68u, 0u, 0x200u});
    call(rdram, ctx, runtime, 0x3124F4u, {0x6F89E0u, 0u, 0x80u});
    call(rdram, ctx, runtime, 0x3124F4u, {0x6F8C68u, 0u, 0x3Cu});
    call(rdram, ctx, runtime, 0x2EB630u, {0u, 6u, 0u, 0u});
    g.st32(0x6F8A64u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x274A70u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x2EB7C8u);
    call(rdram, ctx, runtime, 0x2E2D00u, {4u, 0u, 0u});
    const uint32_t voice = reg(ctx, 2);
    const uint32_t sys = g.ld32(0x6F8A64u);
    g.st32(0x6F8A60u, voice);
    g.st32(sys + 0x1418u, voice);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 16, 0x7080E0u);
    call(rdram, ctx, runtime, 0x2E0B40u, {0x7080E0u});
    call(rdram, ctx, runtime, 0x2E09C0u, {0xCu, 0x80u, 0u, 0u, 0x7080E0u, 0x40804u});
    call(rdram, ctx, runtime, 0x2E0600u, {0x7080E0u, 0x40804u});
    std::memcpy(&ctx->r[16], s0, 16);
    ret(ctx, 1u);
}
} // namespace fn_001d9270

// ===== 0x1D9358 OpenDevice_7310D0 (was 001d9358_OpenDevice_7310D0.cpp) =====
// 0x1D9358 OpenDevice_7310D0(): h = 0x2DC470(0x7310D0, 1), kept at 0x6B3C2C; when h is not 0: 0x10ADF8(),
// 0x2DC648(), 0x2EA3F8() when 0x2E1B50() is not 0, and the flag at 0x339E08 = 1; otherwise the flag = 0. Returns the
// flag. (Names are guesses.)
#include "ps2x_decomp.h"
namespace fn_001d9358 {
PS2X_DECOMP(0x1D9358, OpenDevice_7310D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x2DC470u, {0x7310D0u, 1u});
    const uint32_t h = reg(ctx, 2);
    g.st32(0x6B3C2Cu, h);
    if (reg64(ctx, 2) == 0)
    {
        g.st32(0x339E08u, 0);
        ret(ctx, g.ld32(0x339E08u));
        return;
    }
    call(rdram, ctx, runtime, 0x10ADF8u);
    call(rdram, ctx, runtime, 0x2DC648u);
    call(rdram, ctx, runtime, 0x2E1B50u);
    if (reg64(ctx, 2) != 0)
        call(rdram, ctx, runtime, 0x2EA3F8u);
    g.st32(0x339E08u, 1);
    ret(ctx, g.ld32(0x339E08u));
}
} // namespace fn_001d9358

// ===== 0x1D93D8 Enter339DD0 (was 001d93d8_Enter339DD0.cpp) =====
// 0x1D93D8 Enter339DD0(...): when the count at 0x339DD0 is 0, r = 0x1D9270(...) and, if r is set, 0x1D9038(...);
// else r = 1. Then the count += 1 and r is returned (whole register).
#include "ps2x_decomp.h"
namespace fn_001d93d8 {
PS2X_DECOMP(0x1D93D8, Enter339DD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint64_t r = 1;
    if (g.ld32(0x339DD0u) == 0)
    {
        call(rdram, ctx, runtime, 0x1D9270u);
        r = reg64(ctx, 2);
        if (r != 0)
        {
            setReg(ctx, 3, g.ld32(0x339DD0u));
            call(rdram, ctx, runtime, 0x1D9038u);
        }
    }
    const uint32_t n = g.ld32(0x339DD0u) + 1u;
    setReg(ctx, 3, n);
    g.st32(0x339DD0u, n);
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
} // namespace fn_001d93d8

// ===== 0x1D9448 RemoveFromList6F89E0 (was 001d9448_RemoveFromList6F89E0.cpp) =====
// 0x1D9448 RemoveFromList6F89E0(item): if item is set: 0x1D9810(item), 0x2DC608(), 0x1D91A0(); then every one of the
// 32 words at 0x6F89E0 equal to item (whole register compare) is released with 0x2DD010(it) and cleared; then
// 0x1D9038().
#include "ps2x_decomp.h"
namespace fn_001d9448 {
PS2X_DECOMP(0x1D9448, RemoveFromList6F89E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t item = reg64(ctx, 4);
    if (item == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1D9810u);
    call(rdram, ctx, runtime, 0x2DC608u);
    call(rdram, ctx, runtime, 0x1D91A0u);
    for (uint32_t i = 0; i < 32; ++i)
    {
        const uint32_t slot = 0x6F89E0u + i * 4u;
        const uint32_t entry = g.ld32(slot);
        setReg(ctx, 4, entry);
        if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(entry))) == item)
        {
            call(rdram, ctx, runtime, 0x2DD010u);
            g.st32(slot, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1D9038u);
    retVoid(ctx);
}
} // namespace fn_001d9448

// ===== 0x1D94D0 AddToSlots_6F89E0 (was 001d94d0_AddToSlots_6F89E0.cpp) =====
// 0x1D94D0 AddToSlots_6F89E0(p): puts p in the first free (0) of the 32 slots at 0x6F89E0; returns 0 (0x700000
// when p is 0, as in the game).
#include "ps2x_decomp.h"
namespace fn_001d94d0 {
PS2X_DECOMP(0x1D94D0, AddToSlots_6F89E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0x700000u);
        return;
    }
    for (uint32_t i = 0; i < 32; ++i)
        if (g.ld32(0x6F89E0u + i * 4u) == 0)
        {
            g.st32(0x6F89E0u + i * 4u, p);
            break;
        }
    ret(ctx, 0);
}
} // namespace fn_001d94d0

// ===== 0x1D9508 StepToward339DD8 (was 001d9508_StepToward339DD8.cpp) =====
// 0x1D9508 StepToward339DD8(target, step): moves the value at 0x339DD8 one step toward target without passing it
// (target compared as the whole register), then 0x2EAD20(word 0x6F8A64, 0x339DD8). Returns 1 once it equals target.
#include "ps2x_decomp.h"
namespace fn_001d9508 {
PS2X_DECOMP(0x1D9508, StepToward339DD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t target = static_cast<int64_t>(reg64(ctx, 4));
    const uint32_t step = arg(ctx, 1);
    const auto sx = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };
    bool checkUp = true;
    const uint32_t cur = g.ld32(0x339DD8u);
    if (target < sx(cur))
    {
        const uint32_t down = cur - step;
        g.st32(0x339DD8u, down);
        if (sx(down) < target)
            g.st32(0x339DD8u, static_cast<uint32_t>(target));
        else
            checkUp = false;
    }
    if (checkUp)
    {
        const uint32_t now = g.ld32(0x339DD8u);
        if (sx(now) < target)
        {
            const uint32_t up = now + step;
            g.st32(0x339DD8u, up);
            if (!(sx(up) < target))
                g.st32(0x339DD8u, static_cast<uint32_t>(target));
        }
    }
    call(rdram, ctx, runtime, 0x2EAD20u, {g.ld32(0x6F8A64u), 0x339DD8u});
    ret(ctx, sx(g.ld32(0x339DD8u)) == target ? 1u : 0u);
}
} // namespace fn_001d9508

// ===== 0x1D9598 StepVolume6A0 (was 001d9598_StepVolume6A0.cpp) =====
// 0x1D9598 StepVolume6A0(target in f12, step in f13): the level v = (int at +0x6A0 of the object at 0x6F8A64) /
// 65535 moves toward target by step without passing it; it is stored back as (int)(v * 65535). Returns 1 once it is
// at target, else 0; f0 = v * 65535.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001d9598 {
PS2X_DECOMP(0x1D9598, StepVolume6A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float target = ctx->f[12], step = ctx->f[13];
    const float scale = fbits(0x477FFF00u);
    float v = div_s(cvtsw(static_cast<int32_t>(g.ld32(g.ld32(0x6F8A64u) + 0x6A0u))), scale);
    if (lt_s(target, v))
    {
        v = sub_s(v, step);
        if (lt_s(v, target))
            v = target;
    }
    if (lt_s(v, target))
    {
        v = add_s(v, step);
        if (le_s(target, v))
            v = target;
    }
    const bool atTarget = eq_s(v, target);
    const float scaled = mul_s(v, scale);
    g.st32(g.ld32(0x6F8A64u) + 0x6A0u, static_cast<uint32_t>(cvtws(scaled)));
    ctx->f[0] = scaled;
    ret(ctx, atTarget ? 1u : 0u);
}
} // namespace fn_001d9598

// ===== 0x1D9638 FindInList6F89E0 (was 001d9638_FindInList6F89E0.cpp) =====
// 0x1D9638 FindInList6F89E0(name): for each of the 32 words at 0x6F89E0 that is set, r = 0x2DD1E8(it, name); returns
// the first r that is not 0 (whole register), or 0.
#include "ps2x_decomp.h"
namespace fn_001d9638 {
PS2X_DECOMP(0x1D9638, FindInList6F89E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4);
    for (uint32_t i = 0; i < 32; ++i)
    {
        const uint32_t entry = g.ld32(0x6F89E0u + i * 4u);
        setReg(ctx, 4, entry);
        if (entry == 0)
            continue;
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x2DD1E8u);
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_001d9638

// ===== 0x1D96B8 FindIn6F89E0By2DD1E8 (was 001d96b8_FindIn6F89E0By2DD1E8.cpp) =====
// 0x1D96B8 FindIn6F89E0By2DD1E8(key): the index of the first of the 32 entries of the table at 0x6F89E0 that is set
// and for which 0x2DD1E8(entry, key) is not 0 (whole register); -1 when there is none.
#include "ps2x_decomp.h"
namespace fn_001d96b8 {
PS2X_DECOMP(0x1D96B8, FindIn6F89E0By2DD1E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 4);
    for (uint32_t i = 0; i < 32; ++i)
    {
        const uint32_t e = g.ld32(0x6F89E0u + i * 4u);
        setReg(ctx, 4, e);
        if (e == 0)
            continue;
        setReg64(ctx, 5, key);
        call(rdram, ctx, runtime, 0x2DD1E8u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_001d96b8

// ===== 0x1D9728 FindIn6F89E0 (was 001d9728_FindIn6F89E0.cpp) =====
// 0x1D9728 FindIn6F89E0(value): the index (0-31) of value in the 32-word table at 0x6F89E0, or -1.
#include "ps2x_decomp.h"
namespace fn_001d9728 {
PS2X_DECOMP(0x1D9728, FindIn6F89E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 32; ++i)
        if (sext(g.ld32(0x6F89E0u + i * 4)) == reg64(ctx, 4))
            return ret(ctx, i);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_001d9728

// ===== 0x1D9760 TakeFreeSlot6F8A68 (was 001d9760_TakeFreeSlot6F8A68.cpp) =====
// 0x1D9760 TakeFreeSlot6F8A68(): the table at 0x6F8A68 has 64 pairs {value, used}: marks the first unused one used
// and returns its value; 0 if all are used.
#include "ps2x_decomp.h"
namespace fn_001d9760 {
PS2X_DECOMP(0x1D9760, TakeFreeSlot6F8A68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t k = 0, e = 0x6F8A68u; k < 0x40; ++k, e += 8)
        if (g.ld32(e + 4u) == 0)
        {
            g.st32(e + 4u, 1);
            return ret(ctx, g.ld32(e));
        }
    ret(ctx, 0);
}
} // namespace fn_001d9760

// ===== 0x1D97A8 ReleaseSlot6F8A68 (was 001d97a8_ReleaseSlot6F8A68.cpp) =====
// 0x1D97A8 ReleaseSlot6F8A68(value): finds value (whole register) among the 64 pairs {value, used} of the table at
// 0x6F8A68; for the first match, 0x2E1E70(value, 0) and its used word = 0. Returns 0 when there is none.
#include "ps2x_decomp.h"
namespace fn_001d97a8 {
PS2X_DECOMP(0x1D97A8, ReleaseSlot6F8A68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t value = reg64(ctx, 4);
    setReg64(ctx, 6, value);
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t v = g.ld32(0x6F8A68u + i * 8u);
        if (sext(v) == value)
        {
            setReg(ctx, 3, 0x6F8A68u + i * 8u);
            setReg(ctx, 4, v);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x2E1E70u);
            g.st32(0x6F8A6Cu + i * 8u, 0);
            retVoid(ctx);
            return;
        }
    }
    setReg(ctx, 5, 64);
    ret(ctx, 0);
}
} // namespace fn_001d97a8

// ===== 0x1D9810 Call2E1E70OnSlots6F8A68 (was 001d9810_Call2E1E70OnSlots6F8A68.cpp) =====
// 0x1D9810 Call2E1E70OnSlots6F8A68(): for each of the 64 pairs {value, used} of the table at 0x6F8A68,
// 0x2E1E70(value, 0). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001d9810 {
PS2X_DECOMP(0x1D9810, Call2E1E70OnSlots6F8A68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 64; ++i)
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(0x6F8A68u + i * 8u), 0u});
    ret(ctx, 0); // v0 = the loop test (i < 64), 0 at the end
}
} // namespace fn_001d9810

// ===== 0x1D9860 StepLevel58 (was 001d9860_StepLevel58.cpp) =====
// 0x1D9860 StepLevel58(obj, target in f12, step in f13): the float at obj+0x58 moves toward target by step without
// passing it and is stored back; if obj+0x48 is set, 0x2D9D48(it, 5, 1, level) with the level in f12. Returns 1 once
// it is at target, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001d9860 {
PS2X_DECOMP(0x1D9860, StepLevel58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float target = ctx->f[12], step = ctx->f[13];
    float v = g.ldf(obj + 0x58u);
    if (lt_s(target, v))
    {
        v = sub_s(v, step);
        if (lt_s(v, target))
            v = target;
    }
    if (lt_s(v, target))
    {
        v = add_s(v, step);
        if (le_s(target, v))
            v = target;
    }
    setReg(ctx, 2, obj);
    const uint32_t voice = g.ld32(obj + 0x48u);
    g.stf(obj + 0x58u, v);
    if (voice != 0)
    {
        ctx->f[12] = v;
        call(rdram, ctx, runtime, 0x2D9D48u, {voice, 5u, 1u});
    }
    ret(ctx, eq_s(v, target) ? 1u : 0u);
}
} // namespace fn_001d9860

// ===== 0x1D9908 Global6F8A64 (was 001d9908_Global6F8A64.cpp) =====
// 0x1D9908 Global6F8A64(): the word at 0x6F8A64. (11 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"
namespace fn_001d9908 {
PS2X_DECOMP(0x1D9908, Global6F8A64, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x6F8A64u));
}
} // namespace fn_001d9908

// ===== 0x1D9918 Global6F8A60 (was 001d9918_Global6F8A60.cpp) =====
// 0x1D9918 Global6F8A60(): the word at 0x6F8A60. (12 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"
namespace fn_001d9918 {
PS2X_DECOMP(0x1D9918, Global6F8A60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x6F8A60u));
}
} // namespace fn_001d9918

// ===== 0x1D9928 Addr_339DD8 (was 001d9928_Addr_339DD8.cpp) =====
// 0x1D9928 Addr_339DD8(): the address 0x339DD8 (a global object).
#include "ps2x_decomp.h"
namespace fn_001d9928 {
PS2X_DECOMP(0x1D9928, Addr_339DD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x339DD8u);
}
} // namespace fn_001d9928

// ===== 0x1D9940 Nothing_1D9940 (was 001d9940_Nothing_1D9940.cpp) =====
// 0x1D9940 Nothing_1D9940(): does nothing.
#include "ps2x_decomp.h"
namespace fn_001d9940 {
PS2X_DECOMP(0x1D9940, Nothing_1D9940, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001d9940

// ===== 0x1D9948 ListAddPooled6F8CB0 (was 001d9948_ListAddPooled6F8CB0.cpp) =====
// 0x1D9948 ListAddPooled6F8CB0(item): adds the record {1, item, 0} to the circular list whose head is the word at
// 0x6F8CB0: the 0x18-byte node comes from the free list at 0x338298 (or 0x1DA4D8(0x18) makes a pool when it is
// empty), gets the record at +8 (copied from the stack, 0x50-byte frame: return address at +0x30, s0 at +0x40) and is
// linked in before the head (next +0, prev +4). Returns the old prev.
#include "ps2x_decomp.h"
namespace fn_001d9948 {
PS2X_DECOMP(0x1D9948, ListAddPooled6F8CB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x40), s0[0]);
    g.st64(f.at(0x48), s0[1]);
    g.st64(f.at(0x30), reg64(ctx, 31));
    const uint32_t list = g.ld32(0x6F8CB0u);
    const uint32_t head = g.ld32(0x338298u);
    g.st32(f.at(4), arg(ctx, 0));
    g.st32(f.at(0), 1);
    g.st32(f.at(0x20), list);
    g.st32(f.at(8), 0);
    uint32_t node;
    if (head == 0)
    {
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 0);
        setReg(ctx, 5, list);
        setReg(ctx, 6, 0x338290u);
        call(rdram, ctx, runtime, 0x1DA4D8u, {0x18u});
        node = reg(ctx, 2);
    }
    else
    {
        node = head;
        g.st32(0x338298u, g.ld32(head));
    }
    if (node + 8u != 0)
    {
        const uint64_t rec = g.ldu64(f.at(0));
        const uint32_t last = g.ld32(f.at(8));
        g.stu64(node + 8u, rec);
        g.st32(node + 0x10u, last);
    }
    g.st32(node, g.ld32(f.at(0x20)));
    g.st32(node + 4u, g.ld32(g.ld32(f.at(0x20)) + 4u));
    const uint32_t prev = g.ld32(g.ld32(f.at(0x20)) + 4u);
    g.st32(prev, node);
    g.st32(g.ld32(f.at(0x20)) + 4u, node);
    g.st32(f.at(0x10), node);
    ret(ctx, prev);
}
} // namespace fn_001d9948

// ===== 0x1D9A00 RefreshModels_1D9A00 (was 001d9a00_RefreshModels_1D9A00.cpp) =====
// 0x1D9A00 RefreshModels_1D9A00(): three passes over the model list headed at 0x6F8CB0 (state at +8, owner +0xC,
// model +0x10): state 3 entries free their model (0x1D9448), are unlinked and pushed on the free list at 0x338298;
// state 2 entries whose owner's file 0x317470(+0x40, 0x6A1A68) changed free the model and go back to state 1 with
// none; state 1 entries with an owner open its file (0x205110(+0x40, 0, 1)), set its size 0x24D880(file, +0x48),
// build the model 0x1DA278(owner, file), and when that worked prepare it (0x1D94D0) and go to state 2 with it, then
// close the file (0x205F98). Ends with 0x2DC608().
// The function list runs this entry on into the next functions; only this first function is written here.
// The game keeps its list cursors in stack words (sp+0 .. sp+0x40); they are kept here too.
// Pass 1: drop the entries marked for removal.
// Pass 2: entries whose source file changed lose their model.
// Pass 3: entries waiting for a model build one.
#include "ps2x_decomp.h"
namespace fn_001d9a00 {
PS2X_DECOMP(0x1D9A00, RefreshModels_1D9A00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0xD0);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t slots[7] = {0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x50u), reg64(ctx, 31));
    }
    const uint32_t headPtr = 0x6F8CB0u, freeList = 0x338290u + 8u;
    uint32_t head = g.ld32(headPtr);
    uint32_t node = g.ld32(head);
    g.st32(f.at(0x10u), head);
    g.st32(f.at(0x0u), node);
    setReg(ctx, 4, node);
    while (node != head)
    {
        setReg(ctx, 4, node + 8u);
        if (g.ld32(node + 8u) == 3)
        {
            call(rdram, ctx, runtime, 0x1D9448u, {g.ld32(node + 0x10u)});
            g.st32(f.at(0x20u), node);
            const uint32_t prev = g.ld32(node + 4u), next = g.ld32(node);
            setReg(ctx, 5, next);
            g.st32(prev, next);
            g.st32(next + 4u, prev);
            g.st32(node, g.ld32(freeList));
            g.st32(freeList, node);
            setReg(ctx, 4, node);
            node = next;
        }
        else
            node = g.ld32(node);
        g.st32(f.at(0x0u), node);
        head = g.ld32(headPtr);
        g.st32(f.at(0x10u), head);
    }
    head = g.ld32(headPtr);
    node = g.ld32(head);
    g.st32(f.at(0x30u), head);
    g.st32(f.at(0x10u), node);
    while (node != head)
    {
        if (g.ld32(node + 8u) == 2)
        {
            const uint32_t file = call(rdram, ctx, runtime, 0x317470u, {g.ld32(g.ld32(node + 0xCu) + 0x40u), 0x6A1A68u});
            const uint32_t current = g.ld32(g.ld32(node + 0xCu) + 0x40u);
            setReg(ctx, 4, current);
            if (file != current)
            {
                call(rdram, ctx, runtime, 0x1D9448u, {g.ld32(node + 0x10u)});
                g.st32(node + 8u, 1);
                g.st32(node + 0x10u, 0);
            }
        }
        node = g.ld32(node);
        head = g.ld32(headPtr);
        setReg(ctx, 4, head);
        g.st32(f.at(0x30u), head);
        g.st32(f.at(0x10u), node);
    }
    head = g.ld32(headPtr);
    node = g.ld32(head);
    g.st32(f.at(0x40u), head);
    g.st32(f.at(0x30u), node);
    while (node != head)
    {
        if (g.ld32(node + 8u) == 1)
        {
            setReg(ctx, 5, 0);
            const uint32_t owner = g.ld32(node + 0xCu);
            if (owner != 0)
            {
                const uint32_t file = call(rdram, ctx, runtime, 0x205110u, {g.ld32(owner + 0x40u), 0, 1});
                if (file != 0)
                {
                    call(rdram, ctx, runtime, 0x24D880u, {file, g.ld32(g.ld32(node + 0xCu) + 0x48u)});
                    const uint32_t model = call(rdram, ctx, runtime, 0x1DA278u, {g.ld32(node + 0xCu), file});
                    if (model != 0)
                    {
                        call(rdram, ctx, runtime, 0x1D94D0u, {model});
                        g.st32(node + 8u, 2);
                        g.st32(node + 0x10u, model);
                    }
                    call(rdram, ctx, runtime, 0x205F98u, {file});
                }
            }
        }
        node = g.ld32(node);
        head = g.ld32(headPtr);
        setReg(ctx, 4, head);
        g.st32(f.at(0x40u), head);
        g.st32(f.at(0x30u), node);
    }
    call(rdram, ctx, runtime, 0x2DC608u, {});
    retVoid(ctx);
}
} // namespace fn_001d9a00

// ===== 0x1D9C18 FreeBlock6A1B88 (was 001d9c18_FreeBlock6A1B88.cpp) =====
// 0x1D9C18 FreeBlock6A1B88(obj, arg): obj+0x3C = 0x6A1B88; takes obj's size (+0x24) off the counter at +0xC of its
// owner (+0x38) and off the word at 0x5C0160; walks the ring list whose head is the word at 0x6F8CB0 (next at +0,
// iterator kept on the stack: 0x50-byte frame, return address at +0x20, s1 at +0x30, s0 at +0x40) and sets +8 = 3 on
// every entry whose +0xC is obj; then 0x202350(obj+0x40) when that word is set, and 0x201658(obj, arg).
#include "ps2x_decomp.h"
namespace fn_001d9c18 {
PS2X_DECOMP(0x1D9C18, FreeBlock6A1B88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), arg = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x50);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, arg);
    g.st32(obj + 0x3Cu, 0x6A1B88u);
    const uint32_t owner = g.ld32(obj + 0x38u);
    const uint32_t size = g.ld32(obj + 0x24u);
    g.st32(owner + 0xCu, g.ld32(owner + 0xCu) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 6, size);
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 8, 0x700000u);
    uint32_t head = g.ld32(0x6F8CB0u);
    uint32_t it = g.ld32(head);
    g.st32(f.at(0x10), head);
    g.st32(f.at(0), it);
    if (it != head)
    {
        setReg(ctx, 6, 0x700000u);
        setReg(ctx, 5, 3);
        do
        {
            if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(it + 0xCu))) == static_cast<int64_t>(obj64))
                g.st32(it + 8u, 3);
            head = g.ld32(0x6F8CB0u);
            it = g.ld32(it);
            g.st32(f.at(0x10), head);
            g.st32(f.at(0), it);
        } while (it != head);
    }
    const uint32_t extra = g.ld32(obj + 0x40u);
    if (extra != 0)
        call(rdram, ctx, runtime, 0x202350u, {extra});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, arg);
    call(rdram, ctx, runtime, 0x201658u);
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
} // namespace fn_001d9c18

// ===== 0x1D9CE0 CreateBlockHeap6F8CB4 (was 001d9ce0_CreateBlockHeap6F8CB4.cpp) =====
// 0x1D9CE0 CreateBlockHeap6F8CB4(): heap = 0x2023C0(0x18, 2), 0x200A98(heap, 0), heap+0x14 = 0x6A1AC8; adds two
// 0x14-byte handlers with 0x200B78(heap, handler, slot): one from 0x2023C0(0x14, 2) (+0x10 = 0x6A1B50, also kept in
// the word at 0x339E10) as slot 0 and one from 0x202160(0x14) (+0x10 = 0x6A1AF8) as slot 1, both with +0..+0xC
// cleared; then the word at 0x6F8CB4 = heap. 0x40-byte frame: return address at +0, s2..s0 at +0x10..+0x30.
#include "ps2x_decomp.h"
namespace fn_001d9ce0 {
PS2X_DECOMP(0x1D9CE0, CreateBlockHeap6F8CB4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 17, 0x340000u);
    setReg(ctx, 18, 0x700000u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x18u, 2u});
    const uint64_t heap64 = reg64(ctx, 2);
    const uint32_t heap = static_cast<uint32_t>(heap64);
    setReg64(ctx, 16, heap64);
    setReg64(ctx, 4, heap64);
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x200A98u);
    g.st32(heap + 0x14u, 0x6A1AC8u);
    setReg(ctx, 3, 0x6A1AC8u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x14u, 2u});
    // Fills one new handler (table at +0x10, +0..+0xC cleared) and adds it to the heap in the given slot.
    const auto addHandler = [&](uint32_t table, uint32_t slot, bool keep)
    {
        const uint64_t h64 = reg64(ctx, 2);
        const uint32_t h = static_cast<uint32_t>(h64);
        g.st32(h + 0x10u, table);
        if (keep)
            g.st32(0x339E10u, h);
        for (uint32_t off = 0; off < 0x10u; off += 4)
            g.st32(h + off, 0);
        setReg(ctx, 3, table);
        setReg64(ctx, 4, heap64);
        setReg64(ctx, 5, h64);
        setReg(ctx, 6, slot);
        call(rdram, ctx, runtime, 0x200B78u);
    };
    addHandler(0x6A1B50u, 0, true);
    call(rdram, ctx, runtime, 0x202160u, {0x14u});
    addHandler(0x6A1AF8u, 1, false);
    g.st32(0x6F8CB4u, heap);
    std::memcpy(&ctx->r[16], s, 48);
    retVoid(ctx);
}
} // namespace fn_001d9ce0

// ===== 0x1D9DB0 LoadNamedAsset_1D9DB0 (was 001d9db0_LoadNamedAsset_1D9DB0.cpp) =====
// 0x1D9DB0 LoadNamedAsset_1D9DB0(name): finds the file for name (FindFile_1F3040(name, path, 0x6A1AB0, 0)) and
// opens it (OpenFile_205110(path, 0, 0)); without a file it returns 0. Otherwise it reads the chunk header
// (ReadChunkHeaderInfo) and has the loader at [0x339E10] read the asset (its method +0x28/+0x2C with the header,
// name and file), closes the file (RegisterAndRefresh) and gives the asset copies of name (+0x10) and of the
// loader's current name (method +0x18/+0x1C; +0x14), each through strlen/malloc/strcpy of the string table at
// 0x73108C (+0x30, Alloc 0x2023C0 with 2, +8) and 0 for no or empty string, after freeing the old ones. It also
// clears the asset's 16-byte key (SetKey16_201770), stores the chunk's version (+0x1C) and the loader (+0x38).
// Returns the asset.
#include "ps2x_decomp.h"
namespace fn_001d9db0 {
PS2X_DECOMP(0x1D9DB0, LoadNamedAsset_1D9DB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1A0);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x160}, {18, 0x170}, {20, 0x150}, {16, 0x190}, {17, 0x180}, {21, 0x140}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x130u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const uint64_t name = reg64(ctx, 4);
    const uint32_t strings = 0x73108Cu;

    // *slot = a copy of text (strlen / Alloc / strcpy), or 0 for none or an empty one
    const auto copyString = [&](uint32_t slot, uint64_t text) {
        setReg(ctx, 2, 0x730000u);
        if (text == 0)
        {
            g.st32(slot, 0u);
            return;
        }
        setReg64(ctx, 4, text);
        if (callAt(g.ld32(strings + 0x30u)) == 0) // strlen(text)
        {
            g.st32(slot, 0u);
            return;
        }
        setReg64(ctx, 4, text);
        const uint32_t length = static_cast<uint32_t>(callAt(g.ld32(strings + 0x30u))); // strlen(text)
        setReg(ctx, 4, length + 1u);
        setReg(ctx, 5, 2u);
        const uint32_t copy = static_cast<uint32_t>(callAt(0x2023C0u)); // Alloc(length + 1, 2)
        g.st32(slot, copy);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg64(ctx, 5, text);
        callAt(g.ld32(strings + 8u)); // strcpy(copy, text)
    };

    setReg(ctx, 6, 0x6A1AB0u);
    setReg(ctx, 5, sp);
    setReg64(ctx, 19, name);
    setReg(ctx, 7, 0u);
    setReg(ctx, 20, 0u);
    callAt(0x1F3040u); // FindFile_1F3040(name, path, 0x6A1AB0, 0)
    setReg(ctx, 4, sp);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0u);
    const uint64_t file = callAt(0x205110u); // OpenFile_205110(path, 0, 0)
    setReg64(ctx, 18, file);
    const uint32_t header = sp + 0x110u;
    setReg(ctx, 17, header);
    uint64_t asset = 0;
    if (file != 0)
    {
        setReg64(ctx, 4, file);
        setReg(ctx, 5, header);
        setReg(ctx, 16, 0x340000u);
        callAt(0x249F48u); // ReadChunkHeaderInfo(file, header)
        setReg(ctx, 21, 0x340000u);
        const uint32_t loader = g.ld32(0x339E10u);
        setReg(ctx, 9, loader);
        setReg(ctx, 5, header);
        setReg(ctx, 8, g.ld32(sp + 0x114u));
        setReg64(ctx, 6, name);
        const uint32_t vt = g.ld32(loader + 0x10u);
        setReg(ctx, 3, vt);
        setReg64(ctx, 7, file);
        setReg(ctx, 4, loader + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x28u)))));
        asset = callAt(g.ld32(vt + 0x2Cu)); // loader->read(header, name, file)
        setReg64(ctx, 20, asset);
        const uint32_t at = static_cast<uint32_t>(asset);
        setReg64(ctx, 4, file);
        callAt(0x205F98u); // RegisterAndRefresh(file)
        setReg(ctx, 4, g.ld32(at + 0x10u));
        callAt(0x2022E0u); // OperatorDelete(asset+0x10)
        if (name != 0)
            setReg(ctx, 16, strings);
        copyString(at + 0x10u, name);

        setReg64(ctx, 4, asset);
        setReg(ctx, 5, sp + 0x100u);
        g.st32(sp + 0x100u, 0u);
        g.st32(sp + 0x104u, 0u);
        g.st32(sp + 0x108u, 0u);
        g.st32(sp + 0x10Cu, 0u);
        callAt(0x2016F0u); // SetKey16_201770(asset, {0, 0, 0, 0})
        const uint32_t loader2 = g.ld32(0x339E10u);
        setReg(ctx, 5, loader2);
        const uint32_t vt2 = g.ld32(loader2 + 0x10u);
        setReg(ctx, 3, vt2);
        setReg(ctx, 4, loader2 + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt2 + 0x18u)))));
        const uint64_t current = callAt(g.ld32(vt2 + 0x1Cu)); // loader->name()
        setReg(ctx, 4, g.ld32(at + 0x14u));
        setReg64(ctx, 16, current);
        callAt(0x2022E0u); // OperatorDelete(asset+0x14)
        if (current != 0)
            setReg(ctx, 17, strings);
        copyString(at + 0x14u, current);
        const uint32_t version = g.ld32(sp + 0x114u);
        setReg(ctx, 2, version);
        g.st32(at + 0x1Cu, version);
        const uint32_t loader3 = g.ld32(0x339E10u);
        setReg(ctx, 3, loader3);
        g.st32(at + 0x38u, loader3);
    }
    setReg64(ctx, 2, asset);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x130u)), 8);
    retVoid(ctx);
}
} // namespace fn_001d9db0

// ===== 0x1D9F88 ResetBlockRing6F8CB0 (was 001d9f88_ResetBlockRing6F8CB0.cpp) =====
// 0x1D9F88 ResetBlockRing6F8CB0(on, id): only for id 0xFFFF. When on: 0x1FEF98(0x6F8CA8), then takes a node from the
// free list at 0x338298 (or 0x1DA4D8(0x18) when it is empty) as the new empty ring head (word at 0x6F8CB0; next +0 and
// prev +4 point at itself). When off: puts every ring node and then the head back on the free list (next at +0),
// leaves the head pointing at itself, and 0x1FEFB0(0x6F8CA8, 2). 0x30-byte frame: return address at +0x10, s0 at
// +0x20.
#include "ps2x_decomp.h"
namespace fn_001d9f88 {
PS2X_DECOMP(0x1D9F88, ResetBlockRing6F8CB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t on = reg64(ctx, 4), id = reg64(ctx, 5);
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 2, 0xFFFFu);
    if (id != 0xFFFFu)
        return retVoid(ctx);
    const uint32_t freeList = 0x338298u, headAt = 0x6F8CB0u;
    if (on != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F8CA8u});
        setReg(ctx, 16, headAt);
        uint32_t node = g.ld32(freeList);
        if (node == 0)
        {
            call(rdram, ctx, runtime, 0x1DA4D8u, {0x18u});
            node = reg(ctx, 2);
        }
        else
        {
            g.st32(freeList, g.ld32(node));
            setReg(ctx, 3, 0x338290u);
        }
        g.st32(headAt, node);
        g.st32(node, node);
        const uint32_t head = g.ld32(headAt);
        g.st32(head + 4u, head);
        setReg(ctx, 2, head);
        setReg(ctx, 4, node);
    }
    else
    {
        uint32_t head = g.ld32(headAt);
        uint32_t node = g.ld32(head);
        if (node != head)
        {
            uint32_t cur;
            do
            {
                cur = node;
                const uint32_t top = g.ld32(freeList);
                node = g.ld32(node);
                g.st32(cur, top);
                g.st32(freeList, cur);
            } while (node != g.ld32(headAt));
        }
        head = g.ld32(headAt);
        g.st32(head, head);
        const uint32_t h2 = g.ld32(headAt);
        g.st32(h2 + 4u, h2);
        const uint32_t h3 = g.ld32(headAt);
        g.st32(h3, g.ld32(freeList));
        g.st32(freeList, h3);
        setReg(ctx, 3, h3);
        setReg(ctx, 7, headAt);
        setReg(ctx, 6, 0x338290u);
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F8CA8u, 2u});
    }
    std::memcpy(&ctx->r[16], s0, 16);
    retVoid(ctx);
}
} // namespace fn_001d9f88

// ===== 0x1DA070 Dtor69AC60 (was 001da070_Dtor69AC60.cpp) =====
// 0x1DA070 Dtor69AC60(obj, flags): destructor: obj+0x10 = 0x69AC60 (the base class's table); if flags bit 0 is set,
// 0x2022E0(obj, 1) (frees it). Returns 0x69AC60 when not freed.
#include "ps2x_decomp.h"
namespace fn_001da070 {
PS2X_DECOMP(0x1DA070, Dtor69AC60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5) & 1u;
    setReg64(ctx, 5, flags);
    setReg(ctx, 2, 0x69AC60u);
    g.st32(arg(ctx, 0) + 0x10u, 0x69AC60u);
    if (flags != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001da070

// ===== 0x1DA0A0 Addr6A1A38 (was 001da0a0_Addr6A1A38.cpp) =====
// 0x1DA0A0 Addr6A1A38(): returns the address 0x6A1A38 (a global).
#include "ps2x_decomp.h"
namespace fn_001da0a0 {
PS2X_DECOMP(0x1DA0A0, Addr6A1A38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6A1A38u);
}
} // namespace fn_001da0a0

// ===== 0x1DA0B0 Return809_1DA0B0 (was 001da0b0_Return809_1DA0B0.cpp) =====
// 0x1DA0B0 Return809_1DA0B0(): returns 0x809 (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001da0b0 {
PS2X_DECOMP(0x1DA0B0, Return809_1DA0B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x809u);
}
} // namespace fn_001da0b0

// ===== 0x1DA0B8 Dtor69AC60_2 (was 001da0b8_Dtor69AC60_2.cpp) =====
// 0x1DA0B8 Dtor69AC60_2(obj, flags): destructor: obj+0x10 = 0x69AC60 (the base class's table); if flags bit 0 is set,
// 0x2022E0(obj, 1) (frees it). Returns 0x69AC60 when not freed. The same code as 0x1DA070.
#include "ps2x_decomp.h"
namespace fn_001da0b8 {
PS2X_DECOMP(0x1DA0B8, Dtor69AC60_2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5) & 1u;
    setReg64(ctx, 5, flags);
    setReg(ctx, 2, 0x69AC60u);
    g.st32(arg(ctx, 0) + 0x10u, 0x69AC60u);
    if (flags != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001da0b8

// ===== 0x1DA0E8 Return0_1DA0E8 (was 001da0e8_Return0_1DA0E8.cpp) =====
// 0x1DA0E8 Return0_1DA0E8(): returns 0 (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001da0e8 {
PS2X_DECOMP(0x1DA0E8, Return0_1DA0E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x0u);
}
} // namespace fn_001da0e8

// ===== 0x1DA0F0 Addr6A1A48 (was 001da0f0_Addr6A1A48.cpp) =====
// 0x1DA0F0 Addr6A1A48(): returns the address 0x6A1A48 (a global).
#include "ps2x_decomp.h"
namespace fn_001da0f0 {
PS2X_DECOMP(0x1DA0F0, Addr6A1A48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6A1A48u);
}
} // namespace fn_001da0f0

// ===== 0x1DA100 ReturnD00_1DA100 (was 001da100_ReturnD00_1DA100.cpp) =====
// 0x1DA100 ReturnD00_1DA100(): returns 0xD00 (a vtable stub).
#include "ps2x_decomp.h"
namespace fn_001da100 {
PS2X_DECOMP(0x1DA100, ReturnD00_1DA100, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0xD00u);
}
} // namespace fn_001da100
