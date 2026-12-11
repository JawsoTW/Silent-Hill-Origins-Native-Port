// 0x1918C0 CollectItem_1918C0(item, owner, equip): picks up an item in the world (nothing without its clump name
// +0xD4). A scripted item (+0x108) holds +0x104 = 1 and sends the ref 0x6F8898 from item+0x78 (0x1FF260); else the
// clump is found and handled (FindThenApply_17BA68 (0x17BA68)(*0x33870C, name)). A placed clump (+0xD8, +0xDC) is
// taken out of the world (0x25E668) and +0xDC cleared. The settings object 0x338B2C gets the item
// (CallWithFieldsC0C4_190440 (0x190440)) and, with equip, it is set as the held one (SetFieldE0 0x191370); +0xFC =
// owner. A scripted item fires its vtable entry +0x58/+0x5C (vtable +0x30) and, with the hud 0x339168, asks it to
// show event 6 (0x1B0930). Otherwise the message "msg_item_collected" / "msg_item_equipped" and the item's name
// (+0xD0 when equipping and set, else +0xCC) are looked up (0x1F3648), joined into a new wide string +0xF8
// (StrLen16, func_202490, sprintfWide), and either shown by the hud (event 8 with {result, text} on the stack; item
// +0x10C, which also sets +0x100 and sends 0x6F8898) or put in a new text box +0xF4 (0x2023C0(0xCC), Construct_153738,
// ResetBuffer_153ED0, SetPairC4 with the callback 0x191F30, Start_153108; ref 0x6F8880 sent, +0x100 = 0). Ends by
// reading the ref 0x6B4488 when it is live; v0 is what the game leaves there.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1918C0, CollectItem_1918C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    const uint32_t owner = arg(ctx, 1);
    const uint32_t equip = arg(ctx, 2);
    const Frame frame(ctx, 0x90);
    const uint32_t refs = item + 0x78;
    const uint32_t hud = 0x339168u;

    const uint32_t clumpName = g.ld32(item + 0xD4);
    if (clumpName == 0)
        return retVoid(ctx); // v0 as the caller left it
    uint32_t message = 0x6995B8u; // "msg_item_collected"
    if (g.ld32(item + 0x108) != 0)
    {
        g.st32(item + 0x104, 1);
        call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8898u, 0, 0x8000});
    }
    else
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), clumpName});
    const uint32_t placed = g.ld32(item + 0xD8);
    if (placed != 0)
    {
        const uint32_t clump = g.ld32(item + 0xDC);
        if (clump != 0)
        {
            call(rdram, ctx, runtime, 0x25E668u, {clump, placed});
            g.st32(item + 0xDC, 0);
        }
    }
    const uint32_t settings = g.ld32(0x338B2Cu);
    const uint32_t entry = call(rdram, ctx, runtime, 0x190440u, {settings, item, 0});
    if (equip != 0)
    {
        call(rdram, ctx, runtime, 0x191370u, {settings, entry});
        message = 0x6995D0u; // "msg_item_equipped"
    }
    g.st32(item + 0xFC, owner);

    if (g.ld32(item + 0x108) != 0)
    {
        const uint32_t vtable = g.ld32(item + 0x30);
        const int16_t adjust = int16_t(g.ld16(vtable + 0x58));
        call(rdram, ctx, runtime, g.ld32(vtable + 0x5C), {item + uint32_t(int32_t(adjust))});
        const uint32_t hudObj = g.ld32(hud);
        if (hudObj != 0)
        {
            setReg(ctx, 8, 1);
            call(rdram, ctx, runtime, 0x1B0930u, {hudObj, 6, entry, 1});
        }
    }
    else
    {
        const uint32_t text = call(rdram, ctx, runtime, 0x1F3648u, {message, 0});
        uint32_t namePtr = 0;
        if (equip != 0)
            namePtr = g.ld32(item + 0xD0);
        if (namePtr == 0)
            namePtr = g.ld32(item + 0xCC);
        const uint32_t name = call(rdram, ctx, runtime, 0x1F3648u, {namePtr, 0});
        uint32_t length = call(rdram, ctx, runtime, 0x317700u, {text});
        length += call(rdram, ctx, runtime, 0x317700u, {name});
        length += 2;
        const uint32_t joined = call(rdram, ctx, runtime, 0x202490u, {length << 1, 2});
        g.st32(item + 0xF8, joined);
        call(rdram, ctx, runtime, 0x314E00u, {joined, text, name}); // sprintfWide(joined, message, name)
        if (g.ld32(item + 0x10C) != 0)
        {
            g.st32(item + 0x100, 1);
            call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8898u, 0, 0x8000});
            const uint32_t hudObj = g.ld32(hud);
            if (hudObj != 0)
            {
                const uint32_t pair = frame.at(0);
                g.st32(pair, entry);
                g.st32(pair + 4, g.ld32(item + 0xF8));
                setReg(ctx, 8, 1);
                call(rdram, ctx, runtime, 0x1B0930u, {hudObj, 8, pair, 0});
            }
        }
        else
        {
            const uint32_t box = call(rdram, ctx, runtime, 0x153738u, {call(rdram, ctx, runtime, 0x2023C0u, {0xCC, 2})});
            g.st32(item + 0xF4, box);
            call(rdram, ctx, runtime, 0x153ED0u, {box, g.ld32(item + 0xF8), 0});
            call(rdram, ctx, runtime, 0x153F18u, {g.ld32(item + 0xF4), 0x191F30u, item});
            call(rdram, ctx, runtime, 0x153108u, {g.ld32(item + 0xF4)});
            call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8880u, 0, 0x8000});
            g.st32(item + 0x100, 0);
        }
    }

    const uint32_t ref = g.ld32(0x6B4488u);
    if (ref == g.ld32(0x701A70u))
        return ret(ctx, 0x6B0000u); // the lui left in v0
    const uint32_t pair = frame.at(0x10);
    if (g.ld32(ref) == 0)
        return ret(ctx, pair);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {pair})), retVoid(ctx));
}
