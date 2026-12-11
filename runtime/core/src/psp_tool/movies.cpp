// movie_port.py, line for line, with FFmpeg's libraries in place of the ffmpeg command (see movies.h).
#include "movies.h"

#include <cmath>

#if defined(PT_FFMPEG)
extern "C"
{
#include <libavcodec/avcodec.h>
#include <libavfilter/buffersink.h>
#include <libavfilter/buffersrc.h>
#include <libavformat/avformat.h>
#include <libavutil/opt.h>
#include <libavutil/rational.h>
}
#endif

namespace pt
{
namespace
{
struct Clip
{
    const char *psp, *ps2;
};
const Clip CLIPS[] = {{"SHO_GD", "STATG"}, {"SHO_BAD", "STATB"}, {"SHO_UFO", "STATU"}};

const int PS2_W = 512, PS2_H = 448, PS2_PIC_H = 380, PS2_PIC_Y = 34;
const int PSP_PIC_W = 480, PSP_PIC_H = 232, PSP_PIC_Y = 20;
const int64_t PACK = 16384, PES_MAX = 4096, PES_HDR = 19, MUX_RATE = 7500, FRAME = 3003, PTS_BASE = 11700;

struct Pic
{
    int64_t off, pts, dts;
};

std::vector<Pic> pictures(const Bytes &es)
{
    std::vector<Pic> out;
    int64_t gop_base = 0, gop_count = 0, k = 0;
    const Bytes sc("\0\0\1", 3);
    size_t i = es.find(sc);
    auto at = [&](size_t j) { return (int64_t)(uint8_t)es[j]; };
    while (i != Bytes::npos && i + 6 <= es.size())
    {
        int64_t code = at(i + 3);
        if (code == 0xB8)
        {
            gop_base += gop_count;
            gop_count = 0;
        }
        else if (code == 0x00)
        {
            int64_t tr = (at(i + 4) << 2) | (at(i + 5) >> 6);
            int64_t ptype = (at(i + 5) >> 3) & 7;
            int64_t disp = gop_base + tr;
            gop_count++;
            int64_t pts = PTS_BASE + (disp + 1) * FRAME, dts = PTS_BASE + k * FRAME;
            out.push_back({(int64_t)i, pts, ptype != 3 ? dts : pts});
            k++;
        }
        i = es.find(sc, i + 3);
    }
    return out;
}

Bytes ts_bytes(int prefix, int64_t t)
{
    Bytes b;
    b += (char)((prefix << 4) | (((t >> 30) & 7) << 1) | 1);
    b += (char)((t >> 22) & 0xFF);
    b += (char)((((t >> 15) & 0x7F) << 1) | 1);
    b += (char)((t >> 7) & 0xFF);
    b += (char)(((t & 0x7F) << 1) | 1);
    return b;
}

Bytes pack_header(int64_t scr)
{
    int64_t base = scr, ext = 0;
    Bytes b("\0\0\1\xBA", 4);
    b += (char)(0x44 | (((base >> 30) & 7) << 3) | ((base >> 28) & 3));
    b += (char)((base >> 20) & 0xFF);
    b += (char)((((base >> 15) & 0x1F) << 3) | 0x04 | ((base >> 13) & 3));
    b += (char)((base >> 5) & 0xFF);
    b += (char)(((base & 0x1F) << 3) | 0x04 | ((ext >> 7) & 3));
    b += (char)(((ext & 0x7F) << 1) | 1);
    int64_t m = MUX_RATE << 2 | 3;
    b += (char)((m >> 16) & 0xFF);
    b += (char)((m >> 8) & 0xFF);
    b += (char)(m & 0xFF);
    b += (char)0xF8;
    return b;
}

void be16(Bytes &b, int64_t v)
{
    b += (char)((v >> 8) & 0xFF);
    b += (char)(v & 0xFF);
}
} // namespace

const std::vector<std::string> &movie_names()
{
    static const std::vector<std::string> n = {"STATGN.PSS", "STATGW.PSS", "STATBN.PSS", "STATBW.PSS", "STATUN.PSS", "STATUW.PSS"};
    return n;
}

size_t es_pictures(const Bytes &es) { return pictures(es).size(); }

Bytes mux_pss(const Bytes &es)
{
    static const Bytes SYSTEM_HEADER = unhex("000001bb0009803a9900217fe0e706");
    auto pics = pictures(es);
    size_t pi = 0;
    Bytes out;
    int64_t pos = 0, npack = 0, n = (int64_t)es.size();
    while (pos < n)
    {
        Bytes pack = pack_header(npack * PACK * 90000 / (MUX_RATE * 50));
        if (npack == 0)
            pack += SYSTEM_HEADER;
        while ((int64_t)pack.size() < PACK && pos < n)
        {
            int64_t room = PACK - (int64_t)pack.size();
            int64_t size = std::min(PES_MAX, room);
            if (room - size && room - size < 6)
                size = room - 6;
            if (size <= PES_HDR)
                break;
            int64_t payload = std::min(size - PES_HDR, n - pos);
            int64_t left = room - PES_HDR - payload;
            if (0 < left && left < 6)
                payload -= 6;
            while (pi < pics.size() && pics[pi].off < pos)
                pi++;
            Bytes hdr;
            if (pi < pics.size() && pics[pi].off < pos + payload)
            {
                int64_t pts = pics[pi].pts, dts = pics[pi].dts;
                if (pts != dts)
                    hdr += Bytes("\x83\xC0\x0A", 3) + ts_bytes(3, pts) + ts_bytes(1, dts);
                else
                    hdr += Bytes("\x83\x80\x0A", 3) + ts_bytes(2, pts) + Bytes(5, '\xFF');
            }
            else
                hdr += Bytes("\x83\x00\x0A", 3) + Bytes(10, '\xFF');
            pack += Bytes("\0\0\1\xE0", 4);
            be16(pack, (int64_t)hdr.size() + payload);
            pack += hdr;
            pack += es.substr((size_t)pos, (size_t)payload);
            pos += payload;
        }
        if ((int64_t)pack.size() < PACK)
        {
            int64_t k = PACK - (int64_t)pack.size();
            pack += Bytes("\0\0\1\xBE", 4);
            be16(pack, k - 6);
            pack += Bytes((size_t)(k - 6), '\xFF');
        }
        if ((int64_t)pack.size() != PACK)
            raise(Exc::Assertion, "a .PSS pack isn't 16 KB");
        out += pack;
        npack++;
    }
    return out + Bytes("\0\0\1\xB9", 4);
}

Bytes psp_clip(const std::string &psp, const std::string &name)
{
    std::string rel = "PSP_GAME/USRDIR/MOVIES/" + name + ".PMF";
    Bytes data;
    if (is_dir(psp))
    {
        fs::path p = P(psp) / "PSP_GAME" / "USRDIR" / "MOVIES" / (name + ".PMF");
        std::error_code ec;
        if (!fs::is_regular_file(p, ec)) // case
            for (auto it = fs::recursive_directory_iterator(P(psp), ec); !ec && it != fs::recursive_directory_iterator(); it.increment(ec))
                if (upper(S(it->path().filename())) == name + ".PMF")
                    p = it->path();
        data = read_file(S(p));
    }
    else
    {
        Iso iso(psp);
        data = iso.read(rel);
    }
    if (data.substr(0, 4) != "PSMF")
        raise(Exc::Value, name + " is not a PSMF movie");
    need(data, 8, 4);
    uint32_t off = (uint32_t)(uint8_t)data[8] << 24 | (uint32_t)(uint8_t)data[9] << 16 | (uint32_t)(uint8_t)data[10] << 8 | (uint8_t)data[11];
    return sl_from(data, off ? off : 2048);
}

#if defined(PT_FFMPEG)
bool movies_available() { return true; }

namespace
{
struct MemIn
{
    const Bytes *b;
    int64_t pos = 0;
};
int mem_read(void *op, uint8_t *buf, int n)
{
    auto *m = (MemIn *)op;
    int64_t left = (int64_t)m->b->size() - m->pos;
    if (left <= 0)
        return AVERROR_EOF;
    int k = (int)std::min<int64_t>(n, left);
    memcpy(buf, m->b->data() + m->pos, (size_t)k);
    m->pos += k;
    return k;
}
int64_t mem_seek(void *op, int64_t off, int whence)
{
    auto *m = (MemIn *)op;
    if (whence == AVSEEK_SIZE)
        return (int64_t)m->b->size();
    whence &= ~AVSEEK_FORCE;
    int64_t p = whence == SEEK_SET ? off : whence == SEEK_CUR ? m->pos + off : (int64_t)m->b->size() + off;
    if (p < 0)
        return -1;
    m->pos = p;
    return p;
}
std::string averr(int e)
{
    char b[AV_ERROR_MAX_STRING_SIZE] = {0};
    av_strerror(e, b, sizeof b);
    return b;
}
void chk(int r, const char *what)
{
    if (r < 0)
        raise(Exc::Runtime, std::string("ffmpeg failed: ") + what + ": " + averr(r));
}
} // namespace

// movie_port.encode_es: ffmpeg -f mpeg -i src -map 0:v:0 -an -vf <crop,scale,format,pad,setsar> -r 30000/1001
//   -c:v mpeg2video -profile:v 4 -level:v 8 -b:v 2600k -maxrate 3000k -minrate 0 -bufsize 1835008 -g 15 -bf 2
//   -flags +cgop -sc_threshold 1000000000 -aspect 16:9|4:3 -qmin 1 -f mpeg2video out
Bytes encode_es(const Bytes &ps, bool wide)
{
    av_log_set_level(AV_LOG_ERROR);
    std::string crop;
    if (wide)
        crop = fmt("crop=%d:%d:0:%d", PSP_PIC_W, PSP_PIC_H, PSP_PIC_Y);
    else
    {
        int w = PSP_PIC_W * 3 / 4;
        crop = fmt("crop=%d:%d:%d:%d", w, PSP_PIC_H, (PSP_PIC_W - w) / 2, PSP_PIC_Y);
    }
    std::string vf = fmt("%s,scale=%d:%d:flags=lanczos:in_range=pc:out_range=tv,format=yuv420p,pad=%d:%d:0:%d:black,setsar=1",
                         crop.c_str(), PS2_W, PS2_PIC_H, PS2_W, PS2_H, PS2_PIC_Y);

    // demux
    MemIn mi{&ps};
    const int iosz = 32768;
    uint8_t *iobuf = (uint8_t *)av_malloc(iosz);
    AVIOContext *io = avio_alloc_context(iobuf, iosz, 0, &mi, mem_read, nullptr, mem_seek);
    AVFormatContext *fc = avformat_alloc_context();
    fc->pb = io;
    const AVInputFormat *ifmt = av_find_input_format("mpeg");
    AVCodecContext *dc = nullptr, *ec = nullptr;
    AVFilterGraph *g = nullptr;
    AVPacket *pkt = av_packet_alloc(), *opkt = av_packet_alloc();
    AVFrame *fr = av_frame_alloc(), *ff = av_frame_alloc();
    Bytes out;
    std::string err;
    try
    {
        chk(avformat_open_input(&fc, nullptr, ifmt, nullptr), "open");
        chk(avformat_find_stream_info(fc, nullptr), "stream info");
        int vs = -1;
        for (unsigned i = 0; i < fc->nb_streams; i++)
            if (fc->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO)
            {
                vs = (int)i;
                break;
            }
        if (vs < 0)
            raise(Exc::Runtime, "ffmpeg failed: no video in the PSP clip");
        AVStream *st = fc->streams[vs];
        const AVCodec *dec = avcodec_find_decoder(st->codecpar->codec_id);
        if (!dec)
            raise(Exc::Runtime, "ffmpeg failed: no decoder for the PSP clip");
        dc = avcodec_alloc_context3(dec);
        chk(avcodec_parameters_to_context(dc, st->codecpar), "decoder parameters");
        dc->pkt_timebase = st->time_base;
        chk(avcodec_open2(dc, dec, nullptr), "decoder");

        AVRational otb = {1001, 30000}; // -r 30000/1001
        const AVCodec *enc = avcodec_find_encoder_by_name("mpeg2video");
        if (!enc)
            raise(Exc::Runtime, "ffmpeg failed: no MPEG-2 encoder");
        int64_t next_pts = AV_NOPTS_VALUE; // the CFR frame counter (fftools' video_sync_process)
        bool enc_open = false;
        auto drain = [&](bool flush) {
            if (flush)
                avcodec_send_frame(ec, nullptr);
            for (;;)
            {
                int r = avcodec_receive_packet(ec, opkt);
                if (r == AVERROR(EAGAIN) || r == AVERROR_EOF)
                    break;
                chk(r, "encode");
                out.append((const char *)opkt->data, (size_t)opkt->size);
                av_packet_unref(opkt);
            }
        };
        auto encode = [&](AVFrame *f) {
            if (!enc_open)
            {
                ec = avcodec_alloc_context3(enc);
                ec->width = f->width;
                ec->height = f->height;
                ec->pix_fmt = (AVPixelFormat)f->format;
                ec->time_base = otb;
                ec->framerate = {30000, 1001};
                AVRational dar = wide ? AVRational{16, 9} : AVRational{4, 3};
                ec->sample_aspect_ratio = av_mul_q(dar, AVRational{ec->height, ec->width});
                av_reduce(&ec->sample_aspect_ratio.num, &ec->sample_aspect_ratio.den, ec->sample_aspect_ratio.num,
                          ec->sample_aspect_ratio.den, 255);
                ec->color_range = f->color_range;
                ec->color_primaries = f->color_primaries;
                ec->color_trc = f->color_trc;
                ec->colorspace = f->colorspace;
                ec->chroma_sample_location = f->chroma_location;
                ec->profile = 4;
                ec->level = 8;
                ec->bit_rate = 2600000;
                ec->rc_max_rate = 3000000;
                ec->rc_min_rate = 0;
                ec->rc_buffer_size = 1835008;
                ec->gop_size = 15;
                ec->max_b_frames = 2;
                ec->flags |= AV_CODEC_FLAG_CLOSED_GOP;
                ec->qmin = 1;
                ec->thread_count = 1; // the same bytes on every PC
                AVDictionary *o = nullptr;
                av_dict_set(&o, "sc_threshold", "1000000000", 0);
                chk(avcodec_open2(ec, enc, &o), "encoder");
                av_dict_free(&o);
                enc_open = true;
            }
            chk(avcodec_send_frame(ec, f), "encode");
            drain(false);
        };
        // the filters, made when the first picture is decoded (as the ffmpeg command does)
        AVFilterContext *src = nullptr, *sink = nullptr;
        auto make_graph = [&](AVFrame *f) {
            g = avfilter_graph_alloc();
            g->nb_threads = 1;
            std::string args = fmt("video_size=%dx%d:pix_fmt=%d:time_base=%d/%d:pixel_aspect=%d/%d", f->width, f->height, f->format,
                                   st->time_base.num, st->time_base.den, f->sample_aspect_ratio.num,
                                   f->sample_aspect_ratio.den ? f->sample_aspect_ratio.den : 1);
            chk(avfilter_graph_create_filter(&src, avfilter_get_by_name("buffer"), "in", args.c_str(), nullptr, g), "buffer");
            AVBufferSrcParameters *bp = av_buffersrc_parameters_alloc();
            bp->color_range = f->color_range;
            bp->color_space = f->colorspace;
            bp->frame_rate = av_guess_frame_rate(fc, st, nullptr);
            chk(av_buffersrc_parameters_set(src, bp), "buffer parameters");
            av_free(bp);
            chk(avfilter_graph_create_filter(&sink, avfilter_get_by_name("buffersink"), "out", nullptr, nullptr, g), "buffersink");
            AVFilterInOut *outs = avfilter_inout_alloc(), *ins = avfilter_inout_alloc();
            outs->name = av_strdup("in");
            outs->filter_ctx = src;
            outs->pad_idx = 0;
            outs->next = nullptr;
            ins->name = av_strdup("out");
            ins->filter_ctx = sink;
            ins->pad_idx = 0;
            ins->next = nullptr;
            int r = avfilter_graph_parse_ptr(g, vf.c_str(), &ins, &outs, nullptr);
            avfilter_inout_free(&ins);
            avfilter_inout_free(&outs);
            chk(r, "filters");
            chk(avfilter_graph_config(g, nullptr), "filters");
        };
        auto pull = [&] {
            for (;;)
            {
                int r = av_buffersink_get_frame(sink, ff);
                if (r == AVERROR(EAGAIN) || r == AVERROR_EOF)
                    break;
                chk(r, "filters");
                // -r 30000/1001, constant frame rate: a picture kept, dropped or repeated by its time
                AVRational ftb = av_buffersink_get_time_base(sink);
                double t = ff->pts == AV_NOPTS_VALUE ? 0 : ff->pts * av_q2d(ftb) / av_q2d(otb);
                int64_t nb = 1;
                if (next_pts == AV_NOPTS_VALUE)
                    next_pts = (int64_t)std::llround(t);
                double delta = t - (double)next_pts;
                if (delta < -1.1)
                    nb = 0;
                else if (delta > 1.1)
                    nb = std::llround(delta);
                for (int64_t k = 0; k < nb; k++)
                {
                    AVFrame *c = av_frame_clone(ff);
                    c->pts = next_pts++;
                    c->duration = 1;
                    c->pict_type = AV_PICTURE_TYPE_NONE;
                    encode(c);
                    av_frame_free(&c);
                }
                av_frame_unref(ff);
            }
        };
        auto decoded = [&] {
            for (;;)
            {
                int r = avcodec_receive_frame(dc, fr);
                if (r == AVERROR(EAGAIN) || r == AVERROR_EOF)
                    break;
                chk(r, "decode");
                fr->pts = fr->best_effort_timestamp;
                if (!g)
                    make_graph(fr);
                chk(av_buffersrc_add_frame_flags(src, fr, AV_BUFFERSRC_FLAG_KEEP_REF), "filters");
                av_frame_unref(fr);
                pull();
            }
        };
        while (av_read_frame(fc, pkt) >= 0)
        {
            if (pkt->stream_index == vs)
            {
                int r = avcodec_send_packet(dc, pkt);
                if (r < 0 && r != AVERROR(EAGAIN) && r != AVERROR_INVALIDDATA)
                    chk(r, "decode");
                decoded();
            }
            av_packet_unref(pkt);
        }
        avcodec_send_packet(dc, nullptr);
        decoded();
        if (g)
        {
            chk(av_buffersrc_add_frame_flags(src, nullptr, 0), "filters");
            pull();
        }
        if (enc_open)
            drain(true);
    }
    catch (std::exception &e)
    {
        err = e.what();
    }
    av_frame_free(&fr);
    av_frame_free(&ff);
    av_packet_free(&pkt);
    av_packet_free(&opkt);
    avfilter_graph_free(&g);
    avcodec_free_context(&dc);
    avcodec_free_context(&ec);
    avformat_close_input(&fc);
    if (io)
    {
        av_freep(&io->buffer);
        avio_context_free(&io);
    }
    if (!err.empty())
        raise(Exc::Runtime, err);
    if (out.size() < 4096)
        raise(Exc::Runtime, "ffmpeg failed: the MPEG-2 stream came out empty");
    return out;
}
#else
bool movies_available() { return false; }
Bytes encode_es(const Bytes &, bool) { raise(Exc::Runtime, "psp_tool was built without FFmpeg"); }
#endif

void movies_make(const std::string &psp, const std::string &out_dir, const Log &log)
{
    std::error_code ec;
    fs::create_directories(P(out_dir), ec);
    for (auto &c : CLIPS)
    {
        Bytes src = psp_clip(psp, c.psp);
        for (bool wide : {false, true})
        {
            Bytes es = encode_es(src, wide);
            std::string name = std::string(c.ps2) + (wide ? "W" : "N") + ".PSS";
            Bytes data = mux_pss(es);
            write_file(S(P(out_dir) / name), data);
            log(fmt("[movies] %s from %s.PMF: %d frames, %.1f MB", name.c_str(), c.psp, (int)es_pictures(es), data.size() / 1e6));
        }
    }
}
} // namespace pt
