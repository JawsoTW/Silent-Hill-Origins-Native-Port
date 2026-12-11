// 0x2AEEA8 BuildIslands_2AEEA8(world): the step's island pass. space = [[world +0x70] +0]; its bodies are at +0x50
// (word table by index), with bit sets +0x5C (awake), +0x60 (moved), +0x70 and +0x74 (visited), and an island
// stack of halfword indices at +0x78 (count +0x7C, +0x80 its size). A body has flags at +8, its index (halfword)
// at +0x20 and its group at +0x24 (group bit sets +0x60 and +0x64, by body index).
//  1. clears +0x2C of each listed contact's object (world +0x3E0, 0x14 bytes each, count +0x3E4) and empties the
//     world's lists (+0x3E4, +0x90, +0x78, +0x84, +0xB8, space +0x7C) and the space's +0x70 / +0x74 sets;
//  2. for each awake body not visited yet: a body whose group has it in +0x64 but not in +0x60 wakes the group
//     (WakeGroup_2AD0B8); otherwise a body of a group holding it in +0x60 is listed (world +0x74, count +0x78), it
//     is pushed on the island stack, marked visited and added (AddToIsland_2AF880);
//  3. for each stacked body: CollectContacts_2AC958 appends contacts (world +0x80, 0x14 bytes, count +0x84, room
//     +0x88); contacts whose bodies are both outside their groups' +0x64 sets are swap-removed; then
//     CollectJoints_2C4B30 appends joints (world +0x8C, 0xE0 bytes, count +0x90, room +0x94), and each joint
//     body (+0xB4 / +0xBC) in its group's +0x64 set goes to AddJointBody_2AF730;
//  4. each body in +0x60 but not awake and with flag 2 goes to Sleep_2AD448;
//  5. the listed bodies (+0x74) and the list at +0xB4 (two bodies at +0x50 / +0x58 of each) not in their groups'
//     +0x60 sets are swap-removed.
// The fakes in the kit hash every argument register, so the register writes are kept as the game does them,
// including the four-times unrolled loops.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AEEA8, BuildIslands_2AEEA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    enum { A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10, T3 = 11 };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const uint32_t world = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const auto mult = [&](uint32_t a, uint32_t b) { // mult: lo / hi, the low word returned
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    // is the body in its group's bit set at `field`? (a0 = the bit, a1 = the set, as the game leaves them)
    const auto inGroupSet = [&](uint32_t body, uint32_t group, uint32_t field) {
        const uint32_t id = g.ld16(body + 0x20u);
        const uint32_t set = g.ld32(group + field);
        R(A1, set);
        R(A0, 1u << (id & 0x1Fu));
        return (g.ld32(set + ((id >> 5) << 2)) & (1u << (id & 0x1Fu))) != 0u;
    };

    g.st32(0x683034u, 0u);
    const uint32_t space = g.ld32(g.ld32(world + 0x70u));

    // 1. the contacts' objects (+0x2C cleared), four at a time
    {
        const uint32_t n = g.ld32(world + 0x3E4u);
        if (n != 0u)
        {
            uint32_t off = 0, done = 0;
            R(A0, 0u);
            const auto one = [&] {
                const uint32_t obj = g.ld32(g.ld32(world + 0x3E0u) + off);
                if (obj != 0u)
                    g.st32(obj + 0x2Cu, 0u);
                off += 0x14u;
                ++done;
                R(A0, off);
            };
            int start;
            if (static_cast<int32_t>(n) <= 0)
                start = 2;
            else if ((n & 3u) == 0u)
                start = 3;
            else if ((n & 3u) < 2u)
                start = 2;
            else if ((n & 3u) < 3u)
                start = 1;
            else
                start = 0;
            bool more = true;
            if (start <= 0)
                one();
            if (start <= 1)
                one();
            if (start <= 2)
            {
                one();
                more = done < n;
            }
            while (more)
            {
                for (uint32_t k = 0; k < 4u; ++k)
                {
                    const uint32_t obj = g.ld32(g.ld32(world + 0x3E0u) + off + 0x14u * k);
                    if (obj != 0u)
                        g.st32(obj + 0x2Cu, 0u);
                }
                done += 4u;
                more = done < n;
                off += 0x50u;
                R(A0, off);
            }
        }
    }
    g.st32(world + 0x3E4u, 0u);
    g.st32(world + 0x90u, 0u);
    g.st32(world + 0x78u, 0u);
    g.st32(world + 0x84u, 0u);
    g.st32(world + 0xB8u, 0u);
    g.st32(space + 0x7Cu, 0u);
    if (g.ld32(space + 4u) != 0u)
    {
        uint32_t visited = g.ld32(space + 0x74u), other = g.ld32(space + 0x70u);
        uint32_t i = 0;
        do
        {
            g.st32(visited, 0u);
            ++i;
            g.st32(other, 0u);
            visited += 4u;
            R(A0, visited);
            other += 4u;
        } while (i < g.ld32(space + 4u));
    }

    // 2. the awake bodies not yet visited
    for (uint32_t word = 0; word < g.ld32(space + 4u); ++word)
    {
        if (g.ld32(g.ld32(space + 0x5Cu) + (word << 2)) == 0u)
            continue;
        uint32_t index = word << 5, mask = 1u;
        for (uint32_t bit = 0; bit < 0x20u; ++bit, ++index, mask <<= 1)
        {
            const uint32_t id = index & 0xFFFFu;
            R(T0, id);
            if ((g.ld32(g.ld32(space + 0x5Cu) + (word << 2)) & mask) == 0u)
                continue;
            const uint32_t idBit = 1u << (id & 0x1Fu);
            R(A0, idBit);
            R(A2, 1u);
            if (g.ld32(g.ld32(space + 0x74u) + ((id >> 5) << 2)) & idBit)
                continue; // visited
            const uint32_t bodies = g.ld32(space + 0x50u);
            R(T2, id << 2);
            R(T1, bodies);
            const uint32_t body = g.ld32(bodies + (id << 2));
            R(A1, body);
            const uint32_t group = g.ld32(body + 0x24u);
            R(A3, group);
            if (group != 0u)
            {
                const uint32_t own = g.ld16(body + 0x20u);
                const uint32_t ownBit = 1u << (own & 0x1Fu);
                R(A0, (own >> 5) << 2);
                R(A2, ownBit);
                if ((g.ld32(g.ld32(group + 0x64u) + ((own >> 5) << 2)) & ownBit) != 0u &&
                    (g.ld32(g.ld32(group + 0x60u) + ((own >> 5) << 2)) & ownBit) == 0u)
                {
                    R(A0, group);
                    R(A2, 0u);
                    call(rdram, ctx, runtime, 0x2AD0B8u, {}); // WakeGroup(group, body, 0)
                    continue;
                }
                const uint32_t again = g.ld32(bodies + (id << 2)); // the table as read before
                R(A2, again);
                const uint32_t group2 = g.ld32(again + 0x24u);
                if (group2 != 0u && inGroupSet(again, group2, 0x60u))
                {
                    const uint32_t n = g.ld32(world + 0x78u);
                    g.st32(g.ld32(world + 0x74u) + (n << 2), again);
                    g.st32(world + 0x78u, n + 1u);
                }
            }
            // push it on the island stack, mark it visited and add it
            const uint32_t depth = g.ld32(space + 0x7Cu);
            g.st16(g.ld32(space + 0x78u) + (depth << 1), static_cast<uint16_t>(id));
            const uint32_t at = ((id >> 5) << 2) + g.ld32(space + 0x74u);
            R(A3, at);
            g.st32(space + 0x7Cu, depth + 1u);
            const uint32_t slot = (id << 2) + g.ld32(space + 0x50u);
            R(A2, slot);
            const uint32_t set = g.ld32(at) | (1u << (id & 0x1Fu));
            R(A0, world);
            R(A1, g.ld32(slot));
            g.st32(at, set);
            call(rdram, ctx, runtime, 0x2AF880u, {}); // AddToIsland(world, body)
        }
    }

    // 3. the stacked bodies' contacts and joints
    for (uint32_t s = 0; s < g.ld32(space + 0x7Cu); ++s)
    {
        const uint32_t first = g.ld32(world + 0x84u);
        const uint32_t firstJoint = g.ld32(world + 0x90u);
        R(A0, space);
        R(T2, mult(first, 0x14u));
        R(A2, g.ld32(world + 0x80u) + first * 0x14u);
        R(A1, g.ld16(g.ld32(space + 0x78u) + (s << 1)));
        R(T0, g.ld32(space + 0x80u));
        R(A3, g.ld32(world + 0x88u) - first);
        R(T1, g.ld32(space + 0x70u));
        call(rdram, ctx, runtime, 0x2AC958u, {}); // CollectContacts(space, index, at, room, ...)
        uint32_t count = g.ld32(world + 0x84u) + reg(ctx, 2);
        g.st32(world + 0x84u, count);
        uint32_t c = first;
        if (c < count)
        {
            uint32_t off = mult(c, 0x14u);
            R(T1, off);
            R(T3, 0x14u);
            R(T2, 1u);
            uint32_t contacts = g.ld32(world + 0x80u);
            R(T0, contacts);
            for (;;)
            {
                const uint32_t entry = off + contacts;
                R(A3, entry);
                const uint32_t bodyA = g.ld32(entry), bodyB = g.ld32(entry + 8u);
                R(A2, bodyB);
                const uint32_t groupA = g.ld32(bodyA + 0x24u);
                bool keep = groupA != 0u && inGroupSet(bodyA, groupA, 0x64u);
                if (!keep)
                {
                    const uint32_t groupB = g.ld32(bodyB + 0x24u);
                    keep = groupB != 0u && inGroupSet(bodyB, groupB, 0x64u);
                }
                if (keep)
                {
                    off += 0x14u;
                    R(T1, off);
                    ++c;
                }
                else
                {
                    // swap-remove: the last contact moves here
                    const uint32_t last = g.ld32(world + 0x84u) - 1u;
                    const uint32_t from = mult(last, 0x14u) + contacts;
                    R(A0, from - contacts);
                    g.st32(world + 0x84u, last);
                    const uint64_t w0 = g.ldu64(from), w1 = g.ldu64(from + 8u);
                    setReg64(ctx, A1, w0);
                    setReg64(ctx, A2, w1);
                    const uint32_t w2 = g.ld32(from + 0x10u);
                    g.stu64(entry, w0);
                    g.stu64(entry + 8u, w1);
                    g.st32(entry + 0x10u, w2);
                }
                if (!(c < g.ld32(world + 0x84u)))
                    break;
                contacts = g.ld32(world + 0x80u);
                R(T0, contacts);
            }
        }
        {
            const uint32_t joints = g.ld32(world + 0x90u);
            R(T0, g.ld32(world + 0x94u) - firstJoint);
            mult(first, 0x14u);
            const uint32_t jointAt = g.ld32(world + 0x8Cu) + mult(joints, 0xE0u);
            R(A0, world);
            R(A1, g.ld32(world + 0x80u) + first * 0x14u);
            R(A2, g.ld32(world + 0x84u) - first);
            R(A3, jointAt);
            call(rdram, ctx, runtime, 0x2C4B30u, {}); // CollectJoints(world, contacts, count, at, room)
        }
        const uint32_t jointCount = g.ld32(world + 0x90u) + reg(ctx, 2);
        g.st32(world + 0x90u, jointCount);
        uint32_t j = firstJoint;
        if (j < jointCount)
        {
            uint32_t off = mult(j, 0xE0u);
            do
            {
                const uint32_t joint = g.ld32(world + 0x8Cu) + off;
                for (uint32_t side = 0xB4u; side <= 0xBCu; side += 8u)
                {
                    const uint32_t body = g.ld32(joint + side);
                    R(A2, body);
                    const uint32_t group = g.ld32(body + 0x24u);
                    if (group == 0u)
                        continue;
                    const bool in = inGroupSet(body, group, 0x64u);
                    R(A1, body);
                    if (in)
                    {
                        R(A0, world);
                        call(rdram, ctx, runtime, 0x2AF730u, {}); // AddJointBody(world, body)
                    }
                }
                ++j;
                off += 0xE0u;
            } while (j < g.ld32(world + 0x90u));
        }
    }

    // 4. bodies that moved but are not awake: those with flag 2 go to sleep
    for (uint32_t word = 0; word < g.ld32(space + 4u); ++word)
    {
        const uint32_t awakeAt = g.ld32(space + 0x5Cu) + (word << 2);
        R(A0, awakeAt);
        const uint32_t moved = g.ld32(g.ld32(space + 0x60u) + (word << 2));
        R(A1, moved);
        const uint32_t bits = moved & ~g.ld32(awakeAt);
        if (bits == 0u)
            continue;
        uint32_t mask = 1u;
        for (uint32_t bit = 0; bit < 0x20u; ++bit, mask <<= 1)
        {
            if ((bits & mask) == 0u)
                continue;
            const uint32_t id = ((word << 5) + bit) & 0xFFFFu;
            const uint32_t body = g.ld32(g.ld32(space + 0x50u) + (id << 2));
            R(A1, body);
            if (g.ld32(body + 8u) & 2u)
            {
                R(A0, space);
                call(rdram, ctx, runtime, 0x2AD448u, {}); // Sleep(space, body)
            }
        }
    }

    // 5. drop listed bodies whose groups do not hold them in +0x60 (swap-remove)
    if (g.ld32(world + 0x78u) != 0u)
    {
        const uint32_t list = g.ld32(world + 0x74u);
        R(A3, list);
        R(T0, 1u);
        uint32_t at = list, i = 0;
        R(A2, at);
        do
        {
            const uint32_t body = g.ld32(at);
            const uint32_t group = g.ld32(body + 0x24u);
            if (group != 0u && inGroupSet(body, group, 0x60u))
            {
                at += 4u;
                R(A2, at);
                ++i;
            }
            else
            {
                const uint32_t last = g.ld32(world + 0x78u) - 1u;
                g.st32(world + 0x78u, last);
                g.st32(at, g.ld32(list + (last << 2)));
            }
        } while (i < g.ld32(world + 0x78u));
    }
    if (g.ld32(world + 0xB8u) != 0u)
    {
        const uint32_t list = g.ld32(world + 0xB4u);
        R(T0, list);
        R(T1, 1u);
        uint32_t at = list, i = 0;
        R(A3, at);
        do
        {
            const uint32_t item = g.ld32(at);
            R(A2, item);
            bool keep = false;
            for (uint32_t side = 0x50u; side <= 0x58u && !keep; side += 8u)
            {
                const uint32_t body = g.ld32(item + side);
                const uint32_t group = g.ld32(body + 0x24u);
                keep = group != 0u && inGroupSet(body, group, 0x60u);
            }
            if (keep)
            {
                at += 4u;
                R(A3, at);
                ++i;
            }
            else
            {
                const uint32_t last = g.ld32(world + 0xB8u) - 1u;
                g.st32(world + 0xB8u, last);
                g.st32(at, g.ld32(list + (last << 2)));
            }
        } while (i < g.ld32(world + 0xB8u));
    }
    ret(ctx, world);
}
