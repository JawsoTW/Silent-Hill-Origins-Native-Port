// 0x20EED0 InitMemoryMgr(cinfo): libjpeg jinit_memory_mgr. A 0x68-byte memory manager (jpeg_get_small; out of
// memory is error 0x36 after jpeg_mem_term) with its eleven methods, max_memory_to_use from jpeg_mem_init,
// max_alloc_chunk 1,000,000,000, empty small / large pool lists and virtual array lists, total_space_allocated
// 0x68, then put in cinfo +4. A JPEGMEM environment value ("%ld%c", thousands, or millions with m / M) replaces
// max_memory_to_use. Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20EED0, InitMemoryMgr, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    g.st32(cinfo + 4u, 0u);
    call(rdram, ctx, runtime, 0x20F4A8u, {cinfo}); // jpeg_mem_init
    const uint32_t maxToUseAt = frame.at(8);
    g.st64(maxToUseAt, reg64(ctx, 2));
    const uint32_t m = call(rdram, ctx, runtime, 0x20F3E8u, {cinfo, 0x68u}); // jpeg_get_small
    if (m == 0)
    {
        call(rdram, ctx, runtime, 0x20F4B0u, {cinfo}); // jpeg_mem_term
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x36u); // JERR_OUT_OF_MEMORY
        g.st32(g.ld32(cinfo) + 0x18u, 0u);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
    }
    static const uint32_t kMethods[11] = {
        0x20DC68u, // alloc_small
        0x20F0A0u, // alloc_large
        0x20DE80u, // alloc_sarray
        0x20E0B0u, // alloc_barray
        0x20F1E0u, // request_virt_sarray
        0x20F2B0u, // request_virt_barray
        0x20E2E8u, // realize_virt_arrays
        0x20E8C8u, // access_virt_sarray
        0x20EAF8u, // access_virt_barray
        0x20ED30u, // free_pool
        0x20F380u, // self_destruct
    };
    for (uint32_t k = 0; k < 11; ++k)
        g.st32(m + k * 4u, kMethods[k]);
    g.st64(m + 0x38u, 1000000000ull); // max_alloc_chunk
    g.st64(m + 0x30u, g.ld64(maxToUseAt)); // max_memory_to_use
    for (int32_t pool = 1; pool >= 0; --pool)
    {
        g.st32(m + 0x40u + static_cast<uint32_t>(pool) * 4u, 0u); // small_list
        g.st32(m + 0x48u + static_cast<uint32_t>(pool) * 4u, 0u); // large_list
    }
    g.st32(m + 0x50u, 0u);     // virt_sarray_list
    g.st64(m + 0x58u, 0x68u);  // total_space_allocated
    g.st32(m + 0x54u, 0u);     // virt_barray_list
    // the method addresses the game leaves in registers for the next two calls
    const int left[7] = {5, 6, 7, 8, 9, 10, 11};
    const uint32_t leftVals[7] = {0x20E0B0u, 0x20F1E0u, 0x20F2B0u, 0x20E2E8u, 0x20E8C8u, 0x20EAF8u, 0x20ED30u};
    for (int k = 0; k < 7; ++k)
        setReg(ctx, left[k], leftVals[k]);
    g.st32(cinfo + 4u, m);
    const uint32_t env = call(rdram, ctx, runtime, 0x315008u, {0x6A5598u}); // getenv("JPEGMEM")
    if (env == 0)
        return ret(ctx, 0x78u);
    const uint32_t chAt = frame.at(0);
    g.st8(chAt, 'x');
    const uint32_t got = call(rdram, ctx, runtime, 0x313F98u, {env, 0x6A55A0u, maxToUseAt, chAt}); // sscanf "%ld%c"
    if (static_cast<int32_t>(got) <= 0)
        return ret(ctx, got);
    const int8_t ch = static_cast<int8_t>(g.ld8(chAt));
    if (ch == 'm' || ch == 'M')
        g.st64(maxToUseAt, g.ld64(maxToUseAt) * 1000u);
    const uint64_t bytes = g.ld64(maxToUseAt) * 1000u;
    g.st64(m + 0x30u, bytes);
    setReg64(ctx, 2, bytes);
    retVoid(ctx);
}
