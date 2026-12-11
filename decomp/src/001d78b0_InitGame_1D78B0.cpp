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
