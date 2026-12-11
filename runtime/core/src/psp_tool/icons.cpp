// port 7401 (12-05, requested: "Have an option to add them from the launcher, e.g. Import Icons, so the release exes don't
// have the copyrighted icons"): sho.exe and launcher.exe are built with no game icon. The launcher's Import Icons
// button (or psp_tool --import-icons) draws them from the player's own disc, as tools/sho_icons.py (port 3040) did at
// build time, and puts them into the two exes on this PC:
//   sho.exe       the Jocasta artifact (SH.ARC Inventory.arc, CInventoryItemDef.Key_SA_MommasKey), its model and
//                 texture seen from above
//   launcher.exe  the Flauros (the memory-card icon MC_Icon.ico in SH.ARC), seen from the front
// The pictures are kept in build\pc\icons\ (sho.ico, launcher.ico) so build.bat can put them back after a rebuild
// (psp_tool --apply-icons, no disc needed). Nothing of the game is in the source or the release exes.
// This is sho_icons.py turned into C++ step by step (same maths, same sizes), so the pictures come out the same.
#include "disc.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <vector>


using namespace pt;

namespace
{
const int SIZES[] = {256, 128, 64, 48, 32, 24, 16};

struct RGBA
{
    uint8_t r = 0, g = 0, b = 0, a = 0;
};
struct Tex
{
    int w = 0, h = 0;
    std::vector<RGBA> px;
};
using Rows = std::vector<std::vector<uint8_t>>; // size rows of size * 4 RGBA bytes

uint16_t u16le(const Bytes &b, size_t o)
{
    if (o + 2 > b.size())
        raise(Exc::Struct, "short read");
    return (uint16_t)((uint8_t)b[o] | ((uint8_t)b[o + 1] << 8));
}
uint32_t u32le(const Bytes &b, size_t o)
{
    if (o + 4 > b.size())
        raise(Exc::Struct, "short read");
    return (uint32_t)(uint8_t)b[o] | ((uint32_t)(uint8_t)b[o + 1] << 8) | ((uint32_t)(uint8_t)b[o + 2] << 16) |
           ((uint32_t)(uint8_t)b[o + 3] << 24);
}
int32_t i32le(const Bytes &b, size_t o) { return (int32_t)u32le(b, o); }
int16_t i16le(const Bytes &b, size_t o) { return (int16_t)u16le(b, o); }
float f32le(const Bytes &b, size_t o)
{
    uint32_t v = u32le(b, o);
    float f;
    std::memcpy(&f, &v, 4);
    return f;
}

// ------------------------------------------------------------------------------------------------ archives
// arc_data: a member, inflated when it starts like a zlib stream (and inflates)
Bytes arcData(Source &src, const ArcEntry &e)
{
    Bytes d = src.read(e.off, e.size);
    if (!d.empty() && (uint8_t)d[0] == 0x78)
    {
        Bytes out;
        if (zlib_decompress(d, out))
            return out;
    }
    return d;
}

std::vector<ArcEntry> arcEntries(Source &src, uint64_t size)
{
    std::vector<ArcEntry> out;
    Bytes h = src.read(0, 20);
    if (h.size() < 20)
        return out;
    uint32_t count = u32le(h, 4), namesOff = u32le(h, 12), namesSize = u32le(h, 16);
    if (!(count > 0 && count < 2000000) || (uint64_t)namesOff + namesSize > size)
        return out;
    Bytes table = src.read(20, 16ull * count), names = src.read(namesOff, namesSize);
    if (table.size() < 16ull * count)
        return out;
    for (uint32_t i = 0; i < count; i++)
    {
        uint32_t nOff = u32le(table, 16 * i);
        size_t end = names.find('\0', nOff);
        Bytes nm = nOff <= names.size() ? names.substr(nOff, end == Bytes::npos ? Bytes::npos : end - nOff) : Bytes();
        out.push_back({nm, u32le(table, 16 * i + 4), u32le(table, 16 * i + 8), u32le(table, 16 * i + 12)});
    }
    return out;
}

Bytes lastLower(const Bytes &name)
{
    Bytes l = lower(name);
    std::replace(l.begin(), l.end(), '\\', '/');
    size_t p = l.rfind('/');
    return p == Bytes::npos ? l : l.substr(p + 1);
}

// find_icon: MC_Icon.ico (else save.ico) anywhere in the disc's .ARC files, two archives deep
Bytes findIcon(Iso &iso, std::string &where)
{
    const Bytes wanted[] = {"mc_icon.ico", "save.ico"};
    std::vector<std::tuple<int, std::string, Bytes>> found;
    std::function<void(Source &, uint64_t, const std::string &, int)> search = [&](Source &src, uint64_t size, const std::string &at, int depth)
    {
        for (const ArcEntry &e : arcEntries(src, size))
        {
            Bytes low = lastLower(e.name);
            int w = low == wanted[0] ? 0 : low == wanted[1] ? 1 : -1;
            if (w >= 0)
                found.emplace_back(w, at + "/" + e.name, arcData(src, e));
            else if (depth < 2 && low.size() > 4 && low.compare(low.size() - 4, 4, ".arc") == 0 && e.size < 64u * 1024u * 1024u)
            {
                auto inner = std::make_shared<const Bytes>(arcData(src, e));
                BytesSource bs(inner);
                search(bs, inner->size(), at + "/" + e.name, depth + 1);
            }
        }
    };
    std::vector<Bytes> keys;
    for (auto &kv : iso.files)
        keys.push_back(kv.first);
    std::sort(keys.begin(), keys.end());
    for (const Bytes &k : keys)
    {
        Bytes low = lower(iso_name_key(k));
        int w = low == wanted[0] ? 0 : low == wanted[1] ? 1 : -1;
        if (w >= 0)
            found.emplace_back(w, k, iso.read(k));
        else if (k.size() > 4 && k.compare(k.size() - 4, 4, ".ARC") == 0)
        {
            auto src = iso.open_member(k);
            search(*src, iso.files.at(k).second, k, 0);
        }
    }
    if (found.empty())
        raise(Exc::Value, "no MC_Icon.ico / save.ico on the disc");
    std::stable_sort(found.begin(), found.end(), [](auto &a, auto &b) { return std::get<0>(a) < std::get<0>(b); });
    where = std::get<1>(found[0]);
    return std::get<2>(found[0]);
}

// ------------------------------------------------------------------------------------------------ the PS2 icon
struct IcoVert
{
    double x, y, z, u, v;
    int r, g, b;
};

void parseIcon(const Bytes &b, std::vector<IcoVert> &verts, std::vector<RGBA> &tex)
{
    uint32_t magic = u32le(b, 0), shapes = u32le(b, 4), texType = u32le(b, 8), nverts = u32le(b, 16);
    if (magic != 0x010000 || shapes < 1 || shapes > 64 || nverts < 3 || nverts > 65535)
        raise(Exc::Value, "not a PS2 icon");
    size_t pos = 20;
    for (uint32_t i = 0; i < nverts; i++)
    {
        int x = i16le(b, pos), y = i16le(b, pos + 2), z = i16le(b, pos + 4); // the first shape
        pos += 8 * shapes;
        pos += 8; // normal
        int u = i16le(b, pos), v = i16le(b, pos + 2);
        pos += 4;
        if (pos + 4 > b.size())
            raise(Exc::Struct, "short read");
        IcoVert vt{x / 4096.0, y / 4096.0, z / 4096.0, u / 4096.0, v / 4096.0, (uint8_t)b[pos], (uint8_t)b[pos + 1], (uint8_t)b[pos + 2]};
        pos += 4;
        verts.push_back(vt);
    }
    uint32_t nframes = u32le(b, pos + 16);
    pos += 20;
    for (uint32_t i = 0; i < nframes; i++)
    {
        uint32_t nkeys = u32le(b, pos + 4);
        pos += 16 + 8ull * nkeys;
    }
    tex.clear();
    if (!(texType & 4))
        return;
    std::vector<uint16_t> px;
    px.reserve(128 * 128);
    if (texType & 8)
    {
        uint32_t csize = u32le(b, pos);
        pos += 4;
        size_t src = pos, end = pos + csize;
        while (src + 2 <= end && px.size() < 128 * 128)
        {
            uint16_t code = u16le(b, src);
            src += 2;
            if (code & 0x8000)
            {
                int n = 0x10000 - code;
                for (int k = 0; k < n; k++, src += 2)
                    px.push_back(u16le(b, src));
            }
            else
            {
                uint16_t c = u16le(b, src);
                src += 2;
                px.insert(px.end(), code, c);
            }
        }
        px.resize(128 * 128, 0);
    }
    else
    {
        if (b.size() < 128 * 128 * 2)
            raise(Exc::Struct, "short read");
        size_t o = b.size() - 128 * 128 * 2;
        for (int k = 0; k < 128 * 128; k++)
            px.push_back(u16le(b, o + 2 * k));
    }
    for (uint16_t c : px)
        tex.push_back({(uint8_t)((c & 31) * 255 / 31), (uint8_t)(((c >> 5) & 31) * 255 / 31), (uint8_t)(((c >> 10) & 31) * 255 / 31), 255});
}

// the coverage-weighted 3x3 average of a supersampled picture (None = no pixel)
Rows downsample(const std::vector<int> &set, const std::vector<RGBA> &color, int size, int ss)
{
    const int n = size * ss;
    Rows rows(size, std::vector<uint8_t>(size * 4, 0));
    for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++)
        {
            int r = 0, g = 0, bb = 0, cov = 0;
            for (int j = 0; j < ss; j++)
                for (int i = 0; i < ss; i++)
                {
                    size_t k = (size_t)(y * ss + j) * n + (x * ss + i);
                    if (set[k])
                    {
                        r += color[k].r, g += color[k].g, bb += color[k].b, cov++;
                    }
                }
            if (cov)
            {
                uint8_t *p = &rows[y][x * 4];
                p[0] = (uint8_t)(r / cov), p[1] = (uint8_t)(g / cov), p[2] = (uint8_t)(bb / cov), p[3] = (uint8_t)(cov * 255 / (ss * ss));
            }
        }
    return rows;
}

int floorInt(double v) { return (int)std::floor(v); } // Python int() of these (all >= 0 where used) truncates; same

Rows renderIcon(const std::vector<IcoVert> &verts, const std::vector<RGBA> &tex, int size)
{
    const int ss = 3, n = size * ss;
    double minx = 1e30, maxx = -1e30, miny = 1e30, maxy = -1e30;
    for (auto &v : verts)
        minx = std::min(minx, v.x), maxx = std::max(maxx, v.x), miny = std::min(miny, v.y), maxy = std::max(maxy, v.y);
    double cx = (minx + maxx) / 2, cy = (miny + maxy) / 2;
    double extent = std::max(maxx - minx, maxy - miny);
    if (extent == 0)
        extent = 1.0;
    double scale = n * 0.92 / extent;
    struct PV
    {
        double x, y, z, u, v;
        int r, g, b;
    };
    std::vector<PV> P;
    for (auto &v : verts)
        P.push_back({(v.x - cx) * scale + n / 2.0, (v.y - cy) * scale + n / 2.0, v.z, v.u, v.v, v.r, v.g, v.b});
    std::vector<RGBA> color((size_t)n * n);
    std::vector<int> set((size_t)n * n, 0);
    std::vector<double> depth((size_t)n * n, 1e30);
    for (size_t t = 0; t + 2 < P.size(); t += 3)
    {
        const PV &a = P[t], &b2 = P[t + 1], &c = P[t + 2];
        double den = (b2.y - c.y) * (a.x - c.x) + (c.x - b2.x) * (a.y - c.y);
        if (std::fabs(den) < 1e-9)
            continue;
        int x0 = std::max(0, (int)std::min({a.x, b2.x, c.x})), x1 = std::min(n - 1, (int)std::max({a.x, b2.x, c.x}) + 1);
        int y0 = std::max(0, (int)std::min({a.y, b2.y, c.y})), y1 = std::min(n - 1, (int)std::max({a.y, b2.y, c.y}) + 1);
        for (int y = y0; y <= y1; y++)
        {
            double py = y + 0.5;
            for (int x = x0; x <= x1; x++)
            {
                double px = x + 0.5;
                double w0 = ((b2.y - c.y) * (px - c.x) + (c.x - b2.x) * (py - c.y)) / den;
                double w1 = ((c.y - a.y) * (px - c.x) + (a.x - c.x) * (py - c.y)) / den;
                double w2 = 1 - w0 - w1;
                if (w0 < 0 || w1 < 0 || w2 < 0)
                    continue;
                double z = a.z * w0 + b2.z * w1 + c.z * w2;
                size_t k = (size_t)y * n + x;
                if (z >= depth[k])
                    continue;
                depth[k] = z;
                set[k] = 1;
                if (!tex.empty())
                {
                    double u = a.u * w0 + b2.u * w1 + c.u * w2, v = a.v * w0 + b2.v * w1 + c.v * w2;
                    int tx = std::min(127, std::max(0, (int)(u * 128))), ty = std::min(127, std::max(0, (int)(v * 128)));
                    color[k] = tex[ty * 128 + tx];
                }
                else
                    color[k] = {(uint8_t)(int)(a.r * w0 + b2.r * w1 + c.r * w2), (uint8_t)(int)(a.g * w0 + b2.g * w1 + c.g * w2),
                                (uint8_t)(int)(a.b * w0 + b2.b * w1 + c.b * w2), 255};
            }
        }
    }
    return downsample(set, color, size, ss);
}

// ------------------------------------------------------------------------------------------------ RenderWare
struct Chunk
{
    uint32_t id;
    size_t s, e;
};
std::vector<Chunk> rwChunks(const Bytes &b, size_t o = 0, size_t end = SIZE_MAX)
{
    end = std::min(end, b.size());
    std::vector<Chunk> out;
    while (o + 12 <= end)
    {
        uint32_t id = u32le(b, o), size = u32le(b, o + 4);
        if (size > end - o - 12)
            break;
        out.push_back({id, o + 12, o + 12 + size});
        o += 12 + size;
    }
    return out;
}
std::vector<Chunk> rwKids(const Bytes &b, size_t s, size_t e, uint32_t id)
{
    std::vector<Chunk> out;
    for (auto &c : rwChunks(b, s, e))
        if (c.id == id)
            out.push_back(c);
    return out;
}
Chunk first(const std::vector<Chunk> &v, const char *what)
{
    if (v.empty())
        raise(Exc::Index, std::string("no ") + what);
    return v[0];
}
Bytes cstr(const Bytes &b, size_t s, size_t e)
{
    Bytes t = b.substr(s, e - s);
    size_t z = t.find('\0');
    return z == Bytes::npos ? t : t.substr(0, z);
}

struct Asset
{
    Bytes name, type, rw;
};
std::vector<Asset> streamAssets(const Bytes &d)
{
    std::vector<Asset> out;
    for (auto &c : rwChunks(d))
    {
        if (c.id != 0x716)
            continue;
        Bytes p = d.substr(c.s, c.e - c.s);
        uint32_t hsize = u32le(p, 0);
        size_t o = 4;
        uint32_t nl = u32le(p, o);
        Bytes name = cstr(p, o + 4, std::min(p.size(), o + 4 + nl));
        o += 4 + nl + 16;
        uint32_t tl = u32le(p, o);
        Bytes typ = cstr(p, o + 4, std::min(p.size(), o + 4 + tl));
        out.push_back({name, typ, hsize + 8 <= p.size() ? p.substr(hsize + 8) : Bytes()});
    }
    return out;
}

uint32_t swz(uint32_t x, uint32_t y, int logw)
{
    auto X = [&](int n) { return (x >> n) & 1u; };
    auto Y = [&](int n) { return (y >> n) & 1u; };
    x ^= (Y(1) ^ Y(2)) << 2;
    uint32_t nx = (x & 7u) | ((x >> 1) & ~7u);
    uint32_t ny = (y & 1u) | ((y >> 1) & ~1u);
    return (Y(1) | X(3) << 1) | nx << 2 | ny << (logw - 1 + 2);
}

int bitLength(uint32_t v)
{
    int n = 0;
    while (v)
        n++, v >>= 1;
    return n;
}

std::map<Bytes, Tex> txdImages(const Bytes &d)
{
    std::map<Bytes, Tex> out;
    if (d.size() < 12 || u32le(d, 0) != 0x16)
        return out;
    for (auto &c : rwChunks(d, 12, 12 + (size_t)u32le(d, 4)))
    {
        if (c.id != 0x15)
            continue;
        auto ch = rwChunks(d, c.s, c.e);
        if (ch.size() < 4 || d.compare(ch[0].s, 4, Bytes("PS2\0", 4)) != 0)
            continue;
        Bytes name = lower(cstr(d, ch[1].s, ch[1].e));
        auto sub = rwChunks(d, ch[3].s, ch[3].e);
        if (sub.size() < 2 || sub[0].e - sub[0].s != 64)
            continue;
        int w = i32le(d, sub[0].s), h = i32le(d, sub[0].s + 4), dep = i32le(d, sub[0].s + 8);
        uint16_t fmt = u16le(d, sub[0].s + 12);
        uint32_t pixsize = u32le(d, sub[0].s + 48), palsize = u32le(d, sub[0].s + 52);
        if ((fmt != 0x4504 && fmt != 0x2504) || (dep != 4 && dep != 8) || w <= 0 || h <= 0)
            continue;
        size_t po = sub[1].s;
        auto slice = [&](size_t a, size_t bb) { return a >= d.size() ? Bytes() : d.substr(a, std::min(bb, d.size()) - a); };
        Bytes img = slice(po + 80, po + pixsize), raw = slice(po + pixsize + 80, po + pixsize + palsize);
        int logw = bitLength((uint32_t)(w - 1));
        uint32_t mask = (1u << (logw + 2)) - 1;
        int n = dep == 4 ? 16 : 256;
        std::vector<RGBA> cols(n);
        std::vector<bool> full(n);
        for (int i = 0; i < n; i++)
            if ((size_t)4 * i + 4 <= raw.size())
            {
                cols[i] = {(uint8_t)raw[4 * i], (uint8_t)raw[4 * i + 1], (uint8_t)raw[4 * i + 2], (uint8_t)raw[4 * i + 3]};
                full[i] = true;
            }
        if (n == 256)
        {
            std::vector<RGBA> c2(256);
            std::vector<bool> f2(256);
            for (int i = 0; i < 256; i++)
            {
                int j = ((i & 0x18) == 0x08 || (i & 0x18) == 0x10) ? (i ^ 0x18) : i;
                c2[i] = cols[j], f2[i] = full[j];
            }
            cols = c2, full = f2;
        }
        for (int i = 0; i < n; i++)
            cols[i] = full[i] ? RGBA{cols[i].r, cols[i].g, cols[i].b, (uint8_t)std::min(255, cols[i].a * 255 / 128)} : RGBA{0, 0, 0, 0};
        Tex t;
        t.w = w, t.h = h;
        t.px.reserve((size_t)w * h);
        for (int y = 0; y < h; y++)
        {
            uint32_t y0 = (uint32_t)y & ~3u;
            for (int x = 0; x < w; x++)
            {
                uint32_t i = (y0 << logw) + (swz((uint32_t)x, (uint32_t)y, logw) & mask);
                int v;
                if (dep == 8)
                    v = i < img.size() ? (uint8_t)img[i] : 0;
                else
                {
                    v = (i >> 1) < img.size() ? (uint8_t)img[i >> 1] : 0;
                    v = (i & 1) ? v >> 4 : v & 15;
                }
                t.px.push_back(cols[v]);
            }
        }
        out[name] = std::move(t);
    }
    return out;
}

int unpackLen(int cmd, int num)
{
    int vn = (cmd >> 2) & 3, vl = cmd & 3;
    return ((num ? num : 256) * (32 >> vl) * (vn + 1) + 31) / 32 * 4;
}

struct Slot
{
    int cmd = 0, num = 0;
    Bytes data;
};
struct MeshVert
{
    Bytes xyz, uv, rgba, nrm; // empty = none
};

std::vector<MeshVert> ps2MeshVertices(const Bytes &blob)
{
    size_t q = 0;
    std::vector<std::map<int, Slot>> batches;
    std::map<int, Slot> cur;
    for (;;)
    {
        uint32_t t0 = u32le(blob, q * 16), t1 = u32le(blob, q * 16 + 4), t2 = u32le(blob, q * 16 + 8), t3 = u32le(blob, q * 16 + 12);
        uint32_t tid = (t0 >> 28) & 7, qwc = t0 & 0xFFFF, addr = t1;
        if (tid == 3)
        {
            uint32_t up = t3;
            Slot s;
            s.cmd = (up >> 24) & 0x7F, s.num = (up >> 16) & 0xFF;
            size_t a = (size_t)addr * 16;
            s.data = a < blob.size() ? blob.substr(a, std::min<size_t>((size_t)qwc * 16, blob.size() - a)) : Bytes();
            cur[up & 0x3FF] = s;
            q += 1;
            continue;
        }
        std::vector<uint32_t> words = {t2, t3};
        for (uint32_t k = 0; k < qwc * 4; k++)
            words.push_back(u32le(blob, (q + 1) * 16 + 4 * k));
        size_t i = 0;
        while (i < words.size())
        {
            uint32_t w = words[i++];
            int cmd = (w >> 24) & 0x7F, num = (w >> 16) & 0xFF;
            if ((cmd & 0x60) == 0x60)
            {
                size_t ln = unpackLen(cmd, num) / 4;
                Slot s;
                s.cmd = cmd, s.num = num;
                for (size_t k = 0; k < ln; k++)
                {
                    uint32_t v = i + k < words.size() ? words[i + k] : 0;
                    if (i + k >= words.size())
                        raise(Exc::Struct, "unpack past the packet");
                    for (int bb = 0; bb < 4; bb++)
                        s.data.push_back((char)((v >> (8 * bb)) & 0xFF));
                }
                cur[w & 0x3FF] = s;
                i += ln;
            }
            else if (cmd == 0x15 || cmd == 0x17)
            {
                batches.push_back(cur);
                cur.clear();
            }
        }
        q += 1 + qwc;
        if (tid == 6 || tid == 7)
            break;
    }
    std::vector<MeshVert> out;
    for (size_t bi = 0; bi < batches.size(); bi++)
    {
        auto &b = batches[bi];
        if (!b.count(0))
            raise(Exc::Key, "0");
        int n = b[0].num;
        std::map<int, std::vector<Bytes>> cols;
        for (auto &kv : b)
        {
            int vn = (kv.second.cmd >> 2) & 3, vl = kv.second.cmd & 3;
            size_t per = (size_t)((32 >> vl) * (vn + 1) / 8);
            std::vector<Bytes> c;
            for (int k = 0; k < n; k++)
                c.push_back(k * per < kv.second.data.size() ? kv.second.data.substr(k * per, per) : Bytes());
            cols[kv.first] = c;
        }
        for (int k = (bi == 0 ? 0 : 2); k < n; k++)
        {
            MeshVert v;
            Bytes *dst[4] = {&v.xyz, &v.uv, &v.rgba, &v.nrm};
            for (int s = 0; s < 4; s++)
                if (cols.count(s))
                    *dst[s] = cols[s][k];
            out.push_back(v);
        }
    }
    return out;
}

struct V3
{
    double x, y, z;
};
struct TriV
{
    V3 p;
    double u, v;
    V3 n;
};
struct Tri
{
    TriV v[3];
    Bytes tex;
    bool hasTex;
};

std::vector<Tri> clumpTriangles(const Bytes &b)
{
    Chunk cl = first(rwKids(b, 0, b.size(), 0x10), "clump");
    Chunk fl = first(rwKids(b, cl.s, cl.e, 0x0E), "frame list");
    size_t fs = first(rwKids(b, fl.s, fl.e, 0x01), "frame struct").s;
    uint32_t nfr = u32le(b, fs);
    struct Fr
    {
        double r[9], p[3];
        int par;
    };
    std::vector<Fr> frames(nfr);
    for (uint32_t i = 0; i < nfr; i++)
    {
        size_t o = fs + 4 + 56 * i;
        for (int k = 0; k < 9; k++)
            frames[i].r[k] = f32le(b, o + 4 * k);
        for (int k = 0; k < 3; k++)
            frames[i].p[k] = f32le(b, o + 36 + 4 * k);
        frames[i].par = i32le(b, o + 48);
    }
    std::map<int, std::pair<std::vector<double>, std::vector<double>>> ltm;
    std::function<std::pair<std::vector<double>, std::vector<double>>(int, int)> world = [&](int i, int depth)
    {
        auto it = ltm.find(i);
        if (it != ltm.end())
            return it->second;
        if (i < 0 || (size_t)i >= frames.size() || depth > 64)
            raise(Exc::Index, "frame");
        const Fr &f = frames[i];
        std::vector<double> r(f.r, f.r + 9), p(f.p, f.p + 3);
        if (f.par >= 0)
        {
            auto pr = world(f.par, depth + 1);
            std::vector<double> r2(9), p2(3);
            for (int a = 0; a < 3; a++)
                for (int c = 0; c < 3; c++)
                {
                    double s = 0;
                    for (int k = 0; k < 3; k++)
                        s += r[a * 3 + k] * pr.first[k * 3 + c];
                    r2[a * 3 + c] = s;
                }
            for (int c = 0; c < 3; c++)
            {
                double s = 0;
                for (int k = 0; k < 3; k++)
                    s += p[k] * pr.first[k * 3 + c];
                p2[c] = pr.second[c] + s;
            }
            r = r2, p = p2;
        }
        ltm[i] = {r, p};
        return ltm[i];
    };
    Chunk gl = first(rwKids(b, cl.s, cl.e, 0x1A), "geometry list");
    auto geos = rwKids(b, gl.s, gl.e, 0x0F);
    std::vector<Tri> tris;
    for (auto &at : rwKids(b, cl.s, cl.e, 0x14))
    {
        size_t as = first(rwKids(b, at.s, at.e, 0x01), "atomic struct").s;
        uint32_t fi = u32le(b, as), gi = u32le(b, as + 4);
        if (gi >= geos.size())
            raise(Exc::Index, "geometry");
        Chunk g = geos[gi];
        Chunk ml = first(rwKids(b, g.s, g.e, 0x08), "material list");
        std::vector<std::pair<bool, Bytes>> texnames;
        for (auto &m : rwKids(b, ml.s, ml.e, 0x07))
        {
            auto tx = rwKids(b, m.s, m.e, 0x06);
            std::vector<Chunk> names;
            if (!tx.empty())
                names = rwKids(b, tx[0].s, tx[0].e, 0x02);
            if (!names.empty())
                texnames.push_back({true, lower(cstr(b, names[0].s, names[0].e))});
            else
                texnames.push_back({false, Bytes()});
        }
        Chunk ext = first(rwKids(b, g.s, g.e, 0x03), "extension");
        size_t bm = first(rwKids(b, ext.s, ext.e, 0x50E), "bin mesh").s;
        uint32_t nmesh = u32le(b, bm + 4);
        std::vector<uint32_t> mats;
        for (uint32_t i = 0; i < nmesh; i++)
            mats.push_back(u32le(b, bm + 12 + 8 * i + 4));
        Chunk nat = first(rwKids(b, ext.s, ext.e, 0x510), "native data");
        size_t o = nat.s + 12 + 4;
        auto W = world((int)fi, 0);
        const auto &R = W.first, &Pp = W.second;
        for (uint32_t mi = 0; mi < nmesh; mi++)
        {
            uint32_t size = u32le(b, o);
            if (o + 8 + size > b.size())
                raise(Exc::Struct, "mesh past the end");
            auto vs = ps2MeshVertices(b.substr(o + 8, size));
            o += 8 + size;
            struct Pt
            {
                TriV t;
                bool adc;
            };
            std::vector<Pt> pts;
            for (auto &mv : vs)
            {
                double x = f32le(mv.xyz, 0), y = f32le(mv.xyz, 4), z = f32le(mv.xyz, 8);
                bool adc = mv.xyz.size() == 16 && (u32le(mv.xyz, 12) & 0x8000);
                double u = 0, v = 0;
                if (mv.uv.size() >= 8)
                    u = f32le(mv.uv, 0), v = f32le(mv.uv, 4);
                double nx = 0, ny = 0, nz = 1;
                if (!mv.nrm.empty())
                {
                    if (mv.nrm.size() < 3)
                        raise(Exc::Struct, "normal");
                    nx = (int8_t)mv.nrm[0] / 127.0, ny = (int8_t)mv.nrm[1] / 127.0, nz = (int8_t)mv.nrm[2] / 127.0;
                }
                V3 w{Pp[0] + x * R[0] + y * R[3] + z * R[6], Pp[1] + x * R[1] + y * R[4] + z * R[7], Pp[2] + x * R[2] + y * R[5] + z * R[8]};
                V3 nn{nx * R[0] + ny * R[3] + nz * R[6], nx * R[1] + ny * R[4] + nz * R[7], nx * R[2] + ny * R[5] + nz * R[8]};
                pts.push_back({{w, u, v, nn}, adc});
            }
            bool has = mats[mi] < texnames.size() && texnames[mats[mi]].first;
            Bytes tex = has ? texnames[mats[mi]].second : Bytes();
            for (size_t i = 0; i + 2 < pts.size(); i++)
                if (!pts[i + 2].adc)
                    tris.push_back({{pts[i].t, pts[i + 1].t, pts[i + 2].t}, tex, has});
        }
    }
    return tris;
}

Rows renderModel(const std::vector<Tri> &tris, const std::map<Bytes, Tex> &textures, int size, double yaw, double pitch)
{
    const int ss = 3, n = size * ss;
    double cy = std::cos(yaw), sy = std::sin(yaw), cp = std::cos(pitch), sp = std::sin(pitch);
    auto turn = [&](V3 p)
    {
        double x = p.x * cy + p.z * sy, z = -p.x * sy + p.z * cy;
        return V3{x, p.y * cp - z * sp, p.y * sp + z * cp};
    };
    std::vector<Tri> T = tris;
    double minx = 1e300, maxx = -1e300, miny = 1e300, maxy = -1e300;
    for (auto &t : T)
        for (auto &v : t.v)
        {
            v.p = turn(v.p), v.n = turn(v.n);
            minx = std::min(minx, v.p.x), maxx = std::max(maxx, v.p.x), miny = std::min(miny, v.p.y), maxy = std::max(maxy, v.p.y);
        }
    if (T.empty())
        raise(Exc::Value, "the model has no triangles");
    double cx = (minx + maxx) / 2, cyy = (miny + maxy) / 2;
    double sc = n * 0.94 / std::max(maxx - minx, maxy - miny);
    double L[3] = {-0.4, 0.5, -0.75};
    double ll = std::sqrt(L[0] * L[0] + L[1] * L[1] + L[2] * L[2]);
    for (double &c : L)
        c /= ll;
    std::vector<RGBA> color((size_t)n * n);
    std::vector<int> set((size_t)n * n, 0);
    std::vector<double> depth((size_t)n * n, 1e30);
    for (auto &t : T)
    {
        const Tex *tex = nullptr;
        auto it = textures.find(t.hasTex ? t.tex : Bytes());
        if (it != textures.end() && it->second.w > 0 && it->second.h > 0)
            tex = &it->second;
        struct SV
        {
            double x, y, z, u, v;
            V3 n;
        } p3[3];
        for (int k = 0; k < 3; k++)
            p3[k] = {(t.v[k].p.x - cx) * sc + n / 2.0, -(t.v[k].p.y - cyy) * sc + n / 2.0, t.v[k].p.z, t.v[k].u, t.v[k].v, t.v[k].n};
        const SV &a = p3[0], &b2 = p3[1], &c = p3[2];
        double den = (b2.y - c.y) * (a.x - c.x) + (c.x - b2.x) * (a.y - c.y);
        if (std::fabs(den) < 1e-9)
            continue;
        int x0 = std::max(0, (int)std::min({a.x, b2.x, c.x})), x1 = std::min(n - 1, (int)std::max({a.x, b2.x, c.x}) + 1);
        int y0 = std::max(0, (int)std::min({a.y, b2.y, c.y})), y1 = std::min(n - 1, (int)std::max({a.y, b2.y, c.y}) + 1);
        for (int y = y0; y <= y1; y++)
        {
            double py = y + 0.5;
            for (int x = x0; x <= x1; x++)
            {
                double px = x + 0.5;
                double w0 = ((b2.y - c.y) * (px - c.x) + (c.x - b2.x) * (py - c.y)) / den;
                double w1 = ((c.y - a.y) * (px - c.x) + (a.x - c.x) * (py - c.y)) / den;
                double w2 = 1 - w0 - w1;
                if (w0 < 0 || w1 < 0 || w2 < 0)
                    continue;
                double z = a.z * w0 + b2.z * w1 + c.z * w2;
                size_t k = (size_t)y * n + x;
                if (z >= depth[k])
                    continue;
                RGBA p{128, 128, 128, 255};
                if (tex)
                {
                    double u = a.u * w0 + b2.u * w1 + c.u * w2, v = a.v * w0 + b2.v * w1 + c.v * w2;
                    auto pymod = [](long long a_, long long m) { long long r = a_ % m; return r < 0 ? r + m : r; };
                    long long ty = pymod((long long)(v * tex->h), tex->h), tx = pymod((long long)(u * tex->w), tex->w);
                    p = tex->px[(size_t)(ty * tex->w + tx)];
                    if (p.a < 64)
                        continue;
                }
                double nv[3] = {a.n.x * w0 + b2.n.x * w1 + c.n.x * w2, a.n.y * w0 + b2.n.y * w1 + c.n.y * w2, a.n.z * w0 + b2.n.z * w1 + c.n.z * w2};
                double nl = std::sqrt(nv[0] * nv[0] + nv[1] * nv[1] + nv[2] * nv[2]);
                if (nl == 0)
                    nl = 1.0;
                double shade = 0.42 + 0.62 * std::fabs(nv[0] / nl * L[0] + nv[1] / nl * L[1] + nv[2] / nl * L[2]);
                depth[k] = z;
                set[k] = 1;
                color[k] = {(uint8_t)std::min(255, (int)(p.r * shade)), (uint8_t)std::min(255, (int)(p.g * shade)), (uint8_t)std::min(255, (int)(p.b * shade)), 255};
            }
        }
    }
    return downsample(set, color, size, ss);
}

// ------------------------------------------------------------------------------------------------ PNG / ICO
uint32_t crc32b(const Bytes &d)
{
    static uint32_t table[256];
    static bool made = false;
    if (!made)
    {
        for (uint32_t i = 0; i < 256; i++)
        {
            uint32_t c = i;
            for (int k = 0; k < 8; k++)
                c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            table[i] = c;
        }
        made = true;
    }
    uint32_t c = 0xFFFFFFFFu;
    for (unsigned char x : d)
        c = table[(c ^ x) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}
void be32(Bytes &o, uint32_t v)
{
    for (int k = 3; k >= 0; k--)
        o.push_back((char)((v >> (8 * k)) & 0xFF));
}
void le16(Bytes &o, uint32_t v) { o.push_back((char)(v & 0xFF)), o.push_back((char)((v >> 8) & 0xFF)); }
void le32(Bytes &o, uint32_t v) { le16(o, v & 0xFFFF), le16(o, v >> 16); }

Bytes png(const Rows &rows, int size)
{
    Bytes raw;
    for (auto &r : rows)
        raw.push_back('\0'), raw.append(reinterpret_cast<const char *>(r.data()), r.size());
    auto chunk = [](const char *t, const Bytes &d)
    {
        Bytes o;
        be32(o, (uint32_t)d.size());
        Bytes td = Bytes(t, 4) + d;
        o += td;
        be32(o, crc32b(td));
        return o;
    };
    Bytes ihdr;
    be32(ihdr, (uint32_t)size), be32(ihdr, (uint32_t)size);
    ihdr += Bytes("\x08\x06\x00\x00\x00", 5);
    return Bytes("\x89PNG\r\n\x1a\n", 8) + chunk("IHDR", ihdr) + chunk("IDAT", zlib_compress(raw, 9)) + chunk("IEND", Bytes());
}

Bytes ico(const std::vector<std::pair<int, Bytes>> &images)
{
    Bytes head, dirs, blobs;
    le16(head, 0), le16(head, 1), le16(head, (uint32_t)images.size());
    uint32_t offset = 6 + 16 * (uint32_t)images.size();
    for (auto &im : images)
    {
        dirs.push_back((char)(im.first % 256)), dirs.push_back((char)(im.first % 256)), dirs.push_back(0), dirs.push_back(0);
        le16(dirs, 1), le16(dirs, 32), le32(dirs, (uint32_t)im.second.size()), le32(dirs, offset + (uint32_t)blobs.size());
        blobs += im.second;
    }
    return head + dirs + blobs;
}

// ------------------------------------------------------------------------------------------------ the two icons
Bytes jocastaIco(Game &game)
{
    if (!game.has("inventory.arc"))
        raise(Exc::Value, "Inventory.arc not in SH.ARC");
    auto inv = game.get("inventory.arc");
    BytesSource src(inv);
    Bytes item;
    bool found = false;
    for (auto &e : arcEntries(src, inv->size()))
        if (e.name == "CInventoryItemDef.Key_SA_MommasKey")
            item = arcData(src, e), found = true;
    if (!found)
        raise(Exc::Value, "CInventoryItemDef.Key_SA_MommasKey not in Inventory.arc");
    std::map<Bytes, Tex> textures;
    Bytes clump;
    bool haveClump = false;
    for (auto &a : streamAssets(item))
    {
        if (a.type == "rwID_TEXDICTIONARY")
            for (auto &kv : txdImages(a.rw))
                textures[kv.first] = kv.second;
        else if (a.type == "rwID_CLUMP" && !haveClump && lower(a.name).find("shadow") == Bytes::npos)
            clump = a.rw, haveClump = true;
    }
    if (!haveClump)
        raise(Exc::Value, "no model in the item");
    auto tris = clumpTriangles(clump);
    std::vector<std::pair<int, Bytes>> images;
    const double pi = 3.14159265358979323846;
    for (int s : SIZES) // seen from above, turned so the ring sits top left and the stem points to the bottom right
        images.push_back({s, png(renderModel(tris, textures, s, pi / 4, pi / 2), s)});
    return ico(images);
}

Bytes flaurosIco(const std::string &isoPath, std::string &where)
{
    Iso iso(isoPath);
    Bytes data = findIcon(iso, where);
    std::vector<IcoVert> verts;
    std::vector<RGBA> tex;
    parseIcon(data, verts, tex);
    std::vector<std::pair<int, Bytes>> images;
    for (int s : SIZES)
        images.push_back({s, png(renderIcon(verts, tex, s), s)});
    return ico(images);
}

} // namespace

// psp_tool --import-icons: the icons drawn from the PS2 disc (iso), kept in <pc>\icons (port 7404: built in by the next build)
int icons_import(const std::string &pc, const std::string &iso)
{
    if (iso.empty())
    {
        std::printf("[icons] no PS2 disc found: choose it in the launcher's Disc tab (or drop it on play.bat) first\n");
        return 2;
    }
    std::printf("[icons] drawing the icons from %s ...\n", iso.c_str());
    Game game(iso);
    Bytes sho = jocastaIco(game);
    std::string where;
    Bytes launcher = flaurosIco(iso, where);
    const std::string dir = S(P(pc) / "icons");
    std::error_code ec;
    fs::create_directories(P(dir), ec);
    write_file(S(P(dir) / "sho.ico"), sho);
    write_file(S(P(dir) / "launcher.ico"), launcher);
    std::printf("[icons] sho.ico (the Jocasta artifact) and launcher.ico (%s) kept in %s\n", where.c_str(), dir.c_str());
    // port 7404: no exe is changed here; the next build.bat compiles these in place of the placeholders
    std::printf("[icons] run build.bat to put them into sho.exe and launcher.exe\n");
    return 0;
}

// psp_tool --apply-icons: port 7404 stopped editing built exes; the build itself takes the kept icons now
int icons_apply(const std::string &pc)
{
    (void)pc;
    return 0;
}
