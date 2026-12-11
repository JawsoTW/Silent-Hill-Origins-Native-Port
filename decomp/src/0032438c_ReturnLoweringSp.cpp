// 0x32438C ReturnLoweringSp(): just "jr ra". Its delay slot is the next function's first instruction (SifInitRpc's
// addiu sp, sp, -0x40), so on the PS2 it returns with sp 0x40 lower; nothing seems to call it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x32438C, ReturnLoweringSp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    // PS2RECOMP-QUIRK: PS2Recomp ends this function before the delay slot at 0x324390, so sp is left as it was; the EE
    // runs that delay slot (sp -= 0x40). Kept as PS2Recomp has it, the tested reference.
    retVoid(ctx);
}
