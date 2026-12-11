// 0x201428 OpenKeyedFile(a, key, c, path, name): looks the 16-byte key up in the 64-bucket table at 0x5C0170
// (bucket = sum of its words & 0x3F, nodes linked by +8, key at +0x28). Found: 0x201010(a, key, c, buffer, 0, 0).
// Not found: copies name and path into two stack buffers (string hook 0x73108C +8), turns backslashes into
// slashes, looks up the path's file id (FindFileId 0x205ED0), opens it (OpenFile 0x205110(path, 0, 1)) and calls
// 0x201010(a, key, c, nameBuffer, file, id); an opened file is registered (0x205F98). Returns 0x201010's answer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201428, OpenKeyedFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), key = arg(ctx, 1), c = arg(ctx, 2), path = arg(ctx, 3), name = arg(ctx, 4);
    const Frame frame(ctx, 0x270);
    const int saves[6][2] = {{16, 0x260}, {17, 0x250}, {18, 0x240}, {19, 0x230}, {20, 0x220}, {21, 0x210}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x200), reg64(ctx, 31));

    const uint32_t k0 = g.ld32(key), k1 = g.ld32(key + 4u), k2 = g.ld32(key + 8u), k3 = g.ld32(key + 0xCu);
    uint32_t node = g.ld32(0x5C0170u + (((k0 + k1 + k2 + k3) & 0x3Fu) << 2));
    uint32_t found = 0;
    if (node != 0)
    {
        setReg(ctx, 7, k0); // the walk leaves the first key word in a3 and 0 in a2
        setReg(ctx, 6, 0u);
        for (; node != 0; node = g.ld32(node + 8u))
            if (g.ld32(node + 0x28u) == k0 && g.ld32(node + 0x2Cu) == k1 && g.ld32(node + 0x30u) == k2 &&
                g.ld32(node + 0x34u) == k3)
            {
                found = node;
                setReg(ctx, 6, 1u);
                break;
            }
    }
    setReg(ctx, 9, 0u);

    const uint32_t nameBuf = frame.at(0), pathBuf = frame.at(0x100);
    uint32_t file = 0, id = 0;
    if (found == 0)
    {
        call(rdram, ctx, runtime, g.ld32(0x731094u), {nameBuf, name}); // string copy hook (0x73108C +8)
        call(rdram, ctx, runtime, g.ld32(0x731094u), {pathBuf, path});
        call(rdram, ctx, runtime, 0x205DC8u, {nameBuf}); // BackslashToSlash
        call(rdram, ctx, runtime, 0x205DC8u, {pathBuf});
        id = call(rdram, ctx, runtime, 0x205ED0u, {pathBuf}); // FindFileId
        file = call(rdram, ctx, runtime, 0x205110u, {pathBuf, 0u, 1u}); // OpenFile_205110
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x201010u, {a, key, c, nameBuf, file, id});
    if (file != 0)
        call(rdram, ctx, runtime, 0x205F98u, {file}); // RegisterAndRefresh
    ret(ctx, result);
}
