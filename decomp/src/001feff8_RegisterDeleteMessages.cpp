// 0x1FEFF8 RegisterDeleteMessages(): sets up the two pools (0x1FF580(0x800, 1), 0x1FF660(0x400, 1)) and registers
// the delete messages with 0x1FE690(slot, name, argument type): iMsgDeleteEventHandler, iMsgDeleteEntity,
// iMsgOnDeleteEntity (CEventHandler*) and OnRegisterDeleteEntity (CAttributeHandler*).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FEFF8, RegisterDeleteMessages, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FF580u, {0x800u, 1u});
    call(rdram, ctx, runtime, 0x1FF660u, {0x400u, 1u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x701A78u, 0x6A3548u /* iMsgDeleteEventHandler */, 0u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x701A80u, 0x6A3560u /* iMsgDeleteEntity */, 0u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x701A88u, 0x6A3578u /* iMsgOnDeleteEntity */, 0x6A3590u /* CEventHandler* */});
    call(rdram, ctx, runtime, 0x1FE690u,
         {0x701A90u, 0x6A35A0u /* OnRegisterDeleteEntity */, 0x6A35B8u /* CAttributeHandler* */});
    retVoid(ctx);
}
