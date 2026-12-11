// 0x2DE358 MatchGroupId(unused, owner, search): a ForEachGroup 0x2E4018 callback (CreateVoiceFromRecord 0x2DED18
// passes it). Walks the owner's group list (+0x20, next +0; each group is the node - 0x40) for a group whose id
// (+0x30) is the word *search+0 points at; when found it goes into search+4 and 1 is returned (stop), else 0.
// Reached only through a pointer; its funcs2 entry 0x2DE350 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DE358, MatchGroupId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = reg(ctx, 5) + 0x20u, search = reg(ctx, 6);
    uint32_t result = 0;
    for (uint32_t node = g.ld32(list); node != list; node = g.ld32(node))
    {
        const uint32_t group = node - 0x40u;
        if (g.ld32(group + 0x30u) == g.ld32(g.ld32(search)))
        {
            g.st32(search + 4u, group);
            result = 1;
            break;
        }
    }
    setReg(ctx, 2, result);
    retVoid(ctx);
}
