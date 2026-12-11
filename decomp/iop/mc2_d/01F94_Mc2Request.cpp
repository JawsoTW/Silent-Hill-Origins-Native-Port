// mc2_d 0x1F94 Mc2Request(): (id, cmd, out, request): runs one EE request on the card whose dep has this id (0 when
// none). A new card answers 2 to everything but 4 and 13. The answer (g_answer: a sequence number, the id, the
// status, data) goes back with DepReply, or with DepSend after the pages for a read. *out = 0x2080. Commands:
// 1 read pages (with ECC check) / 8 read raw pages, 2 write pages (through the backup block when the erase block
// is shared with other data), 3 card spec, 4 is the card there, 5 backup state, 6 finish a cut-off rewrite,
// 7 copy a block, 9 erase a block, 10 the clock, 11 write raw pages, 12 probe, 13 clear the "new card" mark.
// Returns the status.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1F94, Mc2Request)
{
    const uint32_t f = frame(c, 0x58);
    saveRa(c, 0x54); // next to the clock buffer given to sceCdReadClock
    const uint32_t cmd = arg(c, 1), out = arg(c, 2);
    st32(c, c.sp, arg(c, 0)); // the id is kept in the caller's argument slot and read back from there
    const uint32_t portp = f + 0x20, slotp = f + 0x24;
    const uint32_t status = mod(c, g_status), answer = mod(c, g_answer), page = mod(c, g_page);
    const uint32_t pageSize = mod(c, g_pageSize), eccSize = mod(c, g_eccSize), request = mod(c, g_request);
    auto port = [&] { return ld32(c, portp); };
    auto slot = [&] { return ld32(c, slotp); };
    auto rq = [&] { return ld32(c, request); };
    auto reply = [&] {
        call(c, mod(c, fn::DepReply), ld32(c, c.sp), answer, 0x80);
        ret(c, ld32(c, status));
    };
    auto fail = [&] {
        st32(c, status, 0);
        reply();
    };

    const uint32_t found = call(c, mod(c, fn::FindPort), arg(c, 0), portp, slotp);
    st32(c, status, found);
    if (found == 0)
        return ret(c, 0);
    const uint32_t flag = call(c, mod(c, fn::Mc2GetFlag), port(), slot());
    if (flag == 2 && cmd != 4 && cmd != 0xD)
    {
        st32(c, status, flag);
        return reply();
    }
    call(c, mod(c, stub::memset), answer + 0xC, 0, 0x74);
    st32(c, request, arg(c, 3));
    st32(c, out, 0x2080);
    st32(c, answer + 8, 1);
    st32(c, answer + 4, ld32(c, c.sp));
    st32(c, answer + 0, ld32(c, answer) + 1);
    if (ld32(c, rq() + req::ecc) != 0 || cmd == 8)
        st32(c, eccSize, static_cast<int32_t>(ld32(c, rq() + req::pageSize)) / 128 * 3);
    else
        st32(c, eccSize, 0);
    st32(c, pageSize, ld32(c, rq() + req::pageSize) + ld32(c, eccSize));
    if (cmd == 1 || cmd == 8 || cmd == 2 || cmd == 5 || cmd == 6 || cmd == 0xB)
    {
        const uint32_t q = rq();
        const int32_t cardSize = static_cast<int32_t>(ld32(c, q + req::cardSize));
        const uint32_t pages = ld32(c, q + req::blockSize);
        if (cardSize < static_cast<int32_t>(ld32(c, q + req::page) + ld32(c, q + req::count)) ||
            cardSize < static_cast<int32_t>((ld32(c, q + req::backupBlock) + 1) * pages) ||
            cardSize < static_cast<int32_t>((ld32(c, q + req::backupBlock2) + 1) * pages))
            return fail();
    }
    switch (cmd)
    {
    case 1: // read pages
    case 8:
    {
        if (cmd == 8)
            st32(c, rq() + req::count, 1);
        uint32_t at = 0x80; // where the next page goes in the EE's buffer (after the answer)
        for (uint32_t k = 0; static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, rq() + req::count)); ++k)
        {
            uint32_t r = call(c, mod(c, fn::ReadPage), port(), slot(), ld32(c, rq() + req::page) + k, ld32(c, pageSize), page);
            if (cmd == 1 && r != 0)
                r = call(c, mod(c, fn::EccCheck), page, ld32(c, rq() + req::pageSize), ld32(c, eccSize));
            if (r == 0)
                st32(c, status, 0);
            if (cmd == 1)
            {
                call(c, mod(c, fn::DepSend), ld32(c, c.sp), at, page, ld32(c, rq() + req::pageSize));
                at += ld32(c, rq() + req::pageSize);
            }
            else
                call(c, mod(c, fn::DepSend), ld32(c, c.sp), at, page,
                     static_cast<uint32_t>(static_cast<int32_t>(ld32(c, pageSize)) / 128 + 1) << 7);
        }
        call(c, mod(c, fn::DepSend), ld32(c, c.sp), 0, answer, 0x80);
        return ret(c, ld32(c, status));
    }
    case 2: // write pages
    {
        uint32_t from = 0; // offset of the next page in the request's data
        int32_t pg = static_cast<int32_t>(ld32(c, rq() + req::page));
        for (;;)
        {
            uint32_t q = rq();
            const int32_t pages = static_cast<int32_t>(ld32(c, q + req::blockSize));
            const uint32_t start = pg - smod(c, pg, pages); // the erase block's first page
            // a block shared with pages the request doesn't write goes through the backup block
            bool backup = start != ld32(c, q + req::backupBlock) * pages && start != ld32(c, q + req::backupBlock2) * pages;
            if (ld32(c, rq() + req::backupBlock2) == 0)
                backup = false;
            if (backup)
            {
                uint32_t r = call(c, mod(c, fn::BackupRecover), port(), slot());
                st32(c, status, r);
                if (r == 0)
                    return reply();
                q = rq();
                st32(c, page, sdiv(c, start, ld32(c, q + req::blockSize))); // the backup names the block
                call(c, mod(c, fn::EccMake), page, ld32(c, q + req::pageSize), ld32(c, eccSize));
                q = rq();
                r = call(c, mod(c, fn::WritePage), port(), slot(), ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize),
                         page, ld32(c, pageSize));
                st32(c, status, r);
                if (r == 0)
                    return reply();
                q = rq();
                r = call(c, mod(c, fn::CopyBlock), port(), slot(), ld32(c, q + req::backupBlock),
                         sdiv(c, start, ld32(c, q + req::blockSize)), 0);
                st32(c, status, r);
                if (r == 0)
                    return reply();
                q = rq();
                st32(c, page, sdiv(c, start, ld32(c, q + req::blockSize)));
                call(c, mod(c, fn::EccMake), page, ld32(c, q + req::pageSize), ld32(c, eccSize));
                q = rq();
                r = call(c, mod(c, fn::WritePage), port(), slot(),
                         ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize) + 1, page, ld32(c, pageSize));
                st32(c, status, r);
                if (r == 0)
                    return reply();
            }
            const uint32_t r = call(c, mod(c, fn::EraseBlock), port(), slot(), start);
            st32(c, status, r);
            if (r == 0)
                return reply();
            for (uint32_t k = 0; static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, rq() + req::blockSize)); ++k)
            {
                q = rq();
                const int32_t inBlock = smod(c, pg, static_cast<int32_t>(ld32(c, q + req::blockSize)));
                if (static_cast<int32_t>(k) == inBlock &&
                    pg < static_cast<int32_t>(ld32(c, q + req::page) + ld32(c, q + req::count)))
                {
                    // one of the request's pages
                    call(c, mod(c, stub::memcpy), page, q + from + req::data, ld32(c, q + req::pageSize));
                    call(c, mod(c, fn::EccMake), page, ld32(c, rq() + req::pageSize), ld32(c, eccSize));
                    if (call(c, mod(c, fn::WritePage), port(), slot(), pg, page, ld32(c, pageSize)) == 0 ||
                        call(c, mod(c, fn::ReadPage), port(), slot(), pg, ld32(c, pageSize), page) == 0 ||
                        call(c, mod(c, fn::EccCheck), page, ld32(c, rq() + req::pageSize), ld32(c, eccSize)) == 0)
                        st32(c, status, 0);
                    ++pg;
                    from += ld32(c, rq() + req::pageSize);
                }
                else if (backup)
                {
                    // a page the request doesn't write: back from the backup copy, then compared
                    q = rq();
                    if (call(c, mod(c, fn::ReadPage), port(), slot(), ld32(c, q + req::backupBlock) * ld32(c, q + req::blockSize) + k,
                             ld32(c, pageSize), page) == 0)
                        return fail();
                    if (call(c, mod(c, fn::WritePage), port(), slot(), start + k, page, ld32(c, pageSize)) == 0)
                        return fail();
                    if (call(c, mod(c, fn::ReadPage), port(), slot(), start + k, ld32(c, pageSize), mod(c, g_verify)) == 0)
                        return fail();
                    st32(c, status, call(c, mod(c, stub::memcmp), page, mod(c, g_verify), ld32(c, pageSize)) == 0 ? 1 : 0);
                    continue;
                }
                if (ld32(c, status) == 0)
                    return reply();
            }
            if (backup)
            {
                q = rq();
                if (call(c, mod(c, fn::EraseBlock), port(), slot(), ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize)) == 0)
                    return fail();
            }
            q = rq();
            if (!(pg < static_cast<int32_t>(ld32(c, q + req::page) + ld32(c, q + req::count))))
                return reply();
        }
    }
    case 3: // card spec
    {
        const uint32_t r = call(c, mod(c, fn::GetSpec), port(), slot(), page);
        st32(c, status, r);
        if (r == 0)
            return reply();
        st32(c, answer + 0xC, ld32(c, page));
        st32(c, answer + 0x10, ld32(c, page + 4));
        return reply();
    }
    case 4: // is the card there (and new?)
        if (call(c, mod(c, fn::GetTerminator), port(), slot()) == 0)
            return fail();
        st32(c, status, call(c, mod(c, fn::Mc2GetFlag), port(), slot()) == 2 ? 2 : 1);
        return reply();
    case 13: // the EE has seen the new card
        st32(c, status, 1);
        call(c, mod(c, fn::Mc2SetFlag), port(), slot(), 0);
        return reply();
    case 6:
        st32(c, status, call(c, mod(c, fn::BackupRecover), port(), slot()));
        return reply();
    case 5:
    {
        const uint32_t r = call(c, mod(c, fn::BackupCheck), port(), slot(), f + 0x28);
        const uint32_t block = ld32(c, f + 0x28);
        st32(c, status, r);
        st32(c, status + 4, block);
        return reply();
    }
    case 7:
        st32(c, status, call(c, mod(c, fn::CopyBlock), port(), slot(), ld32(c, rq() + req::to), ld32(c, rq() + req::from), 0));
        return reply();
    case 9:
        st32(c, status, call(c, mod(c, fn::EraseBlock), port(), slot(), ld32(c, rq() + req::to) * ld32(c, rq() + req::blockSize)));
        return reply();
    case 10: // the clock
    {
        const uint32_t r = call(c, mod(c, stub::sceCdReadClock), f + 0x18);
        st32(c, status, r);
        const uint32_t lo = ld32(c, f + 0x18), hi = ld32(c, f + 0x1C);
        st32(c, status + 4, lo);
        st32(c, status + 8, hi);
        return reply();
    }
    case 11: // write raw pages (erasing each 16-page block as it is reached), all from the request's first page
    {
        if (static_cast<int32_t>(ld32(c, rq() + req::count)) <= 0)
            return reply();
        for (uint32_t k = 0;;)
        {
            const uint32_t pg = ld32(c, rq() + req::page) + k;
            if ((pg & 0xF) == 0)
            {
                const uint32_t r = call(c, mod(c, fn::EraseBlock), port(), slot(), pg);
                st32(c, status, r);
                if (r == 0)
                    return reply();
            }
            const uint32_t q = rq();
            call(c, mod(c, stub::memcpy), page, q + req::data, ld32(c, q + req::pageSize));
            call(c, mod(c, fn::EccMake), page, ld32(c, rq() + req::pageSize), ld32(c, eccSize));
            const uint32_t r = call(c, mod(c, fn::WritePage), port(), slot(), ld32(c, rq() + req::page) + k, page, ld32(c, pageSize));
            st32(c, status, r);
            ++k;
            if (r == 0 || !(static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, rq() + req::count))))
                return reply();
        }
    }
    case 12:
        st32(c, status, call(c, mod(c, fn::Mc2Probe), port(), slot()));
        return reply();
    default:
        return reply();
    }
}
