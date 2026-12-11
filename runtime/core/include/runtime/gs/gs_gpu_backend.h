#pragma once

// GS drawing on the GPU (sho patch 0049). The PS2's 4 MiB of GS local memory lives in a GPU buffer, laid out
// exactly as on the PS2 (swizzled pages/blocks/columns), and compute shaders do what GSCpuBackend does: each
// primitive is binned into 16x16 pixel tiles; one workgroup per tile walks the tile's primitives in order, one
// thread per pixel, with the CPU backend's rasterisation, texturing, tests and blending, reading and writing
// GS memory directly. So render-to-texture, palettes in GS memory and odd formats work the same as before.
// Image transfers, palette loads and local copies run on the GPU too. When the CPU needs GS memory (the
// picture on screen every vsync, local->host transfers, ReadVram), the buffer is copied back.
//
// GL runs on a thread of its own with a context the host provides (GSGpuSetContextHooks); with no hooks or no
// OpenGL 4.5, the GS stays on the CPU backend.

#include "runtime/gs/gs_backend.h"
#include "runtime/gs/gs_cpu_backend.h"

#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

struct GSGpuContextHooks
{
    bool (*makeCurrent)(void *user) = nullptr; // make a GL 4.5 core context current on the calling thread
    void *(*getProc)(const char *name) = nullptr;
    void *user = nullptr;
    bool sharesHostTextures = false; // sho patch 0070: the context shares objects with the one the host draws with
};
void GSGpuSetContextHooks(const GSGpuContextHooks &hooks);
// sho patch 0067: texture anti-aliasing for textures drawn smaller than they are (no mipmaps)
void GSGpuSetTextureAA(bool enabled);
bool GSGpuTextureAAEnabled();
bool GSGpuHasContextHooks();
// port 5300: before Start: the draw shaders are left out (a run where the GS draws nothing); built at a first draw
void GSGpuSetDrawShadersLater(bool later);
bool GSGpuDrawShadersLater();

// sho patch 0070: drawing at a higher resolution. The host says how much bigger than 512x448 the picture is shown
// (the window size / the PS2 size, fractions allowed); the backend draws everything that goes to a 512-wide
// 32-bit frame buffer (and its depth buffer) a second time at that resolution into its own copies, and when
// such a frame is on screen it is shown from there. Off when the scale is about 1 or PS2X_HIRES=0;
// PS2X_HIRES_MAX caps the scale (default 6). The hi-res picture is a GL texture shared with the host's context
// (GSGpuContextHooks::sharesHostTextures).
void GSGpuSetHiResScale(float sx, float sy);
// sho patch 0173: the size (pixels) the picture is shown at; the hi-res picture handed to the host is made that size
// (scaled by area from the hi-res drawing, which is a whole number of hi-res pixels per PS2 pixel). 0: as drawn.
void GSGpuSetHiResOutput(uint32_t w, uint32_t h);
struct GSGpuHiResFrame
{
    unsigned texture = 0;              // GL texture name (RGBA8, row 0 at the top)
    uint32_t width = 0, height = 0;    // the texture's size
    uint32_t usedWidth = 0, usedHeight = 0; // the part that is the picture
    uint64_t serial = 0;
};
// the hi-res picture for what was presented last, if it was drawn hi-res (render thread)
bool GSGpuHiResLatest(GSGpuHiResFrame &out);

class GSGpuBackend final : public GSRasterBackend
{
public:
    GSGpuBackend();
    ~GSGpuBackend() override;

    // starts the GL thread; false if there's no usable GL (use the CPU backend then)
    bool Start();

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
    // sho patch 0064: light the frame buffer with the flashlight (gs_flashlight.h), in order with the drawing
    void ApplyFlashlight(const struct GSFlashlightPass &pass);
    // sho patch 0070: tests: the hi-res copy of the colour buffer at this base block (empty if none)
    bool DebugReadHiRes(uint32_t block, std::vector<uint8_t> &rgba, uint32_t &width, uint32_t &height);
    // sho patch 1088: after Start, before the GS hands over its memory: the same uploads, palettes and drawing on the
    // GPU and on the CPU backend, compared byte for byte; false (logged) if this driver gets any of it wrong
    bool SelfTest();

    struct Impl;

private:
    // ---- recording (caller threads, under m_mutex)
    static constexpr uint32_t kPrimWords = 64u;
    struct PendingTarget
    {
        uint32_t start, end; // VRAM byte range
        uint32_t key;        // base | width | psm of the buffer that writes it
    };
    void AddPrimUnlocked(const uint32_t *words);
    void CutBatchUnlocked();
    bool TextureOverlapsPendingUnlocked(const GSDrawState &state) const;
    bool TargetConflictsUnlocked(const GSDrawState &state) const;
    void NoteTargetsUnlocked(const GSDrawState &state);
    void EncodeAndAdd(const GSPrimitiveBatch &batch);
    void EncodeLine(const GSPrimitiveBatch &batch);
    uint32_t PublishClutUnlocked();
    void LoadClutUnlocked(const GSTex0Reg &tex0, const GSTexClutReg &texclut);
    void PerformLocalToLocalUnlocked();
    // ---- sho patch 0070: hi-res copies of frame/depth buffers ("slots")
    struct HiSlot
    {
        bool used = false, valid = false, depth = false;
        uint32_t block = 0, fbw = 0, psm = 0;
        uint32_t start = 0, end = 0; // GS memory bytes it copies
        uint64_t lastUse = 0;
    };
    static constexpr int kHiSlots = 6;
    void HiUpdateScaleUnlocked();
    uint32_t HiPlanUnlocked(const GSDrawState &state, bool colourOnly, uint32_t rows);
    int HiSlotUnlocked(uint32_t block, uint32_t fbw, uint32_t psm, bool depth);
    void HiInvalidateUnlocked(uint32_t start, uint32_t end, int keep1 = -1, int keep2 = -1);
    void HiInvalidateAllUnlocked();
    std::array<HiSlot, kHiSlots> m_hi{};
    bool m_hiOn = false;
    uint32_t m_hiW = 0, m_hiH = 0;
    float m_hiSx = 1.0f, m_hiSy = 1.0f;
    uint64_t m_hiClock = 0;
    uint32_t m_curHi = 0; // the W_HI word for the primitives being encoded
    bool m_hiEverChecked = false;
    uint64_t m_presentSerial = 0;
    // sho patch 0075: the frames shown hi-res in a row, and the display setup of the last one
    uint32_t m_hiPresentStreak = 0;
    GSPresentationRequest m_hiLastRequest{};
    uint32_t m_hiLastWidth = 0, m_hiLastHeight = 0;
    // sho patch 0076: frame pacing (at most 2 hi-res frames queued for the GL thread) and its load report
    std::deque<uint64_t> m_frameTickets;
    void reportGlLoad(uint64_t serial);
    mutable std::atomic<uint64_t> m_glBusyNs{0};
    std::chrono::steady_clock::time_point m_glReportStart{};
    uint32_t m_glReportFrames = 0;
    uint64_t m_glReportMaxBehind = 0;
    // the CPU copy of GS memory (m_vram) brought up to date / sent back
    void MirrorFromGpuUnlocked() const;
    void MirrorToGpuUnlocked();

    // ---- the GL thread
    void Enqueue(std::function<void()> job) const;
    void RunAndWait(std::function<void()> job) const;
    uint64_t EnqueueTicket(std::function<void()> job) const; // sho patch 0075
    void WaitTicket(uint64_t ticket) const;
    void ThreadMain();

    mutable std::mutex m_mutex;
    std::unique_ptr<Impl> m_impl;
    uint8_t *m_vram = nullptr;
    uint32_t m_vramSize = 0;
    mutable bool m_mirrorValid = true; // m_vram matches the GPU's memory
    GSCpuBackend m_cpu;                // works on m_vram for what the CPU does (presentation, local->host, ...)

    std::vector<uint32_t> m_prims;     // the batch being recorded, kPrimWords per primitive
    std::vector<PendingTarget> m_pendingTargets;
    uint32_t m_curRows = 0; // sho patch 0108: the rows the primitive being added can reach (0: the scissor's)
    uint32_t m_batchKey = ~0u;

    // palettes: versions in GPU slots, as the CPU backend's
    static constexpr uint32_t kClutSlots = 1024u; // sho patch 0093: was 64 (a batch was cut at every 64th palette)
    uint32_t m_clutSlot = 0;
    bool m_clutDirty = true;
    std::array<uint32_t, 2> m_clutCbp{};
    std::vector<uint64_t> m_clutSlotBatch; // batch number that last used each slot
    // sho patch 0093: palette loads / copies waiting to go to the GL thread as one job (before any other job)
    mutable std::vector<uint32_t> m_clutOps;
    void FlushClutOps() const;
    // sho patch 1095: the image transfer pieces waiting to go to the GL thread as one upload job
    mutable std::vector<uint8_t> m_upBytes;
    mutable std::array<uint32_t, 9> m_upPrm{};
    mutable bool m_upPending = false;
    // sho patch 1097: the transfers before it in the same batch (9 values each, the last one data offset), where each
    // group starts (no two transfers in a group write the same 8 KiB page), and the pages the group writes (512 bits)
    mutable std::vector<uint32_t> m_upDone;
    mutable std::vector<uint32_t> m_upGroups;
    mutable std::array<uint64_t, 8> m_upPagesGroup{}, m_upPagesLast{};
    void FlushUpload() const;
    void ThrottleQueue() const;   // sho patch 0105: waits while too many jobs are queued for the GL thread
    std::thread::id m_glThreadId; // (set by the GL thread)
    uint64_t m_batchNumber = 1;
    struct ClutLoad
    {
        uint32_t params[16];
    };
    std::vector<ClutLoad> m_clutLoads; // this slot's loads (applied in order onto the previous slot)

    GSTransferCommand m_transfer{};
    GSTransferSnapshot m_transferState{};
    std::vector<uint8_t> m_localToHostBuffer;
    size_t m_localToHostReadPos = 0;

    // GL thread
    mutable std::mutex m_jobMutex;
    mutable std::condition_variable m_jobCv, m_doneCv;
    mutable std::deque<std::function<void()>> m_jobs;
    mutable uint64_t m_jobsQueued = 0, m_jobsDone = 0;
    bool m_quit = false;
    std::thread m_thread;
    bool m_started = false;
    bool m_selfTest = false; // sho patch 1088: SelfTest running (no librw hooks, no hi-res)
};
