#pragma once

// sho patch 0058: the SIO2 (the controller-port serial interface) and a memory card behind it.
//
// The game saves with libmc2: its file system runs on the EE, and MC2_D.IRX on the IOP reads and writes the card's
// pages through DBCMAN/SIO2D/SIO2MAN.IRX (all from the disc, run by the IOP emulator) -- which drive the SIO2
// hardware. Nothing emulated that hardware: a transfer was started and never finished, so no card was ever found.
// This emulates the SIO2 registers (0x1F808200..0x1F808284), the SIO2in/SIO2out DMA channels (11/12, which
// SIO2MAN starts through dmacman's dmac_request/dmac_transfer), the end-of-transfer interrupt (IRQ 17), and a PS2
// memory card on port 2 (memory card slot 1; patch 0078) answering the card's command set (the same bytes PCSX2
// answers with). The card is an 8 MB image with ECC (the PCSX2 .ps2 layout, 528-byte pages: a PCSX2 card file can be dropped in), mc0/Mcd001.ps2 in
// the folder the game runs in (PS2X_MEMCARD overrides the path); a new one is blank, like a new card, and the game
// offers to format it. Pads and other devices answer "nothing connected" (the game reads the pads on the EE side).
// PS2X_MC_LOG=1 logs every card command.

#include <cstdint>
#include <cstdio>
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace ps2x::iop::detail
{
    class MemoryCard
    {
    public:
        static constexpr uint32_t kPageSize = 512u;
        static constexpr uint32_t kSpareSize = 16u;
        static constexpr uint32_t kRawPage = kPageSize + kSpareSize;
        static constexpr uint32_t kPagesPerBlock = 16u;
        static constexpr uint32_t kPages = 16384u; // 8 MB
        static constexpr uint32_t kImageSize = kRawPage * kPages;

        ~MemoryCard();
        bool open(const std::string &path); // loads it, or creates a blank one
        [[nodiscard]] bool present() const noexcept { return m_open8204 || !m_data.empty(); }

        // a whole command, as sent (the first byte is 0x81); the answer has the same length
        std::vector<uint8_t> command(const std::vector<uint8_t> &in);

    private:
        void save(uint32_t offset, uint32_t size);
        // port 8204: the image's byte at `off` (< kImageSize): in m_data (whole image, PS2X_8204_OFF=1) or in the
        // 64 KB piece of it read from the card file the first time it's touched
        uint8_t &byte8204(uint32_t off);

        static constexpr uint32_t kChunk8204 = 65536u;
        std::vector<uint8_t> m_data;
        std::vector<std::unique_ptr<uint8_t[]>> m_chunks8204;
        std::FILE *m_read8204 = nullptr; // the card file for reading when it can't be opened for writing
        bool m_open8204 = false;
        std::string m_path;
        std::FILE *m_file = nullptr;
        uint8_t m_term = 0x55u;
        uint32_t m_sector = 0u;
        uint32_t m_transfer = 0u; // byte offset of the next read/write in the image
    };

    class Sio2
    {
    public:
        static constexpr uint32_t kBase = 0x1F808200u;
        static constexpr uint32_t kEnd = 0x1F808284u;
        static constexpr int kIrq = 17;

        [[nodiscard]] static bool owns(uint32_t phys) noexcept { return phys >= kBase && phys < kEnd; }

        uint32_t read(uint32_t phys);
        // returns the delay (IOP cycles) of the interrupt when this write starts a transfer
        std::optional<uint64_t> write(uint32_t phys, uint32_t value, uint8_t *ram, uint32_t ramSize);

        // dmacman (channel 11 = SIO2in, 12 = SIO2out): size is in words per block
        void dmaRequest(uint32_t channel, uint32_t address, uint32_t size, uint32_t count);
        void dmaTransfer(uint32_t channel);
        // where the last transfer's SIO2out DMA wrote (address, bytes)
        [[nodiscard]] std::pair<uint32_t, uint32_t> lastDmaOut() const noexcept { return m_lastOut; }

    private:
        std::optional<uint64_t> run(uint8_t *ram, uint32_t ramSize);
        std::vector<uint8_t> device(uint32_t port, const std::vector<uint8_t> &command);
        MemoryCard &card();

        struct Dma
        {
            uint32_t address = 0u, size = 0u, count = 0u;
            bool requested = false, started = false;
        };
        uint32_t m_send3[16] = {};
        uint32_t m_send12[8] = {}; // SEND1/SEND2 pairs (port control)
        uint32_t m_ctrl = 0u;
        uint32_t m_recv1 = 0x1D100u, m_recv2 = 0xFu, m_recv3 = 0u;
        uint32_t m_istat = 0u;
        uint32_t m_unknown278 = 0u, m_unknown27c = 0u;
        std::vector<uint8_t> m_fifoIn;
        std::deque<uint8_t> m_fifoOut;
        Dma m_dma[2];
        MemoryCard m_card;
        bool m_cardOpened = false;
        uint64_t m_transfers = 0u;
        std::pair<uint32_t, uint32_t> m_lastOut{0u, 0u};
    };
}
