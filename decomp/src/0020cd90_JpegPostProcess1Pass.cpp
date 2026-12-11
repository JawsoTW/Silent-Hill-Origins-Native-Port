// 0x20CD90 JpegPostProcess1Pass(cinfo, input_buf, in_row_group_ctr, in_row_groups_avail, output_buf, out_row_ctr,
// out_rows_avail): libjpeg's post_process_1pass: upsamples at most post->strip_height (cinfo->post at +0x1B0:
// +0xC buffer, +0x10 strip_height) rows into the strip buffer (cinfo->upsample at +0x1C4, method +4), colour-
// quantizes them into output_buf + *out_row_ctr (cinfo->cquantize at +0x1CC, method +4), and advances
// *out_row_ctr by the rows made (returned).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20CD90, JpegPostProcess1Pass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t cinfo = arg(ctx, 0), outputBuf = arg(ctx, 4), outRowCtr = arg(ctx, 5), outRowsAvail = arg(ctx, 6);
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    const uint32_t post = g.ld32(cinfo + 0x1B0u);
    const uint32_t numRows = frame.at(0x0);
    const uint32_t stripHeight = g.ld32(post + 0x10u);
    g.st32(numRows, 0);
    uint32_t maxRows = outRowsAvail - g.ld32(outRowCtr);
    if (stripHeight < maxRows)
        maxRows = stripHeight;
    const uint32_t upsample = g.ld32(cinfo + 0x1C4u);
    const uint32_t upsampleFn = g.ld32(upsample + 0x4u);
    call(rdram, ctx, runtime, upsampleFn, // (t3 holds the method's address, as in the game)
         {cinfo, arg(ctx, 1), arg(ctx, 2), arg(ctx, 3), g.ld32(post + 0xCu), numRows, maxRows, upsampleFn});
    const uint32_t cquantize = g.ld32(cinfo + 0x1CCu);
    call(rdram, ctx, runtime, g.ld32(cquantize + 0x4u),
         {cinfo, g.ld32(post + 0xCu), outputBuf + g.ld32(outRowCtr) * 4u, g.ld32(numRows)});
    const uint32_t rows = g.ld32(outRowCtr) + g.ld32(numRows);
    g.st32(outRowCtr, rows);
    ret(ctx, rows);
}
