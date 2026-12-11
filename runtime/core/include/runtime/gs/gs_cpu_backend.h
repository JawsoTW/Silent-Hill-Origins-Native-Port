#pragma once

#include "runtime/gs/gs_backend.h"
#include "runtime/gs/gs_texture_page_cache.h"

#include <array>
#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

class GSCpuBackend final : public GSRasterBackend
{
public:
    GSCpuBackend();
    ~GSCpuBackend() override;

    void Initialize(uint8_t *vram, uint32_t vramSize) override;
    void Reset() override;

    void Submit(const GSPrimitiveBatch &batch) override;
    void LoadClut(const GSTex0Reg &tex0, const GSTexClutReg &texclut) override;
    void BeginTransfer(const GSTransferCommand &command) override;
    void UploadImage(const uint8_t *data, uint32_t sizeBytes) override;

    void Flush() override;
    void TextureFlush() override;
    void Sync(GSSyncReason reason) override;
    PresentationFrame Present(const GSPresentationRequest &request) override;

    bool ClearFramebuffer(const GSContext &context, uint32_t rgba) override;
    uint32_t ConsumeLocalToHostBytes(uint8_t *dst, uint32_t maxBytes) override;

    uint32_t ReadVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y) const override;
    void WriteVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y, uint32_t value) override;
    void SnapshotVram(std::vector<uint8_t> &out) const override;
    GSTransferSnapshot GetTransferSnapshot() const override;

private:
    // Drawing on several threads (sho patch 0020): Submit() queues the primitive; each worker draws every queued
    // primitive, but only the rows it owns (8-row bands, interleaved), so workers never touch the same pixel and
    // each one keeps the primitives' order for its pixels. Anything else that touches GS memory first waits for
    // the queue to empty (DrainUnlocked), and so does a primitive whose texture is in memory a queued primitive
    // draws to. Palettes are versioned so loading one doesn't have to wait. PS2X_GS_THREADS sets the number of
    // threads (1: draw immediately, as before).
    struct QueuedPrimitive
    {
        GSPrimitiveBatch batch;
        uint32_t clutSlot = 0;
    };
    static constexpr uint32_t kRingSize = 4096u;
    static constexpr uint32_t kClutSlots = 64u;
    void StartWorkersUnlocked();
    void StopWorkers();
    void WorkerMain(uint32_t index);
    void DrainUnlocked() const;
    uint64_t MinDone() const;
    bool TextureOverlapsPending(const GSDrawState &state) const;
    void NotePendingTargets(const GSDrawState &state);
    void PublishClutUnlocked();

    uint32_t m_threadCount = 1;
    bool m_workersStarted = false;
    std::vector<std::thread> m_workers;
    std::unique_ptr<QueuedPrimitive[]> m_ring;
    std::atomic<uint64_t> m_written{0};
    std::unique_ptr<std::atomic<uint64_t>[]> m_done;
    std::atomic<bool> m_quit{false};
    std::atomic<uint32_t> m_sleepers{0};
    mutable std::atomic<bool> m_draining{false};
    mutable std::mutex m_wakeMutex;
    std::condition_variable m_wakeCv;
    mutable std::mutex m_doneMutex;
    mutable std::condition_variable m_doneCv;
    std::vector<std::unique_ptr<GSMem::TexturePageCache>> m_workerCaches;
    std::vector<std::array<uint16_t, 512>> m_clutSlotData;
    std::vector<uint64_t> m_clutSlotLastUse;
    uint32_t m_clutSlot = 0;
    bool m_clutDirty = true;
    mutable std::vector<std::pair<uint32_t, uint32_t>> m_pendingTargets; // VRAM byte ranges queued primitives draw to

    void ResetUnlocked();
    void LoadClutUnlocked(const GSTex0Reg &tex0, const GSTexClutReg &texclut);
    uint32_t ReadVramUnlocked(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y) const;
    uint32_t ReadTextureVramUnlocked(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y);
    void WriteVramUnlocked(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y, uint32_t value);

    void DrawPrimitive(const GSPrimitiveBatch &batch);
    void DrawSprite(const GSPrimitiveBatch &batch);
    void DrawTriangle(const GSPrimitiveBatch &batch);
    void DrawLine(const GSPrimitiveBatch &batch);
    void WritePixel(const GSDrawState &state, int x, int y, int z, uint8_t r, uint8_t g, uint8_t b, uint8_t a, uint8_t fog);
    uint32_t SampleTexture(const GSDrawState &state, float s, float t, float q, uint16_t u, uint16_t v);
    uint32_t LookupCLUT(const GSDrawState &state, uint8_t index, uint8_t cpsm, uint8_t csm, uint8_t csa, uint8_t sourcePsm);

    void PerformLocalToLocalTransfer();
    void PerformLocalToHostTransfer();
    PresentationFrame PresentFromLocalMemory(const GSPresentationRequest &request);
    bool CopyFrameToHostRgba(const GSFrameReg &frame,
                             uint32_t width,
                             uint32_t height,
                             std::vector<uint8_t> &outPixels,
                             bool preserveAlpha,
                             bool useLocalMemoryLayout,
                             bool frameBaseIsPages,
                             uint32_t sourceOriginX,
                             uint32_t sourceOriginY) const;

    using WriteVramFunc = void (*)(uint8_t *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    using ReadVramFunc = uint32_t (*)(uint8_t *, uint32_t, uint32_t, uint32_t, uint32_t);

    static constexpr size_t kPsmHandlerCount = 1u << 6u;
    mutable std::mutex m_mutex;
    uint8_t *m_vram = nullptr;
    uint32_t m_vramSize = 0;
    std::array<ReadVramFunc, kPsmHandlerCount> m_readVramFuncs{};
    std::array<WriteVramFunc, kPsmHandlerCount> m_writeVramFuncs{};
    std::array<uint16_t, 512> m_clut{};
    std::array<uint32_t, 2> m_clutCbp{};
    GSMem::TexturePageCache m_texturePageCache;

    GSTransferCommand m_transfer{};
    GSTransferSnapshot m_transferState{};
    std::vector<uint8_t> m_localToHostBuffer;
    size_t m_localToHostReadPos = 0;
};
