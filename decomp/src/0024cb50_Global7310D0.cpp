// 0x24CB50 Global7310D0(): the address 0x7310D0 (a game object kept there; 45 callers ask for it this way).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24CB50, Global7310D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x7310D0u);
}
