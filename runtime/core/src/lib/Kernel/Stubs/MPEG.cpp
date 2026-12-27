#include <chrono>
#include <atomic>
#include <cstdlib>
#include "Common.h"
#include "MPEG.h"
#include "runtime/ee_scheduler.h"
#include "runtime/ps2x_movie_frames.h" // port 4801
#include <mutex>

#if !defined(PS2X_HAS_FFMPEG)
#define PS2X_HAS_FFMPEG 1
#endif

#if PS2X_HAS_FFMPEG
extern "C"
{
#include <libavcodec/avcodec.h>
#include <libavutil/error.h>
#include <libavutil/log.h>
#include <libswscale/swscale.h>
}
#endif

#include <deque>
#include <memory>
#include <condition_variable>
#include <cstdio>
#include <filesystem>
#include <thread>
#include "ps2x_mem_5700.h" // port 5700: movie memory counted
#include "runtime/ps2_iso.h" // port 13200

#include "Syscalls/Helpers/State.h"

extern std::atomic<uint64_t> g_ps2xStatMpegNs; // [perf] (ps2_vif1_interpreter.cpp)
extern std::atomic<int> g_ps2xActivity;
// sho patch 0146: when a movie picture was last asked for (steady clock, ns): the screen shape's "a movie shows"
std::atomic<int64_t> g_ps2xLastMovieNs{0};
// port 7302: the movie the PC plays now is the main menu's (MOVIES\M\MENU?.PSS): its picture is the main menu's background
std::atomic<bool> g_ps2xMenuMovie7302{false};

// port 4801: the last pictures handed to the game, for librw to draw the movie from (runtime/ps2x_movie_frames.h)
namespace
{
    std::mutex g_movieFrames4801Mutex;
    Ps2xMovieFrame4801 g_movieFrames4801[3];
    uint64_t g_movieSerial4801 = 0;
    void keepMovieFrame4801(const std::vector<uint8_t> &rgba, int width, int height)
    {
        Ps2xMovieFrame4801 f;
        f.rgba = std::make_shared<const std::vector<uint8_t>>(rgba);
        f.width = width;
        f.height = height;
        std::lock_guard<std::mutex> lock(g_movieFrames4801Mutex);
        f.serial = ++g_movieSerial4801;
        g_movieFrames4801[2] = std::move(g_movieFrames4801[1]);
        g_movieFrames4801[1] = std::move(g_movieFrames4801[0]);
        g_movieFrames4801[0] = std::move(f);
    }
}
int ps2xMovieFrames4801(Ps2xMovieFrame4801 *out, int max)
{
    std::lock_guard<std::mutex> lock(g_movieFrames4801Mutex);
    int n = 0;
    for (int i = 0; i < 3 && n < max; ++i)
        if (g_movieFrames4801[i].rgba)
            out[n++] = g_movieFrames4801[i];
    return n;
}
int64_t ps2xNowNs4801()
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

namespace ps2_stubs
{
    namespace
    {
        struct MpegDecodedFrame
        {
            int width = 0;
            int height = 0;
            int repeatPict = 0;
            int64_t pts90k = -1;
            std::vector<uint8_t> rgba;
        };

#if PS2X_HAS_FFMPEG
        std::string ffmpegErrorString(int err)
        {
            std::array<char, AV_ERROR_MAX_STRING_SIZE> buffer{};
            if (av_strerror(err, buffer.data(), buffer.size()) < 0)
            {
                return "unknown FFmpeg error";
            }
            return std::string(buffer.data());
        }

        void configureFfmpegLogLevel()
        {
            static std::once_flag s_once;
            std::call_once(s_once, []
                           {
#if AGRESSIVE_LOGS
                               av_log_set_level(AV_LOG_WARNING);
#else
                               av_log_set_level(AV_LOG_ERROR);
#endif
                           });
        }

        class MpegFfmpegDecoder
        {
        public:
            MpegFfmpegDecoder() = default;

            ~MpegFfmpegDecoder()
            {
                reset();
            }

            MpegFfmpegDecoder(const MpegFfmpegDecoder &) = delete;
            MpegFfmpegDecoder &operator=(const MpegFfmpegDecoder &) = delete;

            bool feed(const uint8_t *data, size_t size, std::deque<MpegDecodedFrame> &frames, int64_t pts90k = -1, int64_t dts90k = -1)
            {
                if (!data || size == 0)
                {
                    return true;
                }

                if (!ensureInitialized())
                {
                    return false;
                }

                static uint32_t s_feedLogCount = 0u;
                const bool shouldLog = (s_feedLogCount < 32u);
                if (shouldLog)
                    ++s_feedLogCount;

                size_t totalParsed = 0u;
                size_t totalPacketsSent = 0u;
                size_t framesBefore = frames.size();

                const uint8_t *cursor = data;
                size_t remaining = size;
                int64_t parserPts = pts90k >= 0 ? pts90k : AV_NOPTS_VALUE;
                int64_t parserDts = dts90k >= 0 ? dts90k : AV_NOPTS_VALUE;
                while (remaining > 0)
                {
                    uint8_t *packetData = nullptr;
                    int packetSize = 0;
                    const int chunk = static_cast<int>(std::min<size_t>(
                        remaining, static_cast<size_t>(std::numeric_limits<int>::max())));
                    const int used = av_parser_parse2(
                        m_parser,
                        m_codecCtx,
                        &packetData,
                        &packetSize,
                        cursor,
                        chunk,
                        parserPts,
                        parserDts,
                        0);
                    if (used < 0)
                    {
                        std::cerr << "[MPEG] parser failed: " << ffmpegErrorString(used) << std::endl;
                        return false;
                    }
                    if (used == 0 && packetSize == 0)
                    {
                        break;
                    }

                    totalParsed += static_cast<size_t>(used);
                    cursor += used;
                    remaining -= static_cast<size_t>(used);

                    if (used > 0)
                    {
                        parserPts = AV_NOPTS_VALUE;
                        parserDts = AV_NOPTS_VALUE;
                    }

                    if (packetSize > 0)
                    {
                        ++totalPacketsSent;
                        if (!sendPacket(packetData, static_cast<size_t>(packetSize), frames, m_parser->pts, m_parser->dts))
                        {
                            return false;
                        }
                    }
                }

                if (shouldLog)
                {
                    PS2_IF_AGRESSIVE_LOGS({
                        std::cerr << "[MPEG:feed] inSize=" << size
                                  << " parsed=" << totalParsed
                                  << " packets=" << totalPacketsSent
                                  << " newFrames=" << (frames.size() - framesBefore)
                                  << " totalFrames=" << frames.size()
                                  << std::endl;
                    });
                }

                return true;
            }

            bool flush(std::deque<MpegDecodedFrame> &frames)
            {
                if (!m_initialized || m_drained)
                {
                    return true;
                }

                if (m_parser)
                {
                    uint8_t *packetData = nullptr;
                    int packetSize = 0;
                    const int used = av_parser_parse2(
                        m_parser,
                        m_codecCtx,
                        &packetData,
                        &packetSize,
                        nullptr,
                        0,
                        AV_NOPTS_VALUE,
                        AV_NOPTS_VALUE,
                        0);
                    (void)used;
                    if (packetSize > 0 && !sendPacket(packetData, static_cast<size_t>(packetSize), frames, m_parser->pts, m_parser->dts))
                    {
                        return false;
                    }
                }

                const int sendRet = avcodec_send_packet(m_codecCtx, nullptr);
                if (sendRet < 0 && sendRet != AVERROR_EOF)
                {
                    std::cerr << "[MPEG] decoder flush failed: " << ffmpegErrorString(sendRet) << std::endl;
                    return false;
                }

                const bool ok = receiveFrames(frames);
                m_drained = true;
                return ok;
            }

            void reset()
            {
                if (m_swsCtx)
                {
                    sws_freeContext(m_swsCtx);
                    m_swsCtx = nullptr;
                }
                if (m_frame)
                {
                    av_frame_free(&m_frame);
                }
                if (m_packet)
                {
                    av_packet_free(&m_packet);
                }
                if (m_codecCtx)
                {
                    avcodec_free_context(&m_codecCtx);
                }
                if (m_parser)
                {
                    av_parser_close(m_parser);
                    m_parser = nullptr;
                }

                m_swsWidth = 0;
                m_swsHeight = 0;
                m_swsFormat = AV_PIX_FMT_NONE;
                m_initialized = false;
                m_drained = false;
            }

        private:
            bool ensureInitialized()
            {
                if (m_initialized)
                {
                    return true;
                }

                configureFfmpegLogLevel();

                const AVCodec *codec = avcodec_find_decoder(AV_CODEC_ID_MPEG2VIDEO);
                if (!codec)
                {
                    std::cerr << "[MPEG] FFmpeg MPEG-2 decoder not found." << std::endl;
                    return false;
                }

                m_parser = av_parser_init(AV_CODEC_ID_MPEG2VIDEO);
                if (!m_parser)
                {
                    std::cerr << "[MPEG] FFmpeg MPEG-video parser not found." << std::endl;
                    return false;
                }

                m_codecCtx = avcodec_alloc_context3(codec);
                m_frame = av_frame_alloc();
                m_packet = av_packet_alloc();
                if (!m_codecCtx || !m_frame || !m_packet)
                {
                    std::cerr << "[MPEG] failed to allocate FFmpeg decoder state." << std::endl;
                    reset();
                    return false;
                }

                // sho patch 0180: MPEG-2 decoded on several cores, slice by slice (slice threads hand each picture
                // back from the same call, as one thread does: no frames held back), so the movie's decode stops
                // taking ~6.5 ms of the game thread's vsync. PS2X_MPEG_THREADS=n sets the count (1: as before; 0 or
                // unset: FFmpeg picks, from the cores).
                {
                    const char *e = std::getenv("PS2X_MPEG_THREADS");
                    m_codecCtx->thread_count = (e && std::atoi(e) > 0) ? std::atoi(e) : 0;
                    m_codecCtx->thread_type = FF_THREAD_SLICE;
                }
                m_codecCtx->pkt_timebase = AVRational{1, 90000};
                // feedElementaryStream() does not create the decoder until a valid
                // MPEG sequence header has been found.  Dropping non-key pictures
                // here therefore throws away real presentation frames and makes
                // movies finish early once the EE is fast enough to drain them.
                m_codecCtx->skip_frame = AVDISCARD_DEFAULT;
                m_codecCtx->err_recognition = 0;
                const int ret = avcodec_open2(m_codecCtx, codec, nullptr);
                if (ret < 0)
                {
                    std::cerr << "[MPEG] failed to open MPEG decoder: " << ffmpegErrorString(ret) << std::endl;
                    reset();
                    return false;
                }

                m_initialized = true;
                m_drained = false;
                return true;
            }

            bool sendPacket(const uint8_t *data,
                            size_t size,
                            std::deque<MpegDecodedFrame> &frames,
                            int64_t pts = AV_NOPTS_VALUE,
                            int64_t dts = AV_NOPTS_VALUE)
            {
                if (!data || size == 0)
                {
                    return true;
                }

                av_packet_unref(m_packet);
                const int allocRet = av_new_packet(m_packet, static_cast<int>(size));
                if (allocRet < 0)
                {
                    std::cerr << "[MPEG] failed to allocate packet: " << ffmpegErrorString(allocRet) << std::endl;
                    return false;
                }
                std::memcpy(m_packet->data, data, size);
                m_packet->pts = pts;
                m_packet->dts = dts;

                int ret = avcodec_send_packet(m_codecCtx, m_packet);
                if (ret == AVERROR(EAGAIN))
                {
                    if (!receiveFrames(frames))
                    {
                        av_packet_unref(m_packet);
                        return false;
                    }
                    ret = avcodec_send_packet(m_codecCtx, m_packet);
                }
                av_packet_unref(m_packet);
                if (ret < 0 && ret != AVERROR(EAGAIN))
                {
                    static uint32_t s_rejectedPacketLogCount = 0u;
                    if (s_rejectedPacketLogCount < 32u)
                    {
                        std::cerr << "[MPEG] decoder rejected packet, dropping: "
                                  << ffmpegErrorString(ret) << std::endl;
                        ++s_rejectedPacketLogCount;
                    }
                    return true;
                }

                return receiveFrames(frames);
            }

            bool receiveFrames(std::deque<MpegDecodedFrame> &frames)
            {
                while (true)
                {
                    const int ret = avcodec_receive_frame(m_codecCtx, m_frame);
                    if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF)
                    {
                        return true;
                    }
                    if (ret < 0)
                    {
                        static uint32_t s_receiveErrorLogCount = 0u;
                        if (s_receiveErrorLogCount < 32u)
                        {
                            std::cerr << "[MPEG] decoder receive failed, dropping: "
                                      << ffmpegErrorString(ret) << std::endl;
                            ++s_receiveErrorLogCount;
                        }
                        return true;
                    }

                    if (!convertFrame(frames))
                    {
                        av_frame_unref(m_frame);
                        return false;
                    }
                    av_frame_unref(m_frame);
                }
            }

            bool convertFrame(std::deque<MpegDecodedFrame> &frames)
            {
                const int width = m_frame->width;
                const int height = m_frame->height;
                const AVPixelFormat srcFormat = static_cast<AVPixelFormat>(m_frame->format);
                if (width <= 0 || height <= 0 || srcFormat == AV_PIX_FMT_NONE)
                {
                    return false;
                }

                if (!m_swsCtx ||
                    m_swsWidth != width ||
                    m_swsHeight != height ||
                    m_swsFormat != srcFormat)
                {
                    if (m_swsCtx)
                    {
                        sws_freeContext(m_swsCtx);
                        m_swsCtx = nullptr;
                    }
                    m_swsCtx = sws_getContext(
                        width,
                        height,
                        srcFormat,
                        width,
                        height,
                        AV_PIX_FMT_RGBA,
                        SWS_BILINEAR,
                        nullptr,
                        nullptr,
                        nullptr);
                    if (!m_swsCtx)
                    {
                        std::cerr << "[MPEG] failed to create FFmpeg scaler." << std::endl;
                        return false;
                    }
                    m_swsWidth = width;
                    m_swsHeight = height;
                    m_swsFormat = srcFormat;
                }

                MpegDecodedFrame decoded;
                decoded.width = width;
                decoded.height = height;
                decoded.repeatPict = std::max(0, m_frame->repeat_pict);
                decoded.pts90k = m_frame->best_effort_timestamp != AV_NOPTS_VALUE
                                     ? m_frame->best_effort_timestamp
                                     : -1;
                decoded.rgba.resize(static_cast<size_t>(width) * static_cast<size_t>(height) * 4u);

                uint8_t *dstData[4] = {decoded.rgba.data(), nullptr, nullptr, nullptr};
                int dstLinesize[4] = {width * 4, 0, 0, 0};
                const int scaledRows = sws_scale(
                    m_swsCtx,
                    m_frame->data,
                    m_frame->linesize,
                    0,
                    height,
                    dstData,
                    dstLinesize);
                if (scaledRows <= 0)
                {
                    std::cerr << "[MPEG] FFmpeg scaler produced no rows." << std::endl;
                    return false;
                }

                frames.push_back(std::move(decoded));
                return true;
            }

            AVCodecParserContext *m_parser = nullptr;
            AVCodecContext *m_codecCtx = nullptr;
            AVFrame *m_frame = nullptr;
            AVPacket *m_packet = nullptr;
            SwsContext *m_swsCtx = nullptr;
            int m_swsWidth = 0;
            int m_swsHeight = 0;
            AVPixelFormat m_swsFormat = AV_PIX_FMT_NONE;
            bool m_initialized = false;
            bool m_drained = false;
        };
#else
        // TODO
        class MpegFfmpegDecoder
        {
        public:
            bool feed(const uint8_t *, size_t, std::deque<MpegDecodedFrame> &, int64_t = -1, int64_t = -1)
            {
                static bool s_warnedNoFfmpeg = false;
                if (!s_warnedNoFfmpeg)
                {
                    std::cerr << "[MPEG] runtime built without FFmpeg; MPEG video decode is disabled." << std::endl;
                    s_warnedNoFfmpeg = true;
                }
                return false;
            }

            bool flush(std::deque<MpegDecodedFrame> &)
            {
                return true;
            }

            void reset() {}
        };
#endif

        struct MpegRegisteredCallback
        {
            uint32_t type = 0u;
            uint32_t streamId = 0u;
            uint32_t func = 0u;
            uint32_t data = 0u;
            uint32_t handle = 0u;
            bool stream = false;
        };

        constexpr uint64_t kPictureClockOne = 1ull << 32u;
        // NTSC-style fields at ~59.94 Hz to keep MPEG timing yet (29.97 fps).
        constexpr uint64_t kDefaultPictureIntervalQ32 = 2ull * kPictureClockOne;
        constexpr size_t kMpegTimingScanLimit = 4096u;
        // port 4822: was a fixed 8 pictures (267 ms). The demux stops while that many pictures wait, and with it
        // the movie's sound, which a PSS file stores later than the pictures it goes with. At the Konami logo the
        // game then has no sound to send for ~260 ms and the SPU2 replays its last 128 ms (the stutter). The real
        // library only stops when the game's (byte-sized) video ring is full. Now 32; PS2X_4822_AHEAD=N (8-120).
        static size_t maxDecodedPicturesAhead4822()
        {
            static const size_t value = [] {
                const char *env = std::getenv("PS2X_4822_AHEAD");
                long n = env ? std::strtol(env, nullptr, 10) : 8; // port 4823: back to 8 (32 stuttered more)
                if (n < 8)
                    n = 8;
                if (n > 120)
                    n = 120;
                std::fprintf(stderr, "[MPEG] movie pictures decoded ahead: up to %ld (port 4822)\n", n);
                return static_cast<size_t>(n);
            }();
            return value;
        }
#define kMaxDecodedPicturesAhead (maxDecodedPicturesAhead4822())

        struct MpegPlaybackState
        {
            uint32_t picturesServed = 0u;
            uint32_t width = 320u;
            uint32_t height = 240u;
            uint32_t decodeMode = 0u;
            uint32_t imageBufferAddr = 0u;
            bool sawInput = false;
            bool sawSequenceEnd = false;
            bool streamEnded = false;
            bool decoderFailed = false;
            uint64_t cdStreamGeneration = 0u;
            bool waitingForVideoSequenceHeader = true;
            std::vector<uint8_t> videoSequenceSyncBuffer;
            std::vector<uint8_t> pssBuffer;
            std::vector<uint32_t> pssGuestAddrs;
            std::deque<MpegDecodedFrame> decodedFrames;
            std::unique_ptr<MpegFfmpegDecoder> decoder;
            uint8_t frameRateCode = 0u;
            uint8_t frameRateExtensionN = 0u;
            uint8_t frameRateExtensionD = 0u;
            bool hasFrameRateExtension = false;
            std::vector<uint8_t> videoTimingScanBuffer;
            uint64_t pictureIntervalQ32 = kDefaultPictureIntervalQ32;
            uint64_t nextPictureTickQ32 = std::numeric_limits<uint64_t>::max();
            uint64_t presentationEndTickQ32 = std::numeric_limits<uint64_t>::max();
            int64_t firstPresentedPts90k = -1;
            uint64_t ptsPresentationBaseTickQ32 = 0u;
            uint64_t skipStartTick = std::numeric_limits<uint64_t>::max();   // sho patch 0045
            uint64_t skipStreamGeneration = 0u;
        };

        struct MpegStreamCallbackEvent
        {
            uint32_t mpegAddr = 0u;
            uint32_t streamType = 0u;
            uint32_t dataAddr = 0u;
            uint32_t len = 0u;
            uint64_t pts = 0xFFFFFFFFFFFFFFFFull;
            uint64_t dts = 0xFFFFFFFFFFFFFFFFull;
            std::vector<MpegRegisteredCallback> callbacks;
            std::vector<uint8_t> bytes; // port 4818: a sound packet's payload as demuxed (the host copy)
        };

        struct MpegStubState
        {
            bool initialized = false;
            uint32_t nextCallbackHandle = 1u;
            uint64_t cdStreamGeneration = 0u;
            uint64_t cdStreamBytesProduced = 0u;
            uint64_t cdStreamBytesDemuxed = 0u;
            bool cdStreamEofPending = false;
            bool currentCdStreamEofSeen = false;
            uint32_t feedEsTraceCount = 0u;
            uint32_t demuxPssTraceCount = 0u;
            uint32_t demuxRingTraceCount = 0u;
            uint32_t getPictureWaitTraceCount = 0u;
            uint32_t pictureTraceCount = 0u;
            uint32_t isEndTraceCount = 0u;
            std::unordered_map<uint32_t, std::vector<MpegRegisteredCallback>> callbacksByMpeg;
            std::unordered_map<uint32_t, MpegPlaybackState> playbackByMpeg;
        };

        std::mutex g_mpeg_stub_mutex;

        bool g_cdStreamPastEnd = false;   // sceCdStRead is returning blank sectors past the file's end
        constexpr uint32_t kMpegPictureWaitType = 1u;
        MpegStubState g_mpeg_stub_state;

        // TODO this resolution should follow runtime resolution
        constexpr uint32_t kStubMovieWidth = 320u;
        constexpr uint32_t kStubMovieHeight = 240u;
        constexpr uint32_t kMpegStrM2V = 0u;
        constexpr uint32_t kMpegStrPCM = 1u;
        constexpr uint32_t kMpegStrADPCM = 2u;
        constexpr uint8_t kMpegPackHeader = 0xBAu;
        constexpr uint8_t kMpegSystemHeader = 0xBBu;
        constexpr uint8_t kMpegProgramEnd = 0xB9u;
        constexpr uint8_t kMpegSequenceEnd = 0xB7u;
        constexpr uint8_t kMpegPrivateStream1 = 0xBDu;
        constexpr size_t kStartCodeNotFound = std::numeric_limits<size_t>::max();
        constexpr uint32_t kMpegCallbackDataSize = 0x20u;

        uint64_t mpegPictureIntervalQ32(uint8_t frameRateCode, uint8_t frameRateExtensionN = 0u, uint8_t frameRateExtensionD = 0u)
        {
            uint64_t frameRateNumerator = 0u;
            uint64_t frameRateDenominator = 1u;
            switch (frameRateCode)
            {
            case 1u:
                frameRateNumerator = 24000u;
                frameRateDenominator = 1001u;
                break;
            case 2u:
                frameRateNumerator = 24u;
                break;
            case 3u:
                frameRateNumerator = 25u;
                break;
            case 4u:
                frameRateNumerator = 30000u;
                frameRateDenominator = 1001u;
                break;
            case 5u:
                frameRateNumerator = 30u;
                break;
            case 6u:
                frameRateNumerator = 50u;
                break;
            case 7u:
                frameRateNumerator = 60000u;
                frameRateDenominator = 1001u;
                break;
            case 8u:
                frameRateNumerator = 60u;
                break;
            default:
                return 0u;
            }

            const uint64_t extensionNumerator = static_cast<uint64_t>(frameRateExtensionN) + 1u;
            const uint64_t extensionDenominator = static_cast<uint64_t>(frameRateExtensionD) + 1u;
            const uint64_t denominator = 1001u * frameRateNumerator * extensionNumerator;
            const uint64_t numerator = (60000u * frameRateDenominator * extensionDenominator) << 32u;
            return std::max(kPictureClockOne, (numerator + denominator / 2u) / denominator);
        }

        uint32_t readMpegBits(const uint8_t *data, size_t bitOffset, uint32_t bitCount)
        {
            uint32_t value = 0u;
            for (uint32_t bit = 0u; bit < bitCount; ++bit)
            {
                const size_t absoluteBit = bitOffset + bit;
                const uint8_t source = data[absoluteBit >> 3u];
                value = (value << 1u) | ((source >> (7u - static_cast<uint32_t>(absoluteBit & 7u))) & 1u);
            }
            return value;
        }

        void updateMpegPictureTiming(MpegPlaybackState &playback, const uint8_t *data, size_t size)
        {
            if (!data || size == 0u)
            {
                return;
            }

            playback.videoTimingScanBuffer.insert(playback.videoTimingScanBuffer.end(), data, data + size);
            if (playback.videoTimingScanBuffer.size() > kMpegTimingScanLimit)
            {
                const size_t discard = playback.videoTimingScanBuffer.size() - kMpegTimingScanLimit;
                playback.videoTimingScanBuffer.erase(playback.videoTimingScanBuffer.begin(), playback.videoTimingScanBuffer.begin() + static_cast<std::ptrdiff_t>(discard));
            }

            const std::vector<uint8_t> &buffer = playback.videoTimingScanBuffer;
            size_t lastSequenceHeader = kStartCodeNotFound;
            for (size_t i = 0u; i + 7u < buffer.size(); ++i)
            {
                if (buffer[i + 0u] == 0x00u &&
                    buffer[i + 1u] == 0x00u &&
                    buffer[i + 2u] == 0x01u &&
                    buffer[i + 3u] == 0xB3u)
                {
                    const uint8_t frameRateCode = buffer[i + 7u] & 0x0Fu;
                    if (mpegPictureIntervalQ32(frameRateCode) != 0u)
                    {
                        lastSequenceHeader = i;
                    }
                }
            }

            if (lastSequenceHeader == kStartCodeNotFound)
            {
                return;
            }

            playback.frameRateCode = buffer[lastSequenceHeader + 7u] & 0x0Fu;
            playback.frameRateExtensionN = 0u;
            playback.frameRateExtensionD = 0u;
            playback.hasFrameRateExtension = false;
            playback.pictureIntervalQ32 = mpegPictureIntervalQ32(playback.frameRateCode);

            for (size_t i = lastSequenceHeader + 8u; i + 9u < buffer.size(); ++i)
            {
                if (buffer[i + 0u] != 0x00u ||
                    buffer[i + 1u] != 0x00u ||
                    buffer[i + 2u] != 0x01u)
                {
                    continue;
                }

                if (buffer[i + 3u] == 0xB3u)
                {
                    break;
                }
                if (buffer[i + 3u] != 0xB5u)
                {
                    continue;
                }

                const uint8_t *extension = buffer.data() + i + 4u;
                if (readMpegBits(extension, 0u, 4u) != 1u)
                {
                    continue;
                }

                playback.frameRateExtensionN = static_cast<uint8_t>(readMpegBits(extension, 41u, 2u));
                playback.frameRateExtensionD = static_cast<uint8_t>(readMpegBits(extension, 43u, 5u));
                playback.hasFrameRateExtension = true;
                playback.pictureIntervalQ32 = mpegPictureIntervalQ32(
                    playback.frameRateCode,
                    playback.frameRateExtensionN,
                    playback.frameRateExtensionD);
                break;
            }

            if (playback.pictureIntervalQ32 == 0u)
            {
                playback.pictureIntervalQ32 = kDefaultPictureIntervalQ32;
            }
        }

        uint64_t decodedFrameIntervalQ32(const MpegPlaybackState &playback,
                                         const MpegDecodedFrame &frame)
        {
            const uint64_t base = playback.pictureIntervalQ32 != 0u
                                      ? playback.pictureIntervalQ32
                                      : kDefaultPictureIntervalQ32;
            const uint64_t fields = static_cast<uint64_t>(2 + std::max(0, frame.repeatPict));
            return std::max(kPictureClockOne, (base * fields + 1u) / 2u);
        }

        constexpr uint64_t kMpegPtsWrap = 1ull << 33u;
        constexpr uint64_t kMpegPtsHalfWrap = 1ull << 32u;

        int64_t mpegPtsDelta90k(int64_t fromPts, int64_t toPts)
        {
            if (fromPts < 0 || toPts < 0)
            {
                return 0;
            }

            uint64_t from = static_cast<uint64_t>(fromPts) & (kMpegPtsWrap - 1u);
            uint64_t to = static_cast<uint64_t>(toPts) & (kMpegPtsWrap - 1u);
            uint64_t delta = (to - from) & (kMpegPtsWrap - 1u);
            if (delta >= kMpegPtsHalfWrap)
            {
                return -static_cast<int64_t>(kMpegPtsWrap - delta);
            }
            return static_cast<int64_t>(delta);
        }

        uint64_t mpegPtsDeltaToVSyncQ32(uint64_t delta90k)
        {
            // 90 kHz MPEG clock -> NTSC field clock (60000/1001 Hz):
            // fields = pts * 60000 / (90000 * 1001) = pts * 2 / 3003.
            constexpr uint64_t kPtsDivisor = 3003u;
            const uint64_t whole = delta90k / kPtsDivisor;
            const uint64_t remainder = delta90k % kPtsDivisor;
            const uint64_t wholeQ32 = whole * 2u * kPictureClockOne;
            const uint64_t remainderQ32 = ((remainder * 2u * kPictureClockOne) + kPtsDivisor / 2u) / kPtsDivisor;
            return wholeQ32 + remainderQ32;
        }

        uint64_t presentationTickForFrame(MpegPlaybackState &playback, const MpegDecodedFrame &frame, uint64_t currentTickQ32)
        {
            if (frame.pts90k < 0)
            {
                if (playback.nextPictureTickQ32 == std::numeric_limits<uint64_t>::max())
                {
                    playback.nextPictureTickQ32 = currentTickQ32;
                }
                return playback.nextPictureTickQ32;
            }

            if (playback.firstPresentedPts90k < 0)
            {
                playback.firstPresentedPts90k = frame.pts90k;
                playback.ptsPresentationBaseTickQ32 = currentTickQ32;
                return currentTickQ32;
            }

            const int64_t delta = mpegPtsDelta90k(playback.firstPresentedPts90k, frame.pts90k);
            if (delta >= 0)
            {
                return playback.ptsPresentationBaseTickQ32 + mpegPtsDeltaToVSyncQ32(static_cast<uint64_t>(delta));
            }

            const uint64_t backwards = mpegPtsDeltaToVSyncQ32(static_cast<uint64_t>(-delta));
            return playback.ptsPresentationBaseTickQ32 > backwards
                       ? playback.ptsPresentationBaseTickQ32 - backwards
                       : 0u;
        }

        uint32_t align16(uint32_t value)
        {
            return (value + 15u) & ~15u;
        }

        uint32_t readStackArg(uint8_t *rdram, R5900Context *ctx, uint32_t offset)
        {
            if (!rdram || !ctx)
            {
                return 0u;
            }
            return FAST_READ32(getRegU32(ctx, 29) + offset);
        }

        uint32_t readAbiArg4(uint8_t *rdram, R5900Context *ctx)
        {
            const uint32_t regArg = getRegU32(ctx, 8);
            if (regArg != 0u)
            {
                return regArg;
            }
            return readStackArg(rdram, ctx, 0x10u);
        }

        MpegPlaybackState &getPlaybackState(uint32_t mpegAddr)
        {
            return g_mpeg_stub_state.playbackByMpeg[mpegAddr];
        }

        MpegPlaybackState makeFreshPlaybackState()
        {
            MpegPlaybackState playback{};
            playback.cdStreamGeneration = g_mpeg_stub_state.cdStreamGeneration;
            return playback;
        }

        MpegPlaybackState makeFreshPlaybackStatePreservingConfig(const MpegPlaybackState &oldPlayback)
        {
            MpegPlaybackState playback = makeFreshPlaybackState();
            playback.decodeMode = oldPlayback.decodeMode;
            playback.imageBufferAddr = oldPlayback.imageBufferAddr;
            playback.width = oldPlayback.width;
            playback.height = oldPlayback.height;
            return playback;
        }

        uint16_t readBe16(const uint8_t *p)
        {
            return static_cast<uint16_t>((static_cast<uint16_t>(p[0]) << 8u) | static_cast<uint16_t>(p[1]));
        }

        bool isVideoStreamId(uint8_t streamId)
        {
            return streamId >= 0xE0u && streamId <= 0xEFu;
        }

        bool isAudioStreamId(uint8_t streamId)
        {
            return streamId == kMpegPrivateStream1 || (streamId >= 0xC0u && streamId <= 0xDFu);
        }

        bool isLengthPrefixedHeader(uint8_t streamId)
        {
            switch (streamId)
            {
            case kMpegSystemHeader:
            case 0xBCu: // program_stream_map
            case 0xBEu: // padding_stream
            case 0xBFu: // private_stream_2
            case 0xF0u: // ECM
            case 0xF1u: // EMM
            case 0xF2u: // DSMCC
            case 0xF8u: // ITU-T H.222.1 type E
            case 0xFFu: // program_stream_directory
                return true;
            default:
                return false;
            }
        }

        size_t findStartCode(const std::vector<uint8_t> &buffer, size_t from)
        {
            if (buffer.size() < 4 || from >= buffer.size() - 3u)
            {
                return kStartCodeNotFound;
            }

            for (size_t i = from; i + 3u < buffer.size(); ++i)
            {
                if (buffer[i] == 0x00u && buffer[i + 1u] == 0x00u && buffer[i + 2u] == 0x01u)
                {
                    return i;
                }
            }
            return kStartCodeNotFound;
        }

        bool containsMpegSequenceEnd(const uint8_t *data, size_t size)
        {
            if (!data || size < 4)
            {
                return false;
            }

            for (size_t i = 0; i + 3u < size; ++i)
            {
                if (data[i] == 0x00u &&
                    data[i + 1u] == 0x00u &&
                    data[i + 2u] == 0x01u &&
                    data[i + 3u] == kMpegSequenceEnd)
                {
                    return true;
                }
            }
            return false;
        }

        size_t findMpegSequenceHeader(const uint8_t *data, size_t size)
        {
            if (!data || size < 8u)
            {
                return kStartCodeNotFound;
            }

            for (size_t i = 0; i + 7u < size; ++i)
            {
                if (data[i] == 0x00u &&
                    data[i + 1u] == 0x00u &&
                    data[i + 2u] == 0x01u &&
                    data[i + 3u] == 0xB3u)
                {
                    const uint32_t width = (static_cast<uint32_t>(data[i + 4u]) << 4u) |
                                           (static_cast<uint32_t>(data[i + 5u]) >> 4u);
                    const uint32_t height = ((static_cast<uint32_t>(data[i + 5u]) & 0x0Fu) << 8u) |
                                            static_cast<uint32_t>(data[i + 6u]);
                    const uint8_t frameRateCode = data[i + 7u] & 0x0Fu;
                    if (width != 0u && height != 0u && width <= 4096u && height <= 4096u &&
                        mpegPictureIntervalQ32(frameRateCode) != 0u)
                    {
                        return i;
                    }
                }
            }
            return kStartCodeNotFound;
        }

        struct MpegPesHeader
        {
            size_t payloadOffset = 0u;
            int64_t pts90k = -1;
            int64_t dts90k = -1;
        };

        int64_t decodePesTimestamp90k(const uint8_t *p, size_t remaining)
        {
            if (!p || remaining < 5u)
            {
                return -1;
            }

            const uint64_t value =
                (static_cast<uint64_t>((p[0] >> 1u) & 0x07u) << 30u) |
                (static_cast<uint64_t>(p[1]) << 22u) |
                (static_cast<uint64_t>((p[2] >> 1u) & 0x7Fu) << 15u) |
                (static_cast<uint64_t>(p[3]) << 7u) |
                static_cast<uint64_t>((p[4] >> 1u) & 0x7Fu);
            return static_cast<int64_t>(value & (kMpegPtsWrap - 1u));
        }

        MpegPesHeader parsePesHeader(const uint8_t *packet, size_t packetSize)
        {
            MpegPesHeader result{};
            result.payloadOffset = packetSize;
            if (!packet || packetSize <= 6u)
            {
                return result;
            }

            size_t pos = 6u;
            if (packetSize >= 9u && (packet[pos] & 0xC0u) == 0x80u)
            {
                const uint8_t ptsDtsFlags = packet[pos + 1u] & 0xC0u;
                const size_t headerDataLength = static_cast<size_t>(packet[pos + 2u]);
                const size_t optionalStart = 9u;
                const size_t optionalEnd = std::min(packetSize, optionalStart + headerDataLength);
                if ((ptsDtsFlags == 0x80u || ptsDtsFlags == 0xC0u) && optionalEnd >= optionalStart + 5u)
                {
                    result.pts90k = decodePesTimestamp90k(packet + optionalStart, optionalEnd - optionalStart);
                }
                if (ptsDtsFlags == 0xC0u && optionalEnd >= optionalStart + 10u)
                {
                    result.dts90k = decodePesTimestamp90k(packet + optionalStart + 5u, optionalEnd - optionalStart - 5u);
                }
                result.payloadOffset = optionalEnd;
                return result;
            }

            // MPEG-1 PES.
            while (pos < packetSize && packet[pos] == 0xFFu)
            {
                ++pos;
            }
            if (pos + 1u < packetSize && (packet[pos] & 0xC0u) == 0x40u)
            {
                pos += 2u;
            }
            if (pos >= packetSize)
            {
                return result;
            }

            const uint8_t marker = packet[pos] & 0xF0u;
            if (marker == 0x20u && pos + 5u <= packetSize)
            {
                result.pts90k = decodePesTimestamp90k(packet + pos, packetSize - pos);
                pos += 5u;
            }
            else if (marker == 0x30u && pos + 10u <= packetSize)
            {
                result.pts90k = decodePesTimestamp90k(packet + pos, packetSize - pos);
                result.dts90k = decodePesTimestamp90k(packet + pos + 5u, packetSize - pos - 5u);
                pos += 10u;
            }
            else if (packet[pos] == 0x0Fu)
            {
                ++pos;
            }

            result.payloadOffset = std::min(packetSize, pos);
            return result;
        }

        void flushDecoderIfEnded(MpegPlaybackState &playback)
        {
            if (playback.streamEnded && playback.decoder)
            {
                playback.decoder->flush(playback.decodedFrames);
            }
        }

        void feedElementaryStream(MpegPlaybackState &playback, const uint8_t *data, size_t size, int64_t pts90k = -1, int64_t dts90k = -1)
        {
            if (!data || size == 0)
            {
                return;
            }

            const uint32_t feedEsIdx = g_mpeg_stub_state.feedEsTraceCount++;
            if (feedEsIdx < 32u)
            {
                PS2_IF_AGRESSIVE_LOGS({
                    char hexBuf[16] = {};
                    for (size_t i = 0; i < std::min<size_t>(4u, size); ++i)
                    {
                        ::snprintf(hexBuf + i * 2, 3, "%02x", data[i]);
                    }
                    std::cerr << "[MPEG:feedES] #" << feedEsIdx
                              << " size=" << size
                              << " first4=" << hexBuf
                              << " decoderFailed=" << playback.decoderFailed
                              << " waitSeq=" << playback.waitingForVideoSequenceHeader
                              << std::endl;
                });
            }

            playback.sawInput = true;
            updateMpegPictureTiming(playback, data, size);
            if (playback.waitingForVideoSequenceHeader)
            {
                playback.videoSequenceSyncBuffer.insert(
                    playback.videoSequenceSyncBuffer.end(),
                    data,
                    data + size);

                constexpr size_t kMaxVideoSequenceSyncBytes = 2u * 1024u * 1024u;
                if (playback.videoSequenceSyncBuffer.size() > kMaxVideoSequenceSyncBytes)
                {
                    const size_t keepFrom = playback.videoSequenceSyncBuffer.size() - 3u;
                    playback.videoSequenceSyncBuffer.erase(
                        playback.videoSequenceSyncBuffer.begin(),
                        playback.videoSequenceSyncBuffer.begin() + static_cast<std::ptrdiff_t>(keepFrom));
                }

                const size_t sequenceHeader = findMpegSequenceHeader(
                    playback.videoSequenceSyncBuffer.data(),
                    playback.videoSequenceSyncBuffer.size());
                if (sequenceHeader == kStartCodeNotFound)
                {
                    return;
                }

                if (sequenceHeader != 0u)
                {
                    playback.videoSequenceSyncBuffer.erase(
                        playback.videoSequenceSyncBuffer.begin(),
                        playback.videoSequenceSyncBuffer.begin() + static_cast<std::ptrdiff_t>(sequenceHeader));
                }

                data = playback.videoSequenceSyncBuffer.data();
                size = playback.videoSequenceSyncBuffer.size();
                if (playback.pictureIntervalQ32 == 0u)
                {
                    playback.pictureIntervalQ32 = kDefaultPictureIntervalQ32;
                }
                playback.nextPictureTickQ32 = std::numeric_limits<uint64_t>::max();
                playback.presentationEndTickQ32 = std::numeric_limits<uint64_t>::max();
                playback.firstPresentedPts90k = -1;
                playback.ptsPresentationBaseTickQ32 = 0u;
                playback.waitingForVideoSequenceHeader = false;
                playback.decoderFailed = false;
                playback.decoder.reset();
                playback.decodedFrames.clear();
            }

            if (containsMpegSequenceEnd(data, size))
            {
                playback.sawSequenceEnd = true;
                playback.cdStreamGeneration = g_mpeg_stub_state.cdStreamGeneration;
            }

            if (!playback.decoder)
            {
                playback.decoder = std::make_unique<MpegFfmpegDecoder>();
            }

            if (!playback.decoder->feed(data, size, playback.decodedFrames, pts90k, dts90k))
            {
                playback.decoder.reset();
                playback.waitingForVideoSequenceHeader = true;
                playback.videoSequenceSyncBuffer.clear();
                playback.decoderFailed = false;
                return;
            }

            playback.videoSequenceSyncBuffer.clear();
            flushDecoderIfEnded(playback);
        }

        void erasePssPrefix(MpegPlaybackState &playback, size_t count)
        {
            std::vector<uint8_t> &buffer = playback.pssBuffer;
            std::vector<uint32_t> &guestAddrs = playback.pssGuestAddrs;
            const size_t clamped = std::min(count, buffer.size());
            if (clamped == 0u)
            {
                return;
            }

            buffer.erase(buffer.begin(), buffer.begin() + static_cast<std::ptrdiff_t>(clamped));
            if (guestAddrs.size() >= clamped)
            {
                guestAddrs.erase(guestAddrs.begin(), guestAddrs.begin() + static_cast<std::ptrdiff_t>(clamped));
            }
            else
            {
                guestAddrs.clear();
            }
        }

        std::vector<MpegRegisteredCallback> matchingStreamCallbacks(uint32_t mpegAddr, uint32_t streamType)
        {
            std::vector<MpegRegisteredCallback> out;
            auto it = g_mpeg_stub_state.callbacksByMpeg.find(mpegAddr);
            if (it == g_mpeg_stub_state.callbacksByMpeg.end())
            {
                return out;
            }

            for (const MpegRegisteredCallback &callback : it->second)
            {
                if (callback.stream && callback.type == streamType)
                {
                    out.push_back(callback);
                }
            }
            return out;
        }

        void queueStreamCallbackEvent(uint32_t mpegAddr,
                                      uint32_t streamType,
                                      uint32_t dataAddr,
                                      uint32_t len,
                                      std::vector<MpegStreamCallbackEvent> &callbackEvents,
                                      int64_t pts90k = -1,
                                      int64_t dts90k = -1,
                                      const uint8_t *hostBytes = nullptr)
        {
            MpegStreamCallbackEvent event{};
            event.mpegAddr = mpegAddr;
            event.streamType = streamType;
            event.dataAddr = dataAddr;
            event.len = len;
            event.pts = pts90k >= 0 ? static_cast<uint64_t>(pts90k) : 0xFFFFFFFFFFFFFFFFull;
            event.dts = dts90k >= 0 ? static_cast<uint64_t>(dts90k) : 0xFFFFFFFFFFFFFFFFull;
            event.callbacks = matchingStreamCallbacks(mpegAddr, streamType);
            if (!event.callbacks.empty())
            {
                if (hostBytes && len)
                    event.bytes.assign(hostBytes, hostBytes + len); // port 4818
                callbackEvents.push_back(std::move(event));
            }
        }

        void processPssBuffer(uint32_t mpegAddr,
                              MpegPlaybackState &playback,
                              std::vector<MpegStreamCallbackEvent> &callbackEvents,
                              bool finalChunk = false)
        {
            std::vector<uint8_t> &buffer = playback.pssBuffer;

            while (true)
            {
                if (playback.streamEnded)
                {
                    erasePssPrefix(playback, buffer.size());
                    return;
                }

                const size_t start = findStartCode(buffer, 0u);
                if (start == kStartCodeNotFound)
                {
                    if (finalChunk)
                    {
                        erasePssPrefix(playback, buffer.size());
                        return;
                    }
                    if (buffer.size() > 3u)
                    {
                        erasePssPrefix(playback, buffer.size() - 3u);
                    }
                    return;
                }

                if (start > 0u)
                {
                    erasePssPrefix(playback, start);
                }

                if (buffer.size() < 4u)
                {
                    return;
                }

                const uint8_t streamId = buffer[3u];

                if (streamId == kMpegProgramEnd)
                {
                    playback.streamEnded = true;
                    playback.cdStreamGeneration = g_mpeg_stub_state.cdStreamGeneration;
                    flushDecoderIfEnded(playback);
                    erasePssPrefix(playback, buffer.size());
                    return;
                }

                if (streamId == kMpegPackHeader)
                {
                    if (buffer.size() < 12u)
                    {
                        if (finalChunk)
                        {
                            erasePssPrefix(playback, buffer.size());
                        }
                        return;
                    }

                    size_t packSize = 12u;
                    if ((buffer[4u] & 0xC0u) == 0x40u)
                    {
                        if (buffer.size() < 14u)
                        {
                            if (finalChunk)
                            {
                                erasePssPrefix(playback, buffer.size());
                            }
                            return;
                        }
                        packSize = 14u + static_cast<size_t>(buffer[13u] & 0x07u);
                    }
                    if (buffer.size() < packSize)
                    {
                        if (finalChunk)
                        {
                            erasePssPrefix(playback, buffer.size());
                        }
                        return;
                    }
                    erasePssPrefix(playback, packSize);
                    continue;
                }

                if (buffer.size() < 6u)
                {
                    if (finalChunk)
                    {
                        erasePssPrefix(playback, buffer.size());
                    }
                    return;
                }

                const uint16_t packetLength = readBe16(buffer.data() + 4u);
                if (isLengthPrefixedHeader(streamId))
                {
                    const size_t packetEnd = 6u + static_cast<size_t>(packetLength);
                    if (buffer.size() < packetEnd)
                    {
                        if (finalChunk)
                        {
                            erasePssPrefix(playback, buffer.size());
                        }
                        return;
                    }
                    erasePssPrefix(playback, packetEnd);
                    continue;
                }

                size_t packetEnd = 0u;
                if (packetLength != 0u)
                {
                    packetEnd = 6u + static_cast<size_t>(packetLength);
                    if (buffer.size() < packetEnd)
                    {
                        if (!finalChunk)
                        {
                            return;
                        }
                        packetEnd = buffer.size();
                    }
                }
                else
                {
                    const size_t next = findStartCode(buffer, 6u);
                    if (next == kStartCodeNotFound)
                    {
                        if (!finalChunk)
                        {
                            return;
                        }
                        packetEnd = buffer.size();
                    }
                    else
                    {
                        packetEnd = next;
                    }
                }

                if (isVideoStreamId(streamId))
                {
                    const MpegPesHeader pes = parsePesHeader(buffer.data(), packetEnd);
                    const size_t payloadStart = pes.payloadOffset;
                    if (payloadStart < packetEnd)
                    {
                        if (payloadStart < playback.pssGuestAddrs.size())
                        {
                            queueStreamCallbackEvent(
                                mpegAddr,
                                kMpegStrM2V,
                                playback.pssGuestAddrs[payloadStart],
                                static_cast<uint32_t>(packetEnd - payloadStart),
                                callbackEvents,
                                pes.pts90k,
                                pes.dts90k);
                        }
                        feedElementaryStream(
                            playback,
                            buffer.data() + payloadStart,
                            packetEnd - payloadStart,
                            pes.pts90k,
                            pes.dts90k);
                    }
                }
                else if (isAudioStreamId(streamId))
                {
                    const MpegPesHeader pes = parsePesHeader(buffer.data(), packetEnd);
                    const size_t payloadStart = pes.payloadOffset;
                    if (payloadStart < packetEnd && payloadStart < playback.pssGuestAddrs.size())
                    {
                        queueStreamCallbackEvent(
                            mpegAddr,
                            kMpegStrPCM,
                            playback.pssGuestAddrs[payloadStart],
                            static_cast<uint32_t>(packetEnd - payloadStart),
                            callbackEvents,
                            pes.pts90k,
                            pes.dts90k,
                            buffer.data() + payloadStart);
                        queueStreamCallbackEvent(
                            mpegAddr,
                            kMpegStrADPCM,
                            playback.pssGuestAddrs[payloadStart],
                            static_cast<uint32_t>(packetEnd - payloadStart),
                            callbackEvents,
                            pes.pts90k,
                            pes.dts90k,
                            buffer.data() + payloadStart);
                    }
                }

                erasePssPrefix(playback, packetEnd);
            }
        }

        void finishPlaybackStream(uint32_t mpegAddr, MpegPlaybackState &playback)
        {
            std::vector<MpegStreamCallbackEvent> ignoredCallbacks;
            processPssBuffer(mpegAddr, playback, ignoredCallbacks, true);
            playback.streamEnded = true;
            playback.cdStreamGeneration = g_mpeg_stub_state.cdStreamGeneration;
            flushDecoderIfEnded(playback);
        }

        void finalizeCdStreamEofUnlocked(std::vector<uint32_t> &completedMpegIds, bool &changed)
        {
            g_mpeg_stub_state.cdStreamEofPending = false;
            g_mpeg_stub_state.currentCdStreamEofSeen = true;
            for (auto &[mpegAddr, playback] : g_mpeg_stub_state.playbackByMpeg)
            {
                completedMpegIds.push_back(mpegAddr);
                if (!playback.sawInput || playback.streamEnded)
                {
                    continue;
                }

                finishPlaybackStream(mpegAddr, playback);
                changed = true;
            }
        }

        bool mpegDemuxBackpressured(const MpegPlaybackState &playback)
        {
            // Let EOF finalization drain any tail that is already in the guest
            // ring, otherwise bound decode lead to a handful of pictures.
            //
            // Important: do not park sceMpegDemuxPss/Ring here. Code Veronica
            // explicitly wakes its video thread before every demux call and that
            // thread sleeps again after presenting one picture. A single host
            // decoder feed can enqueue more than kMaxDecodedPicturesAhead frames;
            // parking the producer then leaves the consumer asleep after draining
            // just one frame, with nobody left to issue the next WakeupThread.
            // Returning 0 bytes consumed instead leaves the guest ring intact and
            // lets the game's producer loop wake the consumer again. Backpressure
            // still propagates naturally to sceCdStRead because the ring does not
            // advance while this is true.
            const bool held = !g_mpeg_stub_state.currentCdStreamEofSeen &&
                              playback.decodedFrames.size() >= kMaxDecodedPicturesAhead;
            { // port 4822 (log): how often and how long the demux (and so the movie sound) is held back
                using clock4822 = std::chrono::steady_clock;
                static clock4822::time_point s_window = clock4822::now(), s_heldSince{};
                static bool s_held = false;
                static uint64_t s_calls = 0, s_spells = 0;
                static double s_longest = 0.0, s_total = 0.0;
                static int s_lines = 0;
                const auto now = clock4822::now();
                if (held)
                {
                    ++s_calls;
                    if (!s_held)
                    {
                        s_held = true;
                        s_heldSince = now;
                        ++s_spells;
                    }
                }
                else if (s_held)
                {
                    s_held = false;
                    const double ms = std::chrono::duration<double, std::milli>(now - s_heldSince).count();
                    s_total += ms;
                    if (ms > s_longest)
                        s_longest = ms;
                }
                if (now - s_window >= std::chrono::seconds(2))
                {
                    if (s_spells != 0 && s_lines < 200)
                    {
                        ++s_lines;
                        std::fprintf(stderr, "[MPEG] demux held back in 2 s (port 4822): %llu times in %llu spells, %.0f ms in all, longest %.0f ms (%zu pictures waiting, up to %zu)\n",
                                     static_cast<unsigned long long>(s_calls), static_cast<unsigned long long>(s_spells), s_total, s_longest,
                                     playback.decodedFrames.size(), static_cast<size_t>(kMaxDecodedPicturesAhead));
                    }
                    s_window = now;
                    s_calls = s_spells = 0;
                    s_longest = s_total = 0.0;
                    if (s_held)
                        s_spells = 1;
                }
            }
            return held;
        }

        void recordCdStreamBytesDemuxedUnlocked(
            size_t consumed,
            std::vector<uint32_t> &completedMpegIds,
            bool &changed)
        {
            g_mpeg_stub_state.cdStreamBytesDemuxed += consumed;
            if (g_mpeg_stub_state.cdStreamEofPending &&
                g_mpeg_stub_state.cdStreamBytesDemuxed >= g_mpeg_stub_state.cdStreamBytesProduced)
            {
                finalizeCdStreamEofUnlocked(completedMpegIds, changed);
            }
        }

        void appendPssBytes(uint32_t mpegAddr,
                            MpegPlaybackState &playback,
                            const uint8_t *data,
                            size_t size,
                            uint32_t guestAddr,
                            std::vector<MpegStreamCallbackEvent> &callbackEvents)
        {
            if (!data || size == 0)
            {
                return;
            }

            if (playback.sawInput && playback.cdStreamGeneration != g_mpeg_stub_state.cdStreamGeneration)
            {
                playback = makeFreshPlaybackState();
            }

            if (playback.streamEnded)
            {
                if (playback.cdStreamGeneration == g_mpeg_stub_state.cdStreamGeneration)
                {
                    playback.sawInput = true;
                    return;
                }

                playback = makeFreshPlaybackState();
            }

            if (!playback.sawInput)
            {
                playback.cdStreamGeneration = g_mpeg_stub_state.cdStreamGeneration;
            }
            playback.sawInput = true;

            playback.pssBuffer.insert(playback.pssBuffer.end(), data, data + size);
            playback.pssGuestAddrs.reserve(playback.pssGuestAddrs.size() + size);
            for (size_t i = 0; i < size; ++i)
            {
                playback.pssGuestAddrs.push_back(guestAddr + static_cast<uint32_t>(i));
            }
            processPssBuffer(mpegAddr, playback, callbackEvents);
        }

        size_t appendGuestBytes(uint32_t mpegAddr,
                                MpegPlaybackState &playback,
                                const uint8_t *rdram,
                                uint32_t addr,
                                size_t size,
                                std::vector<MpegStreamCallbackEvent> &callbackEvents)
        {
            size_t copied = 0u;
            while (copied < size)
            {
                const uint32_t curAddr = addr + static_cast<uint32_t>(copied);
                const uint32_t offset = ps2xRamOff9711(curAddr);
                size_t chunk = std::min<size_t>(size - copied, g_ps2xRamBytes9711 - offset);
                if (chunk == 0u)
                {
                    break;
                }

                const uint8_t *src = getConstMemPtr(rdram, curAddr);
                if (!src)
                {
                    break;
                }

                appendPssBytes(
                    mpegAddr,
                    playback,
                    src,
                    chunk,
                    curAddr,
                    callbackEvents);
                copied += chunk;
            }
            return copied;
        }

        size_t appendGuestRingBytes(uint32_t mpegAddr,
                                    MpegPlaybackState &playback,
                                    const uint8_t *rdram,
                                    uint32_t dataAddr,
                                    uint32_t byteCount,
                                    uint32_t ringBaseAddr,
                                    uint32_t ringSize,
                                    std::vector<MpegStreamCallbackEvent> &callbackEvents)
        {
            if (byteCount == 0u)
            {
                return 0u;
            }

            const uint32_t base = ps2xRamOff9711(ringBaseAddr);
            const uint32_t data = ps2xRamOff9711(dataAddr);
            if (ringBaseAddr != 0u && ringSize != 0u && ringSize <= g_ps2xRamBytes9711)
            {
                const uint32_t ringOffset = ps2xRamOff9711(data - base);
                if (ringOffset < ringSize)
                {
                    const uint32_t first = std::min<uint32_t>(byteCount, ringSize - ringOffset);
                    size_t copied = appendGuestBytes(
                        mpegAddr,
                        playback,
                        rdram,
                        dataAddr,
                        first,
                        callbackEvents);
                    if (copied < first)
                    {
                        return copied;
                    }

                    const uint32_t remaining = byteCount - first;
                    if (remaining != 0u)
                    {
                        copied += appendGuestBytes(
                            mpegAddr,
                            playback,
                            rdram,
                            ringBaseAddr,
                            remaining,
                            callbackEvents);
                    }
                    return copied;
                }
            }

            return appendGuestBytes(mpegAddr, playback, rdram, dataAddr, byteCount, callbackEvents);
        }

        bool writeMpegCallbackData(uint8_t *rdram, uint32_t addr, const MpegStreamCallbackEvent &event)
        {
            if (!rdram || addr == 0u)
            {
                return false;
            }

            uint8_t *data = getMemPtr(rdram, addr);
            if (!data)
            {
                return false;
            }

            std::memset(data, 0, kMpegCallbackDataSize);
            *reinterpret_cast<uint32_t *>(data + 0x00u) = event.streamType;
            *reinterpret_cast<uint32_t *>(data + 0x08u) = event.dataAddr;
            *reinterpret_cast<uint32_t *>(data + 0x0Cu) = event.len;
            *reinterpret_cast<uint64_t *>(data + 0x10u) = event.pts;
            *reinterpret_cast<uint64_t *>(data + 0x18u) = event.dts;
            return true;
        }

        void dispatchGuestStreamCallback(uint8_t *rdram,
                                         R5900Context *callerCtx,
                                         PS2Runtime *runtime,
                                         const MpegStreamCallbackEvent &event,
                                         const MpegRegisteredCallback &callback)
        {
            if (!rdram || !callerCtx || !runtime || callback.func == 0u || !runtime->hasFunction(callback.func))
            {
                return;
            }

            const uint32_t cbDataAddr = runtime->guestMalloc(kMpegCallbackDataSize, 16u);
            if (cbDataAddr == 0u)
            {
                return;
            }
            if (!writeMpegCallbackData(rdram, cbDataAddr, event))
            {
                runtime->guestFree(cbDataAddr);
                return;
            }

            R5900Context callbackCtx = *callerCtx;
            SET_GPR_U32(&callbackCtx, 4, event.mpegAddr);
            SET_GPR_U32(&callbackCtx, 5, cbDataAddr);
            SET_GPR_U32(&callbackCtx, 6, callback.data);
            SET_GPR_U32(&callbackCtx, 7, 0u);
            SET_GPR_U32(&callbackCtx, 29, 0u);
            SET_GPR_U32(&callbackCtx, 31, 0u);
            callbackCtx.pc = callback.func;

            GuestInvocation invocation{};
            invocation.kind = GuestInvocationKind::RpcCallback;
            invocation.context = callbackCtx;
            invocation.onComplete = [runtime, cbDataAddr](const R5900Context &, R5900Context &)
            {
                runtime->guestFree(cbDataAddr);
            };
            runtime->eeScheduler().queueInvocation(std::move(invocation));
        }

        void dispatchStreamCallbacks(uint8_t *rdram,
                                     R5900Context *ctx,
                                     PS2Runtime *runtime,
                                     const std::vector<MpegStreamCallbackEvent> &events)
        {
            if (events.empty())
            {
                return;
            }

            for (const MpegStreamCallbackEvent &event : events)
            {
                for (const MpegRegisteredCallback &callback : event.callbacks)
                {
                    dispatchGuestStreamCallback(rdram, ctx, runtime, event, callback);
                }
            }
        }

        // libmpeg calls the stream callbacks (sceMpegAddStrCallback) synchronously from inside
        // sceMpegDemuxPss(Ring): a game that feeds a decoder ring from them (Silent Hill: Origins copies each
        // video chunk into its IPU ring there) needs them done before demux returns. They run here one after
        // another on the calling thread (HleCall invocations, each starting the next), then the caller gets
        // `result`. The data they point at is still in the caller's buffer, which is what libmpeg relies on.
        // sho patch 0059: audio packets a stream callback turned away. libmpeg stops demuxing when a callback
        // returns 0 ("no room, give it to me again") and the packet is offered again on the next call; the game's
        // FMV sound callback (0x182990) does that when its ring to the IOP is full. Dropping them instead (as the
        // HLE did) lost pieces of the sound and, as packets aren't whole numbers of the SPU2's 512-byte left/right
        // blocks, swapped the channels' halves from then on: static. They wait here (copied, in order) and each
        // demux call offers them again, ahead of the new packets, until the game takes them. Demuxing itself
        // goes on (the video keeps flowing): holding it back stalled the movie, as the game drains its sound ring
        // from the same loop that waits for the pictures.
        struct PendingAudioPacket
        {
            MpegStreamCallbackEvent event;
            std::vector<uint8_t> bytes;
            uint64_t generation = 0u;
        };
        std::unordered_map<uint32_t, std::deque<PendingAudioPacket>> g_pendingAudio;

        bool isAudioStreamType(uint32_t type)
        {
            return type == kMpegStrPCM || type == kMpegStrADPCM;
        }

        void stashPendingAudio(uint8_t *rdram, const MpegStreamCallbackEvent &event)
        {
            PendingAudioPacket packet;
            packet.event = event;
            packet.bytes.resize(event.len);
            for (uint32_t i = 0; i < event.len; ++i)
            {
                const uint8_t *b = getMemPtr(rdram, event.dataAddr + i);
                packet.bytes[i] = b ? *b : 0u;
            }
            static uint64_t s_held = 0;
            if (++s_held == 1u || s_held == 10u || s_held == 100u || s_held % 1000u == 0u)
                std::fprintf(stderr, "[MPEG] sound callback had no room: packet held for the next demux (%llu so far)\n",
                             static_cast<unsigned long long>(s_held));
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            packet.generation = getPlaybackState(event.mpegAddr).cdStreamGeneration;
            auto &queue = g_pendingAudio[event.mpegAddr];
            queue.push_back(std::move(packet));
            if (queue.size() > 256u) // ~1 MB, several seconds: the sound isn't being taken at all; don't hoard it
                queue.pop_front();
        }


        struct PendingStreamCallback
        {
            MpegStreamCallbackEvent event;
            MpegRegisteredCallback callback;
            uint32_t tempAddr = 0u; // sho patch 0059: a re-offered packet's copy in guest memory (freed after)
            bool retry = false;     // sho patch 0059: a held packet offered again (it's at the front of the queue)
        };

        // sho patch 0059: set once an audio callback in the chain turns its packet away; the chain's later audio
        // packets then wait too (in order) instead of being offered
        struct StreamCallbackChain
        {
            std::vector<PendingStreamCallback> items;
            bool audioRefused = false;
        };

        void runStreamCallbackAt(uint8_t *rdram,
                                 R5900Context *caller,
                                 PS2Runtime *runtime,
                                 std::shared_ptr<StreamCallbackChain> chain,
                                 size_t index,
                                 int32_t result)
        {
            for (; index < chain->items.size(); ++index)
            {
                const PendingStreamCallback &item = chain->items[index];
                const bool audio = isAudioStreamType(item.event.streamType);
                if (audio && chain->audioRefused)
                {
                    if (item.retry)
                    {
                        if (item.tempAddr)
                            runtime->guestFree(item.tempAddr); // still at the front of the queue
                    }
                    else
                    {
                        stashPendingAudio(rdram, item.event);
                        if (item.tempAddr)
                            runtime->guestFree(item.tempAddr); // port 4818
                    }
                    continue;
                }
                const uint32_t cbDataAddr = runtime->guestMalloc(kMpegCallbackDataSize, 16u);
                if (cbDataAddr == 0u)
                    continue;
                if (!writeMpegCallbackData(rdram, cbDataAddr, item.event))
                {
                    runtime->guestFree(cbDataAddr);
                    continue;
                }
                GuestInvocation invocation{};
                invocation.kind = GuestInvocationKind::HleCall;
                invocation.context = *caller;
                invocation.context.pc = item.callback.func;
                SET_GPR_U32(&invocation.context, 4, item.event.mpegAddr);
                SET_GPR_U32(&invocation.context, 5, cbDataAddr);
                SET_GPR_U32(&invocation.context, 6, item.callback.data);
                SET_GPR_U32(&invocation.context, 7, 0u);
                SET_GPR_U32(&invocation.context, 29, 0u);
                SET_GPR_U32(&invocation.context, 31, 0u);
                invocation.onComplete = [rdram, runtime, chain, index, result, cbDataAddr, audio](const R5900Context &done, R5900Context &parent)
                {
                    runtime->guestFree(cbDataAddr);
                    const PendingStreamCallback &item = chain->items[index];
                    if (audio)
                    {
                        const bool refused = getRegU32(&done, 2) == 0u;
                        if (refused)
                        {
                            chain->audioRefused = true;
                            if (!item.retry)
                                stashPendingAudio(rdram, item.event);
                        }
                        else if (item.retry)
                        {
                            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
                            auto &queue = g_pendingAudio[item.event.mpegAddr];
                            if (!queue.empty())
                                queue.pop_front();
                        }
                        if (item.tempAddr)
                            runtime->guestFree(item.tempAddr);
                    }
                    setReturnS32(&parent, result);
                    runStreamCallbackAt(rdram, &parent, runtime, chain, index + 1u, result);
                };
                runtime->eeScheduler().invokeCurrent(std::move(invocation));
                return; // the next one runs from this one's completion
            }
        }

        // sho patch 0059: the held audio packets of this stream, offered again ahead of anything new (copies in
        // guest memory, freed once offered)
        void addPendingAudioItems(uint8_t *rdram, PS2Runtime *runtime, uint32_t mpegAddr, StreamCallbackChain &chain)
        {
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            auto it = g_pendingAudio.find(mpegAddr);
            if (it == g_pendingAudio.end())
                return;
            auto &queue = it->second;
            const uint64_t generation = getPlaybackState(mpegAddr).cdStreamGeneration;
            while (!queue.empty() && queue.front().generation != generation)
                queue.pop_front(); // from an earlier movie
            for (const PendingAudioPacket &packet : queue)
            {
                const uint32_t temp = runtime->guestMalloc(std::max<uint32_t>(16u, static_cast<uint32_t>(packet.bytes.size())), 16u);
                uint8_t *dst = temp ? getMemPtr(rdram, temp) : nullptr;
                if (!dst)
                {
                    if (temp)
                        runtime->guestFree(temp);
                    break;
                }
                std::memcpy(dst, packet.bytes.data(), packet.bytes.size());
                MpegStreamCallbackEvent event = packet.event;
                event.dataAddr = temp;
                bool first = true;
                for (const MpegRegisteredCallback &callback : event.callbacks)
                {
                    if (callback.func == 0u || !runtime->hasFunction(callback.func))
                        continue;
                    PendingStreamCallback item{event, callback, first ? temp : 0u, true};
                    chain.items.push_back(item);
                    first = false;
                }
                if (first)
                    runtime->guestFree(temp);
            }
        }

        void runStreamCallbacksThenReturn(uint8_t *rdram,
                                          R5900Context *ctx,
                                          PS2Runtime *runtime,
                                          uint32_t mpegAddr,
                                          const std::vector<MpegStreamCallbackEvent> &events,
                                          int32_t result)
        {
            setReturnS32(ctx, result);
            if (!rdram || !ctx || !runtime)
                return;
            auto chain = std::make_shared<StreamCallbackChain>();
            addPendingAudioItems(rdram, runtime, mpegAddr, *chain);
            // port 4818: a sound packet is handed to the game from the demuxer's own copy (in guest memory, freed
            // after), not as a pointer into the game's buffer. All the bytes are taken on each demux call, so a
            // packet split over two calls began in data the game had already dropped or moved: the pointer showed
            // older bytes there -- the movie's words heard again.
            static const bool s_off4818 = [] { const char *e = std::getenv("PS2X_4818_OFF"); return e && *e == '1'; }();
            static uint64_t s_packets4818 = 0, s_stale4818 = 0;
            for (const MpegStreamCallbackEvent &source : events)
            {
                MpegStreamCallbackEvent event = source;
                uint32_t temp = 0u;
                if (!event.bytes.empty())
                {
                    ++s_packets4818;
                    bool same = true;
                    for (uint32_t i = 0; i < event.len && same; ++i)
                    {
                        const uint8_t *b = getMemPtr(rdram, event.dataAddr + i);
                        same = b && *b == event.bytes[i];
                    }
                    if (!same && (++s_stale4818 == 1u || s_stale4818 == 10u || s_stale4818 == 100u || s_stale4818 % 1000u == 0u))
                        std::fprintf(stderr, "[MPEG] sound packets the game's buffer no longer held as demuxed: %llu of %llu%s (port 4818)\n",
                                     static_cast<unsigned long long>(s_stale4818), static_cast<unsigned long long>(s_packets4818),
                                     s_off4818 ? ", handed over anyway (PS2X_4818_OFF)" : ", given from the demuxer's copy");
                    if (!s_off4818)
                    {
                        temp = runtime->guestMalloc(std::max<uint32_t>(16u, event.len), 16u);
                        uint8_t *dst = temp ? getMemPtr(rdram, temp) : nullptr;
                        if (dst)
                        {
                            std::memcpy(dst, event.bytes.data(), event.len);
                            event.dataAddr = temp;
                        }
                        else if (temp)
                        {
                            runtime->guestFree(temp);
                            temp = 0u;
                        }
                    }
                }
                size_t last = chain->items.size();
                for (const MpegRegisteredCallback &callback : event.callbacks)
                    if (callback.func != 0u && runtime->hasFunction(callback.func))
                    {
                        last = chain->items.size();
                        chain->items.push_back({event, callback, 0u, false});
                    }
                if (temp)
                {
                    if (last < chain->items.size())
                        chain->items[last].tempAddr = temp; // freed after the event's last callback
                    else
                        runtime->guestFree(temp);
                }
            }
            if (!chain->items.empty())
                runStreamCallbackAt(rdram, ctx, runtime, chain, 0u, result);
        }

        void dispatchStreamCallbacksUnlocked(uint8_t *rdram,
                                             R5900Context *ctx,
                                             PS2Runtime *runtime,
                                             const std::vector<MpegStreamCallbackEvent> &events)
        {
            if (events.empty())
            {
                return;
            }

            dispatchStreamCallbacks(rdram, ctx, runtime, events);
        }

        void writeBlankMpegFrame(uint8_t *rdram, uint32_t destAddr, uint32_t width, uint32_t height)
        {
            if (!rdram || destAddr == 0u)
            {
                return;
            }

            const uint32_t outWidth = align16(width == 0u ? kStubMovieWidth : width);
            const uint32_t outHeight = align16(height == 0u ? kStubMovieHeight : height);
            const uint32_t macroblockColumns = outWidth / 16u;
            for (uint32_t mbx = 0u; mbx < macroblockColumns; ++mbx)
            {
                const size_t stripOffset =
                    static_cast<size_t>(mbx) * static_cast<size_t>(outHeight) * 16u * 4u;
                for (uint32_t y = 0u; y < outHeight; ++y)
                {
                    uint8_t *dst = getMemPtr(
                        rdram,
                        destAddr + static_cast<uint32_t>(stripOffset + static_cast<size_t>(y) * 16u * 4u));
                    if (!dst)
                    {
                        continue;
                    }
                    for (uint32_t x = 0u; x < 16u; ++x)
                    {
                        dst[x * 4u + 0u] = 0u;
                        dst[x * 4u + 1u] = 0u;
                        dst[x * 4u + 2u] = 0u;
                        dst[x * 4u + 3u] = 0x80u;
                    }
                }
            }
        }

        void writeDecodedFrameToGuest(uint8_t *rdram, uint32_t destAddr, const MpegDecodedFrame &frame)
        {
            if (!rdram || destAddr == 0u || frame.rgba.empty() || frame.width <= 0 || frame.height <= 0)
            {
                return;
            }

            const uint32_t width = static_cast<uint32_t>(frame.width);
            const uint32_t height = static_cast<uint32_t>(frame.height);
            const uint32_t outWidth = align16(width);
            const uint32_t outHeight = align16(height);
            const uint32_t macroblockColumns = outWidth / 16u;

            for (uint32_t mbx = 0u; mbx < macroblockColumns; ++mbx)
            {
                const size_t stripOffset =
                    static_cast<size_t>(mbx) * static_cast<size_t>(outHeight) * 16u * 4u;
                for (uint32_t y = 0u; y < outHeight; ++y)
                {
                    uint8_t *dst = getMemPtr(
                        rdram,
                        destAddr + static_cast<uint32_t>(stripOffset + static_cast<size_t>(y) * 16u * 4u));
                    if (!dst)
                    {
                        continue;
                    }

                    for (uint32_t x = 0u; x < 16u; ++x)
                    {
                        const uint32_t srcX = mbx * 16u + x;
                        const uint8_t *src = nullptr;
                        if (srcX < width && y < height)
                        {
                            src = frame.rgba.data() +
                                  (static_cast<size_t>(y) * static_cast<size_t>(width) + srcX) * 4u;
                        }

                        if (src)
                        {
                            dst[x * 4u + 0u] = src[0u];
                            dst[x * 4u + 1u] = src[1u];
                            dst[x * 4u + 2u] = src[2u];
                            dst[x * 4u + 3u] = 0x80u;
                        }
                        else
                        {
                            dst[x * 4u + 0u] = 0u;
                            dst[x * 4u + 1u] = 0u;
                            dst[x * 4u + 2u] = 0u;
                            dst[x * 4u + 3u] = 0x80u;
                        }
                    }
                }
            }
        }

        void resetMpegStubStateUnlocked()
        {
            g_mpeg_stub_state.initialized = false;
            g_mpeg_stub_state.nextCallbackHandle = 1u;
            g_mpeg_stub_state.cdStreamGeneration = 0u;
            g_mpeg_stub_state.cdStreamBytesProduced = 0u;
            g_mpeg_stub_state.cdStreamBytesDemuxed = 0u;
            g_mpeg_stub_state.cdStreamEofPending = false;
            g_mpeg_stub_state.currentCdStreamEofSeen = false;
            g_mpeg_stub_state.feedEsTraceCount = 0u;
            g_mpeg_stub_state.demuxPssTraceCount = 0u;
            g_mpeg_stub_state.demuxRingTraceCount = 0u;
            g_mpeg_stub_state.getPictureWaitTraceCount = 0u;
            g_mpeg_stub_state.pictureTraceCount = 0u;
            g_mpeg_stub_state.isEndTraceCount = 0u;
            g_mpeg_stub_state.callbacksByMpeg.clear();
            g_mpeg_stub_state.playbackByMpeg.clear();
        }
    }

    void resetMpegStubState()
    {
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        resetMpegStubStateUnlocked();
    }

    void enqueueMpegDecodedFrameForTesting(uint32_t mpegAddr)
    {
        constexpr int kTestFrameWidth = 16;
        constexpr int kTestFrameHeight = 16;

        MpegDecodedFrame frame;
        frame.width = kTestFrameWidth;
        frame.height = kTestFrameHeight;
        frame.rgba.resize(static_cast<size_t>(kTestFrameWidth * kTestFrameHeight * 4), 0x80u);

        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        MpegPlaybackState &playback = getPlaybackState(mpegAddr);
        playback.sawInput = true;
        playback.decodedFrames.push_back(std::move(frame));
    }

    void notifyMpegCdStreamStart(PS2Runtime *runtime)
    {
        (void)runtime;
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        ++g_mpeg_stub_state.cdStreamGeneration;
        g_cdStreamPastEnd = false;
        g_mpeg_stub_state.cdStreamBytesProduced = 0u;
        g_mpeg_stub_state.cdStreamBytesDemuxed = 0u;
        g_mpeg_stub_state.cdStreamEofPending = false;
        g_mpeg_stub_state.currentCdStreamEofSeen = false;
        g_mpeg_stub_state.feedEsTraceCount = 0u;
        g_mpeg_stub_state.demuxPssTraceCount = 0u;
        g_mpeg_stub_state.demuxRingTraceCount = 0u;
        g_mpeg_stub_state.getPictureWaitTraceCount = 0u;
        g_mpeg_stub_state.pictureTraceCount = 0u;
        g_mpeg_stub_state.isEndTraceCount = 0u;

        for (auto &[mpegAddr, playback] : g_mpeg_stub_state.playbackByMpeg)
        {
            playback = makeFreshPlaybackStatePreservingConfig(playback);
        }
        PS2_IF_AGRESSIVE_LOGS({
            std::cerr << "[MPEG:CdStreamStart] generation=" << g_mpeg_stub_state.cdStreamGeneration
                      << " reopened=" << g_mpeg_stub_state.playbackByMpeg.size() << std::endl;
        });
    }

    void notifyMpegCdStreamPastEnd()
    {
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        g_cdStreamPastEnd = true;
    }

    void notifyMpegCdStreamDataProduced(uint32_t byteCount, bool endOfStream)
    {
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        g_mpeg_stub_state.cdStreamBytesProduced += byteCount;
        if (endOfStream)
        {
            g_mpeg_stub_state.cdStreamEofPending = true;
        }
    }

    void notifyMpegCdStreamEof(PS2Runtime *runtime)
    {
        std::vector<uint32_t> completedMpegIds;
        bool changed = false;
        {
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            finalizeCdStreamEofUnlocked(completedMpegIds, changed);
        }

        if (changed)
        {
            static uint32_t s_eofLogCount = 0u;
            if (s_eofLogCount < 8u)
            {
                PS2_IF_AGRESSIVE_LOGS({
                    std::cerr << "[MPEG:CdStreamEof] finalized active MPEG playback" << std::endl;
                });
                ++s_eofLogCount;
            }
        }
        if (runtime)
        {
            for (const uint32_t mpegAddr : completedMpegIds)
            {
                runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, mpegAddr, KE_OK);
            }
        }
    }

    void sceMpegFlush(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        bool wakePictureWaiter = false;
        {
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            MpegPlaybackState &playback = getPlaybackState(mpegAddr);
            const size_t framesBefore = playback.decodedFrames.size();
            if (playback.decoder)
            {
                playback.decoder->flush(playback.decodedFrames);
            }
            wakePictureWaiter = playback.decodedFrames.size() != framesBefore ||
                                playback.streamEnded ||
                                playback.decoderFailed;
        }
        if (wakePictureWaiter)
        {
            runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, mpegAddr, KE_OK);
        }
        setReturnS32(ctx, 0);
    }

    void sceMpegAddBs(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        const uint32_t dataAddr = getRegU32(ctx, 5);
        const uint32_t byteCount = getRegU32(ctx, 6);

        size_t copied = 0u;
        bool wakePictureWaiter = false;
        {
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            MpegPlaybackState &playback = getPlaybackState(mpegAddr);
            const size_t framesBefore = playback.decodedFrames.size();
            while (copied < byteCount)
            {
                const uint32_t curAddr = dataAddr + static_cast<uint32_t>(copied);
                const uint32_t offset = ps2xRamOff9711(curAddr);
                const size_t chunk = std::min<size_t>(static_cast<size_t>(byteCount) - copied, g_ps2xRamBytes9711 - offset);
                const uint8_t *src = getConstMemPtr(rdram, curAddr);
                if (!src || chunk == 0u)
                {
                    break;
                }
                feedElementaryStream(playback, src, chunk);
                copied += chunk;
            }
            wakePictureWaiter = playback.decodedFrames.size() != framesBefore || playback.streamEnded || playback.decoderFailed;
        }

        if (wakePictureWaiter)
        {
            runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, mpegAddr, KE_OK);
        }
        setReturnS32(ctx, static_cast<int32_t>(copied));
    }

    void sceMpegAddCallback(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;

        const uint32_t mpegAddr = getRegU32(ctx, 4);
        const uint32_t callbackType = getRegU32(ctx, 5);
        const uint32_t callbackFunc = getRegU32(ctx, 6);
        const uint32_t callbackData = getRegU32(ctx, 7);

        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        g_mpeg_stub_state.initialized = true;
        (void)getPlaybackState(mpegAddr);

        const uint32_t handle = g_mpeg_stub_state.nextCallbackHandle++;
        g_mpeg_stub_state.callbacksByMpeg[mpegAddr].push_back(
            MpegRegisteredCallback{callbackType, 0u, callbackFunc, callbackData, handle, false});

        setReturnU32(ctx, handle);
    }

    void sceMpegAddStrCallback(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)runtime;
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        const uint32_t streamType = getRegU32(ctx, 5);
        const uint32_t streamId = getRegU32(ctx, 6);
        const uint32_t callbackFunc = getRegU32(ctx, 7);
        const uint32_t callbackData = readAbiArg4(rdram, ctx);

        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        g_mpeg_stub_state.initialized = true;
        (void)getPlaybackState(mpegAddr);
        const uint32_t handle = g_mpeg_stub_state.nextCallbackHandle++;
        g_mpeg_stub_state.callbacksByMpeg[mpegAddr].push_back(
            MpegRegisteredCallback{streamType, streamId, callbackFunc, callbackData, handle, true});
        setReturnU32(ctx, 0u);
    }

    void sceMpegClearRefBuff(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)ctx;
        (void)runtime;
        static const uint32_t kRefGlobalAddrs[] = {
            0x171800u, 0x17180Cu, 0x171818u, 0x171804u, 0x171810u, 0x17181Cu};
        for (uint32_t addr : kRefGlobalAddrs)
        {
            uint8_t *p = getMemPtr(rdram, addr);
            if (!p)
                continue;
            uint32_t ptr = *reinterpret_cast<uint32_t *>(p);
            if (ptr != 0u)
            {
                uint8_t *q = getMemPtr(rdram, ptr + 0x28u);
                if (q)
                    *reinterpret_cast<uint32_t *>(q) = 0u;
            }
        }
        setReturnU32(ctx, 1u);
    }

    static void mpegGuestWrite32(uint8_t *rdram, uint32_t addr, uint32_t value)
    {
        if (uint8_t *p = getMemPtr(rdram, addr))
            *reinterpret_cast<uint32_t *>(p) = value;
    }
    static void mpegGuestWrite64(uint8_t *rdram, uint32_t addr, uint64_t value)
    {
        if (uint8_t *p = getMemPtr(rdram, addr))
        {
            *reinterpret_cast<uint32_t *>(p) = static_cast<uint32_t>(value);
            *reinterpret_cast<uint32_t *>(p + 4) = static_cast<uint32_t>(value >> 32);
        }
    }

    void sceMpegCreate(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t param_1 = getRegU32(ctx, 4); // a0
        const uint32_t param_2 = getRegU32(ctx, 5); // a1
        const uint32_t param_3 = getRegU32(ctx, 6); // a2

        const uint32_t uVar3 = (param_2 + 3u) & 0xFFFFFFFCu;
        const int32_t iVar2_signed = static_cast<int32_t>(param_3) - static_cast<int32_t>(uVar3 - param_2);

        if (iVar2_signed <= 0x117)
        {
            setReturnU32(ctx, 0u);
            return;
        }

        {
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            getPlaybackState(param_1) = makeFreshPlaybackState();
        }

        const uint32_t puVar4 = uVar3 + 0x108u;
        const uint32_t innerSize = static_cast<uint32_t>(iVar2_signed) - 0x118u;

        mpegGuestWrite32(rdram, param_1 + 0x40, uVar3);

        const uint32_t a1_init = uVar3 + 0x118u;
        mpegGuestWrite32(rdram, puVar4 + 0x0, a1_init);
        mpegGuestWrite32(rdram, puVar4 + 0x4, innerSize);
        mpegGuestWrite32(rdram, puVar4 + 0x8, a1_init);
        mpegGuestWrite32(rdram, puVar4 + 0xC, a1_init);

        const uint32_t allocResult = runtime ? runtime->guestMalloc(0x600, 8u) : (uVar3 + 0x200u);
        mpegGuestWrite32(rdram, uVar3 + 0x44, allocResult);

        // param_1[0..2] = 0; param_1[4..0xe] = 0xffffffff/0 as per decompilation
        mpegGuestWrite32(rdram, param_1 + 0x00, 0);
        mpegGuestWrite32(rdram, param_1 + 0x04, 0);
        mpegGuestWrite32(rdram, param_1 + 0x08, 0);
        mpegGuestWrite64(rdram, param_1 + 0x10, 0xFFFFFFFFFFFFFFFFULL);
        mpegGuestWrite64(rdram, param_1 + 0x18, 0xFFFFFFFFFFFFFFFFULL);
        mpegGuestWrite64(rdram, param_1 + 0x20, 0);
        mpegGuestWrite64(rdram, param_1 + 0x28, 0xFFFFFFFFFFFFFFFFULL);
        mpegGuestWrite64(rdram, param_1 + 0x30, 0xFFFFFFFFFFFFFFFFULL);
        mpegGuestWrite64(rdram, param_1 + 0x38, 0);

        static const unsigned s_zeroOffsets[] = {
            0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD4, 0xD8, 0xDC, 0xE0, 0xE4, 0xE8, 0xF8,
            0x0C, 0x14, 0x2C, 0x34, 0x3C,
            0x48, 0xFC, 0x100, 0x104, 0x70, 0x90, 0xAC};
        for (unsigned off : s_zeroOffsets)
            mpegGuestWrite32(rdram, uVar3 + off, 0u);
        mpegGuestWrite64(rdram, uVar3 + 0x78, 0);
        mpegGuestWrite64(rdram, uVar3 + 0x88, 0);

        mpegGuestWrite64(rdram, uVar3 + 0xF0, 0xFFFFFFFFFFFFFFFFULL);
        mpegGuestWrite32(rdram, uVar3 + 0x1C, 0x1209F8u);
        mpegGuestWrite32(rdram, uVar3 + 0x24, 0x120A08u);
        mpegGuestWrite32(rdram, uVar3 + 0xB0, 1u);
        mpegGuestWrite32(rdram, uVar3 + 0x9C, 0xFFFFFFFFu);
        mpegGuestWrite32(rdram, uVar3 + 0x80, 0xFFFFFFFFu);
        mpegGuestWrite32(rdram, uVar3 + 0x94, 0xFFFFFFFFu);
        mpegGuestWrite32(rdram, uVar3 + 0x98, 0xFFFFFFFFu);

        mpegGuestWrite32(rdram, 0x1717BCu, param_1);

        static const uint32_t s_refValues[] = {
            0x171A50u, 0x171C58u, 0x171CC0u, 0x171D28u, 0x171D90u,
            0x171AB8u, 0x171B20u, 0x171B88u, 0x171BF0u};
        for (unsigned i = 0; i < 9u; ++i)
            mpegGuestWrite32(rdram, 0x171800u + i * 4u, s_refValues[i]);

        uint32_t setDynamicRet = a1_init;
        if (uint8_t *p = getMemPtr(rdram, puVar4 + 8))
            setDynamicRet = *reinterpret_cast<uint32_t *>(p);
        mpegGuestWrite32(rdram, puVar4 + 12, setDynamicRet);

        setReturnU32(ctx, setDynamicRet);
    }

    void sceMpegDelete(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        { // port 4824: the movie is over: librw no longer draws its pictures
            std::lock_guard<std::mutex> lock(g_movieFrames4801Mutex);
            for (auto &f : g_movieFrames4801)
                f = Ps2xMovieFrame4801{};
        }

        const uint32_t mpegAddr = getRegU32(ctx, 4);
        {
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            g_mpeg_stub_state.callbacksByMpeg.erase(mpegAddr);
            g_mpeg_stub_state.playbackByMpeg.erase(mpegAddr);
        }
        runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, mpegAddr, KE_WAIT_DELETE);
        setReturnU32(ctx, 0u);
    }

    namespace
    {
        // the data is the blank sectors sceCdStRead returns past the end of the movie's file: consume none
        // of it (libmpeg stops at the program end), and the movie is over
        bool mpegDemuxPastStreamEnd(PS2Runtime *runtime, uint32_t mpegAddr)
        {
            std::vector<uint32_t> completedMpegIds;
            {
                std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
                if (!g_cdStreamPastEnd)
                    return false;
                bool changed = false;
                if (!g_mpeg_stub_state.currentCdStreamEofSeen)
                    finalizeCdStreamEofUnlocked(completedMpegIds, changed);
            }
            if (runtime)
            {
                runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, mpegAddr, KE_OK);
                for (const uint32_t id : completedMpegIds)
                    if (id != mpegAddr)
                        runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, id, KE_OK);
            }
            return true;
        }
    }

    void sceMpegDemuxPss(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        struct MoviePerf
        {
            std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
            int previous = ::g_ps2xActivity.exchange(5, std::memory_order_relaxed);
            ~MoviePerf()
            {
                ::g_ps2xStatMpegNs.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count()), std::memory_order_relaxed);
                ::g_ps2xActivity.store(previous, std::memory_order_relaxed);
            }
        } moviePerf;
        if (mpegDemuxPastStreamEnd(runtime, getRegU32(ctx, 4)))
        {
            setReturnS32(ctx, 0);
            return;
        }
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        const uint32_t dataAddr = getRegU32(ctx, 5);
        const uint32_t byteCount = getRegU32(ctx, 6);

        std::vector<MpegStreamCallbackEvent> callbackEvents;
        std::vector<uint32_t> completedMpegIds;
        size_t consumed = 0u;
        size_t decodedBefore = 0u;
        size_t decodedCount = 0u;
        uint32_t traceIdx = 0u;
        bool eofChanged = false;
        bool backpressured = false;
        {
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            MpegPlaybackState &playback = getPlaybackState(mpegAddr);
            decodedBefore = playback.decodedFrames.size();
            backpressured = mpegDemuxBackpressured(playback);
            if (!backpressured)
            {
                consumed = appendGuestBytes(mpegAddr, playback, rdram, dataAddr, byteCount, callbackEvents);
                recordCdStreamBytesDemuxedUnlocked(consumed, completedMpegIds, eofChanged);
            }
            decodedCount = playback.decodedFrames.size();
            traceIdx = g_mpeg_stub_state.demuxPssTraceCount++;
        }

        if (backpressured)
        {
            if (traceIdx < 32u)
            {
                PS2_IF_AGRESSIVE_LOGS({
                    std::cerr << "[MPEG:DemuxPss:BACKPRESSURE] mpeg=0x" << std::hex << mpegAddr << std::dec << " decoded=" << decodedCount << std::endl;
                });
            }
            setReturnS32(ctx, 0);
            return;
        }
        const bool currentStreamCompleted = std::find(completedMpegIds.begin(), completedMpegIds.end(), mpegAddr) != completedMpegIds.end();
        if (decodedCount != decodedBefore || eofChanged || currentStreamCompleted)
        {
            runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, mpegAddr, KE_OK);
        }
        for (const uint32_t completedMpegId : completedMpegIds)
        {
            if (completedMpegId != mpegAddr)
            {
                runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, completedMpegId, KE_OK);
            }
        }

        if (traceIdx < 32u)
        {
            PS2_IF_AGRESSIVE_LOGS({
                std::cerr << "[MPEG:DemuxPss] mpeg=0x" << std::hex << mpegAddr
                          << " data=0x" << dataAddr << std::dec
                          << " bytes=" << byteCount
                          << " consumed=" << consumed
                          << " decoded=" << decodedCount
                          << " callbacks=" << callbackEvents.size()
                          << std::endl;
            });
        }

        runStreamCallbacksThenReturn(rdram, ctx, runtime, mpegAddr, callbackEvents, static_cast<int32_t>(consumed));
    }

    void sceMpegDemuxPssRing(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (mpegDemuxPastStreamEnd(runtime, getRegU32(ctx, 4)))
        {
            setReturnS32(ctx, 0);
            return;
        }
        static std::atomic<uint32_t> s_demuxRingEntryCount{0u};
        const uint32_t entryIdx = s_demuxRingEntryCount.fetch_add(1u, std::memory_order_relaxed);
        if (entryIdx < 4u)
        {
            PS2_IF_AGRESSIVE_LOGS({
                std::cerr << "[MPEG:DemuxPssRing:ENTER] call #" << entryIdx
                          << " pc=0x" << std::hex << ctx->pc
                          << " ra=0x" << getRegU32(ctx, 31)
                          << std::dec << std::endl;
            });
        }

        const uint32_t mpegAddr = getRegU32(ctx, 4);
        const uint32_t dataAddr = getRegU32(ctx, 5);
        const uint32_t availableBytes = getRegU32(ctx, 6);
        const uint32_t ringBaseAddr = getRegU32(ctx, 7);
        const uint32_t ringSize = readAbiArg4(rdram, ctx);

        std::vector<MpegStreamCallbackEvent> callbackEvents;
        std::vector<uint32_t> completedMpegIds;
        size_t consumed = 0u;
        size_t decodedBefore = 0u;
        size_t decodedCount = 0u;
        uint32_t traceIdx = 0u;
        bool eofChanged = false;
        bool backpressured = false;
        {
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            MpegPlaybackState &playback = getPlaybackState(mpegAddr);
            decodedBefore = playback.decodedFrames.size();
            backpressured = mpegDemuxBackpressured(playback);
            if (!backpressured)
            {
                consumed = appendGuestRingBytes(
                    mpegAddr,
                    playback,
                    rdram,
                    dataAddr,
                    availableBytes,
                    ringBaseAddr,
                    ringSize,
                    callbackEvents);
                recordCdStreamBytesDemuxedUnlocked(consumed, completedMpegIds, eofChanged);
            }
            decodedCount = playback.decodedFrames.size();
            traceIdx = g_mpeg_stub_state.demuxRingTraceCount++;
        }

        if (backpressured)
        {
            if (traceIdx < 32u)
            {
                PS2_IF_AGRESSIVE_LOGS({
                    std::cerr << "[MPEG:DemuxPssRing:BACKPRESSURE] mpeg=0x" << std::hex << mpegAddr
                              << std::dec << " decoded=" << decodedCount
                              << " avail=" << availableBytes << std::endl;
                });
            }
            setReturnS32(ctx, 0);
            return;
        }
        const bool currentStreamCompleted = std::find(completedMpegIds.begin(), completedMpegIds.end(), mpegAddr) != completedMpegIds.end();
        if (decodedCount != decodedBefore || eofChanged || currentStreamCompleted)
        {
            runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, mpegAddr, KE_OK);
        }
        for (const uint32_t completedMpegId : completedMpegIds)
        {
            if (completedMpegId != mpegAddr)
            {
                runtime->eeScheduler().completeExternalWait(kMpegPictureWaitType, completedMpegId, KE_OK);
            }
        }

        if (traceIdx < 32u)
        {
            PS2_IF_AGRESSIVE_LOGS({
                std::cerr << "[MPEG:DemuxPssRing] mpeg=0x" << std::hex << mpegAddr
                          << " data=0x" << dataAddr
                          << " ring=0x" << ringBaseAddr << std::dec
                          << " avail=" << availableBytes
                          << " consumed=" << consumed
                          << " decoded=" << decodedCount
                          << " callbacks=" << callbackEvents.size()
                          << std::endl;
            });
        }

        runStreamCallbacksThenReturn(rdram, ctx, runtime, mpegAddr, callbackEvents, static_cast<int32_t>(consumed));
    }

    void sceMpegDispCenterOffX(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        setReturnS32(ctx, 0);
    }

    void sceMpegDispCenterOffY(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        setReturnS32(ctx, 0);
    }

    void sceMpegDispHeight(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        setReturnU32(ctx, getPlaybackState(mpegAddr).height);
    }

    void sceMpegDispWidth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        setReturnU32(ctx, getPlaybackState(mpegAddr).width);
    }

    void sceMpegGetDecodeMode(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        setReturnU32(ctx, getPlaybackState(mpegAddr).decodeMode);
    }

    namespace
    {
        constexpr uint32_t kSceMpegCbNodata = 1u;   // sceMpegCbType: Error 0, Nodata 1, StopDMA 2, ...
        bool s_skipNodataCallbackOnce = false;      // set when the game's Nodata callback had no data
    }

    void sceMpegGetPicture(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        ::g_ps2xLastMovieNs.store(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(),
                                  std::memory_order_relaxed); // sho patch 0146
        struct MoviePerf
        {
            std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
            int previous = ::g_ps2xActivity.exchange(5, std::memory_order_relaxed);
            ~MoviePerf()
            {
                ::g_ps2xStatMpegNs.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count()), std::memory_order_relaxed);
                ::g_ps2xActivity.store(previous, std::memory_order_relaxed);
            }
        } moviePerf;
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        const uint32_t imageAddr = getRegU32(ctx, 5);
        uint32_t width = kStubMovieWidth;
        uint32_t height = kStubMovieHeight;
        uint32_t frameCount = 0u;
        bool haveFrame = false;
        MpegDecodedFrame frame;
        {
            std::unique_lock<std::mutex> lock(g_mpeg_stub_mutex);
            MpegPlaybackState &playback = getPlaybackState(mpegAddr);
            // The disc stream has delivered its last sector and the decoder is out of pictures: that's the end
            // of the movie. libmpeg sees the sequence end there and doesn't ask the game for more data; asking
            // (the Nodata callback below) would make the game read a stream that has nothing left, forever.
            // Data the game still holds back (not yet demuxed) is dropped.
            if (playback.decodedFrames.empty() && g_mpeg_stub_state.cdStreamEofPending &&
                !g_mpeg_stub_state.currentCdStreamEofSeen)
            {
                std::vector<uint32_t> completedMpegIds;
                bool changed = false;
                finalizeCdStreamEofUnlocked(completedMpegIds, changed);
            }
            if (playback.decodedFrames.empty() &&
                !g_mpeg_stub_state.currentCdStreamEofSeen &&
                !playback.streamEnded &&
                !playback.decoderFailed)
            {
                if (g_mpeg_stub_state.getPictureWaitTraceCount < 32u)
                {
                    PS2_IF_AGRESSIVE_LOGS({
                        std::cerr << "[MPEG:GetPicture] waiting for frames, mpeg=0x" << std::hex << mpegAddr
                                  << std::dec << " ended=" << playback.streamEnded
                                  << " failed=" << playback.decoderFailed
                                  << " sawInput=" << playback.sawInput << std::endl;
                    });
                    ++g_mpeg_stub_state.getPictureWaitTraceCount;
                }

                // Like libmpeg: out of data, call the game's sceMpegCbNodata callback (sceMpegAddCallback type
                // 1) on this thread. It reads more of the stream and feeds it (sceMpegDemuxPss); then try again.
                // Games that play movies from one thread (read in the callback, decode in GetPicture) depend on
                // it. If the callback has nothing to give (returns 0), fall back to waiting for a feeder thread.
                uint32_t nodataFunc = 0u;
                uint32_t nodataData = 0u;
                if (!s_skipNodataCallbackOnce && !g_mpeg_stub_state.cdStreamEofPending)
                {
                    const auto callbacks = g_mpeg_stub_state.callbacksByMpeg.find(mpegAddr);
                    if (callbacks != g_mpeg_stub_state.callbacksByMpeg.end())
                        for (const MpegRegisteredCallback &callback : callbacks->second)
                            if (!callback.stream && callback.type == kSceMpegCbNodata && callback.func != 0u)
                            {
                                nodataFunc = callback.func;
                                nodataData = callback.data;
                            }
                }
                s_skipNodataCallbackOnce = false;
                if (nodataFunc != 0u && runtime->hasFunction(nodataFunc))
                {
                    lock.unlock();
                    const uint32_t cbDataAddr = runtime->guestMalloc(kMpegCallbackDataSize, 16u);
                    if (cbDataAddr != 0u)
                    {
                        if (uint8_t *cbData = getMemPtr(rdram, cbDataAddr))
                        {
                            std::memset(cbData, 0, kMpegCallbackDataSize);
                            const uint32_t type = kSceMpegCbNodata;
                            std::memcpy(cbData, &type, sizeof(type));
                        }
                        GuestInvocation invocation{};
                        invocation.kind = GuestInvocationKind::HleCall;
                        invocation.context = *ctx;
                        invocation.context.pc = nodataFunc;
                        SET_GPR_U32(&invocation.context, 4, mpegAddr);
                        SET_GPR_U32(&invocation.context, 5, cbDataAddr);
                        SET_GPR_U32(&invocation.context, 6, nodataData);
                        SET_GPR_U32(&invocation.context, 29, 0u);
                        SET_GPR_U32(&invocation.context, 31, 0u);
                        invocation.onComplete = [rdram, runtime, cbDataAddr](const R5900Context &callee, R5900Context &parent)
                        {
                            runtime->guestFree(cbDataAddr);
                            // 0 = no data: wait this time instead of calling it straight back
                            if (static_cast<int32_t>(getRegU32(&callee, 2)) == 0)
                                s_skipNodataCallbackOnce = true;
                            sceMpegGetPicture(rdram, &parent, runtime);
                        };
                        runtime->eeScheduler().invokeCurrent(std::move(invocation));
                    }
                    lock.lock();
                }

                lock.unlock();
                const auto waitStart4819 = std::chrono::steady_clock::now();
                runtime->eeScheduler().waitExternal(
                    EeWaitReason::Mpeg,
                    kMpegPictureWaitType,
                    mpegAddr,
                    [rdram, runtime, waitStart4819](R5900Context &resumeContext)
                    {
                        // port 4819 (log only): the game's movie loop (which also feeds the movie's sound) held here
                        // with no picture decoded
                        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - waitStart4819).count();
                        static int s_lines = 0;
                        if (ms >= 30.0 && s_lines < 60)
                        {
                            ++s_lines;
                            const long long clock = static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() % 1000000);
                            std::fprintf(stderr, "[MPEG] the movie loop waited %.0f ms for a picture to be decoded, clock %lld ms (port 4819)%s\n", ms, clock,
                                         s_lines == 60 ? " (no more of these lines)" : "");
                        }
                        if (static_cast<int32_t>(getRegU32(&resumeContext, 2)) < 0)
                        {
                            return;
                        }
                        sceMpegGetPicture(rdram, &resumeContext, runtime);
                    });
            }

            if (!playback.decodedFrames.empty())
            {
                const uint64_t currentTick = runtime->eeScheduler().currentVSyncTick();
                const uint64_t currentTickQ32 = currentTick << 32u;
                const MpegDecodedFrame &nextFrame = playback.decodedFrames.front();
                const uint64_t frameIntervalQ32 = decodedFrameIntervalQ32(playback, nextFrame);
                uint64_t presentationTargetQ32 = presentationTickForFrame(playback, nextFrame, currentTickQ32);

                if (currentTickQ32 > presentationTargetQ32 && currentTickQ32 - presentationTargetQ32 >= frameIntervalQ32)
                {
                    const uint64_t correction = currentTickQ32 - presentationTargetQ32;
                    presentationTargetQ32 = currentTickQ32;
                    if (nextFrame.pts90k >= 0 && playback.firstPresentedPts90k >= 0)
                    {
                        playback.ptsPresentationBaseTickQ32 += correction;
                    }
                    playback.nextPictureTickQ32 = currentTickQ32;
                }

                if (currentTickQ32 < presentationTargetQ32)
                {
                    const uint64_t eligibleTick = (presentationTargetQ32 + kPictureClockOne - 1u) >> 32u;
                    {
                        // port 4819 (log only): the movie loop held back until the picture's time, when that is long
                        static int s_lines = 0;
                        const uint64_t vsyncs = eligibleTick > currentTick + 1u ? eligibleTick - 1u - currentTick : 0u;
                        if (vsyncs >= 3u && s_lines < 60)
                        {
                            ++s_lines;
                            const long long clock = static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() % 1000000);
                            std::fprintf(stderr, "[MPEG] the movie loop held %llu vsyncs until the next picture's time, clock %lld ms (port 4819)%s\n",
                                         static_cast<unsigned long long>(vsyncs), clock, s_lines == 60 ? " (no more of these lines)" : "");
                        }
                    }
                    lock.unlock();
                    runtime->eeScheduler().waitVSync(
                        eligibleTick - 1u,
                        -1,
                        [rdram, runtime](R5900Context &resumeContext)
                        {
                            if (static_cast<int32_t>(getRegU32(&resumeContext, 2)) < 0)
                            {
                                return;
                            }
                            sceMpegGetPicture(rdram, &resumeContext, runtime);
                        });
                }

                frame = std::move(playback.decodedFrames.front());
                playback.decodedFrames.pop_front();
                playback.width = static_cast<uint32_t>(frame.width);
                playback.height = static_cast<uint32_t>(frame.height);
                width = playback.width;
                height = playback.height;
                frameCount = playback.picturesServed;
                playback.picturesServed += 1u;
                playback.nextPictureTickQ32 = presentationTargetQ32 + frameIntervalQ32;
                playback.presentationEndTickQ32 = playback.nextPictureTickQ32;
                haveFrame = true;
                if (g_mpeg_stub_state.pictureTraceCount < 32u)
                {
                    PS2_IF_AGRESSIVE_LOGS({
                        std::cerr << "[MPEG:GetPicture:FRAME] mpeg=0x" << std::hex << mpegAddr
                                  << std::dec << " generation=" << g_mpeg_stub_state.cdStreamGeneration
                                  << " frame=" << frameCount
                                  << " queued=" << playback.decodedFrames.size()
                                  << " size=" << width << "x" << height << std::endl;
                    });
                    ++g_mpeg_stub_state.pictureTraceCount;
                }
            }
            else
            {
                width = playback.width;
                height = playback.height;
                frameCount = playback.picturesServed;
            }
        }

        mpegGuestWrite32(rdram, mpegAddr + 0x00u, width);
        mpegGuestWrite32(rdram, mpegAddr + 0x04u, height);
        mpegGuestWrite32(rdram, mpegAddr + 0x08u, frameCount);

        if (uint8_t *base = getMemPtr(rdram, mpegAddr))
        {
            const uint32_t iVar1 = *reinterpret_cast<uint32_t *>(base + 0x40);
            if (uint8_t *inner = getMemPtr(rdram, iVar1))
            {
                *reinterpret_cast<uint32_t *>(inner + 0xb0) = 1;
                *reinterpret_cast<uint32_t *>(inner + 0xd8) = (getRegU32(ctx, 5) & 0x0FFFFFFFu) | 0x20000000u;
                *reinterpret_cast<uint32_t *>(inner + 0xe4) = getRegU32(ctx, 6);
                *reinterpret_cast<uint32_t *>(inner + 0xdc) = 0;
                *reinterpret_cast<uint32_t *>(inner + 0xe0) = 0;
            }
        }

        if (haveFrame)
        {
            writeDecodedFrameToGuest(rdram, imageAddr, frame);
            keepMovieFrame4801(frame.rgba, frame.width, frame.height); // port 4801
        }
        else if (frameCount == 0u)
        {
            writeBlankMpegFrame(rdram, imageAddr, width, height);
        }

        setReturnS32(ctx, 0);
    }

    void sceMpegGetPictureRAW8(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        TODO_NAMED("sceMpegGetPictureRAW8", rdram, ctx, runtime);
    }

    void sceMpegGetPictureRAW8xy(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        TODO_NAMED("sceMpegGetPictureRAW8xy", rdram, ctx, runtime);
    }

    void sceMpegInit(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        const uint64_t cdStreamGeneration = g_mpeg_stub_state.cdStreamGeneration;
        const uint64_t cdStreamBytesProduced = g_mpeg_stub_state.cdStreamBytesProduced;
        const uint64_t cdStreamBytesDemuxed = g_mpeg_stub_state.cdStreamBytesDemuxed;
        const bool cdStreamEofPending = g_mpeg_stub_state.cdStreamEofPending;
        const bool currentCdStreamEofSeen = g_mpeg_stub_state.currentCdStreamEofSeen;
        resetMpegStubStateUnlocked();
        g_mpeg_stub_state.initialized = true;
        g_mpeg_stub_state.cdStreamGeneration = cdStreamGeneration;
        g_mpeg_stub_state.cdStreamBytesProduced = cdStreamBytesProduced;
        g_mpeg_stub_state.cdStreamBytesDemuxed = cdStreamBytesDemuxed;
        g_mpeg_stub_state.cdStreamEofPending = cdStreamEofPending;
        g_mpeg_stub_state.currentCdStreamEofSeen = currentCdStreamEofSeen;
        setReturnU32(ctx, 0u);
    }

    void sceMpegIsEnd(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        const uint32_t mpegAddr = getRegU32(ctx, 4);

        // PS2X_SKIP_MOVIES=1: every movie reports it has ended, so games that check sceMpegIsEnd skip them
        static const bool s_skipMovies = []
        {
            const char *env = std::getenv("PS2X_SKIP_MOVIES");
            return env != nullptr && env[0] != '\0' && env[0] != '0';
        }();
        // sho patch 0045: a skipped movie still "plays" for a moment (PS2X_SKIP_MOVIES_FRAMES vsyncs, default 120 =
        // 2 s). Games do work in the background while a movie runs and expect it done when it ends: Silent Hill:
        // Origins checks the memory card during the opening logos, and with a movie that ended at once it went on
        // before the check had answered, so the card was never noticed.
        if (s_skipMovies)
        {
            static const uint64_t s_minFrames = []
            {
                const char *env = std::getenv("PS2X_SKIP_MOVIES_FRAMES");
                return env ? static_cast<uint64_t>(std::strtoull(env, nullptr, 0)) : uint64_t{120};
            }();
            const uint64_t now = runtime ? runtime->eeScheduler().currentVSyncTick() : 0u;
            bool ended = true;
            {
                std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
                MpegPlaybackState &playback = getPlaybackState(mpegAddr);
                // a new movie starts a new disc stream: time it from then
                if (playback.skipStartTick == std::numeric_limits<uint64_t>::max() ||
                    playback.skipStreamGeneration != g_mpeg_stub_state.cdStreamGeneration)
                {
                    playback.skipStartTick = now;
                    playback.skipStreamGeneration = g_mpeg_stub_state.cdStreamGeneration;
                }
                ended = now - playback.skipStartTick >= s_minFrames;
            }
            setReturnS32(ctx, ended ? 1 : 0);
            return;
        }

        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        g_mpeg_stub_state.initialized = true;
        MpegPlaybackState &playback = getPlaybackState(mpegAddr);
        // Only the producer/demux EOF is authoritative. A sequence_end_code can
        // be observed while more PSS data is still buffered, and a decoder
        // failure before producer EOF may still recover on a later sequence.
        const bool producerEnded =
            g_mpeg_stub_state.currentCdStreamEofSeen &&
            playback.cdStreamGeneration == g_mpeg_stub_state.cdStreamGeneration;
        const bool ended = producerEnded &&
                           (playback.streamEnded || (playback.decoderFailed && playback.sawInput));
        const uint64_t presentationEnd = playback.presentationEndTickQ32;
        const uint64_t currentTickQ32 = runtime != nullptr
                                            ? (runtime->eeScheduler().currentVSyncTick() << 32u)
                                            : std::numeric_limits<uint64_t>::max();
        const bool presentationComplete =
            presentationEnd == std::numeric_limits<uint64_t>::max() ||
            currentTickQ32 >= presentationEnd;

        if (g_mpeg_stub_state.isEndTraceCount < 16u)
        {
            PS2_IF_AGRESSIVE_LOGS({
                std::cerr << "[MPEG:IsEnd] mpeg=0x" << std::hex << mpegAddr << std::dec
                          << " ended=" << ended
                          << " producerEof=" << producerEnded
                          << " seqEnd=" << playback.sawSequenceEnd
                          << " streamEnded=" << playback.streamEnded
                          << " presentationComplete=" << presentationComplete
                          << " frames=" << playback.decodedFrames.size()
                          << " sawInput=" << playback.sawInput << std::endl;
            });
            ++g_mpeg_stub_state.isEndTraceCount;
        }

        setReturnS32(ctx, (ended && playback.decodedFrames.empty() && presentationComplete) ? 1 : 0);
    }

    void sceMpegIsRefBuffEmpty(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        const MpegPlaybackState &playback = getPlaybackState(mpegAddr);
        setReturnS32(ctx, playback.decodedFrames.empty() ? 1 : 0);
    }

    void sceMpegReset(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)runtime;
        const uint32_t param_1 = getRegU32(ctx, 4);
        {
            std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
            MpegPlaybackState &playback = getPlaybackState(param_1);
            MpegPlaybackState resetState = makeFreshPlaybackStatePreservingConfig(playback);
            if (playback.streamEnded || playback.decoderFailed)
            {
                resetState.sawInput = true;
                resetState.streamEnded = true;
                resetState.cdStreamGeneration = playback.cdStreamGeneration;
            }
            playback = std::move(resetState);
        }
        uint8_t *base = getMemPtr(rdram, param_1);
        if (!base)
        {
            return;
        }
        uint32_t inner = *reinterpret_cast<uint32_t *>(base + 0x40);
        if (inner == 0u)
            return;
        mpegGuestWrite32(rdram, param_1 + 0x00u, 0u);
        mpegGuestWrite32(rdram, param_1 + 0x04u, 0u);
        mpegGuestWrite32(rdram, param_1 + 0x08u, 0u);
        mpegGuestWrite32(rdram, inner + 0x00, 0u);
        mpegGuestWrite32(rdram, inner + 0x04, 0u);
        mpegGuestWrite32(rdram, inner + 0x08, 0u);
        mpegGuestWrite32(rdram, param_1 + 0x08, 0u);
        mpegGuestWrite32(rdram, inner + 0x80, 0xFFFFFFFFu);
        mpegGuestWrite32(rdram, inner + 0xAC, 0u);
        mpegGuestWrite32(rdram, 0x171904u, 0u);
    }

    void sceMpegResetDefaultPtsGap(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        setReturnS32(ctx, 0);
    }

    void sceMpegSetDecodeMode(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        const uint32_t mode = getRegU32(ctx, 5);
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        getPlaybackState(mpegAddr).decodeMode = mode;
        setReturnS32(ctx, 0);
    }

    void sceMpegSetDefaultPtsGap(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        setReturnS32(ctx, 0);
    }

    void sceMpegSetImageBuff(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        const uint32_t mpegAddr = getRegU32(ctx, 4);
        const uint32_t imageBufferAddr = getRegU32(ctx, 5);
        std::lock_guard<std::mutex> lock(g_mpeg_stub_mutex);
        getPlaybackState(mpegAddr).imageBufferAddr = imageBufferAddr;
        setReturnS32(ctx, 0);
    }
}

// ------------------------------------------------------------------------------------------------------------------
// port 4825: THE PC'S OWN MOVIE PLAYER. 11-26 (thread "Get the game off PS2Recomp"): "we're trying to get off
// PS2Recomp", after 4823 (movie sound from the file) fixed the Konami logo. The game plays a movie with its own player
// (OpenMovie 0x1807D8 -> StartMovie_1821A0: opens the file on the IOP's stream, makes the sceMpeg decoder; then once a
// frame, from the movie object's message handler 0x180CD0, StartMovie_182568: reads the disc stream, demuxes, gets a
// picture, uploads it into the frame in 16x16 tiles and feeds the sound to the IOP; at the end Shutdown_182468). All of
// that ran on PS2Recomp's emulated pieces: the disc stream timing, the sceMpeg stand-in, the IOP sound stream, the GS.
// Now those three functions are the PC's: StartMovie_1821A0 reads the whole file from the disc (as sceCdSearchFile
// finds it: 16:9 file 2805, PSP movie 0163), takes out its pictures and sound; StartMovie_182568 decodes the pictures
// with FFmpeg (the same decoder as before) and shows each at its time, on the sound's clock; the sound goes into the
// SPU2's movie input at full volume (as the game's 0x7FFF); Shutdown_182468 ends it. librw draws the picture over the
// whole frame (ps2x_ui2d.cpp). The game's own flags are kept: the movie object, pause (0x338A10: picture and sound
// stop), looping (0x338A04 bit 0: the menu's background movie), skipping (the game's Stop_180A38 calls Shutdown).
// Without librw drawing (ps2xUi2DRecording() false) the game's player is used as before. PS2X_4825_OFF=1: as before.
bool ps2xUi2DRecording(); // ps2x_ui2d.cpp
namespace ps2_stubs
{
    bool ps2xReadDiscFile4825(const std::string &ps2Path, std::vector<uint8_t> &out); // CD.cpp
    bool ps2xDiscFileHost5700(const std::string &ps2Path, std::filesystem::path &host, uint64_t &offset, uint64_t &size); // CD.cpp

    namespace
    {
        // ------------------------------------------------------------------------------------------------------------
        // port 5700: MOVIES STREAMED FROM THE DISC. 12-02 (thread "Cut audio memory use"): "Streaming music
        // instead of retaining entire decoded tracks can save considerable RAM." The PC's movie player (4825) read each
        // movie whole into RAM (the credits ~100 MB), then copied all of its sound out into a second buffer (48 kHz
        // 16-bit stereo, 188 KB a second: the credits 36 MB, the menu's movie 8 MB), and kept the sound and picture
        // lists of the last 3 movies after they ended. Now the file is looked through once, a megabyte at a time, for
        // where its picture and sound packets are (a list of a few hundred KB); the pictures are read from the disc
        // just before they are decoded, and the sound is read ahead into a 768 KB ring (4 s) by a small thread of its
        // own, so a slow game frame can't run it dry. The bytes played are the same ones, in the same order (the
        // game's sound header skipped as before); the clock, looping, pause and skipping are untouched. A movie is
        // freed as soon as it ends (once the sound card has let go of it). PS2X_5700_OFF=1: read whole, as before.
        bool movieStream5700On()
        {
            static const bool on = [] {
                const char *e = std::getenv("PS2X_5700_OFF");
                const bool v = !(e && *e == '1');
                std::fprintf(stderr, "[movie] port 5700: %s\n", v ? "movies streamed from the disc (PS2X_5700_OFF=1: read whole)" : "off (PS2X_5700_OFF=1): movies read whole");
                return v;
            }();
            return on;
        }
        constexpr uint64_t kRing5700 = 768u;          // sound blocks read ahead (1024 bytes = 256 stereo samples each)
        constexpr size_t kScanWindow5700 = 1u << 20;   // the look through the file, a megabyte at a time
        constexpr size_t kReadWindow5700 = 256u << 10; // the pictures' and the sound's reads

        // bytes of one file on the PC, read through a window (one per thread that reads)
        struct FileWindow5700
        {
            std::FILE *f = nullptr;
            uint64_t base = 0, size = 0; // the movie's first byte in the host file, its size
            std::vector<uint8_t> buf;
            uint64_t at = 0;
            size_t valid = 0, cap = 0;
            bool drive = false; // port 13200: the disc is in the DVD drive: read through ps2IsoRead (f stays null)
            bool open(const std::filesystem::path &host, uint64_t b, uint64_t s, size_t c)
            {
                if (ps2IsoIsDrive() && host == ps2IsoImage()) // port 13200
                {
                    drive = true;
                    base = b;
                    size = s;
                    cap = c;
                    return true;
                }
#if defined(_WIN32)
                f = ::_wfopen(host.c_str(), L"rb");
#else
                f = std::fopen(host.string().c_str(), "rb");
#endif
                if (f)
                    std::setvbuf(f, nullptr, _IONBF, 0); // (the window is the buffer)
                base = b;
                size = s;
                cap = c;
                return f != nullptr;
            }
            void close()
            {
                if (f)
                    std::fclose(f);
                f = nullptr;
                drive = false; // port 13200
                std::vector<uint8_t>().swap(buf);
                valid = 0;
            }
            ~FileWindow5700() { close(); }
            // the movie's bytes [o, o + n), or null when they can't be read
            const uint8_t *get(uint64_t o, size_t n)
            {
                if ((!f && !drive) || o + n > size)
                    return nullptr;
                if (o >= at && o + n <= at + valid)
                    return buf.data() + (o - at);
                const size_t want = static_cast<size_t>(std::min<uint64_t>(std::max(cap, n), size - o));
                if (buf.size() < want)
                    buf.resize(want);
                if (drive) // port 13200
                {
                    size_t got = 0;
                    valid = ps2IsoRead(base + o, buf.data(), want, &got) ? got : 0u;
                    at = o;
                    return valid >= n ? buf.data() : nullptr;
                }
#if defined(_WIN32)
                if (_fseeki64(f, static_cast<int64_t>(base + o), SEEK_SET) != 0)
#else
                if (fseeko(f, static_cast<off_t>(base + o), SEEK_SET) != 0)
#endif
                {
                    valid = 0;
                    return nullptr;
                }
                valid = std::fread(buf.data(), 1u, want, f);
                at = o;
                return valid >= n ? buf.data() : nullptr;
            }
        };

        struct MovieStream5700
        {
            std::filesystem::path host;
            uint64_t base = 0, size = 0;
            FileWindow5700 video; // (the game's thread: pictures)
            FileWindow5700 sound; // (the feeder thread, or a restart under `fill`)
            struct Piece
            {
                uint64_t at = 0; // the sound data's first byte in the movie (after the packet's first word)
                uint32_t len = 0;
            };
            std::vector<Piece> pieces;
            uint64_t pcmStart = 0; // sound bytes skipped at the start (the game's SShd / SSbd header)
            uint64_t blocks = 0;   // whole 1024-byte sound blocks
            std::unique_ptr<uint8_t[]> ring;
            std::unique_ptr<std::atomic<uint64_t>[]> tags; // per ring slot: (generation << 32) | (block + 1); 0 = being written
            std::atomic<uint32_t> gen{1u};                 // + 1 at every restart (looping)
            const std::atomic<uint64_t> *audioPos = nullptr;
            std::mutex fill; // the writer's place below
            uint32_t fillGen = 0;
            uint64_t next = 0; // the next block to read into the ring
            size_t piece = 0;
            uint64_t pieceOff = 0;
            std::thread feeder;
            std::atomic<bool> stop{false};
            std::mutex cvm;
            std::condition_variable cv;
            std::atomic<uint64_t> dry{0}; // samples asked for that weren't read yet (should stay 0)

            ~MovieStream5700()
            {
                stop.store(true);
                {
                    std::lock_guard<std::mutex> l(cvm);
                }
                cv.notify_all();
                if (feeder.joinable())
                    feeder.join();
            }

            // the next n sound bytes (from the writer's place) into dst (null: skipped)
            void soundBytes(uint8_t *dst, uint64_t n)
            {
                while (n)
                {
                    if (piece >= pieces.size())
                    {
                        if (dst)
                            std::memset(dst, 0, static_cast<size_t>(n));
                        return;
                    }
                    const Piece &pc = pieces[piece];
                    const size_t k = static_cast<size_t>(std::min<uint64_t>(n, pc.len - pieceOff));
                    if (dst)
                    {
                        const uint8_t *src = sound.get(pc.at + pieceOff, k);
                        if (src)
                            std::memcpy(dst, src, k);
                        else
                            std::memset(dst, 0, k);
                        dst += k;
                    }
                    n -= k;
                    pieceOff += k;
                    if (pieceOff >= pc.len)
                    {
                        ++piece;
                        pieceOff = 0;
                    }
                }
            }

            // read blocks into the ring up to (not including) block upTo; call with `fill` held
            void fillTo(uint64_t upTo)
            {
                const uint32_t g = gen.load(std::memory_order_acquire);
                if (g != fillGen)
                {
                    fillGen = g;
                    next = 0;
                    piece = 0;
                    pieceOff = 0;
                    soundBytes(nullptr, pcmStart);
                }
                upTo = std::min(upTo, blocks);
                while (next < upTo && !stop.load(std::memory_order_relaxed))
                {
                    const size_t slot = static_cast<size_t>(next % kRing5700);
                    tags[slot].store(0u, std::memory_order_relaxed);
                    std::atomic_thread_fence(std::memory_order_release);
                    soundBytes(ring.get() + slot * 1024u, 1024u);
                    tags[slot].store((static_cast<uint64_t>(g) << 32) | (next + 1u), std::memory_order_release);
                    ++next;
                }
            }

            void feederLoop()
            {
                while (!stop.load())
                {
                    {
                        std::lock_guard<std::mutex> l(fill);
                        fillTo(audioPos->load(std::memory_order_relaxed) / 256u + kRing5700 - 2u);
                    }
                    std::unique_lock<std::mutex> l(cvm);
                    cv.wait_for(l, std::chrono::milliseconds(20), [this] { return stop.load(); });
                }
            }

            // stereo sample k of the sound (any thread): false when it isn't in the ring (not read yet, or the end)
            bool sample(uint64_t k, int16_t &l, int16_t &r)
            {
                const uint64_t b = k / 256u;
                if (b >= blocks)
                    return false;
                const size_t slot = static_cast<size_t>(b % kRing5700);
                const uint64_t want = (static_cast<uint64_t>(gen.load(std::memory_order_acquire)) << 32) | (b + 1u);
                const uint64_t t = tags[slot].load(std::memory_order_acquire);
                if (t != want)
                {
                    dry.fetch_add(1u, std::memory_order_relaxed);
                    return false;
                }
                const uint8_t *p = ring.get() + slot * 1024u + static_cast<size_t>(k % 256u) * 2u;
                std::memcpy(&l, p, 2u);
                std::memcpy(&r, p + 512u, 2u);
                std::atomic_thread_fence(std::memory_order_acquire);
                if (tags[slot].load(std::memory_order_relaxed) != t)
                {
                    dry.fetch_add(1u, std::memory_order_relaxed);
                    return false;
                }
                return true;
            }
        };

        // the sound card's thread (or the IOP's) reading a movie: shutdown waits for it before freeing one
        std::atomic<int> g_movieReaders5700{0};
        struct MovieReader5700
        {
            MovieReader5700() { g_movieReaders5700.fetch_add(1); }
            ~MovieReader5700() { g_movieReaders5700.fetch_sub(1); }
        };

        struct NativeMovie4825
        {
            std::string name;
            std::vector<uint8_t> file;
            struct Pes
            {
                size_t at = 0, len = 0;
                int64_t pts = -1;
            };
            std::vector<Pes> video;
            std::vector<uint8_t> pcm; // 1024-byte blocks: 256 left samples, then 256 right (as the SPU2's AutoDMA)
            int64_t pts0 = -1;        // the time 0 of the movie (its first sound's or picture's time stamp)
            std::unique_ptr<MpegFfmpegDecoder> dec;
            std::deque<MpegDecodedFrame> frames;
            size_t nextVideo = 0;
            bool flushed = false;
            uint64_t shown = 0, decoded = 0;
            int64_t lastPts = -1;
            std::atomic<uint64_t> audioPos{0}; // stereo samples played (the IOP's thread moves it)
            std::atomic<bool> soundOn{false};
            double t = 0.0; // seconds into the movie
            uint64_t lastAudioPos = 0;
            // port 5706: where the sound card's last call for movie sound started and ended, and when (ns)
            std::atomic<uint64_t> mixFrom5706{0}, mixTo5706{0};
            std::atomic<int64_t> mixAtNs5706{0};
            std::chrono::steady_clock::time_point lastCall{}, lastMove{};
            bool begun = false;
            bool loop = false;
            uint32_t loops = 0;
            // port 5700: streamed from the disc (pcm and file stay empty)
            std::unique_ptr<MovieStream5700> st;
            size_t pcmBytes = 0; // the sound's bytes (whole 1024-byte blocks), either way
            Ps2xMemTracked5900 memAudio{PS2X_MEM_AUDIO}, memDisc{PS2X_MEM_DISC_IOP};
            void count5700()
            {
                memAudio.set(static_cast<int64_t>(pcm.capacity() +
                                                  (st ? kRing5700 * (1024u + sizeof(uint64_t)) + st->pieces.capacity() * sizeof(MovieStream5700::Piece) + st->sound.buf.capacity() : 0u)));
                memDisc.set(static_cast<int64_t>(file.capacity() + video.capacity() * sizeof(Pes) + (st ? st->video.buf.capacity() : 0u)));
            }
        };
        std::deque<std::unique_ptr<NativeMovie4825>> g_nativeKeep4825; // (the SPU2 may still be reading one)
        std::atomic<NativeMovie4825 *> g_nativeMovie4825{nullptr};
        std::atomic<uint64_t> g_nativeSerial4825{0};
        std::atomic<uint64_t> g_nativeSteps4850{0}; // port 4850: StartMovie_182568 calls (the game stepping the movie)
        PS2Runtime::GameFunction g_gameOpen4825 = nullptr, g_gameFrame4825 = nullptr, g_gameShutdown4825 = nullptr;
        bool g_gamePlayer4825 = false; // this movie is the game's own (no librw drawing)

        uint32_t ld32_4825(uint8_t *rdram, uint32_t a)
        {
            uint32_t v = 0;
            if (const uint8_t *p = getConstMemPtr(rdram, a))
                std::memcpy(&v, p, 4);
            return v;
        }
        void st32_4825(uint8_t *rdram, uint32_t a, uint32_t v)
        {
            if (uint8_t *p = getMemPtr(rdram, a))
                std::memcpy(p, &v, 4);
        }
        std::string guestString4825(uint8_t *rdram, uint32_t a)
        {
            std::string s;
            for (uint32_t i = 0; i < 512u; ++i)
            {
                const uint8_t *p = getConstMemPtr(rdram, a + i);
                if (!p || !*p)
                    break;
                s += static_cast<char>(*p);
            }
            return s;
        }
        // "cdrom0:/MOVIES/L/LOGOW.pss" -> "\MOVIES\L\LOGOW.PSS;1" (as OpenStreamFile 0x182BB0 makes it)
        std::string discPath4825(std::string s)
        {
            if (const size_t colon = s.find(':'); colon != std::string::npos)
                s = s.substr(colon + 1u);
            for (char &c : s)
                c = c == '/' ? '\\' : static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            if (s.empty() || s[0] != '\\')
                s = "\\" + s;
            if (s.find(';') == std::string::npos)
                s += ";1";
            return s;
        }

        // the pictures' and the sound's packets of a PSS file (an MPEG program stream)
        bool splitPss4825(NativeMovie4825 &m)
        {
            const std::vector<uint8_t> &f = m.file;
            if (f.size() < 4u || f[0] != 0 || f[1] != 0 || f[2] != 1 || f[3] != 0xBAu)
                return false;
            int64_t audioPts0 = -1, videoPts0 = -1;
            size_t p = 0;
            while (p + 4u <= f.size())
            {
                if (f[p] != 0 || f[p + 1u] != 0 || f[p + 2u] != 1)
                {
                    ++p;
                    continue;
                }
                const uint8_t id = f[p + 3u];
                if (id == 0xB9u)
                    break;
                if (id == 0xBAu)
                {
                    if (p + 14u > f.size())
                        break;
                    p += (f[p + 4u] & 0xC0u) == 0x40u ? 14u + (f[p + 13u] & 7u) : 12u;
                    continue;
                }
                if (p + 6u > f.size())
                    break;
                const size_t len = (static_cast<size_t>(f[p + 4u]) << 8) | f[p + 5u];
                const size_t end = std::min(f.size(), p + 6u + len);
                if (isVideoStreamId(id) || isAudioStreamId(id))
                {
                    const MpegPesHeader pes = parsePesHeader(f.data() + p, end - p);
                    const size_t data = p + pes.payloadOffset;
                    if (isVideoStreamId(id) && data < end)
                    {
                        m.video.push_back({data, end - data, pes.pts90k});
                        if (videoPts0 < 0 && pes.pts90k >= 0)
                            videoPts0 = pes.pts90k;
                    }
                    else if (data + 4u < end) // (sound: the game skips the packet's first word, WriteRingPacket 0x182990)
                    {
                        m.pcm.insert(m.pcm.end(), f.begin() + static_cast<std::ptrdiff_t>(data + 4u), f.begin() + static_cast<std::ptrdiff_t>(end));
                        if (audioPts0 < 0 && pes.pts90k >= 0)
                            audioPts0 = pes.pts90k;
                    }
                }
                p = end > p ? end : p + 4u;
            }
            // the sound's header ("SShd" + its size + the header, then "SSbd" + the size): 4823 found the game's sound
            // starting 40 bytes in, after it
            if (m.pcm.size() >= 16u && std::memcmp(m.pcm.data(), "SShd", 4) == 0)
            {
                uint32_t hd = 0;
                std::memcpy(&hd, m.pcm.data() + 4u, 4);
                size_t skip = 8u + hd;
                if (skip + 8u <= m.pcm.size() && std::memcmp(m.pcm.data() + skip, "SSbd", 4) == 0)
                    skip += 8u;
                m.pcm.erase(m.pcm.begin(), m.pcm.begin() + static_cast<std::ptrdiff_t>(std::min(skip, m.pcm.size())));
            }
            m.pcm.resize(m.pcm.size() / 1024u * 1024u);
            m.pts0 = audioPts0 >= 0 && !m.pcm.empty() ? audioPts0 : videoPts0;
            return !m.video.empty();
        }

        // port 5700: the pictures' and the sound's packets of a PSS file, looked through on the disc (as splitPss4825,
        // without the file in RAM): the pictures' places, the sound's pieces, and where the sound starts
        bool scanPss5700(NativeMovie4825 &m)
        {
            MovieStream5700 &s = *m.st;
            FileWindow5700 w;
            if (!w.open(s.host, s.base, s.size, kScanWindow5700))
                return false;
            const uint64_t n = s.size;
            const uint8_t *q = w.get(0u, 4u);
            if (!q || q[0] != 0 || q[1] != 0 || q[2] != 1 || q[3] != 0xBAu)
                return false;
            int64_t audioPts0 = -1, videoPts0 = -1;
            uint64_t total = 0, p = 0;
            while (p + 4u <= n)
            {
                q = w.get(p, 4u);
                if (!q)
                    return false;
                if (q[0] != 0 || q[1] != 0 || q[2] != 1)
                {
                    ++p;
                    continue;
                }
                const uint8_t id = q[3];
                if (id == 0xB9u)
                    break;
                if (id == 0xBAu)
                {
                    if (p + 14u > n)
                        break;
                    q = w.get(p, 14u);
                    if (!q)
                        return false;
                    p += (q[4] & 0xC0u) == 0x40u ? 14u + (q[13] & 7u) : 12u;
                    continue;
                }
                if (p + 6u > n)
                    break;
                q = w.get(p, 6u);
                if (!q)
                    return false;
                const uint64_t len = (static_cast<uint64_t>(q[4]) << 8) | q[5];
                const uint64_t end = std::min(n, p + 6u + len);
                if (isVideoStreamId(id) || isAudioStreamId(id))
                {
                    q = w.get(p, static_cast<size_t>(end - p));
                    if (!q)
                        return false;
                    const MpegPesHeader pes = parsePesHeader(q, static_cast<size_t>(end - p));
                    const uint64_t data = p + pes.payloadOffset;
                    if (isVideoStreamId(id) && data < end)
                    {
                        m.video.push_back({static_cast<size_t>(data), static_cast<size_t>(end - data), pes.pts90k});
                        if (videoPts0 < 0 && pes.pts90k >= 0)
                            videoPts0 = pes.pts90k;
                    }
                    else if (data + 4u < end) // (sound: the game skips the packet's first word, WriteRingPacket 0x182990)
                    {
                        s.pieces.push_back({data + 4u, static_cast<uint32_t>(end - (data + 4u))});
                        total += end - (data + 4u);
                        if (audioPts0 < 0 && pes.pts90k >= 0)
                            audioPts0 = pes.pts90k;
                    }
                }
                p = end > p ? end : p + 4u;
            }
            m.video.shrink_to_fit();
            s.pieces.shrink_to_fit();
            // the sound's header ("SShd" + its size + the header, then "SSbd" + the size), skipped as splitPss4825 does
            auto peek = [&](uint64_t o, uint8_t *dst, size_t k) {
                std::memset(dst, 0, k);
                uint64_t pos = 0;
                for (const MovieStream5700::Piece &pc : s.pieces)
                {
                    if (!k)
                        break;
                    if (o < pos + pc.len)
                    {
                        const size_t take = static_cast<size_t>(std::min<uint64_t>(k, pos + pc.len - o));
                        if (const uint8_t *src = w.get(pc.at + (o - pos), take))
                            std::memcpy(dst, src, take);
                        dst += take;
                        k -= take;
                        o += take;
                    }
                    pos += pc.len;
                }
            };
            uint64_t skip = 0;
            if (total >= 16u)
            {
                uint8_t h[8];
                peek(0u, h, 8u);
                if (std::memcmp(h, "SShd", 4) == 0)
                {
                    uint32_t hd = 0;
                    std::memcpy(&hd, h + 4u, 4);
                    skip = 8u + hd;
                    if (skip + 8u <= total)
                    {
                        uint8_t b[4];
                        peek(skip, b, 4u);
                        if (std::memcmp(b, "SSbd", 4) == 0)
                            skip += 8u;
                    }
                    skip = std::min(skip, total);
                }
            }
            s.pcmStart = skip;
            s.blocks = (total - skip) / 1024u;
            m.pcmBytes = static_cast<size_t>(s.blocks * 1024u);
            m.pts0 = audioPts0 >= 0 && m.pcmBytes ? audioPts0 : videoPts0;
            return !m.video.empty();
        }

        // port 5700: the movie's file found and looked through, its sound ring ready and its feeder started
        bool openStream5700(NativeMovie4825 &m)
        {
            auto s = std::make_unique<MovieStream5700>();
            if (!ps2xDiscFileHost5700(m.name, s->host, s->base, s->size) || s->size < 4u)
                return false;
            m.st = std::move(s);
            if (!scanPss5700(m) || !m.st->video.open(m.st->host, m.st->base, m.st->size, kReadWindow5700) ||
                !m.st->sound.open(m.st->host, m.st->base, m.st->size, kReadWindow5700))
            {
                m.st.reset();
                m.video.clear();
                return false;
            }
            MovieStream5700 &st = *m.st;
            st.ring = std::make_unique<uint8_t[]>(kRing5700 * 1024u);
            st.tags = std::make_unique<std::atomic<uint64_t>[]>(kRing5700);
            for (uint64_t i = 0; i < kRing5700; ++i)
                st.tags[i].store(0u);
            st.audioPos = &m.audioPos;
            return true;
        }

        // the sound's stereo sample k, either way
        bool movieSampleAt5700(NativeMovie4825 &m, uint64_t k, int16_t &l, int16_t &r)
        {
            if (m.st)
                return m.st->sample(k, l, r);
            const size_t at = static_cast<size_t>(k / 256u) * 1024u + static_cast<size_t>(k % 256u) * 2u;
            if (at + 512u + 2u > m.pcm.size())
                return false;
            std::memcpy(&l, &m.pcm[at], 2u);
            std::memcpy(&r, &m.pcm[at + 512u], 2u);
            return true;
        }

        // port 5706: SMOOTH MOVIE PICTURES. 12-02 4:28 PM CT: the menu movie "felt laggy" though it ran at its
        // full 29.97 pictures a second. The movie's clock was the sound played so far, which moves only when the sound
        // card asks for more: in jumps of 1024 samples (21.3 ms). Pictures (33.4 ms apart) were picked on game frames
        // (16.7 ms apart) against that stepping clock, so some stayed up for one game frame and others for three: an
        // uneven beat that reads as lag. Now the clock runs on between the sound card's calls: from where its last call
        // started, plus the time since that call, never past what it was handed. Each picture now stays up for two game
        // frames. The sound is untouched; the pictures follow it as before (on average ~10 ms later, which is closer to
        // what is heard). PS2X_5706_OFF=1: the stepping clock as before.
        bool smooth5706On()
        {
            static const bool on = [] { const char *e = std::getenv("PS2X_5706_OFF"); return !(e && *e == '1'); }();
            return on;
        }
        // the movie's sound position (stereo samples) now: a = what has been handed to the sound card
        double smoothClock5706(NativeMovie4825 &m, uint64_t a)
        {
            const int64_t at = m.mixAtNs5706.load(std::memory_order_acquire);
            const uint64_t from = m.mixFrom5706.load(std::memory_order_relaxed), to = m.mixTo5706.load(std::memory_order_relaxed);
            if (!smooth5706On() || at == 0 || a < from || a > to)
                return static_cast<double>(a); // (none yet, the SPU2's path, or a restart since)
            const double ran = static_cast<double>(ps2xNowNs4801() - at) * 48000.0 / 1e9;
            return std::clamp(static_cast<double>(from) + std::max(0.0, ran), static_cast<double>(from), static_cast<double>(to));
        }

        void restart4825(NativeMovie4825 &m)
        {
            m.soundOn.store(false);
            m.dec = std::make_unique<MpegFfmpegDecoder>();
            m.frames.clear();
            m.nextVideo = 0;
            m.flushed = false;
            m.lastPts = -1;
            m.audioPos.store(0);
            m.lastAudioPos = 0;
            m.t = 0.0;
            m.begun = false;
            if (m.st) // port 5700: the ring from the sound's start again (the first 1.3 s read now, the rest by the feeder)
            {
                MovieStream5700 &s = *m.st;
                s.gen.fetch_add(1u, std::memory_order_acq_rel);
                {
                    std::lock_guard<std::mutex> l(s.fill);
                    s.fillTo(256u);
                }
                if (!s.feeder.joinable())
                    s.feeder = std::thread([&s] { s.feederLoop(); });
            }
        }

        // decodes until a picture after time t is waiting (or there are no more)
        void decodeAhead4825(NativeMovie4825 &m, int64_t until)
        {
            int guard = 0;
            // port 5919: pictures without a time of their own (pts -1: most of them, only some packets carry one) made
            // this decode up to 64 packets ahead at once: about 55 pictures, 61 MB, held in the queue (laptop C3).
            // Those are shown one per call, front first, so 8 queued is plenty: the same pictures show in the same
            // order (only the front two are ever looked at), and the decoding is spread over the calls instead of
            // bunched. PS2X_5919_OFF=1: as before
            static const bool s_off5919 = [] { const char *e = std::getenv("PS2X_5919_OFF"); return e && *e == '1'; }();
            while (guard++ < 64 && (m.frames.empty() || m.frames.back().pts90k < 0 || m.frames.back().pts90k <= until))
            {
                if (!s_off5919 && m.frames.size() >= 8u && m.frames.back().pts90k < 0)
                    break;
                if (m.nextVideo < m.video.size())
                {
                    const NativeMovie4825::Pes &v = m.video[m.nextVideo++];
                    const uint8_t *bytes = m.st ? m.st->video.get(v.at, v.len) : m.file.data() + v.at; // port 5700
                    if (bytes)
                        m.dec->feed(bytes, v.len, m.frames, v.pts, -1);
                }
                else if (!m.flushed)
                {
                    m.flushed = true;
                    m.dec->flush(m.frames);
                }
                else
                    break;
            }
        }

        void returnTo4825(R5900Context *ctx, uint32_t v0)
        {
            setReturnU32(ctx, v0);
            ctx->pc = getRegU32(ctx, 31);
        }

        void nativeShutdown4825(const char *why)
        {
            NativeMovie4825 *m = g_nativeMovie4825.exchange(nullptr);
            if (!m)
                return;
            m->soundOn.store(false);
            std::fprintf(stderr, "[movie] port 4825: %s %s: %llu pictures shown of %zu packets, %.1f s, sound %.1f of %.1f s%s\n",
                         why, m->name.c_str(), static_cast<unsigned long long>(m->shown), m->video.size(), m->t,
                         static_cast<double>(m->audioPos.load()) / 48000.0, static_cast<double>(m->pcmBytes) / (48000.0 * 4.0),
                         m->loops ? (", looped " + std::to_string(m->loops) + " times").c_str() : "");
            if (m->st && m->st->dry.load())
                std::fprintf(stderr, "[movie] port 5700: the sound ring ran dry for %llu samples (the disc read fell behind)\n",
                             static_cast<unsigned long long>(m->st->dry.load()));
            m->file.clear();
            m->file.shrink_to_fit();
            m->frames.clear();
            m->dec.reset();
            if (movieStream5700On()) // port 5700: freed now, once the sound card's thread (or the IOP's) has let go of it
            {
                for (int i = 0; i < 2000 && g_movieReaders5700.load() != 0; ++i)
                    std::this_thread::yield();
                if (g_movieReaders5700.load() == 0)
                {
                    for (auto it = g_nativeKeep4825.begin(); it != g_nativeKeep4825.end(); ++it)
                        if (it->get() == m)
                        {
                            g_nativeKeep4825.erase(it); // (stops its feeder; counts go back down)
                            break;
                        }
                    return;
                }
            }
            m->count5700();
        }

        // StartMovie_1821A0(name, mode)
        void nativeOpen4825(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            static const bool off = [] { const char *e = std::getenv("PS2X_4825_OFF"); return e && *e == '1'; }();
            g_gamePlayer4825 = off || !ps2xUi2DRecording();
            if (g_gamePlayer4825)
                return g_gameOpen4825(rdram, ctx, runtime);
            nativeShutdown4825("cut off by the next movie,");
            const std::string asked = guestString4825(rdram, getRegU32(ctx, 4));
            const uint32_t mode = getRegU32(ctx, 5);
            auto m = std::make_unique<NativeMovie4825>();
            m->name = discPath4825(asked);
            const auto t0 = std::chrono::steady_clock::now();
            const bool streamed = movieStream5700On() && openStream5700(*m); // port 5700
            if (!streamed && movieStream5700On())
                std::fprintf(stderr, "[movie] port 5700: %s couldn't be streamed: read whole\n", m->name.c_str());
            if (!streamed && (!ps2xReadDiscFile4825(m->name, m->file) || !splitPss4825(*m)))
            {
                std::fprintf(stderr, "[movie] port 4825: %s (%s) not read as a movie: the game's own player plays it\n", m->name.c_str(), asked.c_str());
                g_gamePlayer4825 = true;
                return g_gameOpen4825(rdram, ctx, runtime);
            }
            m->loop = (mode & 1u) != 0u;
            if (!streamed)
                m->pcmBytes = m->pcm.size(); // port 5700
            restart4825(*m);
            m->count5700();
            if (m->st)
                std::fprintf(stderr, "[movie] port 5700: %s streamed: %zu picture and %zu sound packets listed, %llu KB in RAM (read whole: %llu KB)\n",
                             m->name.c_str(), m->video.size(), m->st->pieces.size(),
                             static_cast<unsigned long long>((m->memAudio.counted + m->memDisc.counted) / 1024),
                             static_cast<unsigned long long>((m->st->size + m->pcmBytes) / 1024u));
            std::fprintf(stderr, "[movie] port 4825: the PC plays %s: %zu KB, %zu picture packets, %.1f s of sound, read in %.0f ms%s\n",
                         m->name.c_str(), static_cast<size_t>(m->st ? m->st->size : m->file.size()) / 1024u, m->video.size(), static_cast<double>(m->pcmBytes) / (48000.0 * 4.0),
                         std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(), m->loop ? ", looping" : "");
            st32_4825(rdram, 0x338A04u, mode); // (as the game's: its frame step picks looping by bit 0)
            st32_4825(rdram, 0x6C3B84u, 0u);   // (the game's player state)
            g_ps2xMenuMovie7302.store(m->name.find("\\M\\MENU") != std::string::npos ||
                                      m->name.find("/M/MENU") != std::string::npos); // port 7302
            g_nativeMovie4825.store(m.get());
            g_nativeKeep4825.push_back(std::move(m));
            while (g_nativeKeep4825.size() > 3u)
                g_nativeKeep4825.pop_front(); // (port 5700 on: ended movies are already gone)
            returnTo4825(ctx, 1u); // (opened: OpenMovie keeps it in the movie object's +8)
        }

        // StartMovie_182568(quick): once a frame; 0 while it plays, non-zero when it is over
        void nativeFrame4825(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            if (g_gamePlayer4825)
                return g_gameFrame4825(rdram, ctx, runtime);
            NativeMovie4825 *m = g_nativeMovie4825.load();
            if (!m)
                return returnTo4825(ctx, 1u);
            g_nativeSteps4850.fetch_add(1u); // port 4850
            const auto now = std::chrono::steady_clock::now();
            const bool paused = ld32_4825(rdram, 0x338A10u) != 0u;
            if (!m->begun)
            {
                m->begun = true;
                m->lastCall = m->lastMove = now;
            }
            // the clock: the sound played so far; the PC's own clock while no sound moves (none, or it's over)
            const uint64_t a = m->audioPos.load();
            if (a != m->lastAudioPos)
            {
                m->lastAudioPos = a;
                m->lastMove = now;
                m->t = std::max(m->t, smoothClock5706(*m, a) / 48000.0);
            }
            else if (!paused && smooth5706On() && now - m->lastMove <= std::chrono::milliseconds(100))
                m->t = std::max(m->t, smoothClock5706(*m, a) / 48000.0); // port 5706: between the sound card's calls
            else if (!paused && (m->pcmBytes == 0u || now - m->lastMove > std::chrono::milliseconds(250)))
                m->t += std::min(0.1, std::chrono::duration<double>(now - m->lastCall).count());
            m->lastCall = now;
            m->soundOn.store(!paused);
            const int64_t at = m->pts0 + static_cast<int64_t>(m->t * 90000.0);
            decodeAhead4825(*m, at);
            // the newest picture whose time has come
            bool fresh = false;
            while (!m->frames.empty() && (m->frames.front().pts90k < 0 || m->frames.front().pts90k <= at || m->shown == 0u))
            {
                MpegDecodedFrame &fr = m->frames.front();
                if (m->frames.size() >= 2u && m->frames[1].pts90k >= 0 && m->frames[1].pts90k <= at)
                {
                    m->frames.pop_front(); // (late: the next one is due too)
                    continue;
                }
                keepMovieFrame4801(fr.rgba, fr.width, fr.height);
                st32_4825(rdram, 0x6BFAA8u, static_cast<uint32_t>(fr.width)); // (the decoder's size, where the game keeps it)
                st32_4825(rdram, 0x6BFAACu, static_cast<uint32_t>(fr.height));
                m->lastPts = fr.pts90k;
                ++m->shown;
                fresh = true;
                m->frames.pop_front();
                break;
            }
            if (fresh)
                g_nativeSerial4825.fetch_add(1u);
            ::g_ps2xLastMovieNs.store(ps2xNowNs4801(), std::memory_order_relaxed); // (a movie shows: librw, 16:9)
            // port 12607 (12-25: test runs "straight up go to them", keeping only the shader building): in an
            // automatic test run (autotest.bat / .sh set PS2X_12607_FAST=1) a movie that doesn't loop (the Konami logos
            // LOGOW.PSS before the main menu, the story movies such as the 162 s opening SCN01W.PSS) ends after 2 s on
            // its clock, the same way as when it runs out. The 2 s are kept because the game does work while a movie
            // runs (sho patch 0045: the memory card check during the logos). Looping movies (the loading screen, the
            // menu's background) are left alone. PS2X_12607_OFF=1: movies play out in test runs too
            static const bool s_fast12607 = [] {
                const char *on = std::getenv("PS2X_12607_FAST"), *off = std::getenv("PS2X_12607_OFF");
                return on && *on == '1' && !(off && *off == '1');
            }();
            if (s_fast12607 && !m->loop && m->t >= 2.0 && !paused)
            {
                st32_4825(rdram, 0x6C3B84u, 1u);
                nativeShutdown4825("cut short (test run, port 12607)");
                return returnTo4825(ctx, 1u);
            }
            const bool picturesOver = m->flushed && m->frames.empty() && m->nextVideo >= m->video.size();
            const bool soundOver = m->pcmBytes == 0u || m->audioPos.load() * 4u >= m->pcmBytes || now - m->lastMove > std::chrono::seconds(2);
            if (picturesOver && soundOver && !paused)
            {
                if (m->loop)
                {
                    ++m->loops;
                    restart4825(*m);
                    return returnTo4825(ctx, 0u);
                }
                st32_4825(rdram, 0x6C3B84u, 1u);
                nativeShutdown4825("played");
                return returnTo4825(ctx, 1u);
            }
            returnTo4825(ctx, 0u);
        }

        // Shutdown_182468(): the movie stopped (its end, or skipped)
        void nativeShutdown4825Fn(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            if (g_gamePlayer4825)
                return g_gameShutdown4825(rdram, ctx, runtime);
            nativeShutdown4825("stopped");
            returnTo4825(ctx, 0u);
        }
    }

    // the sound of the movie the PC plays: one stereo sample (the IOP's thread, from the SPU2)
    // port 4828: 11-26 11:28 PM CT, the Konami logo "random skipping at only one later instance". The log of
    // that run: one 5 s stretch at 96% speed (58 vsyncs/s), sound "played slower (the game behind) by 28 ms". The
    // movie's sound went into the SPU2's output (4825), which the SPU2 makes in game time, so when the game slowed
    // for a moment the sound card ran short and the whole mix was stretched (0092): the movie's sound wobbled with it.
    // Now the movie's sound is added where the PC's sound card asks for samples (ps2_runtime.cpp's audio callback),
    // at the card's own rate: a slow game frame can't touch it, and the pictures follow it as before (audioPos).
    // PS2X_4828_OFF=1: through the SPU2 as 4825 did.
    bool movieMix4828On()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_4828_OFF"); return !(e && *e == '1'); }();
        return v;
    }
    bool ps2xNativeMovieSample4825(int16_t &l, int16_t &r)
    {
        if (movieMix4828On()) // port 4828: added at the sound card instead
            return false;
        const MovieReader5700 reading; // port 5700
        NativeMovie4825 *m = g_nativeMovie4825.load();
        if (!m || !m->soundOn.load(std::memory_order_relaxed))
            return false;
        const uint64_t k = m->audioPos.load(std::memory_order_relaxed);
        if (!movieSampleAt5700(*m, k, l, r)) // port 5700 (the ring, or the whole sound as before)
            return false;
        m->audioPos.store(k + 1u, std::memory_order_relaxed);
        return true;
    }
}

// port 4828: the movie's sound added to what the sound card is given (stereo 16-bit, frames samples), at the level
// 4825 gave it in the SPU2's output (x 0x3FFF / 0x8000); returns the samples added (0: no movie sound now)
size_t ps2xNativeMovieMix4828(int16_t *out, size_t frames)
{
    using namespace ps2_stubs;
    if (!out || !movieMix4828On())
        return 0u;
    const MovieReader5700 reading; // port 5700: the movie isn't freed while this reads it
    NativeMovie4825 *m = g_nativeMovie4825.load();
    if (!m || !m->soundOn.load(std::memory_order_relaxed))
        return 0u;
    uint64_t k = m->audioPos.load(std::memory_order_relaxed);
    const uint64_t from5706 = k; // port 5706
    size_t n = 0;
    for (; n < frames; ++n, ++k)
    {
        int16_t l = 0, r = 0;
        if (!movieSampleAt5700(*m, k, l, r)) // port 5700 (the ring, or the whole sound as before)
            break;
        const int32_t L = out[2 * n] + ((static_cast<int32_t>(l) * 0x3FFF) >> 15);
        const int32_t R = out[2 * n + 1] + ((static_cast<int32_t>(r) * 0x3FFF) >> 15);
        out[2 * n] = static_cast<int16_t>(std::clamp(L, -32768, 32767));
        out[2 * n + 1] = static_cast<int16_t>(std::clamp(R, -32768, 32767));
    }
    if (n) // port 5706: when and from where the movie's clock runs on (set before audioPos moves)
    {
        m->mixFrom5706.store(from5706, std::memory_order_relaxed);
        m->mixTo5706.store(k, std::memory_order_relaxed);
        m->mixAtNs5706.store(ps2xNowNs4801(), std::memory_order_release);
    }
    m->audioPos.store(k, std::memory_order_release);
    return n;
}

// the picture of the movie the PC plays, for librw (ps2x_ui2d.cpp): false when none plays; serial: + 1 per new picture
bool ps2xNativeMovieShowing4825(uint64_t &serial)
{
    if (!ps2_stubs::g_nativeMovie4825.load())
        return false;
    serial = ps2_stubs::g_nativeSerial4825.load();
    return true;
}
// port 4850: how many times the game has stepped the movie the PC plays (its frame function), for ps2x_ui2d.cpp
uint64_t ps2xNativeMovieSteps4850() { return ps2_stubs::g_nativeSteps4850.load(); }

void ps2xNativeMovieInstall4825(PS2Runtime &runtime)
{
    using namespace ps2_stubs;
    g_gameOpen4825 = runtime.lookupFunction(0x1821A0u);
    g_gameFrame4825 = runtime.lookupFunction(0x182568u);
    g_gameShutdown4825 = runtime.lookupFunction(0x182468u);
    const bool ok = g_gameOpen4825 && g_gameFrame4825 && g_gameShutdown4825 &&
                    runtime.replaceFunction(0x1821A0u, &nativeOpen4825) && runtime.replaceFunction(0x182568u, &nativeFrame4825) &&
                    runtime.replaceFunction(0x182468u, &nativeShutdown4825Fn);
    std::fprintf(stderr, ok ? "[movie] port 4825: movies are played by the PC (PS2X_4825_OFF=1: by the game's own player)\n"
                            : "[movie] port 4825: could not put in the PC's movie player\n");
}
