// sio2man 0x01D4 Sio2SendTransfer(td): loads a sio2_transfer_data into the SIO2: the port control words, the
// 16-entry command list, the bytes to send (through the FIFO), and DMA for the big in/out blocks when given.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x01D4, Sio2SendTransfer)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x28);
    for (uint32_t port = 0; port < 4; ++port)
    {
        call(c, mod(c, fn::sio2_portN_ctrl1_set), port, ld32(c, t + td::port_ctrl1 + port * 4));
        call(c, mod(c, fn::sio2_portN_ctrl2_set), port, ld32(c, t + td::port_ctrl2 + port * 4));
    }
    for (uint32_t n = 0; n < 16; ++n)
        call(c, mod(c, fn::sio2_regN_set), n, ld32(c, t + td::regdata + n * 4));
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, t + td::in_size)); ++i)
        call(c, mod(c, fn::sio2_data_out), ld8(c, ld32(c, t + td::in) + i));
    if (ld32(c, t + td::in_dma_addr) != 0)
    {
        call(c, mod(c, stub::sceSetSliceDMA), IOP_DMAC_SIO2in, ld32(c, t + td::in_dma_addr),
             ld32(c, t + td::in_dma_size), ld32(c, t + td::in_dma_count), 1); // 1: to the device
        call(c, mod(c, stub::sceStartDMA), IOP_DMAC_SIO2in);
    }
    if (ld32(c, t + td::out_dma_addr) != 0)
    {
        call(c, mod(c, stub::sceSetSliceDMA), IOP_DMAC_SIO2out, ld32(c, t + td::out_dma_addr),
             ld32(c, t + td::out_dma_size), ld32(c, t + td::out_dma_count), 0); // 0: from the device
        call(c, mod(c, stub::sceStartDMA), IOP_DMAC_SIO2out);
    }
    else
        ret(c, 0); // v0 still holds the (zero) out_dma address
}
