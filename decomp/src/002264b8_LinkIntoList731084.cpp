// 0x2264B8 LinkIntoList731084(obj): obj's node (the pointer at +0xA0) goes at the front of the list whose head is
// at 0x731084, unless its byte 3 already has bits 0-1 set; then bits 0-1 of the node's byte 3 and bits 2-3 of obj's
// byte 3 are set. Links are { next, prev } at node + 8; prev of the first is the head's address. Returns obj.
// (Name is a guess. As in the game, an empty list writes the new link to address 4.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2264B8, LinkIntoList731084, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = 0x731084u;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t node = g.ld32(obj + 0xA0);
    const uint8_t nodeFlags = g.ld8(node + 3);
    if ((nodeFlags & 3u) == 0)
    {
        // (0306: obj->+0xA0 is read again before each use, as the original does: a link may overlap it)
        const uint32_t first = g.ld32(head);
        g.st32(node + 8, first);                         // link.next
        g.st32(g.ld32(obj + 0xA0) + 0xC, head);          // link.prev
        const uint32_t link = g.ld32(obj + 0xA0) + 8;
        g.st32(g.ld32(head) + 4, link);                  // first's prev
        g.st32(head, g.ld32(obj + 0xA0) + 8);
    }
    g.st8(g.ld32(obj + 0xA0) + 3, static_cast<uint8_t>(nodeFlags | 3u));
    g.st8(obj + 3, static_cast<uint8_t>(g.ld8(obj + 3) | 0xCu));
    ret(ctx, obj);
}
