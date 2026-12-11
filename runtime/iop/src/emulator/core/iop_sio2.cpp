#include "iop_sio2.h"
#include "ps2x_iop_debug.h" // port 6404: debug / test switches need debug\sho_debug.dll

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <filesystem>

// sho patch 0058: see iop_sio2.h
namespace ps2x::iop::detail
{
    namespace
    {
        bool mcLogOn()
        {
            static const bool on = []
            {
                const char *e = ps2xIopDebugEnv("PS2X_MC_LOG");
                return e && *e && *e != '0';
            }();
            return on;
        }
    }

    MemoryCard::~MemoryCard()
    {
        if (m_file)
            std::fclose(m_file);
        if (m_read8204)
            std::fclose(m_read8204);
    }

    // port 8204: THE CARD IMAGE NO LONGER HELD WHOLE IN RAM (12-10: "less ram"). The game's saves are N.sav
    // files since 2400, but the game still looks at the card at boot, and the whole 8 MB image was read into memory
    // for that (8.2 MB for the run in the RAM counter's list, MemoryCard::command). Now the image is read from the
    // card file in 64 KB pieces the first time each is touched (a look at the card reads a few pieces); writes still
    // go to the file at once, as before. A card that could not be read or made is blank (0xFF) pieces in memory, as
    // before. PS2X_8204_OFF=1: the whole image read at open, as before
    namespace
    {
        bool mc8204On()
        {
            static const bool on = []
            {
                const char *e = std::getenv("PS2X_8204_OFF");
                const bool o = !(e && *e == '1');
                std::fprintf(stderr, "[mc] port 8204: the memory card image read in 64 KB pieces when used, not held whole%s\n",
                             o ? " (PS2X_8204_OFF=1: held whole)" : " - OFF");
                return o;
            }();
            return on;
        }
    }

    uint8_t &MemoryCard::byte8204(uint32_t off)
    {
        if (!m_open8204)
            return m_data[off];
        const uint32_t ci = off / kChunk8204;
        std::unique_ptr<uint8_t[]> &chunk = m_chunks8204[ci];
        if (!chunk)
        {
            chunk.reset(new uint8_t[kChunk8204]);
            std::memset(chunk.get(), 0xFF, kChunk8204);
            const uint32_t start = ci * kChunk8204, size = std::min(kChunk8204, kImageSize - start);
            if (std::FILE *f = m_file ? m_file : m_read8204)
            {
                std::fseek(f, static_cast<long>(start), SEEK_SET);
                const size_t got = std::fread(chunk.get(), 1, size, f);
                (void)got; // (a short read leaves the rest erased, 0xFF)
            }
        }
        return chunk[off % kChunk8204];
    }

    bool MemoryCard::open(const std::string &path)
    {
        if (mc8204On())
        {
            m_path = path;
            m_open8204 = true;
            m_chunks8204.clear();
            m_chunks8204.resize((kImageSize + kChunk8204 - 1u) / kChunk8204);
            bool fresh = true;
            if (std::FILE *f = std::fopen(path.c_str(), "rb"))
            {
                std::fseek(f, 0, SEEK_END);
                const long got = std::ftell(f);
                std::fclose(f);
                if (got == static_cast<long>(kImageSize))
                    fresh = false;
                else
                {
                    std::fprintf(stderr, "[mc] %s is not an 8 MB card image (%ld bytes): left alone, using a blank card in memory\n",
                                 path.c_str(), got);
                    m_path.clear();
                    return true;
                }
            }
            if (fresh)
            {
                std::error_code ec;
                const std::filesystem::path p(path);
                if (p.has_parent_path())
                    std::filesystem::create_directories(p.parent_path(), ec);
                if (std::FILE *f = std::fopen(path.c_str(), "wb"))
                {
                    std::vector<uint8_t> blank(kChunk8204, 0xFFu);
                    for (uint32_t done = 0; done < kImageSize; done += kChunk8204)
                        std::fwrite(blank.data(), 1, std::min(kChunk8204, kImageSize - done), f);
                    std::fclose(f);
                    std::fprintf(stderr, "[mc] created a new (unformatted) 8 MB memory card: %s\n", path.c_str());
                }
                else
                {
                    std::fprintf(stderr, "[mc] can't create %s: the card works but saves are lost on exit\n", path.c_str());
                    m_path.clear();
                }
            }
            else
                std::fprintf(stderr, "[mc] memory card in slot 1: %s\n", path.c_str());
            if (!m_path.empty())
            {
                m_file = std::fopen(m_path.c_str(), "r+b");
                if (!m_file && !fresh)
                    m_read8204 = std::fopen(m_path.c_str(), "rb"); // (read-only: read as before, writes lost)
            }
            return true;
        }
        m_path = path;
        m_data.assign(kImageSize, 0xFFu);
        bool fresh = true;
        if (std::FILE *f = std::fopen(path.c_str(), "rb"))
        {
            const size_t got = std::fread(m_data.data(), 1, kImageSize, f);
            std::fclose(f);
            if (got == kImageSize)
                fresh = false;
            else
            {
                std::fprintf(stderr, "[mc] %s is not an 8 MB card image (%zu bytes): left alone, using a blank card in memory\n",
                             path.c_str(), got);
                m_path.clear();
                m_data.assign(kImageSize, 0xFFu);
                return true;
            }
        }
        if (fresh)
        {
            std::error_code ec;
            const std::filesystem::path p(path);
            if (p.has_parent_path())
                std::filesystem::create_directories(p.parent_path(), ec);
            // blank (erased), like a new card or one PCSX2 creates: the game offers to format it
            if (std::FILE *f = std::fopen(path.c_str(), "wb"))
            {
                std::fwrite(m_data.data(), 1, kImageSize, f);
                std::fclose(f);
                std::fprintf(stderr, "[mc] created a new (unformatted) 8 MB memory card: %s\n", path.c_str());
            }
            else
            {
                std::fprintf(stderr, "[mc] can't create %s: the card works but saves are lost on exit\n", path.c_str());
                m_path.clear();
            }
        }
        else
            std::fprintf(stderr, "[mc] memory card in slot 1: %s\n", path.c_str());
        if (!m_path.empty())
            m_file = std::fopen(m_path.c_str(), "r+b");
        return true;
    }

    void MemoryCard::save(uint32_t offset, uint32_t size)
    {
        static int s_saves = 0; // sho patch 0097: the first writes to the card file are logged
        if (s_saves < 4)
        {
            ++s_saves;
            std::fprintf(stderr, "[mc] writing the card file: %u bytes at 0x%x%s\n", size, offset,
                         m_file ? "" : " -- the file isn't open, so this is lost on exit");
        }
        if (!m_file || offset >= kImageSize)
            return;
        size = std::min(size, kImageSize - offset);
        std::fseek(m_file, static_cast<long>(offset), SEEK_SET);
        if (m_open8204) // port 8204: from the pieces (each touched one is in memory: the write just changed it)
            for (uint32_t done = 0; done < size;)
            {
                const uint32_t off = offset + done, n = std::min(size - done, kChunk8204 - off % kChunk8204);
                std::fwrite(&byte8204(off), 1, n, m_file);
                done += n;
            }
        else
            std::fwrite(m_data.data() + offset, 1, size, m_file);
        std::fflush(m_file);
    }

    std::vector<uint8_t> MemoryCard::command(const std::vector<uint8_t> &in)
    {
        const size_t len = in.size();
        std::vector<uint8_t> out;
        out.reserve(len);
        out.push_back(0x00); // the answers to the 0x81 and command bytes
        out.push_back(0x00);
        auto at = [&](size_t i) -> uint8_t { return i < len ? in[i] : 0u; };
        // pad with zeros, then 0x2B and the terminator, to `length` bytes
        auto twoBTerminator = [&](size_t length)
        {
            while (out.size() + 2 < length)
                out.push_back(0x00);
            out.push_back(0x2B);
            out.push_back(m_term);
        };
        const uint8_t cmd = at(1);
        switch (cmd)
        {
        case 0x21: // set erase sector
        case 0x22: // set write sector
        case 0x23: // set read sector
        {
            m_sector = at(2) | (at(3) << 8) | (at(4) << 16) | (static_cast<uint32_t>(at(5)) << 24);
            m_transfer = m_sector * kRawPage;
            twoBTerminator(9);
            break;
        }
        case 0x26: // get specs
        {
            const uint8_t spec[8] = {static_cast<uint8_t>(kPageSize & 0xFF), static_cast<uint8_t>(kPageSize >> 8),
                                     static_cast<uint8_t>(kPagesPerBlock & 0xFF), static_cast<uint8_t>(kPagesPerBlock >> 8),
                                     static_cast<uint8_t>(kPages & 0xFF), static_cast<uint8_t>((kPages >> 8) & 0xFF),
                                     static_cast<uint8_t>((kPages >> 16) & 0xFF), static_cast<uint8_t>(kPages >> 24)};
            uint8_t x = 0;
            out.push_back(0x2B);
            for (uint8_t b : spec)
            {
                out.push_back(b);
                x ^= b;
            }
            out.push_back(x);
            out.push_back(m_term);
            break;
        }
        case 0x27: // set terminator
            m_term = at(2);
            out.push_back(0x00);
            out.push_back(0x2B);
            out.push_back(m_term);
            break;
        case 0x28: // get terminator
            out.push_back(0x2B);
            out.push_back(m_term);
            out.push_back(m_term);
            break;
        case 0x42: // write data
        {
            const uint32_t n = at(2);
            out.push_back(0x00);
            out.push_back(0x2B);
            uint8_t x = 0;
            const uint32_t start = m_transfer;
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint8_t b = at(3 + i);
                x ^= b;
                if (m_transfer < kImageSize)
                    byte8204(m_transfer) &= b; // flash: writes can only clear bits (erase sets them)
                ++m_transfer;
                out.push_back(0x00);
            }
            save(start, n);
            out.push_back(x);
            out.push_back(m_term);
            break;
        }
        case 0x43: // read data
        {
            const uint32_t n = at(2);
            out.push_back(0x00);
            out.push_back(0x2B);
            uint8_t x = 0;
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint8_t b = m_transfer < kImageSize ? byte8204(m_transfer) : 0xFFu;
                ++m_transfer;
                x ^= b;
                out.push_back(b);
            }
            out.push_back(x);
            out.push_back(m_term);
            break;
        }
        case 0x82: // erase block (at the sector set by 0x21)
        {
            const uint32_t start = m_transfer;
            if (start < kImageSize)
            {
                const uint32_t size = std::min(kPagesPerBlock * kRawPage, kImageSize - start);
                for (uint32_t i = 0; i < size; ++i) // (port 8204: through the pieces)
                    byte8204(start + i) = 0xFFu;
                save(start, size);
            }
            twoBTerminator(4);
            break;
        }
        case 0xF0: // authentication (data XOR); the card isn't checked
        {
            const uint8_t mode = at(2);
            switch (mode)
            {
            case 0x01: case 0x02: case 0x04: case 0x0F: case 0x11: case 0x13:
            {
                out.push_back(0x00);
                out.push_back(0x2B);
                uint8_t x = 0;
                for (uint32_t i = 0; i < 8; ++i)
                {
                    x ^= at(3 + i);
                    out.push_back(0x00);
                }
                out.push_back(x);
                out.push_back(m_term);
                break;
            }
            case 0x06: case 0x07: case 0x0B:
                twoBTerminator(14);
                break;
            default:
                twoBTerminator(5);
                break;
            }
            break;
        }
        case 0xF3:
            m_term = 0x55; // ready
            twoBTerminator(5);
            break;
        case 0xBF: case 0xF7:
            twoBTerminator(5);
            break;
        default: // 0x11 probe, 0x12, 0x81 end of read/write, ...
            twoBTerminator(4);
            break;
        }
        // exactly as long as the command
        if (out.size() < len)
        {
            // keep 0x2B/terminator at the end when the command is longer than its answer
            std::vector<uint8_t> padded(len, 0x00);
            std::copy(out.begin(), out.begin() + 2, padded.begin());
            std::copy(out.begin() + 2, out.end(), padded.end() - static_cast<long>(out.size() - 2));
            out.swap(padded);
        }
        out.resize(len);
        return out;
    }

    MemoryCard &Sio2::card()
    {
        if (!m_cardOpened)
        {
            m_cardOpened = true;
            const char *env = std::getenv("PS2X_MEMCARD");
            m_card.open(env && *env ? env : "mc0/Mcd001.ps2");
        }
        return m_card;
    }

    uint32_t Sio2::read(uint32_t phys)
    {
        const uint32_t off = phys - kBase;
        if (off < 0x40u)
            return m_send3[off / 4u];
        if (off < 0x60u)
            return m_send12[(off - 0x40u) / 4u];
        switch (off)
        {
        case 0x64:
        {
            if (m_fifoOut.empty())
                return 0xFFu;
            const uint8_t b = m_fifoOut.front();
            m_fifoOut.pop_front();
            return b;
        }
        case 0x68: return m_ctrl;
        case 0x6C: return m_recv1;
        case 0x70: return m_recv2;
        case 0x74: return m_recv3;
        case 0x78: return m_unknown278;
        case 0x7C: return m_unknown27c;
        case 0x80: return m_istat;
        default: return 0u;
        }
    }

    std::optional<uint64_t> Sio2::write(uint32_t phys, uint32_t value, uint8_t *ram, uint32_t ramSize)
    {
        const uint32_t off = phys - kBase;
        // sho patch 0058 (follow-up): say once that the IOP drives the SIO2 at all; with PS2X_MC_LOG, the first
        // 200 register writes
        static bool s_seen = false;
        if (!s_seen)
        {
            s_seen = true;
            std::fprintf(stderr, "[mc] the IOP started using the SIO2 (controller/memory card port)\n");
        }
        static int s_writes = 0;
        if (mcLogOn() && s_writes < 200)
        {
            ++s_writes;
            std::fprintf(stderr, "[sio2] write 0x%02x = 0x%08x\n", off, value);
        }
        if (off < 0x40u)
        {
            m_send3[off / 4u] = value;
            return std::nullopt;
        }
        if (off < 0x60u)
        {
            m_send12[(off - 0x40u) / 4u] = value;
            return std::nullopt;
        }
        switch (off)
        {
        case 0x60:
            m_fifoIn.push_back(static_cast<uint8_t>(value));
            return std::nullopt;
        case 0x68:
            if (value & 0xCu) // reset the FIFOs
            {
                m_fifoIn.clear();
                m_fifoOut.clear();
            }
            m_ctrl = value & ~0xDu;
            if (value & 1u)
                return run(ram, ramSize);
            return std::nullopt;
        case 0x78: m_unknown278 = value; return std::nullopt;
        case 0x7C: m_unknown27c = value; return std::nullopt;
        case 0x80: m_istat &= ~value; return std::nullopt; // acknowledged by writing the bits back
        default: return std::nullopt;
        }
    }

    void Sio2::dmaRequest(uint32_t channel, uint32_t address, uint32_t size, uint32_t count)
    {
        if (mcLogOn())
            std::fprintf(stderr, "[sio2] dma_request ch %u addr 0x%x size %u count %u\n", channel, address, size, count);
        if (channel != 11u && channel != 12u)
            return;
        Dma &d = m_dma[channel - 11u];
        d.address = address & 0x1FFFFFu;
        d.size = size;
        d.count = count;
        d.requested = true;
        d.started = false;
    }

    void Sio2::dmaTransfer(uint32_t channel)
    {
        if (channel == 11u || channel == 12u)
        {
            Dma &d = m_dma[channel - 11u];
            d.started = d.requested;
        }
    }

    std::vector<uint8_t> Sio2::device(uint32_t port, const std::vector<uint8_t> &command)
    {
        // sho patch 0078: the memory card slots are SIO2 ports 2 and 3 (0 and 1 are the controllers): DBCMAN/MC2_D
        // talk to slot 1's card on port 2 (patch 0058 had put it on port 0, where MC2_D never looks: "no memory card")
        if (!command.empty() && command[0] == 0x81u && port == 2u && card().present())
        {
            m_recv1 = 0x1100u;
            std::vector<uint8_t> answer = m_card.command(command);
            // sho patch 0097: always say what the card is asked to do (the first of each kind of command, then a
            // count every 2000 commands): "can't save" needs to show whether the game ever formats / writes
            {
                static uint32_t s_counts[256] = {};
                static uint32_t s_total = 0;
                const uint8_t c = command.size() > 1 ? command[1] : 0u;
                if (s_counts[c]++ == 0u)
                    std::fprintf(stderr, "[mc] first card command %02x (%s)\n", c,
                                 c == 0x42 ? "write" : c == 0x43 ? "read" : c == 0x82 ? "erase block" :
                                 c == 0x21 ? "set erase sector" : c == 0x22 ? "set write sector" :
                                 c == 0x23 ? "set read sector" : c == 0x26 ? "get specs" : c == 0xF0 ? "auth" : "other");
                // sho patch 0100: the first 400 exchanges in full (the save flow stops somewhere after 0x26)
                if (ps2xIopDebugTools() && s_total < 400u) // port 6405: only with the debug tools
                {
                    std::fprintf(stderr, "[mc] #%u", s_total + 1u);
                    for (size_t i = 0; i < std::min<size_t>(command.size(), 24); ++i)
                        std::fprintf(stderr, " %02x", command[i]);
                    if (command.size() > 24)
                        std::fprintf(stderr, " ..(%zu)", command.size());
                    std::fprintf(stderr, " ->");
                    for (size_t i = 0; i < std::min<size_t>(answer.size(), 24); ++i)
                        std::fprintf(stderr, " %02x", answer[i]);
                    if (answer.size() > 24)
                        std::fprintf(stderr, " .. %02x %02x", answer[answer.size() - 2], answer.back());
                    std::fprintf(stderr, "\n");
                }
                if (++s_total % 2000u == 0u && ps2xIopDebugTools()) // port 6405
                    std::fprintf(stderr, "[mc] %u card commands: %u reads, %u writes, %u block erases\n", s_total,
                                 s_counts[0x43], s_counts[0x42], s_counts[0x82]);
            }
            if (mcLogOn())
            {
                std::fprintf(stderr, "[mc] port %u cmd %02x len %zu:", port, command.size() > 1 ? command[1] : 0, command.size());
                for (size_t i = 0; i < std::min<size_t>(command.size(), 12); ++i)
                    std::fprintf(stderr, " %02x", command[i]);
                std::fprintf(stderr, " ->");
                for (size_t i = 0; i < std::min<size_t>(answer.size(), 12); ++i)
                    std::fprintf(stderr, " %02x", answer[i]);
                std::fprintf(stderr, "\n");
            }
            return answer;
        }
        if (!command.empty() && command[0] == 0x81u) // (sho patch 0100: always, the first 40)
        {
            static int s_unanswered = 0;
            if (s_unanswered++ < 40)
            {
                std::fprintf(stderr, "[mc] card command on port %u not answered (no card there):", port);
                for (size_t i = 0; i < std::min<size_t>(command.size(), 12); ++i)
                    std::fprintf(stderr, " %02x", command[i]);
                std::fprintf(stderr, "\n");
            }
        }
        m_recv1 = 0x1D100u; // nothing answered
        return std::vector<uint8_t>(command.size(), 0xFFu);
    }

    std::optional<uint64_t> Sio2::run(uint8_t *ram, uint32_t ramSize)
    {
        std::vector<uint8_t> pio;
        pio.swap(m_fifoIn);
        size_t pioPos = 0;
        Dma &in = m_dma[0], &outDma = m_dma[1];
        const bool dmaIn = in.started;
        const uint32_t inBlock = dmaIn ? in.size * 4u : 0u;
        uint32_t blocksLeft = dmaIn ? in.count : 0u, block = 0u;

        std::vector<uint8_t> out;
        uint32_t bytes = 0u;
        m_recv1 = 0x1D100u;
        for (int i = 0; i < 16; ++i)
        {
            const uint32_t s3 = m_send3[i];
            const uint32_t len = (s3 >> 8) & 0x1FFu;
            if (s3 == 0u || len == 0u)
                break;
            std::vector<uint8_t> cmd;
            bool fromDma = false;
            if (pioPos < pio.size())
            {
                const size_t n = std::min<size_t>(len, pio.size() - pioPos);
                cmd.assign(pio.begin() + static_cast<long>(pioPos), pio.begin() + static_cast<long>(pioPos + n));
                pioPos += n;
            }
            else if (blocksLeft > 0u)
            {
                const uint32_t addr = in.address + block * inBlock;
                const uint32_t n = std::min(len, inBlock);
                for (uint32_t k = 0; k < n; ++k)
                    cmd.push_back(addr + k < ramSize ? ram[addr + k] : 0u);
                ++block;
                --blocksLeft;
                fromDma = true;
            }
            cmd.resize(len, 0u);
            const std::vector<uint8_t> answer = device(s3 & 3u, cmd);
            out.insert(out.end(), answer.begin(), answer.end());
            if (fromDma && inBlock > len)
                out.insert(out.end(), inBlock - len, 0u); // each DMA block holds one command
            bytes += len;
        }
        in = Dma{};
        m_lastOut = {0u, 0u};
        if (outDma.started)
        {
            const uint32_t n = outDma.size * 4u * outDma.count;
            m_lastOut = {outDma.address, n};
            for (uint32_t k = 0; k < n; ++k)
            {
                const uint32_t a = outDma.address + k;
                if (a < ramSize)
                    ram[a] = k < out.size() ? out[k] : 0u;
            }
            if (out.size() > n)
                m_fifoOut.insert(m_fifoOut.end(), out.begin() + n, out.end());
        }
        else
            m_fifoOut.insert(m_fifoOut.end(), out.begin(), out.end());
        outDma = Dma{};
        m_istat |= 1u;
        ++m_transfers;
        // ~ the time on the wire, kept short so loading and saving stay quick
        return static_cast<uint64_t>(2000u + bytes * 32u);
    }
}
