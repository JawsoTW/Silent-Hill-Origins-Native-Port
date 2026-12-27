// geo_models.py, line for line (see geo.h).
#include "geo.h"

#include <algorithm>
#include <set>

namespace pt
{
namespace gm
{
std::map<Bytes, Bytes> TEMPLATES;
bool LAST_FULL = false;
std::set<Bytes> LAST_TEXTURES;
std::vector<std::pair<Bytes, Bytes>> LAST_HOMELESS;

static const uint32_t NOP = 0, STMOD0 = 0x05000000, FLUSH = 0x11000000, MSCAL0 = 0x15000000, MSCNT = 0x17000000;

using Mat = std::array<std::array<double, 4>, 4>;

static void pk_f(Bytes &o, double v)
{
    float f = (float)v;
    const uint8_t *p = (const uint8_t *)&f;
    o.insert(o.end(), p, p + 4);
}

static double psum4(const double *v, int n)
{
    PySum s;
    for (int i = 0; i < n; i++)
        s.add(v[i]);
    return s.get();
}

static std::vector<std::pair<uint32_t, Bytes>> ps2_meshes_of(const Bytes &nat)
{
    Bytes b = sl_from(nat, 12);
    if (u32(b, 0) != 4)
        raise(Exc::Assertion, "");
    int64_t o = 4;
    std::vector<std::pair<uint32_t, Bytes>> out;
    while (o + 8 <= (int64_t)b.size())
    {
        uint32_t size = u32(b, o), flags = u32(b, o + 4);
        o += 8;
        out.push_back({flags, sl(b, o, o + size)});
        o += size;
    }
    return out;
}

static int64_t ps2_unpack_len(uint32_t cmd, uint32_t num)
{
    uint32_t vn = (cmd >> 2) & 3, vl = cmd & 3;
    return ((int64_t)(num ? num : 256) * (32 >> vl) * (vn + 1) + 31) / 32 * 4;
}

struct Unit
{
    uint32_t cmd, num;
    Bytes data;
};
using PBatch = std::map<uint32_t, Unit>;
struct Decoded
{
    std::vector<PBatch> batches;
    int64_t q, refend;
};

static Decoded ps2_decode(const Bytes &blob)
{
    int64_t q = 0, refend = 0;
    std::vector<PBatch> batches;
    PBatch cur;
    while (true)
    {
        need(blob, q * 16, 16);
        uint32_t t0 = u32(blob, q * 16), t1 = u32(blob, q * 16 + 4), t2 = u32(blob, q * 16 + 8), t3 = u32(blob, q * 16 + 12);
        uint32_t tid = (t0 >> 28) & 7, qwc = t0 & 0xFFFF, addr = t1;
        if (tid == 3)
        {
            uint32_t up = t3;
            uint32_t cmd = (up >> 24) & 0x7F, num = (up >> 16) & 0xFF;
            cur[up & 0x3FF] = {cmd, num, sl(blob, (int64_t)addr * 16, (int64_t)addr * 16 + (int64_t)qwc * 16)};
            refend = std::max<int64_t>(refend, (int64_t)addr + qwc);
            q += 1;
            continue;
        }
        std::vector<uint32_t> words{t2, t3};
        need(blob, (q + 1) * 16, (int64_t)qwc * 16);
        for (int64_t k = 0; k < (int64_t)qwc * 4; k++)
            words.push_back(u32(blob, (q + 1) * 16 + 4 * k));
        size_t i = 0;
        while (i < words.size())
        {
            uint32_t w = words[i++];
            uint32_t cmd = (w >> 24) & 0x7F, num = (w >> 16) & 0xFF;
            if ((cmd & 0x60) == 0x60)
            {
                size_t ln = (size_t)(ps2_unpack_len(cmd, num) / 4);
                if (i + ln > words.size())
                    raise(Exc::Struct, "pack expected more items for packing");
                Bytes d;
                for (size_t k = 0; k < ln; k++)
                    pu32(d, words[i + k]);
                cur[w & 0x3FF] = {cmd, num, d};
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
            return {batches, q, refend};
    }
}

using PVert = std::array<std::optional<Bytes>, 5>; // xyz, uv, rgba, normal, weights

static const Unit &unit_at(const PBatch &b, uint32_t slot)
{
    auto it = b.find(slot);
    if (it == b.end())
        raise(Exc::Key, std::to_string(slot));
    return it->second;
}

static std::vector<PVert> ps2_vertices(const std::vector<PBatch> &batches)
{
    std::vector<PVert> out;
    for (size_t bi = 0; bi < batches.size(); bi++)
    {
        const PBatch &b = batches[bi];
        uint32_t n = unit_at(b, 0).num;
        std::map<uint32_t, std::vector<Bytes>> cols;
        for (auto &kv : b)
        {
            uint32_t vn = (kv.second.cmd >> 2) & 3, vl = kv.second.cmd & 3;
            int64_t per = (int64_t)(32 >> vl) * (vn + 1) / 8;
            auto &c = cols[kv.first];
            for (uint32_t k = 0; k < n; k++)
                c.push_back(sl(kv.second.data, k * per, (k + 1) * per));
        }
        std::vector<PVert> vs;
        for (uint32_t k = 0; k < n; k++)
        {
            PVert v;
            for (uint32_t s = 0; s < 5; s++)
            {
                auto it = cols.find(s);
                if (it != cols.end())
                    v[s] = it->second[k];
            }
            vs.push_back(v);
        }
        if (bi == 0)
            out.insert(out.end(), vs.begin(), vs.end());
        else if (vs.size() > 2)
            out.insert(out.end(), vs.begin() + 2, vs.end());
    }
    return out;
}

struct Layout
{
    bool skinned;
    uint32_t batch;
    std::optional<uint32_t> stcycl;
    std::map<uint32_t, std::pair<uint32_t, uint32_t>> units; // slot -> (cmd, addrbits)
};

static const Bytes &vslot(const PVert &v, uint32_t s)
{
    if (s >= 5)
        raise(Exc::Index, "tuple index out of range");
    if (!v[s])
        raise(Exc::Attribute, "TypeError: sequence item: expected a bytes-like object, NoneType found");
    return *v[s];
}

static Bytes ps2_encode(const std::vector<PVert> &verts, const Layout &layout, int pad = 126)
{
    int64_t B = layout.batch;
    if (!layout.stcycl)
        raise(Exc::Attribute, "TypeError: stcycl None");
    uint32_t st = *layout.stcycl;
    auto &units = layout.units;
    std::vector<std::pair<size_t, size_t>> batches;
    int64_t i = 0, n = (int64_t)verts.size();
    while (true)
    {
        int64_t a = std::min(i, n), e = std::min(i + B, n);
        batches.push_back({(size_t)a, (size_t)std::max<int64_t>(0, e - a)});
        if (i + B >= n)
            break;
        i += B - 2;
    }
    std::vector<uint32_t> inl;
    for (auto &kv : units)
        if (!layout.skinned || kv.first != 4)
            inl.push_back(kv.first);
    auto payload = [&](size_t bi, size_t first, size_t len, bool last) {
        std::vector<uint32_t> w;
        for (uint32_t s : inl)
        {
            while (w.size() % 4)
                w.push_back(NOP);
            auto cu = units.at(s);
            w.push_back(NOP);
            w.push_back(STMOD0);
            w.push_back(st);
            w.push_back((cu.first << 24) | (((uint32_t)len & 0xFF) << 16) | cu.second);
            Bytes data;
            for (size_t k = 0; k < len; k++)
                data += vslot(verts[first + k], s);
            while (data.size() % 4)
                data.push_back('\0');
            for (size_t k = 0; k < data.size(); k += 4)
                w.push_back(u32(data, k));
        }
        while (w.size() % 4)
            w.push_back(NOP);
        w.push_back(0x04000000 | (uint32_t)len);
        w.push_back(bi == 0 ? MSCAL0 : MSCNT);
        w.push_back(last ? FLUSH : NOP);
        w.push_back(last ? FLUSH : NOP);
        return w;
    };
    std::vector<uint32_t> out;
    Bytes blob;
    if (layout.skinned)
    {
        int64_t refbase = 0;
        for (size_t bi = 0; bi < batches.size(); bi++)
            refbase += 3 + (int64_t)payload(bi, batches[bi].first, batches[bi].second, bi == batches.size() - 1).size() / 4;
        auto it4 = units.find(4);
        if (it4 == units.end())
            raise(Exc::Key, "4");
        uint32_t cmd = it4->second.first, ab = it4->second.second;
        for (size_t bi = 0; bi < batches.size(); bi++)
        {
            bool last = bi == batches.size() - 1;
            auto p = payload(bi, batches[bi].first, batches[bi].second, last);
            uint32_t len = (uint32_t)batches[bi].second;
            out.insert(out.end(), {0x30000000 | len, (uint32_t)(refbase + (int64_t)bi * (B - 2)), st, (cmd << 24) | ((len & 0xFF) << 16) | ab});
            out.insert(out.end(), {0x10000000, 0, 0, 0});
            out.insert(out.end(), {(last ? 0x60000000u : 0x10000000u) | (uint32_t)(p.size() / 4), 0, NOP, NOP});
            out.insert(out.end(), p.begin(), p.end());
        }
        for (uint32_t w : out)
            pu32(blob, w);
        for (auto &v : verts)
            blob += vslot(v, 4);
    }
    else
    {
        for (size_t bi = 0; bi < batches.size(); bi++)
        {
            auto p = payload(bi, batches[bi].first, batches[bi].second, bi == batches.size() - 1);
            out.insert(out.end(), p.begin(), p.end());
        }
        pu32(blob, 0x60000000 | (uint32_t)(out.size() / 4));
        pu32(blob, 0);
        pu32(blob, FLUSH);
        pu32(blob, FLUSH);
        for (uint32_t w : out)
            pu32(blob, w);
    }
    return blob + Bytes((size_t)pad, '\xe5');
}

static Layout ps2_layout_of(const Bytes &blob)
{
    Decoded d = ps2_decode(blob);
    if (d.batches.empty())
        raise(Exc::Index, "list index out of range");
    const PBatch &b0 = d.batches[0];
    Layout lay;
    size_t nw = blob.size() / 4;
    for (size_t k = 0; k < nw && (int64_t)k < 4 * d.q; k++)
    {
        uint32_t w = u32(blob, 4 * k);
        uint32_t cmd = (w >> 24) & 0x7F;
        if (cmd == 0x01 && !lay.stcycl)
            lay.stcycl = w;
        auto it = b0.find(w & 0x3FF);
        if ((cmd & 0x60) == 0x60 && it != b0.end() && !lay.units.count(w & 0x3FF) && ((w >> 16) & 0xFF) == it->second.num)
            lay.units[w & 0x3FF] = {cmd, w & 0xFFFF};
    }
    lay.skinned = d.refend > 0;
    lay.batch = unit_at(b0, 0).num;
    return lay;
}

// ---------------------------------------------------------------------------------------------- PSP meshes
struct LayPart
{
    char name; // w u c n p
    int64_t off, cnt, sz, kind;
};
static const int SIZES[4] = {0, 1, 2, 4};

static bool vtype_layout(uint32_t vt, std::vector<LayPart> &out, int64_t &stride)
{
    uint32_t tc = vt & 3, col = (vt >> 2) & 7, nrm = (vt >> 5) & 3, pos = (vt >> 7) & 3;
    uint32_t wt = (vt >> 9) & 3, nw = ((vt >> 14) & 7) + 1;
    out.clear();
    stride = 0;
    if (((vt >> 18) & 7) || (vt & (1u << 23)))
        return false;
    std::vector<std::tuple<char, int64_t, int64_t, int64_t>> parts;
    if (wt)
        parts.push_back({'w', SIZES[wt], nw, wt});
    if (tc)
        parts.push_back({'u', SIZES[tc], 2, tc});
    if (col)
    {
        if (col != 7)
            return false;
        parts.push_back({'c', 4, 1, 7});
    }
    if (nrm)
        parts.push_back({'n', SIZES[nrm], 3, nrm});
    if (pos)
        parts.push_back({'p', SIZES[pos], 3, pos});
    int64_t o = 0, big = 1;
    for (auto &p : parts)
    {
        char name = std::get<0>(p);
        int64_t sz = std::get<1>(p), cnt = std::get<2>(p), kind = std::get<3>(p);
        int64_t al = name == 'c' ? 4 : sz;
        o = (o + al - 1) / al * al;
        out.push_back({name, o, cnt, sz, kind});
        o += sz * cnt;
        big = std::max(big, al);
    }
    stride = (o + big - 1) / big * big;
    return true;
}

static std::vector<double> rd_vals(const Bytes &b, int64_t o, int64_t cnt, int64_t sz, int64_t kind, bool sign)
{
    std::vector<double> v;
    if (kind == 3)
    {
        need(b, o, 4 * cnt);
        for (int64_t i = 0; i < cnt; i++)
            v.push_back(f32(b, o + 4 * i));
    }
    else if (sz == 1)
    {
        need(b, o, cnt);
        for (int64_t i = 0; i < cnt; i++)
            v.push_back(sign ? (double)(int8_t)b[(size_t)(o + i)] : (double)(uint8_t)b[(size_t)(o + i)]);
    }
    else
    {
        need(b, o, 2 * cnt);
        for (int64_t i = 0; i < cnt; i++)
            v.push_back(sign ? (double)i16(b, o + 2 * i) : (double)u16(b, o + 2 * i));
    }
    return v;
}

struct MV
{
    int64_t k = 0;
    std::optional<std::vector<double>> p, uv, n, w;
    std::optional<Bytes> rgba;
    std::optional<std::vector<int64_t>> bones;
};
struct PMesh
{
    std::vector<MV> vs;
    int64_t nw;
    uint32_t vt;
};

static std::optional<std::vector<PMesh>> psp_meshes(const Bytes &nat, size_t nmeshes, std::optional<int64_t> nverts)
{
    if (u32(nat, 12) != 0x0A)
        return std::nullopt;
    int64_t data0 = 16;
    std::vector<std::array<uint32_t, 8>> recs;
    for (size_t i = 0; i < nmeshes; i++)
    {
        std::array<uint32_t, 8> r;
        need(nat, 24 + 32 * (int64_t)i, 32);
        for (int k = 0; k < 8; k++)
            r[k] = u32(nat, 24 + 32 * (int64_t)i + 4 * k);
        recs.push_back(r);
    }
    bool shared = false;
    int64_t sh_base = 0, sh_isz = 0;
    bool anyidx = false, allidx = true;
    std::set<uint32_t> vts;
    for (auto &r : recs)
    {
        bool ix = (r[4] >> 11) & 3;
        anyidx |= ix;
        allidx &= ix;
        vts.insert(r[4]);
    }
    if (anyidx)
    {
        if (!nverts || !allidx || vts.size() != 1)
            return std::nullopt;
        uint32_t ib = (recs[0][4] >> 11) & 3;
        if (ib != 1 && ib != 2)
            return std::nullopt;
        int64_t isz = ib;
        std::vector<LayPart> lay;
        int64_t stride;
        if (!vtype_layout(recs[0][4], lay, stride))
            return std::nullopt;
        int64_t iend = 0;
        bool first = true;
        for (auto &r : recs)
        {
            int64_t v = (int64_t)r[6] + (int64_t)r[5] * isz;
            if (first || v > iend)
                iend = v;
            first = false;
        }
        int64_t vbase = recs[0][2] != 0xFFFFFFFF ? (int64_t)recs[0][2] - *nverts * stride : floordiv(iend + 7, 8) * 8;
        if (vbase < iend || data0 + vbase + *nverts * stride > (int64_t)nat.size())
            return std::nullopt;
        shared = true;
        sh_base = vbase;
        sh_isz = isz;
    }
    std::vector<PMesh> out;
    for (size_t i = 0; i < nmeshes; i++)
    {
        auto &r = recs[i];
        uint32_t vt = r[4];
        int64_t cnt = r[5], off = r[7];
        std::vector<LayPart> lay;
        int64_t stride;
        if (!vtype_layout(vt, lay, stride))
            return std::nullopt;
        std::vector<int64_t> order;
        if (shared)
        {
            for (int64_t k = 0; k < cnt; k++)
            {
                int64_t o = data0 + r[6] + sh_isz * k;
                need(nat, data0 + r[6], cnt * sh_isz);
                order.push_back(sh_isz == 1 ? (int64_t)(uint8_t)nat[(size_t)o] : (int64_t)u16(nat, o));
            }
            if (order.empty())
                raise(Exc::Value, "max() arg is an empty sequence");
            if (*std::max_element(order.begin(), order.end()) >= *nverts)
                return std::nullopt;
            off = sh_base;
        }
        else
            for (int64_t k = 0; k < cnt; k++)
                order.push_back(k);
        if (r[3] == 3)
        {
            std::vector<int64_t> strip;
            for (int64_t t = 0; t + 2 < (int64_t)order.size(); t += 3)
            {
                int64_t a = order[t], b = order[t + 1], c = order[t + 2];
                if (!strip.empty())
                {
                    int64_t l = strip.back();
                    strip.push_back(l);
                    strip.push_back(a);
                    if (strip.size() % 2)
                        strip.push_back(a);
                }
                strip.push_back(a);
                strip.push_back(b);
                strip.push_back(c);
            }
            order = strip;
        }
        else if (r[3] != 4)
            return std::nullopt;
        PMesh pm;
        for (int64_t k : order)
        {
            int64_t o = data0 + off + stride * k;
            MV v;
            v.k = k;
            for (auto &lp : lay)
            {
                if (lp.name == 'c')
                    v.rgba = sl(nat, o + lp.off, o + lp.off + 4);
                else if (lp.name == 'w')
                    v.w = rd_vals(nat, o + lp.off, lp.cnt, lp.sz, lp.kind, false);
                else if (lp.name == 'u' && lp.kind != 3)
                {
                    auto x = rd_vals(nat, o + lp.off, lp.cnt, lp.sz, lp.kind, false);
                    for (auto &e : x)
                        e = e / (lp.sz == 1 ? 128.0 : 32768.0);
                    v.uv = x;
                }
                else if (lp.kind != 3)
                {
                    auto x = rd_vals(nat, o + lp.off, lp.cnt, lp.sz, lp.kind, true);
                    for (auto &e : x)
                        e = e / (lp.sz == 1 ? 127.0 : 32767.0);
                    (lp.name == 'u' ? v.uv : lp.name == 'n' ? v.n : v.p) = x;
                }
                else
                {
                    auto x = rd_vals(nat, o + lp.off, lp.cnt, lp.sz, lp.kind, true);
                    (lp.name == 'u' ? v.uv : lp.name == 'n' ? v.n : v.p) = x;
                }
            }
            pm.vs.push_back(std::move(v));
        }
        pm.nw = ((vt >> 9) & 3) ? ((vt >> 14) & 7) + 1 : 0;
        pm.vt = vt;
        out.push_back(std::move(pm));
    }
    if (shared && !((recs[0][4] >> 9) & 3) && recs[0][2] != 0xFFFFFFFF)
    {
        int64_t sb = data0 + recs[0][2];
        if (sb + 24 * *nverts <= (int64_t)nat.size())
        {
            std::vector<LayPart> lay;
            int64_t stride;
            vtype_layout(recs[0][4], lay, stride);
            const LayPart *pos = nullptr;
            for (auto &lp : lay)
                if (lp.name == 'p')
                {
                    pos = &lp;
                    break;
                }
            struct Skin
            {
                V3 p;
                std::vector<int64_t> w, b;
            };
            std::vector<Skin> skin;
            for (int64_t k = 0; k < *nverts; k++)
            {
                int64_t q = sb + 24 * k;
                Skin s;
                need(nat, q + 4, 12);
                s.p = {f32(nat, q + 4), f32(nat, q + 8), f32(nat, q + 12)};
                for (int j = 0; j < 4; j++)
                    s.w.push_back((uint8_t)nat[(size_t)(q + 16 + j)]);
                for (int j = 0; j < 4; j++)
                    s.b.push_back((uint8_t)nat[(size_t)(q + 20 + j)]);
                skin.push_back(s);
            }
            bool good = pos && pos->kind == 3;
            for (auto &pm : out)
                for (auto &v : pm.vs)
                {
                    if (!good)
                    {
                        good = false;
                        break;
                    }
                    if (v.k < 0 || v.k >= (int64_t)skin.size())
                        raise(Exc::Index, "list index out of range");
                    auto &s = skin[(size_t)v.k];
                    if (!v.p)
                        raise(Exc::Key, "p");
                    size_t nn = std::min<size_t>(3, v.p->size());
                    if (nn == 0)
                        raise(Exc::Value, "max() arg is an empty sequence");
                    double mx = std::fabs(s.p[0] - (*v.p)[0]);
                    for (size_t j = 1; j < nn; j++)
                        mx = std::max(mx, std::fabs(s.p[j] - (*v.p)[j]));
                    int64_t sw = s.w[0] + s.w[1] + s.w[2] + s.w[3];
                    if (mx > 1e-5 || !(sw == 254 || sw == 255 || sw == 256))
                    {
                        good = false;
                        break;
                    }
                }
            if (good)
            {
                for (auto &pm : out)
                {
                    for (auto &v : pm.vs)
                    {
                        auto &s = skin[(size_t)v.k];
                        v.w = std::vector<double>(s.w.begin(), s.w.end());
                        v.bones = s.b;
                    }
                    pm.nw = 4;
                }
            }
        }
    }
    return out;
}

struct PspSkin
{
    int64_t nb;
    std::vector<std::array<double, 16>> inv;
    std::vector<std::vector<int64_t>> pal;
};
static std::optional<PspSkin> psp_skin(const Bytes &sk)
{
    Bytes b = sl_from(sk, 12);
    if (u32(b, 0) != 10)
        return std::nullopt;
    PspSkin s;
    s.nb = at(b, 4);
    for (int64_t i = 0; i < s.nb; i++)
    {
        std::array<double, 16> m;
        need(b, 8 + 64 * i, 64);
        for (int k = 0; k < 16; k++)
            m[k] = f32(b, 8 + 64 * i + 4 * k);
        s.inv.push_back(m);
    }
    int64_t o0 = 8 + 64 * s.nb, o = 0;
    int32_t nm = 0, nr = 0;
    bool ok = false;
    for (int extra : {20, 16, 24, 12})
    {
        o = o0 + extra;
        if (o + 12 > (int64_t)b.size())
            continue;
        nm = i32(b, o + 4);
        nr = i32(b, o + 8);
        if (0 <= nm && nm < 256 && 0 <= nr && nr < 256 && o + 12 + (nm ? s.nb + 2 * (nm + nr) : 0) == (int64_t)b.size())
        {
            ok = true;
            break;
        }
    }
    if (!ok)
        return std::nullopt;
    o += 12;
    if (nm)
    {
        o += s.nb;
        std::vector<std::pair<int64_t, int64_t>> rc, rle;
        for (int i = 0; i < nm; i++)
            rc.push_back({at(b, o + 2 * i), at(b, o + 2 * i + 1)});
        o += 2 * nm;
        for (int i = 0; i < nr; i++)
            rle.push_back({at(b, o + 2 * i), at(b, o + 2 * i + 1)});
        for (auto &ss : rc)
        {
            std::vector<int64_t> p;
            for (int64_t q = ss.first; q < ss.first + ss.second && q < (int64_t)rle.size(); q++)
                for (int64_t j = 0; j < rle[(size_t)q].second; j++)
                    p.push_back(rle[(size_t)q].first + j);
            s.pal.push_back(p);
        }
    }
    return s;
}

// ---------------------------------------------------------------------------------------------- clumps
static std::vector<std::pair<uint32_t, uint32_t>> atomics(const NP &clump)
{
    std::vector<std::pair<uint32_t, uint32_t>> out;
    for (auto &a : kids_of(clump))
        if (R(a).cid == 0x14)
        {
            const Bytes &d = R(a->find(0x01)).data;
            need(d, 0, 8);
            out.push_back({u32(d, 0), u32(d, 4)});
        }
    return out;
}

static std::vector<NP> geoms(const NP &clump)
{
    std::vector<NP> out;
    for (auto &k : kids_of(R(clump).find(0x1A)))
        if (R(k).cid == 0x0F)
            out.push_back(k);
    return out;
}

// geo_models._sphere (port 4429): a geometry's bounding sphere (x, y, z, r) from its first morph target, or none
static std::optional<std::array<double, 4>> sphere_of(const NP &g)
{
    try
    {
        const Bytes &st = R(R(g).find(0x01)).data;
        need(st, 0, 16);
        uint32_t fmt = u32(st, 0), ntri = u32(st, 4), nv = u32(st, 8);
        int64_t o = 16;
        if (!(fmt & 0x01000000)) // not native: prelight, texture coordinates and triangles first
        {
            if (fmt & 8)
                o += 4 * (int64_t)nv;
            int64_t ntex = (fmt >> 16) & 0xFF;
            if (!ntex)
                ntex = (fmt & 0x80) ? 2 : ((fmt & 4) ? 1 : 0);
            o += 8 * (int64_t)nv * ntex + 8 * (int64_t)ntri;
        }
        if (o + 16 > (int64_t)st.size())
            raise(Exc::Struct, "unpack_from requires a buffer of at least " + std::to_string(o + 16) + " bytes");
        return std::array<double, 4>{f32(st, o), f32(st, o + 4), f32(st, o + 8), f32(st, o + 12)};
    }
    catch (PyError &e)
    {
        if (!is(e, {Exc::Struct, Exc::Attribute}))
            throw;
        return std::nullopt;
    }
}

// geo_models._pairs: (PS2 geometry, PSP geometry) index pairs: atomics on the same frame, in their order there.
// Port 4429: where several atomics share a frame, by their bounding spheres (nearest centre and size) when both
// have them (Ariel: both geometries on frame 0, stored the other way round on the PSP)
static std::vector<std::pair<uint32_t, uint32_t>> pairs_of(const NP &c2, const NP &c1)
{
    std::map<uint32_t, std::vector<uint32_t>> left;
    for (auto &fg : atomics(c1))
        left[fg.first].push_back(fg.second);
    std::vector<uint32_t> order; // mine's frames in first-seen order (a dict)
    std::map<uint32_t, std::vector<uint32_t>> mine;
    const auto a2 = atomics(c2);
    for (auto &fg : a2)
    {
        if (!mine.count(fg.first))
            order.push_back(fg.first);
        mine[fg.first].push_back(fg.second);
    }
    const auto g2s = geoms(c2), g1s = geoms(c1);
    std::map<uint32_t, std::optional<std::array<double, 4>>> sph2, sph1;
    for (uint32_t fi : order)
        for (uint32_t gi : mine[fi])
            sph2[gi] = gi < g2s.size() ? sphere_of(g2s[gi]) : std::nullopt;
    for (auto &kv : left)
        for (uint32_t gj : kv.second)
            sph1[gj] = gj < g1s.size() ? sphere_of(g1s[gj]) : std::nullopt;
    std::map<uint32_t, uint32_t> chosen;
    for (uint32_t fi : order)
    {
        const auto &gis = mine[fi];
        auto lt = left.find(fi);
        std::vector<uint32_t> cand = lt == left.end() ? std::vector<uint32_t>{} : lt->second;
        if (!(gis.size() > 1 && cand.size() > 1))
            continue;
        bool ok = true;
        for (uint32_t g : gis)
            ok = ok && sph2[g].has_value();
        for (uint32_t g : cand)
            ok = ok && sph1[g].has_value();
        if (!ok)
            continue;
        struct T
        {
            double c;
            uint32_t a, b;
        };
        std::vector<T> todo;
        for (uint32_t a : gis)
            for (uint32_t b : cand)
            {
                const auto &p = *sph2[a], &q = *sph1[b];
                PySum sm;
                for (int j = 0; j < 3; j++)
                {
                    double d = p[j] - q[j];
                    sm.add(d * d); // ** 2
                }
                todo.push_back({std::pow(sm.get(), 0.5) + std::fabs(p[3] - q[3]), a, b});
            }
        std::stable_sort(todo.begin(), todo.end(), [](const T &x, const T &y)
                         {
                             if (x.c != y.c)
                                 return x.c < y.c;
                             if (x.a != y.a)
                                 return x.a < y.a;
                             return x.b < y.b;
                         });
        std::set<uint32_t> used_a, used_b;
        for (auto &t : todo)
        {
            if (used_a.count(t.a) || used_b.count(t.b))
                continue;
            chosen[t.a] = t.b;
            used_a.insert(t.a);
            used_b.insert(t.b);
        }
    }
    std::vector<std::pair<uint32_t, uint32_t>> out;
    for (auto &fg : a2)
    {
        auto ch = chosen.find(fg.second);
        auto it = left.find(fg.first);
        if (ch != chosen.end())
        {
            if (it != left.end())
            {
                auto f = std::find(it->second.begin(), it->second.end(), ch->second);
                if (f != it->second.end())
                {
                    it->second.erase(f);
                    out.push_back({fg.second, ch->second});
                }
            }
        }
        else if (it != left.end() && !it->second.empty())
        {
            out.push_back({fg.second, it->second.front()});
            it->second.erase(it->second.begin());
        }
    }
    return out;
}


struct Ps2Skin
{
    int64_t nb;
    std::vector<std::array<double, 16>> inv;
};
static std::optional<Ps2Skin> ps2_skin(const Bytes &sk)
{
    Bytes b = sl_from(sk, 12);
    if (u32(b, 0) != 4)
        return std::nullopt;
    Ps2Skin s;
    s.nb = at(b, 4);
    int64_t nu = at(b, 5);
    at(b, 6);
    for (int64_t i = 0; i < s.nb; i++)
    {
        std::array<double, 16> m;
        need(b, 8 + nu + 64 * i, 64);
        for (int k = 0; k < 16; k++)
            m[k] = f32(b, 8 + nu + 64 * i + 4 * k);
        s.inv.push_back(m);
    }
    return s;
}

static uint32_t frames_of(const NP &clump) { return u32(R(R(R(clump).find(0x0E)).find(0x01)).data, 0); }

static Bytes ps2_skin_chunk(const Bytes &head12, const std::vector<std::array<double, 16>> &inv, const std::vector<int64_t> &used,
                            int64_t nweights, const std::array<int64_t, 4> &counts)
{
    if (inv.size() > 255 || used.size() > 255 || nweights > 255)
        raise(Exc::Struct, "ubyte format requires 0 <= number <= 255");
    Bytes body;
    pu32(body, 4);
    body.push_back((char)inv.size());
    body.push_back((char)used.size());
    body.push_back((char)nweights);
    body.push_back(0);
    for (int64_t u : used)
    {
        if (u < 0 || u > 255)
            raise(Exc::Value, "bytes must be in range(0, 256)");
        body.push_back((char)u);
    }
    for (auto &m : inv)
        for (double x : m)
            pk_f(body, x);
    for (int k = 0; k < 4; k++)
        pu32(body, (uint32_t)counts[k]);
    for (int k = 0; k < 3; k++)
        pi32(body, 0);
    Bytes h;
    pu32(h, 0x01);
    pu32(h, (uint32_t)body.size());
    pu32(h, u32(head12, 8));
    return h + body;
}

static Mat mm(const Mat &a, const Mat &b)
{
    Mat o;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
        {
            double v[4];
            for (int k = 0; k < 4; k++)
                v[k] = a[i][k] * b[k][j];
            o[i][j] = psum4(v, 4);
        }
    return o;
}

static std::optional<Mat> affine_inv(const Mat &m)
{
    double a[3][3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a[i][j] = m[i][j];
    double det = (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
                  a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]));
    if (std::fabs(det) < 1e-12)
        return std::nullopt;
    double c[3][3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            c[i][j] = (a[(j + 1) % 3][(i + 1) % 3] * a[(j + 2) % 3][(i + 2) % 3] - a[(j + 1) % 3][(i + 2) % 3] * a[(j + 2) % 3][(i + 1) % 3]) / det;
    double t[3];
    for (int j = 0; j < 3; j++)
    {
        double v[3];
        for (int k = 0; k < 3; k++)
            v[k] = m[3][k] * c[k][j];
        t[j] = -psum4(v, 3);
    }
    Mat o;
    for (int i = 0; i < 3; i++)
        o[i] = {c[i][0], c[i][1], c[i][2], 0.0};
    o[3] = {t[0], t[1], t[2], 1.0};
    return o;
}

static std::vector<double> xf_point(const std::vector<double> &p, const Mat &m)
{
    std::vector<double> o;
    for (int j = 0; j < 3; j++)
    {
        double v[3];
        for (int k = 0; k < 3; k++)
            v[k] = p.at(k) * m[k][j];
        o.push_back(psum4(v, 3) + m[3][j]);
    }
    return o;
}

// geo_models._extent4440 (port 4440): the largest side of a geometry's vertex box (PS2 native, PSP native or plain),
// its vertices moved by m (its frame's rest-pose world matrix) first when given, or none. The size 4430 / 4436
// compare (the header spheres are worked out differently on the two discs: 40 items of the same size were shrunk)
// port 8304: a geometry's vertex box (lo x, y, z, hi x, y, z), its vertices moved by m first when given, or none:
// extent4440's points (4440's size is its largest side)
static std::optional<std::array<double, 6>> box8304(const NP &g, const Mat *m)
{
    std::vector<std::vector<double>> pts;
    try
    {
        const Bytes &st = R(R(g).find(0x01)).data;
        need(st, 0, 16);
        uint32_t fmt = u32(st, 0), ntri = u32(st, 4), nv = u32(st, 8), nmt = u32(st, 12);
        NP e = R(g).find(0x03);
        NP nat = e ? e->find(0x510) : nullptr;
        if ((fmt & 0x01000000) && nat && nat->data.size() >= 16)
        {
            if (u32(nat->data, 12) == 0x0A) // PSP
            {
                const Bytes &d50e = R(e->find(0x50E)).data;
                need(d50e, 4, 4);
                uint32_t nm = u32(d50e, 4);
                auto ms = psp_meshes(nat->data, nm, (int64_t)nv);
                if (ms)
                    for (auto &mesh : *ms)
                        for (auto &v : mesh.vs)
                        {
                            if (!v.p)
                                return std::nullopt; // tuple(None): TypeError
                            pts.push_back(*v.p);
                        }
            }
            else // PS2
                for (auto &fb : ps2_meshes_of(nat->data))
                    for (auto &v : ps2_vertices(ps2_decode(fb.second).batches))
                        if (v[0] && v[0]->size() >= 12)
                            pts.push_back({f32(*v[0], 0), f32(*v[0], 4), f32(*v[0], 8)});
        }
        else if (!(fmt & 0x01000000) && nmt)
        {
            int64_t o = 16;
            if (fmt & 8)
                o += 4 * (int64_t)nv;
            int64_t ntex = (fmt >> 16) & 0xFF;
            if (!ntex)
                ntex = (fmt & 0x80) ? 2 : ((fmt & 4) ? 1 : 0);
            o += 8 * (int64_t)nv * ntex + 8 * (int64_t)ntri + 16;
            need(st, o, 4);
            if (u32(st, o))
            {
                need(st, o + 8, 12 * (int64_t)nv);
                for (int64_t i = 0; i < (int64_t)nv; i++)
                    pts.push_back({f32(st, o + 8 + 12 * i), f32(st, o + 12 + 12 * i), f32(st, o + 16 + 12 * i)});
            }
        }
    }
    catch (PyError &ex)
    {
        if (!is(ex, {Exc::Struct, Exc::Attribute, Exc::Index, Exc::Key, Exc::Value, Exc::Assertion}))
            throw;
        return std::nullopt;
    }
    catch (std::out_of_range &)
    {
        return std::nullopt; // an IndexError
    }
    if (pts.empty())
        return std::nullopt;
    if (m)
        for (auto &p : pts)
            p = xf_point(p, *m);
    std::array<double, 6> bx{};
    for (int j = 0; j < 3; j++)
    {
        double hi = pts[0].at(j), lo = pts[0].at(j); // max() / min(): the first, then only a bigger / smaller one
        for (size_t i = 1; i < pts.size(); i++)
        {
            double x = pts[i].at(j);
            if (x > hi)
                hi = x;
            if (x < lo)
                lo = x;
        }
        bx[(size_t)j] = lo;
        bx[(size_t)j + 3] = hi;
    }
    return bx;
}

static std::optional<double> extent4440(const NP &g, const Mat *m)
{
    auto bx = box8304(g, m); // port 8304: the box's points, the same largest side
    if (!bx)
        return std::nullopt;
    double best = 0.0;
    for (int j = 0; j < 3; j++)
    {
        double side = (*bx)[(size_t)j + 3] - (*bx)[(size_t)j];
        if (j == 0 || side > best)
            best = side;
    }
    return best;
}

static std::vector<double> xf_normal(const std::vector<double> &n, const Mat &m)
{
    double v[3];
    for (int j = 0; j < 3; j++)
    {
        double t[3];
        for (int k = 0; k < 3; k++)
            t[k] = n.at(k) * m[k][j];
        v[j] = psum4(t, 3);
    }
    double sq[3] = {v[0] * v[0], v[1] * v[1], v[2] * v[2]};
    double ln = pw(psum4(sq, 3), 0.5);
    if (ln > 1e-9)
        return {v[0] / ln, v[1] / ln, v[2] / ln};
    return n;
}

struct GeoOpts
{
    const std::vector<std::array<double, 16>> *inv = nullptr;
    bool full = false;
    std::optional<int64_t> single_bone;
    const std::vector<std::optional<int64_t>> *bone_map = nullptr;
    const Mat *xform = nullptr;
    // port 8304: per PSP bone (the skin's own numbering): a skinned vertex is moved by its bones' matrices (weighted)
    // from the PSP's bind pose onto the PS2's, so it keeps its place on each bone with the PS2's skin
    const std::vector<std::optional<Mat>> *refit = nullptr;
};

static int64_t py_index(int64_t i, size_t n) // a list index (negative from the end; IndexError)
{
    if (i < 0)
        i += (int64_t)n;
    if (i < 0 || i >= (int64_t)n)
        raise(Exc::Index, "list index out of range");
    return i;
}

static bool convert_geometry(const NP &g2, const NP &g1, const Log &log, const Bytes &name, const GeoOpts &o)
{
    NP e2 = R(g2).find(0x03), e1 = R(g1).find(0x03);
    NP n2 = R(e2).find(0x510), n1 = R(e1).find(0x510);
    if (!n2 || !n1)
    {
        log("  " + name + ": not converted (no native mesh on both)");
        return false;
    }
    const Bytes &bm1 = R(e1->find(0x50E)).data;
    uint32_t nm1 = u32(bm1, 4);
    std::vector<std::pair<uint32_t, uint32_t>> mats1;
    for (uint32_t i = 0; i < nm1; i++)
    {
        need(bm1, 12 + 8 * (int64_t)i, 8);
        mats1.push_back({u32(bm1, 12 + 8 * i), u32(bm1, 16 + 8 * i)});
    }
    auto msr = psp_meshes(n1->data, nm1, (int64_t)u32(R(g1->find(0x01)).data, 8));
    if (!msr)
    {
        log("  " + name + ": a PSP mesh with a vertex type not read, kept the PS2's");
        return false;
    }
    auto &ms = *msr;
    if (o.xform)
        for (auto &pm : ms)
            for (auto &v : pm.vs)
            {
                if (v.p)
                    v.p = xf_point(*v.p, *o.xform);
                if (v.n)
                    v.n = xf_normal(*v.n, *o.xform);
            }
    auto old = ps2_meshes_of(n2->data);
    if (old.empty())
    {
        log("  " + name + ": not converted (no PS2 mesh to copy the layout from)");
        return false;
    }
    Layout lay = ps2_layout_of(old[0].second);
    uint32_t flags0 = old[0].first;
    NP sk2 = e2->find(0x116), sk1 = e1->find(0x116);
    bool skinned = lay.skinned;
    if (o.full && skinned != (bool)sk1)
        return false;
    if (skinned && (!sk2 || !sk1))
        return false;
    std::optional<std::vector<std::vector<int64_t>>> pal;
    std::optional<PspSkin> s1;
    std::optional<Ps2Skin> s2;
    if (skinned)
    {
        s1 = psp_skin(sk1->data);
        s2 = ps2_skin(sk2->data);
        if (!s1 || !s2)
            return false;
        pal = s1->pal;
        bool nown = true;
        for (auto &pm : ms)
            if (pm.nw)
                nown = false;
        if (o.single_bone && pal->empty() && nown)
        {
            for (auto &pm : ms)
            {
                for (auto &v : pm.vs)
                    v.w = std::vector<double>{1};
                pm.nw = 1;
            }
            pal = std::vector<std::vector<int64_t>>(ms.size(), std::vector<int64_t>{*o.single_bone});
        }
        if (!o.full)
        {
            std::set<int64_t> bones;
            for (size_t mi = 0; mi < ms.size(); mi++)
                for (auto &v : ms[mi].vs)
                    if (v.w)
                        for (size_t k = 0; k < v.w->size(); k++)
                            if ((*v.w)[k] != 0 && mi < pal->size() && k < (*pal)[mi].size())
                                bones.insert((*pal)[mi][k]);
            for (int64_t b : bones)
            {
                if (b >= (int64_t)s2->inv.size())
                    return false;
                auto &x1 = s1->inv.at((size_t)py_index(b, s1->inv.size()));
                auto &x2 = s2->inv[(size_t)py_index(b, s2->inv.size())];
                double mx = 0;
                bool first = true;
                for (int k = 0; k < 16; k++)
                {
                    double d = std::fabs(x1[k] - x2[k]) / std::max(1.0, std::fabs(x1[k]));
                    if (first || d > mx)
                        mx = d;
                    first = false;
                }
                if (mx > 0.01)
                {
                    log(fmt("  %s: bone %lld's bind pose differs from the PS2's, kept the PS2's mesh", name.c_str(), (long long)b));
                    return false;
                }
            }
        }
        bool allb = !ms.empty();
        for (auto &pm : ms)
            if (pm.vs.empty() || !pm.vs[0].bones)
                allb = false;
        if (allb)
            pal.reset();
        else if (pal->size() != nm1)
        {
            pal.reset();
            bool many = false;
            for (auto &pm : ms)
                if (pm.nw > 1)
                    many = true;
            if (nm1 > 1 || many)
                return false;
        }
    }
    auto pv = ps2_vertices(ps2_decode(old[0].second).batches);
    if (pv.empty())
        raise(Exc::Index, "list index out of range");
    std::optional<Bytes> rgba = pv[0][2];
    std::vector<int64_t> used;
    std::array<int64_t, 4> counts = {0, 0, 0, 0};
    int64_t maxw = 1;
    std::map<int64_t, int64_t> seen_bone;
    std::set<std::pair<Bytes, Bytes>> seen_key;
    std::vector<std::pair<uint32_t, Bytes>> blobs;
    for (size_t mi = 0; mi < ms.size(); mi++)
    {
        auto &pm = ms[mi];
        if (pm.vs.empty() || !pm.vs[0].p)
            return false;
        if (lay.units.count(3) && !pm.vs[0].n && !o.full)
            return false;
        if (skinned && !pm.nw)
            return false;
        std::vector<PVert> out;
        for (auto &v : pm.vs)
        {
            if (!v.p)
                raise(Exc::Key, "p");
            std::vector<double> pos = *v.p; // port 8304: moved onto the PS2's bind pose when o.refit
            std::optional<std::vector<double>> vn = v.n;
            if (o.refit && skinned && v.w && pos.size() == 3)
            {
                std::vector<std::pair<double, int64_t>> rw;
                for (size_t k = 0; k < v.w->size(); k++)
                    if ((*v.w)[k] != 0)
                        rw.push_back({(*v.w)[k], (int64_t)k});
                std::sort(rw.begin(), rw.end(), [](const auto &x, const auto &y) { return y < x; });
                if (rw.size() > 4)
                    rw.resize(4);
                double tot = 0.0;
                for (auto &x : rw)
                    tot += x.first;
                if (tot == 0.0)
                    tot = 1.0;
                double ap[3] = {0.0, 0.0, 0.0}, an[3] = {0.0, 0.0, 0.0};
                for (auto &xk : rw)
                {
                    int64_t k = xk.second, bone;
                    if (v.bones)
                        bone = (*v.bones)[(size_t)py_index(k, v.bones->size())];
                    else if (pal && !pal->empty() && k < (int64_t)(*pal)[(size_t)py_index((int64_t)mi, pal->size())].size())
                        bone = (*pal)[mi][(size_t)k];
                    else if (pal && !pal->empty() && !(*pal)[(size_t)py_index((int64_t)mi, pal->size())].empty())
                        bone = (*pal)[mi][0];
                    else
                        bone = 0;
                    const Mat *M = (bone >= 0 && bone < (int64_t)o.refit->size() && (*o.refit)[(size_t)bone])
                                       ? &*(*o.refit)[(size_t)bone]
                                       : nullptr;
                    double f = xk.first / tot;
                    auto q = M ? xf_point(*v.p, *M) : *v.p;
                    for (int j = 0; j < 3; j++)
                        ap[j] += q.at((size_t)j) * f;
                    if (v.n && v.n->size() == 3)
                    {
                        auto nq = M ? xf_normal(*v.n, *M) : *v.n;
                        for (int j = 0; j < 3; j++)
                            an[j] += nq.at((size_t)j) * f;
                    }
                }
                pos = {ap[0], ap[1], ap[2]};
                if (v.n && v.n->size() == 3)
                {
                    double ln = std::sqrt(an[0] * an[0] + an[1] * an[1] + an[2] * an[2]);
                    if (ln > 1e-9)
                        vn = std::vector<double>{an[0] / ln, an[1] / ln, an[2] / ln};
                }
            }
            std::vector<double> uv = v.uv ? *v.uv : std::vector<double>{0.0, 0.0};
            std::vector<double> nrm = vn ? *vn : std::vector<double>{0.0, 0.0, 0.0};
            if (pos.size() != 3 || uv.size() != 2)
                raise(Exc::Struct, "pack expected 3 items");
            PVert a;
            Bytes p3, u2, nb;
            for (double x : pos)
                pk_f(p3, x);

            for (double x : uv)
                pk_f(u2, x);
            for (double x : nrm)
            {
                int64_t r = (x == x) ? py_round(x * 127) : 0;
                r = std::max<int64_t>(-127, std::min<int64_t>(127, r));
                nb.push_back((char)(r & 0xFF));
            }
            a[0] = p3;
            a[1] = u2;
            a[2] = rgba;
            a[3] = nb;
            if (skinned)
            {
                if (!v.w)
                    raise(Exc::Key, "w");
                std::vector<std::pair<double, int64_t>> ws;
                for (size_t k = 0; k < v.w->size(); k++)
                    if ((*v.w)[k] != 0)
                        ws.push_back({(*v.w)[k], (int64_t)k});
                std::sort(ws.begin(), ws.end(), [](const auto &x, const auto &y) { return y < x; });
                if (ws.size() > 4)
                    ws.resize(4);
                PySum ts;
                for (auto &x : ws)
                    ts.add(x.first);
                double tot = ts.get();
                if (tot == 0.0)
                    tot = 1.0;
                std::vector<uint32_t> words;
                for (auto &xk : ws)
                {
                    int64_t k = xk.second, bone;
                    if (v.bones)
                        bone = (*v.bones)[(size_t)py_index(k, v.bones->size())];
                    else if (pal && !pal->empty() && k < (int64_t)(*pal)[(size_t)py_index((int64_t)mi, pal->size())].size())
                        bone = (*pal)[mi][(size_t)k];
                    else if (pal && !pal->empty() && !(*pal)[(size_t)py_index((int64_t)mi, pal->size())].empty())
                        bone = (*pal)[mi][0];
                    else
                        bone = 0;
                    if (o.bone_map)
                    {
                        if (bone >= (int64_t)o.bone_map->size() || !(*o.bone_map)[(size_t)py_index(bone, o.bone_map->size())])
                        {
                            log(fmt("  %s: not converted (a vertex on PSP bone %lld, which the PS2's skeleton lacks)", name.c_str(),
                                    (long long)bone));
                            return false;
                        }
                        bone = *(*o.bone_map)[(size_t)py_index(bone, o.bone_map->size())];
                    }
                    if (!seen_bone.count(bone))
                    {
                        seen_bone[bone] = (int64_t)used.size();
                        used.push_back(bone);
                    }
                    uint32_t code = bone ? (uint32_t)((bone + 1) << 2) : 0;
                    words.push_back((f32bits(xk.first / tot) & ~0x3FFu) | code);
                }
                while (words.size() < 4)
                    words.push_back(0);
                Bytes wb;
                for (uint32_t w : words)
                    pu32(wb, w);
                a[4] = wb;
                auto key = std::make_pair(*a[0], wb);
                if (!seen_key.count(key))
                {
                    seen_key.insert(key);
                    counts[(size_t)py_index((int64_t)ws.size() - 1, 4)] += 1;
                }
                maxw = std::max(maxw, (int64_t)ws.size());
            }
            out.push_back(a);
        }
        blobs.push_back({flags0, ps2_encode(out, lay)});
    }
    Bytes inner;
    pu32(inner, 4);
    for (auto &fb : blobs)
    {
        pu32(inner, (uint32_t)fb.second.size());
        pu32(inner, fb.first);
        inner += fb.second;
    }
    {
        Bytes h;
        pu32(h, 0x01);
        pu32(h, (uint32_t)inner.size());
        pu32(h, u32(n2->data, 8));
        n2->data = h + inner;
    }
    NP bm2 = e2->find(0x50E);
    uint32_t bmf = u32(R(bm2).data, 0);
    {
        Bytes d;
        pu32(d, bmf);
        pu32(d, nm1);
        int64_t tot = 0;
        for (auto &cm : mats1)
            tot += cm.first;
        pu32(d, (uint32_t)tot);
        for (auto &cm : mats1)
        {
            pu32(d, cm.first);
            pu32(d, cm.second);
        }
        R(e2->find(0x50E)).data = d;
    }
    NP gs2 = g2->find(0x01);
    Bytes st2 = R(gs2).data;
    const Bytes &st1 = R(g1->find(0x01)).data;
    {
        Bytes a = sl(st1, 4, 12);
        int64_t n = (int64_t)st2.size();
        int64_t s_ = std::min<int64_t>(4, n), e_ = std::min<int64_t>(12, n);
        st2.replace((size_t)s_, (size_t)(e_ - s_), a);
        a = sl(st1, 16, 32);
        n = (int64_t)st2.size();
        s_ = std::min<int64_t>(16, n);
        e_ = std::min<int64_t>(32, n);
        st2.replace((size_t)s_, (size_t)(e_ - s_), a);
    }
    if (o.xform)
    {
        need(st2, 16, 16);
        double sx = f32(st2, 16), sy = f32(st2, 20), sz = f32(st2, 24), sr = f32(st2, 28);
        double sc = 0;
        for (int r = 0; r < 3; r++)
        {
            double sq[3] = {(*o.xform)[r][0] * (*o.xform)[r][0], (*o.xform)[r][1] * (*o.xform)[r][1], (*o.xform)[r][2] * (*o.xform)[r][2]};
            double v = pw(psum4(sq, 3), 0.5);
            if (r == 0 || v > sc)
                sc = v;
        }
        auto pnt = xf_point({sx, sy, sz}, *o.xform);
        Bytes nv;
        for (double x : pnt)
            pk_f(nv, x);
        pk_f(nv, sr * sc);
        st2.replace(16, 16, nv);
    }
    gs2->data = st2;
    g2->kids[g2->index_of(0x08)] = g1->find(0x08);
    if (skinned)
    {
        auto ps = ps2_skin(sk2->data);
        e2->kids[e2->index_of(0x116)]->data =
            ps2_skin_chunk(sl(sk2->data, 0, 12), o.inv ? *o.inv : (ps ? ps->inv : (raise(Exc::Attribute, "'NoneType' object is not subscriptable"), ps->inv)), used, maxw, counts);
    }
    NP b1 = e1->find(0x1101);
    if (b1 && e2->find(0x1101))
        e2->find(0x1101)->data = b1->data;
    return true;
}

static std::optional<Bytes> same_skeleton(const NP &c2, const NP &c1)
{
    if (frames_of(c2) != frames_of(c1))
        return Bytes("frames");
    for (auto &g2 : geoms(c2))
    {
        NP sk2 = R(R(g2).find(0x03)).find(0x116);
        if (!sk2)
            continue;
        auto s2 = ps2_skin(sk2->data);
        for (auto &g1 : geoms(c1))
        {
            NP sk1 = R(R(g1).find(0x03)).find(0x116);
            if (!sk1)
                continue;
            auto s1 = psp_skin(sk1->data);
            if (!s1 || !s2)
                return Bytes("skin not read");
            if (s1->nb != s2->nb)
                return Bytes("bones");
            return std::nullopt;
        }
    }
    return std::nullopt;
}

static std::vector<Mat> bind_worlds(const NP &clump)
{
    const Bytes &st = R(R(R(clump).find(0x0E)).find(0x01)).data;
    uint32_t n = u32(st, 0);
    std::vector<Mat> out;
    for (uint32_t k = 0; k < n; k++)
    {
        int64_t o = 4 + 56 * (int64_t)k;
        need(st, o, 52);
        double v[12];
        for (int i = 0; i < 12; i++)
            v[i] = f32(st, o + 4 * i);
        int32_t par = i32(st, o + 48);
        Mat m;
        m[0] = {v[0], v[1], v[2], 0.0};
        m[1] = {v[3], v[4], v[5], 0.0};
        m[2] = {v[6], v[7], v[8], 0.0};
        m[3] = {v[9], v[10], v[11], 1.0};
        out.push_back((0 <= par && par < (int32_t)k) ? mm(m, out[(size_t)par]) : m);
    }
    return out;
}

static double mat_diff(const Mat &a, const Mat &b)
{
    double mx = 0;
    bool first = true;
    for (int r = 0; r < 4; r++)
        for (int q = 0; q < 3; q++)
        {
            double d = std::fabs(a[r][q] - b[r][q]);
            if (first || d > mx)
                mx = d;
            first = false;
        }
    return mx;
}

static std::pair<Bytes, bool> convert_clump(const Bytes &rw2, const Bytes &rw1, const Log &log, const Bytes &name)
{
    NP c2 = Node::parse1(rw2, true), c1 = Node::parse1(rw1, true);
    if (c2->cid != 0x10 || c1->cid != 0x10)
        return {"not a clump", false};
    if (auto why = same_skeleton(c2, c1))
        return {"other skeleton (" + *why + ")", false};
    auto g2s = geoms(c2), g1s = geoms(c1);
    int done = 0;
    auto fw2 = bind_worlds(c2), fw1 = bind_worlds(c1);
    std::map<uint32_t, uint32_t> fr_of2, fr_of1;
    for (auto &fg : atomics(c2))
        fr_of2[fg.second] = fg.first;
    for (auto &fg : atomics(c1))
        fr_of1[fg.second] = fg.first;
    for (auto &pr : pairs_of(c2, c1))
    {
        uint32_t gi = pr.first, gj = pr.second;
        if (gi >= g2s.size() || gj >= g1s.size())
            continue;
        std::optional<Mat> xf;
        auto f2 = fr_of2.find(gi), f1 = fr_of1.find(gj);
        if (f2 == fr_of2.end() || f1 == fr_of1.end())
            raise(Exc::Key, "frame");
        const Mat &w2 = fw2.at((size_t)py_index(f2->second, fw2.size()));
        const Mat &w1 = fw1.at((size_t)py_index(f1->second, fw1.size()));
        if (!R(R(g1s[gj]).find(0x03)).find(0x116) && mat_diff(w1, w2) > 1e-4)
        {
            auto i2 = affine_inv(w2);
            if (!i2)
                continue;
            xf = mm(w1, *i2);
        }
        // port 4430: a rigid item mesh another size than the PS2's (the Flauros pieces half, the theatre lever two
        // thirds; the PSP game scales them back in its entities, but the zones keep the PS2's) is scaled about its
        // origin to the PS2's bounding sphere radius
        if (name.compare(0, 18, "cinventoryitemdef.") == 0 && !R(R(g1s[gj]).find(0x03)).find(0x116))
        {
            // port 4440: the vertex boxes as each game places them (own frame's rest-pose world), not the header
            // spheres' radii x a frame scale
            auto s2 = extent4440(g2s[gi], &w2), s1 = extent4440(g1s[gj], &w1);
            if (s2 && *s2 != 0.0 && s1 && *s1 != 0.0 && *s1 > 1e-6)
            {
                double ratio = *s2 / *s1;
                if (!(0.85 <= ratio && ratio <= 1.18))
                {
                    Mat sm = {{{ratio, 0.0, 0.0, 0.0}, {0.0, ratio, 0.0, 0.0}, {0.0, 0.0, ratio, 0.0}, {0.0, 0.0, 0.0, 1.0}}};
                    xf = xf ? mm(*xf, sm) : sm;
                    log(fmt("  %s: geometry %u scaled x%.3f to the PS2's size (port 4430)", name.c_str(), gi, ratio));
                }
            }
        }
        try
        {
            GeoOpts o;
            o.xform = xf ? &*xf : nullptr;
            if (convert_geometry(g2s[gi], g1s[gj], log, name, o))
                done++;
        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct, Exc::Index, Exc::Key, Exc::Value}))
                throw;
            log(fmt("  %s: geometry %u not converted (%s)", name.c_str(), gi, e.what()));
        }
    }
    if (!done)
        return {"no geometry to convert", false};
    return {c2->bytes(), true};
}

static std::set<Bytes> material_textures(const Bytes &rw)
{
    NP c = Node::parse1(rw, true);
    std::set<Bytes> out;
    for (auto &g : geoms(c))
        for (auto &m : kids_of(R(g).find(0x08)))
        {
            if (R(m).cid != 0x07)
                continue;
            NP t = m->find(0x06);
            if (t)
            {
                for (auto &k : kids_of(t))
                    if (R(k).cid == 0x02)
                    {
                        out.insert(cstr(k->data));
                        break;
                    }
            }
            NP e = m->find(0x03);
            NP fx = (e && e->has_kids) ? e->find(0x120) : nullptr;
            if (fx)
            {
                const Bytes &d = fx->data;
                const Bytes pat("\x06\0\0\0", 4);
                int64_t o = d.find(pat) == Bytes::npos ? -1 : (int64_t)d.find(pat);
                while (0 <= o && o <= (int64_t)d.size() - 12)
                {
                    uint32_t sz = u32(d, o + 4);
                    if (o + 12 + (int64_t)sz <= (int64_t)d.size())
                    {
                        for (auto &cc : chunks(d, o + 12, o + 12 + sz))
                            if (cc.cid == 0x02)
                            {
                                Bytes nm = cstr(sl(d, cc.s, cc.e));
                                if (!nm.empty())
                                    out.insert(nm);
                                break;
                            }
                    }
                    size_t f = d.find(pat, (size_t)o + 4);
                    o = f == Bytes::npos ? -1 : (int64_t)f;
                }
            }
        }
    return out;
}

// ---------------------------------------------------------------------------------------------- skeletons (0167 / 3306)
static bool native(const NP &g)
{
    NP e = R(g).find(0x03);
    NP n = e ? e->find(0x510) : nullptr;
    return n && n->data.size() >= 16;
}

void remember_templates(const NP &clump, std::map<Bytes, Bytes> *into)
{
    auto &dst = into ? *into : TEMPLATES;
    for (auto &g : geoms(clump))
    {
        if (!native(g))
            continue;
        Layout lay;
        try
        {
            auto ms = ps2_meshes_of(g->find(0x03)->find(0x510)->data);
            if (ms.empty())
                continue;
            lay = ps2_layout_of(ms[0].second);
        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct, Exc::Index, Exc::Key, Exc::Assertion}))
                throw;
            continue;
        }
        Bytes kind = lay.skinned ? "skinned" : "rigid";
        if (kind == "skinned" && !g->find(0x03)->find(0x116))
            continue;
        if (!dst.count(kind))
            dst[kind] = g->bytes();
    }
}

struct Skel
{
    std::vector<std::pair<int32_t, std::optional<uint32_t>>> frames;
    std::vector<uint32_t> nodes;
};
static std::optional<std::pair<uint32_t, std::vector<std::array<uint32_t, 3>>>> hanim(const NP &ext)
{
    if (!ext)
        return std::nullopt;
    NP h = ext->find(0x11E);
    if (!h || h->data.size() < 12)
        return std::nullopt;
    uint32_t nid = u32(h->data, 4), n = u32(h->data, 8);
    std::vector<std::array<uint32_t, 3>> nodes;
    for (uint32_t k = 0; k < n; k++)
    {
        need(h->data, 20 + 12 * (int64_t)k, 12);
        nodes.push_back({u32(h->data, 20 + 12 * k), u32(h->data, 24 + 12 * k), u32(h->data, 28 + 12 * k)});
    }
    return std::make_pair(nid, nodes);
}

static std::optional<Skel> skeleton(const NP &clump)
{
    NP fl = R(clump).find(0x0E);
    const Bytes &st = R(R(fl).find(0x01)).data;
    uint32_t n = u32(st, 0);
    std::vector<NP> exts;
    for (auto &k : kids_of(fl))
        if (R(k).cid == 0x03)
            exts.push_back(k);
    Skel s;
    std::optional<std::vector<std::optional<uint32_t>>> nodes;
    for (uint32_t k = 0; k < n; k++)
    {
        int32_t parent = i32(st, 4 + 56 * (int64_t)k + 48);
        auto h = hanim(k < exts.size() ? exts[k] : nullptr);
        s.frames.push_back({parent, h ? std::optional<uint32_t>(h->first) : std::nullopt});
        if (h && !h->second.empty())
        {
            nodes = std::vector<std::optional<uint32_t>>(h->second.size());
            for (auto &nd : h->second)
            {
                if (nd[1] >= nodes->size())
                    return std::nullopt;
                (*nodes)[nd[1]] = nd[0];
            }
        }
    }
    if (!nodes)
        return std::nullopt;
    for (auto &x : *nodes)
    {
        if (!x)
            return std::nullopt;
        s.nodes.push_back(*x);
    }
    return s;
}

struct GenSkin
{
    int64_t nb, nu, mw, nv;
    std::vector<int64_t> used;
    Bytes idx, w, tail;
    std::vector<std::array<double, 16>> inv;
};
static std::optional<GenSkin> generic_skin(const Bytes &d, const NP &g)
{
    if (d.size() < 4)
        return std::nullopt;
    GenSkin s;
    s.nb = (uint8_t)d[0];
    s.nu = (uint8_t)d[1];
    s.mw = (uint8_t)d[2];
    s.nv = u32(R(R(g).find(0x01)).data, 8);
    int64_t o = 4 + s.nu + s.nv * 20;
    if (o + s.nb * 64 > (int64_t)d.size())
        return std::nullopt;
    Bytes u = sl(d, 4, 4 + s.nu);
    for (char c : u)
        s.used.push_back((uint8_t)c);
    s.idx = sl(d, 4 + s.nu, 4 + s.nu + s.nv * 4);
    s.w = sl(d, 4 + s.nu + s.nv * 4, o);
    for (int64_t i = 0; i < s.nb; i++)
    {
        std::array<double, 16> m;
        for (int k = 0; k < 16; k++)
            m[k] = f32(d, o + 64 * i + 4 * k);
        s.inv.push_back(m);
    }
    s.tail = sl_from(d, o + s.nb * 64);
    return s;
}

struct RT
{
    std::vector<std::optional<int64_t>> bones, frames;
    std::optional<std::vector<std::array<double, 16>>> inv2;
    int64_t nb;
    std::vector<uint32_t> ids2;
    std::vector<std::optional<Mat>> worlds;
    std::vector<Mat> frame_worlds2, frame_worlds1;
    std::map<uint32_t, double> loose;
};

// RT, or why not. port 8304: loose_parents (items): a bone whose parent is another than the PS2's is still mapped
// (the PSP's weapons hang their hand bones another way); the bones the mesh is skinned to are checked by bind_fits
static std::pair<std::optional<RT>, Bytes> skeleton_map(const NP &c2, const NP &c1, bool loose_parents = false)
{
    auto k2 = skeleton(c2), k1 = skeleton(c1);
    if (!k2 || !k1)
        return {std::nullopt, "no HAnim hierarchy on both"};
    std::map<uint32_t, int64_t> idx2;
    for (size_t i = 0; i < k2->nodes.size(); i++)
        idx2[k2->nodes[i]] = (int64_t)i;
    if (idx2.size() != k2->nodes.size())
        return {std::nullopt, "PS2 node IDs not unique"};
    std::map<uint32_t, int64_t> fr2;
    std::vector<int64_t> roots2, roots1;
    for (size_t i = 0; i < k2->frames.size(); i++)
    {
        if (k2->frames[i].second)
            fr2[*k2->frames[i].second] = (int64_t)i;
        else
            roots2.push_back((int64_t)i);
    }
    for (size_t i = 0; i < k1->frames.size(); i++)
        if (!k1->frames[i].second)
            roots1.push_back((int64_t)i);
    if (roots2.size() != 1 || roots1.size() != 1)
        return {std::nullopt, "frames without a bone"};
    RT rt;
    for (auto &f : k1->frames)
    {
        if (!f.second)
            rt.frames.push_back(roots2[0]);
        else
        {
            auto it = fr2.find(*f.second);
            rt.frames.push_back(it == fr2.end() ? std::nullopt : std::optional<int64_t>(it->second));
        }
    }
    for (size_t i = 0; i < k1->frames.size(); i++)
    {
        int32_t par = k1->frames[i].first;
        if (rt.frames[i] && par >= 0)
        {
            auto mine = k2->frames.at((size_t)*rt.frames[i]).first;
            auto want = rt.frames.at((size_t)py_index(par, rt.frames.size()));
            if ((!want || mine != *want) && !loose_parents)
                return {std::nullopt, "bone has another parent"};
        }
    }
    auto worlds = bind_worlds(c2);
    for (auto &g : geoms(c2))
    {
        NP sk = R(R(g).find(0x03)).find(0x116);
        if (!sk)
            continue;
        if (native(g))
        {
            auto s = ps2_skin(sk->data);
            if (s && s->nb == (int64_t)k2->nodes.size())
            {
                rt.inv2 = s->inv;
                break;
            }
        }
        else
        {
            auto s = generic_skin(sk->data, g);
            if (s && s->nb == (int64_t)k2->nodes.size())
            {
                rt.inv2 = s->inv;
                break;
            }
        }
    }
    std::map<int64_t, int64_t> node_frame;
    for (uint32_t nid : k2->nodes)
    {
        auto it = fr2.find(nid);
        if (it != fr2.end())
            node_frame[idx2.at(nid)] = it->second;
    }
    for (uint32_t nid : k1->nodes)
    {
        auto it = idx2.find(nid);
        rt.bones.push_back(it == idx2.end() ? std::nullopt : std::optional<int64_t>(it->second));
    }
    rt.nb = (int64_t)k2->nodes.size();
    rt.ids2 = k2->nodes;
    for (size_t j = 0; j < k2->nodes.size(); j++)
    {
        auto it = node_frame.find((int64_t)j);
        rt.worlds.push_back(it == node_frame.end() ? std::nullopt : std::optional<Mat>(worlds.at((size_t)it->second)));
    }
    rt.frame_worlds2 = worlds;
    rt.frame_worlds1 = bind_worlds(c1);
    return {rt, ""};
}

static const double BIND_TOL = 0.03;
static const double REFIT_TOL8304 = 0.07; // port 8304: joints this far off are refitted (convert_clump_full)


static std::optional<Bytes> bind_fits(const RT &rt, const std::vector<std::array<double, 16>> &psp_inv, const std::set<int64_t> &bones,
                                      double tol = BIND_TOL)
{
    for (int64_t k : bones)
    {
        if (k >= (int64_t)psp_inv.size() || k >= (int64_t)rt.bones.size() || !rt.bones[(size_t)py_index(k, rt.bones.size())])
            return Bytes("PSP skin bone not on the PS2's skeleton");
        int64_t b = *rt.bones[(size_t)py_index(k, rt.bones.size())];
        auto &w = rt.worlds.at((size_t)b);
        if (!w)
            return Bytes("bone has no frame");
        auto &m = psp_inv[(size_t)py_index(k, psp_inv.size())];
        Mat inv;
        for (int r = 0; r < 4; r++)
            inv[r] = {m[r * 4], m[r * 4 + 1], m[r * 4 + 2], r == 3 ? 1.0 : 0.0};
        Mat p = mm(*w, inv);
        double lim = tol;
        if (!rt.ids2.empty())
        {
            auto it = rt.loose.find(rt.ids2.at((size_t)b));
            if (it != rt.loose.end())
                lim = it->second;
        }
        double mx = std::max(std::max(std::fabs(p[3][0]), std::fabs(p[3][1])), std::fabs(p[3][2]));
        if (mx > std::max(tol, lim))
            return Bytes("bone's joint is too far from the PS2's");
    }
    return std::nullopt;
}

static void fix_generic_skin(const NP &sk, const NP &g)
{
    Bytes &d = sk->data;
    int64_t nb = at(d, 0), nu = at(d, 1);
    int64_t nv = u32(R(R(g).find(0x01)).data, 8);
    int64_t end = 4 + nu + nv * 20 + nb * 64;
    if (end + 12 <= (int64_t)d.size())
        d = sl(d, 0, end) + Bytes(12, '\0');
}

// port 8304: frame8304: atomic (its place among the clump's atomics) -> the PS2 frame it goes on, its mesh already
// moved there (an item piece on a frame the PS2 lacks or placed otherwise)
static std::optional<Bytes> put_on_ps2_skeleton(const NP &c2, const NP &c1, const RT &rt,
                                                const std::map<size_t, int64_t> *frame8304 = nullptr)
{
    auto &bm = rt.bones;
    auto gs = geoms(c1);
    for (size_t gi = 0; gi < gs.size(); gi++)
    {
        NP g = gs[gi];
        NP e = R(g).find(0x03);
        NP sk = R(e).find(0x116);
        if (sk && !native(g))
        {
            auto s = generic_skin(sk->data, g);
            if (!s || !rt.inv2)
                return Bytes("generic skin not read");
            bool bad = false;
            for (int64_t b : std::set<int64_t>(s->used.begin(), s->used.end()))
                if (b >= (int64_t)bm.size() || !bm[(size_t)b])
                    bad = true;
            int64_t mx = 0;
            for (char c : s->idx)
                mx = std::max<int64_t>(mx, (uint8_t)c);
            if (bad || mx >= (int64_t)bm.size())
                return Bytes("generic skin bone not on the PS2's skeleton");
            if (auto why = bind_fits(rt, s->inv, std::set<int64_t>(s->used.begin(), s->used.end())))
                return why;
            std::set<int64_t> us;
            for (int64_t b : s->used)
                us.insert(*bm[(size_t)b]);
            if (rt.nb > 255 || us.size() > 255)
                raise(Exc::Struct, "ubyte format requires 0 <= number <= 255");
            Bytes nd;
            nd.push_back((char)rt.nb);
            nd.push_back((char)us.size());
            nd.push_back((char)s->mw);
            nd.push_back(sk->data[3]);
            for (int64_t u : us)
            {
                if (u > 255)
                    raise(Exc::Value, "bytes must be in range(0, 256)");
                nd.push_back((char)u);
            }
            for (char c : s->idx)
            {
                auto &v = bm[(uint8_t)c];
                int64_t x = v ? *v : 0;
                if (x > 255)
                    raise(Exc::Value, "bytes must be in range(0, 256)");
                nd.push_back((char)x);
            }
            nd += s->w;
            for (auto &m : *rt.inv2)
                for (double x : m)
                    pk_f(nd, x);
            nd += s->tail;
            sk->data = nd;
        }
        NP b = e->find(0x1101);
        if (b && b->data.size() >= 48)
        {
            Bytes d = b->data;
            uint32_t n = u32(d, 44);
            if (48 + 8 * (int64_t)n != (int64_t)d.size())
                return Bytes("per-bone bounds not read");
            Bytes pairs;
            uint32_t cnt = 0;
            for (uint32_t k = 0; k < n; k++)
            {
                uint32_t bone = u32(d, 48 + 8 * (int64_t)k);
                float rad;
                std::memcpy(&rad, d.data() + 52 + 8 * k, 4);
                if (bone >= bm.size())
                    return Bytes("per-bone bounds bone out of range");
                if (bm[bone])
                {
                    pu32(pairs, (uint32_t)*bm[bone]);
                    pairs.append((const char *)&rad, 4);
                    cnt++;
                }
            }
            Bytes nd = sl(d, 0, 44);
            pu32(nd, cnt);
            b->data = nd + pairs;
        }
    }
    c1->kids[c1->index_of(0x0E)] = c2->find(0x0E);
    size_t ai8304 = 0;
    for (auto &a : kids_of(c1))
    {
        if (R(a).cid != 0x14)
            continue;
        NP st = R(a->find(0x01)).has_kids ? nullptr : a->find(0x01);
        st = a->find(0x01);
        uint32_t fi = u32(R(st).data, 0);
        if (frame8304) // port 8304
        {
            auto ov = frame8304->find(ai8304++);
            if (ov != frame8304->end())
            {
                Bytes nd;
                pu32(nd, (uint32_t)ov->second);
                st->data = nd + sl_from(st->data, 4);
                continue;
            }
        }

        if (fi >= rt.frames.size() || !rt.frames[fi])
            return Bytes("an atomic on a PSP frame the PS2's skeleton lacks");
        if (fi != 0)
        {
            auto &w1 = rt.frame_worlds1.at(fi);
            auto &w2 = rt.frame_worlds2.at((size_t)*rt.frames[fi]);
            if (mat_diff(w1, w2) > BIND_TOL)
                return Bytes("an atomic placed otherwise than the PS2's");
        }
        Bytes nd;
        pu32(nd, (uint32_t)*rt.frames[fi]);
        st->data = nd + sl_from(st->data, 4);
    }
    return std::nullopt;
}

static const std::map<std::pair<uint32_t, uint32_t>, std::pair<uint32_t, uint32_t>> RTR = {
    {{0x116, 1}, {0x131, 0x11002}}, {{0x116, 2}, {0x131, 0x11013}}, {{0x120, 0}, {0x131, 0x1100D}}};

std::pair<Bytes, bool> convert_clump_full(const Bytes &rw2, const Bytes &rw1, const Log &log, const Bytes &name, bool own_templates,
                                          bool onto_ps2)
{
    NP c2 = Node::parse1(rw2, true), c1 = Node::parse1(rw1, true);
    if (c2->cid != 0x10 || c1->cid != 0x10)
        return {"not a clump", false};
    std::optional<RT> rt;
    // port 8304: the item rules below are for items, and for a zone's own props (a member without a class: the
    // kitchen's, the walkway pool's, the charnel house key, the theatre's store) where the PSP's meshes can't go on
    // the PS2's skeleton alone (another frame count)
    const bool is_item8304 = name.compare(0, 18, "cinventoryitemdef.") == 0;
    const bool rules8304 = is_item8304 || (name.substr(0, name.find(' ')).find('.') == Bytes::npos && (bool)same_skeleton(c2, c1));
    if (onto_ps2 && (skeleton(c2) || skeleton(c1)))
    {
        auto r = skeleton_map(c2, c1, rules8304);
        if (!r.first)
            return {r.second, false};
        rt = std::move(r.first);
        Bytes first = name.substr(0, name.find(' '));
        if (lower(first) == "cigccharacter.travismirror")
            rt->loose = {{27, 0.30}};
    }
    // port 8304 (items): PSP bones the PS2's skeleton lacks (a weapon's extra hand bone) count as their nearest parent
    // the PS2 has, the mesh on them kept where it is on that parent (refitted below); and where the PS2's skeleton
    // can't take the PSP's meshes alone (another frame count), the refit has no limit (the mesh keeps its place on
    // each bone: the PSP's grip, on the PS2's hand)
    std::map<size_t, size_t> anc8304;
    double refit_tol8304 = REFIT_TOL8304;
    if (rules8304 && rt)
    {
        if (same_skeleton(c2, c1))
            refit_tol8304 = 1e9;
        auto k1 = skeleton(c1);
        if (k1)
        {
            std::map<uint32_t, int64_t> idx2, idx1, frame1;
            for (size_t i = 0; i < rt->ids2.size(); i++)
                idx2[rt->ids2[i]] = (int64_t)i;
            for (size_t i = 0; i < k1->nodes.size(); i++)
                idx1[k1->nodes[i]] = (int64_t)i;
            for (size_t f = 0; f < k1->frames.size(); f++)
                if (k1->frames[f].second)
                    frame1[*k1->frames[f].second] = (int64_t)f;
            for (size_t k = 0; k < rt->bones.size() && k < k1->nodes.size(); k++)
            {
                if (rt->bones[k])
                    continue;
                auto fi = frame1.find(k1->nodes[k]);
                if (fi == frame1.end())
                    continue;
                int64_t f = fi->second;
                for (int guard = 0; guard < 256; guard++)
                {
                    f = k1->frames[(size_t)f].first;
                    if (f < 0 || f >= (int64_t)k1->frames.size() || !k1->frames[(size_t)f].second)
                        break;
                    uint32_t id = *k1->frames[(size_t)f].second;
                    auto a2 = idx2.find(id);
                    auto a1 = idx1.find(id);
                    if (a2 != idx2.end() && a1 != idx1.end() && a1->second < (int64_t)rt->bones.size() &&
                        rt->bones[(size_t)a1->second])
                    {
                        rt->bones[k] = a2->second;
                        anc8304[k] = (size_t)a1->second;
                        break;
                    }
                }
            }
        }
    }
    std::map<Bytes, Bytes> tset;
    remember_templates(c2, &tset);
    if (!own_templates)
        for (auto &kv : TEMPLATES)
            if (!tset.count(kv.first))
                tset[kv.first] = kv.second;
    auto gs = geoms(c1);
    std::map<int64_t, int64_t> single;
    auto g2s = geoms(c2);
    for (auto &pr : pairs_of(c2, c1))
    {
        NP sk = pr.first < g2s.size() ? R(R(g2s[pr.first]).find(0x03)).find(0x116) : nullptr;
        if (sk && native(g2s[pr.first]))
        {
            Bytes b = sl_from(sk->data, 12);
            if (u32(b, 0) == 4 && at(b, 5) == 1)
                single[pr.second] = at(b, 8);
        }
    }
    // port 4436: 4430's item size in this (the full) path too, which port_game sends every item through: a rigid
    // item whose PSP mesh is another size than its PS2 twin's (bounding sphere radius x its frame's world scale, read
    // before the frames are renumbered) is scaled about its own origin to the PS2's size
    std::map<uint32_t, double> size4436;
    if (name.compare(0, 18, "cinventoryitemdef.") == 0)
    {
        auto fw2 = bind_worlds(c2), fw1 = bind_worlds(c1);
        std::map<uint32_t, uint32_t> fr_of2, fr_of1;
        for (auto &fg : atomics(c2))
            fr_of2[fg.second] = fg.first;
        for (auto &fg : atomics(c1))
            fr_of1[fg.second] = fg.first;
        for (auto &pr : pairs_of(c2, c1))
        {
            uint32_t gi2 = pr.first, gj = pr.second;
            if (gi2 >= g2s.size() || gj >= gs.size() || R(R(gs[gj]).find(0x03)).find(0x116))
                continue;
            auto f2 = fr_of2.find(gi2), f1 = fr_of1.find(gj);
            if (f2 == fr_of2.end() || f1 == fr_of1.end())
                continue;
            // port 4440: the vertex boxes in each frame's rest-pose world, not the header spheres x the frame scale
            auto s2 = extent4440(g2s[gi2], &fw2.at((size_t)py_index(f2->second, fw2.size())));
            auto s1 = extent4440(gs[gj], &fw1.at((size_t)py_index(f1->second, fw1.size())));
            if (s2 && *s2 != 0.0 && s1 && *s1 != 0.0 && *s1 > 1e-6)
            {
                double ratio = *s2 / *s1;
                if (!(0.85 <= ratio && ratio <= 1.18))
                    size4436[gj] = ratio;
            }
        }
    }
    // port 8304: an item's PSP pieces on frames the PS2's skeleton lacks (keys, ammo, the torch, the necklace) go on
    // the nearest frame the PS2 has, and with them its pieces placed otherwise, their meshes moved to keep their place;
    // and the lamp, the light stand, the AK-47 ammo, room 306's key and the necklace (another size, or more than 2 cm
    // off the PS2's spot) are scaled to the PS2's size (the whole vertex box's largest side, outside 0.85 .. 1.18) and
    // set on its spot (the box's centre on the PS2's), so the PS2's grip and attacks fit them
    std::map<uint32_t, Mat> xf8304;
    std::map<uint32_t, Mat> gskin8304; // a fitted skinned piece's G (in the refit)
    std::set<uint32_t> rigid8305;      // port 8305: skinned PSP pieces made rigid (the PS2's are)
    std::map<size_t, int64_t> frame8304;
    if (rules8304 && rt)
    {
        const auto &fw1 = rt->frame_worlds1;
        const auto &fw2 = rt->frame_worlds2;
        const Bytes &st1 = R(R(R(c1).find(0x0E)).find(0x01)).data;
        int64_t nf1 = (int64_t)u32(st1, 0);
        auto parent1 = [&](int64_t f) -> int64_t { return f >= 0 && f < nf1 ? (int64_t)i32(st1, 4 + 56 * f + 48) : -1; };
        auto at1 = atomics(c1), at2 = atomics(c2);
        std::map<size_t, int64_t> target;
        std::map<size_t, bool> moved;
        bool unmapped = false;
        for (size_t ai = 0; ai < at1.size(); ai++)
        {
            int64_t fi = at1[ai].first, f = fi;
            if (fi >= (int64_t)rt->frames.size() || !rt->frames[(size_t)fi])
                unmapped = true;
            for (int guard = 0; f >= 0 && (f >= (int64_t)rt->frames.size() || !rt->frames[(size_t)f]) && guard < 256; guard++)
                f = parent1(f);
            if (f < 0 || f >= (int64_t)rt->frames.size() || !rt->frames[(size_t)f] || fi >= (int64_t)fw1.size())
                continue;
            int64_t t2 = *rt->frames[(size_t)f];
            if (t2 < 0 || t2 >= (int64_t)fw2.size())
                continue;
            target[ai] = t2;
            moved[ai] = f != fi || (fi != 0 && mat_diff(fw1[(size_t)fi], fw2[(size_t)t2]) > BIND_TOL);
        }
        static const std::set<Bytes> FIT8304{"lightstand", "ak47ammo", "key_mo_room306key", "necklace"};

        Bytes item = is_item8304 ? lower(name.substr(18, name.find(' ') == Bytes::npos ? Bytes::npos : name.find(' ') - 18)) : Bytes();
        std::optional<Mat> G;
        if (FIT8304.count(item))

        {
            // the whole item's vertex box in each game's rest pose (each geometry by its atomic's frame)
            auto whole = [&](const std::vector<NP> &gl, const std::vector<std::pair<uint32_t, uint32_t>> &ats,
                             const std::vector<Mat> &fw) -> std::optional<std::array<double, 6>> {
                std::optional<std::array<double, 6>> acc;
                std::set<uint32_t> seen;
                for (auto &fg : ats)
                {
                    if (fg.second >= gl.size() || !seen.insert(fg.second).second)
                        continue;
                    auto b = box8304(gl[fg.second], fg.first < fw.size() ? &fw[fg.first] : nullptr);
                    if (!b)
                        continue;
                    if (!acc)
                        acc = b;
                    else
                        for (size_t j = 0; j < 3; j++)
                        {
                            (*acc)[j] = std::min((*acc)[j], (*b)[j]);
                            (*acc)[j + 3] = std::max((*acc)[j + 3], (*b)[j + 3]);
                        }
                }
                return acc;
            };
            auto b2 = whole(g2s, at2, fw2), b1 = whole(gs, at1, fw1);
            if (b2 && b1)
            {
                double L2 = 0.0, L1 = 0.0, c2v[3], c1v[3], dd = 0.0;
                for (size_t j = 0; j < 3; j++)
                {
                    L2 = std::max(L2, (*b2)[j + 3] - (*b2)[j]);
                    L1 = std::max(L1, (*b1)[j + 3] - (*b1)[j]);
                    c2v[j] = ((*b2)[j] + (*b2)[j + 3]) / 2;
                    c1v[j] = ((*b1)[j] + (*b1)[j + 3]) / 2;
                    dd += (c2v[j] - c1v[j]) * (c2v[j] - c1v[j]);
                }
                dd = std::sqrt(dd);
                double s = 1.0;
                if (L1 > 1e-6 && L2 > 0.0 && !(0.85 <= L2 / L1 && L2 / L1 <= 1.18))
                    s = L2 / L1;
                if (s != 1.0 || dd > 0.02)
                {
                    G = Mat{{{s, 0.0, 0.0, 0.0}, {0.0, s, 0.0, 0.0}, {0.0, 0.0, s, 0.0},
                             {c2v[0] - c1v[0] * s, c2v[1] - c1v[1] * s, c2v[2] - c1v[2] * s, 1.0}}};
                    log(fmt("  %s: the PSP item fitted to the PS2's: x%.3f, its centre moved %.1f cm (port 8304)", name.c_str(),
                            s, dd * 100.0));
                    if (s != 1.0)
                        size4436.clear();
                }
            }
        }
        for (size_t ai = 0; ai < at1.size(); ai++)
        {
            uint32_t gj = at1[ai].second, fi = at1[ai].first;
            if (gj >= gs.size() || xf8304.count(gj) || fi >= fw1.size())
                continue;
            if (R(R(gs[gj]).find(0x03)).find(0x116) && is_item8304 && !rt->inv2)
            {
                // port 8305: the PS2's item is rigid pieces on frames, the PSP's the same pieces skinned (the drip
                // stand: each piece on one bone): each piece made rigid, at its PSP rest place, on the frame its PS2
                // twin (the same geometry) is on
                auto s1x = psp_skin(R(R(R(gs[gj]).find(0x03)).find(0x116)).data);
                std::set<int64_t> bs1;
                if (s1x)
                    for (auto &pl : s1x->pal)
                        for (int64_t b : pl)
                            bs1.insert(b);
                std::optional<int64_t> f2;
                for (auto &a2 : at2)
                    if (a2.second == gj)
                        f2 = a2.first;
                auto k1 = skeleton(c1);
                std::optional<size_t> bf1;
                if (bs1.size() == 1 && k1 && *bs1.begin() >= 0 && *bs1.begin() < (int64_t)k1->nodes.size())
                    for (size_t f = 0; f < k1->frames.size(); f++)
                        if (k1->frames[f].second && *k1->frames[f].second == k1->nodes[(size_t)*bs1.begin()])
                            bf1 = f;
                if (!s1x || bs1.size() != 1 || !f2 || !bf1 || *f2 >= (int64_t)fw2.size() || *bf1 >= fw1.size() ||
                    *bs1.begin() >= (int64_t)s1x->inv.size())
                    continue;
                const auto &m = s1x->inv[(size_t)*bs1.begin()];
                Mat ib;
                for (int r = 0; r < 4; r++)
                    ib[r] = {m[r * 4], m[r * 4 + 1], m[r * 4 + 2], r == 3 ? 1.0 : 0.0};
                auto i2 = affine_inv(fw2[(size_t)*f2]);
                if (!i2)
                    continue;
                Mat w = mm(ib, fw1[*bf1]);
                if (G)
                    w = mm(w, *G);
                xf8304[gj] = mm(w, *i2);
                frame8304[ai] = *f2;
                rigid8305.insert(gj);
                log(fmt("  %s geometry %u: made rigid on PS2 frame %lld as the PS2's (port 8305)", name.c_str(), gj, (long long)*f2));
                continue;
            }
            if (R(R(gs[gj]).find(0x03)).find(0x116))
            {
                if (G) // a skinned mesh: G goes into its refit (below)
                    gskin8304[gj] = *G;
                // a skinned piece on another frame (the toaster, the TV, the typewriter): on the root frame as the
                // PS2's are (a skinned mesh follows its bones, not its atomic's frame), where the PSP's meshes can't
                // go alone
                if (fi != 0 && refit_tol8304 > 1.0)
                    frame8304[ai] = 0;
                continue;
            }
            auto t = target.find(ai);
            if (t == target.end() || (!((unmapped || refit_tol8304 > 1.0) && moved[ai]) && !G))
                continue;

            auto i2 = affine_inv(fw2[(size_t)t->second]);
            if (!i2)
                continue;
            Mat w = fw1[fi];
            if (G)
                w = mm(w, *G);
            xf8304[gj] = mm(w, *i2);
            frame8304[ai] = t->second;
            if (moved[ai])
                log(fmt("  %s geometry %u: on PS2 frame %lld, kept where the PSP has it (port 8304)", name.c_str(), gj,
                        (long long)t->second));
        }
    }
    for (size_t gi = 0; gi < gs.size(); gi++)
    {
        NP g1 = gs[gi];
        NP e1 = R(g1).find(0x03);
        {
            std::vector<NP> keep;
            for (auto &k : kids_of(e1))
                if (R(k).cid != 0x511)
                    keep.push_back(k);
            e1->kids = keep;
        }
        if (!native(g1))
        {
            NP sk = e1->find(0x116);
            if (sk)
                fix_generic_skin(sk, g1);
            continue;
        }
        if (rigid8305.count((uint32_t)gi)) // port 8305: its skin left out
        {
            std::vector<NP> keep;
            for (auto &k : kids_of(e1))
                if (R(k).cid != 0x116 && R(k).cid != 0x1101)
                    keep.push_back(k);
            e1->kids = keep;
        }
        Bytes kind = e1->find(0x116) ? "skinned" : "rigid";
        if (!tset.count(kind))

            return {"no PS2 " + kind + " mesh to copy the layout from", false};
        NP tmpl = Node::parse1(tset[kind], true);
        std::optional<std::vector<std::array<double, 16>>> inv;
        std::optional<int64_t> sb;
        auto si = single.find((int64_t)gi);
        if (si != single.end())
            sb = si->second;
        std::optional<PspSkin> s1;
        if (kind == "skinned")
        {
            s1 = psp_skin(e1->find(0x116)->data);
            if (!s1)
                return {"PSP skin not read", false};
            inv = s1->inv;
            if (rt)
            {
                if (!rt->inv2)
                    return {"no PS2 skin to take the skeleton's matrices from", false};
                inv = *rt->inv2;
                if (sb)
                {
                    std::map<int64_t, int64_t> back;
                    for (size_t k = 0; k < rt->bones.size(); k++)
                        if (rt->bones[k])
                            back[*rt->bones[k]] = (int64_t)k;
                    auto it = back.find(*sb);
                    if (it == back.end())
                        return {"its bone is a PS2-only one", false};
                    sb = it->second;
                }
            }
        }
        std::optional<Mat> xf4436; // port 4436
        auto sz = size4436.find((uint32_t)gi);
        if (sz != size4436.end() && kind == "rigid")
        {
            double r = sz->second;
            xf4436 = Mat{{{r, 0.0, 0.0, 0.0}, {0.0, r, 0.0, 0.0}, {0.0, 0.0, r, 0.0}, {0.0, 0.0, 0.0, 1.0}}};
            log(fmt("  %s geometry %zu: scaled x%.3f to the PS2's size (port 4436)", name.c_str(), gi, r));
        }
        std::optional<Mat> xf8304g; // port 8304: the piece's move (after 4436's size)
        {
            auto x8 = xf8304.find((uint32_t)gi);
            if (x8 != xf8304.end())
                xf8304g = xf4436 ? mm(*xf4436, x8->second) : x8->second;
        }
        GeoOpts o;
        o.inv = inv ? &*inv : nullptr;
        o.full = true;
        o.single_bone = sb;
        o.bone_map = rt ? &rt->bones : nullptr;
        o.xform = xf8304g ? &*xf8304g : (xf4436 ? &*xf4436 : nullptr);
        if (!convert_geometry(tmpl, g1, log, name + fmt(" geometry %zu", gi), o))
            return {"geometry not converted", false};
        if (xf8304g) // port 8304: g1's bounding sphere moved with its mesh
        {
            NP stn = R(g1).find(0x01);
            Bytes st1 = R(stn).data;
            need(st1, 16, 16);
            double sc = 0.0;
            for (int r = 0; r < 3; r++)
                sc = std::max(sc, std::sqrt((*xf8304g)[r][0] * (*xf8304g)[r][0] + (*xf8304g)[r][1] * (*xf8304g)[r][1] +
                                            (*xf8304g)[r][2] * (*xf8304g)[r][2]));
            auto pc = xf_point({f32(st1, 16), f32(st1, 20), f32(st1, 24)}, *xf8304g);
            float nv[4] = {(float)pc[0], (float)pc[1], (float)pc[2], (float)(f32(st1, 28) * sc)};
            std::memcpy(&st1[16], nv, 16);
            stn->data = st1;
        }
        else if (xf4436) // (port 4436: g1 keeps its own struct, so its bounding sphere is scaled here too)
        {
            NP stn = R(g1).find(0x01);
            Bytes st1 = R(stn).data;
            need(st1, 16, 16);
            double r = (*xf4436)[0][0];
            for (int k = 0; k < 4; k++)
            {
                float f = (float)(f32(st1, 16 + 4 * k) * r);
                std::memcpy(&st1[16 + 4 * k], &f, 4);
            }
            stn->data = st1;
        }
        if (rt && kind == "skinned")
        {
            Bytes b = sl_from(R(R(R(tmpl).find(0x03)).find(0x116)).data, 12);
            std::map<int64_t, int64_t> back;
            for (size_t k = 0; k < rt->bones.size(); k++)
                if (rt->bones[k])
                    back[*rt->bones[k]] = (int64_t)k;
            std::set<int64_t> bs;
            int64_t nu = at(b, 5);
            Bytes ub = sl(b, 8, 8 + nu);
            for (char c : ub)
            {
                auto it = back.find((uint8_t)c);
                if (it == back.end())
                    raise(Exc::Key, "bone");
                bs.insert(it->second);
            }
            if (sb)
                bs.insert(*sb);
            auto why = bind_fits(*rt, s1->inv, bs);
            auto gsk = gskin8304.find((uint32_t)gi);
            if (why || gsk != gskin8304.end() || refit_tol8304 > 1.0)
            {

                // port 8304: joints up to 7 cm from the PS2's (Dahlia, Alessa, Momma, the Carrion Mother, Travis as
                // the Cartographer; items and zone props without that limit where the PSP's meshes can't go alone):
                // the PSP mesh is moved onto the PS2's bind pose. Each vertex is taken where the PSP shows it at rest
                // (its PSP skin matrix x its bone's PSP frame), moved with its bone from the PSP's joint to the PS2's
                // (turned as the PS2's bone is, not scaled), and given in the PS2's skin space (weighted over its
                // bones). A PSP-only bone moves with its nearest parent the PS2 has. For a fitted skinned item (the
                // lamp, the light stand) the PSP's rest pose is set on the PS2's spot and size instead (G)
                if (why && bind_fits(*rt, s1->inv, bs, refit_tol8304))
                    return {*why, false};
                auto mat16 = [](const std::array<double, 16> &m) {
                    Mat x;
                    for (int r = 0; r < 4; r++)
                        x[r] = {m[r * 4], m[r * 4 + 1], m[r * 4 + 2], r == 3 ? 1.0 : 0.0};
                    return x;
                };
                // each PSP bone's frame (rest world)
                std::vector<std::optional<Mat>> w1node(s1->inv.size());
                if (auto k1 = skeleton(c1))
                {
                    std::map<uint32_t, size_t> fr1;
                    for (size_t f = 0; f < k1->frames.size(); f++)
                        if (k1->frames[f].second)
                            fr1[*k1->frames[f].second] = f;
                    for (size_t k = 0; k < w1node.size() && k < k1->nodes.size(); k++)
                    {
                        auto it = fr1.find(k1->nodes[k]);
                        if (it != fr1.end() && it->second < rt->frame_worlds1.size())
                            w1node[k] = rt->frame_worlds1[it->second];
                    }
                }
                std::vector<std::optional<Mat>> refit(s1->inv.size());
                for (size_t k = 0; k < s1->inv.size(); k++)
                {
                    if (k >= rt->bones.size() || !rt->bones[k] || !w1node[k])
                        continue;
                    int64_t b2i = *rt->bones[k];
                    if (b2i < 0 || b2i >= (int64_t)rt->inv2->size() || b2i >= (int64_t)rt->worlds.size() || !rt->worlds[(size_t)b2i])
                        continue;
                    auto an = anc8304.find(k);
                    size_t src = an != anc8304.end() && an->second < s1->inv.size() && w1node[an->second] ? an->second : k;
                    const Mat &L1 = *w1node[src], &L2 = *rt->worlds[(size_t)b2i];
                    Mat N;
                    if (gsk != gskin8304.end())
                        N = gsk->second;
                    else
                    {
                        auto i1 = affine_inv(L1);
                        if (!i1)
                            continue;
                        N = mm(*i1, L2);
                        for (int r = 0; r < 3; r++) // turned, not scaled
                        {
                            double ln = std::sqrt(N[r][0] * N[r][0] + N[r][1] * N[r][1] + N[r][2] * N[r][2]);
                            if (ln > 1e-9)
                                for (int c = 0; c < 3; c++)
                                    N[r][c] /= ln;
                        }
                        for (int c = 0; c < 3; c++) // the PSP's joint onto the PS2's
                            N[3][c] = L2[3][c] - (L1[3][0] * N[0][c] + L1[3][1] * N[1][c] + L1[3][2] * N[2][c]);
                        N[3][3] = 1.0;
                    }
                    auto Q = affine_inv(mm(mat16((*rt->inv2)[(size_t)b2i]), L2));
                    if (!Q)
                        continue;
                    refit[k] = mm(mm(mm(mat16(s1->inv[k]), *w1node[k]), N), *Q);
                }
                NP plain = tmpl; // (converted as it was, without the refit)
                tmpl = Node::parse1(tset[kind], true);
                o.refit = &refit;
                if (!convert_geometry(tmpl, g1, log, name + fmt(" geometry %zu", gi), o))
                    return {"geometry not converted", false};
                // an item or zone prop (no limit to its refit): of the mesh as it was and the refitted one, the one
                // whose vertex box is nearer its PS2 twin's (the butcher's knife needs none, the hammer's head does)
                bool kept_plain = false;
                if (refit_tol8304 > 1.0 && gsk == gskin8304.end())

                {
                    std::optional<uint32_t> twin;
                    for (auto &pr : pairs_of(c2, c1))
                        if (pr.second == (uint32_t)gi && pr.first < g2s.size())
                            twin = pr.first;
                    auto bt = twin ? box8304(g2s[*twin], nullptr) : std::nullopt;
                    auto bp = box8304(plain, nullptr), br = box8304(tmpl, nullptr);
                    auto off = [&](const std::array<double, 6> &x) {
                        double d = 0.0;
                        for (size_t j = 0; j < 6; j++)
                            d += std::fabs(x[j] - (*bt)[j]);
                        return d;
                    };
                    if (bt && bp && (!br || off(*bp) <= off(*br)))
                    {
                        tmpl = plain;
                        kept_plain = true;
                    }
                }
                if (!kept_plain)
                    log(fmt("  %s geometry %zu: moved onto the PS2's bind pose (%s) (port 8304)", name.c_str(), gi,
                            why ? why->c_str() : (gsk != gskin8304.end() ? "fitted" : "nearer the PS2's")));
            }
        }
        NP et = tmpl->find(0x03);
        for (uint32_t cid : {0x510u, 0x50Eu, 0x116u})
            if (R(et).find(cid) && e1->find(cid))
                e1->kids[e1->index_of(cid)] = et->find(cid);
    }
    for (auto &a : kids_of(c1))
    {
        if (R(a).cid != 0x14)
            continue;
        NP ea = a->find(0x03);
        if (!ea)
            continue;
        NP r = ea->find(0x1F);
        if (r && r->data.size() >= 8)
        {
            auto key = std::make_pair(u32(r->data, 0), u32(r->data, 4));
            auto it = RTR.find(key);
            if (it == RTR.end())
                return {"atomic pipeline not known", false};
            Bytes nd;
            pu32(nd, it->second.first);
            pu32(nd, it->second.second);
            r->data = nd;
        }
    }
    if (rt)
    {
        if (auto why = put_on_ps2_skeleton(c2, c1, *rt, frame8304.empty() ? nullptr : &frame8304))
            return {*why, false};
        return {c1->bytes(), true};
    }
    return {c1->bytes(), true};
}

// ---------------------------------------------------------------------------------------------- members
static const char *FULL_TYPES_3306[] = {"rwID_DMORPHANIMATION"};

static std::optional<Bytes> convert_member_(const Bytes &name, const Bytes &ps2_data, const Bytes &psp_data, const TexLib &ps2_lib,
                                            const TexLib &psp_lib, const Log &log, bool full)
{
    Member a(name, ps2_data, false), b(name, psp_data, false);
    if (!(a.studio && b.studio))
        return std::nullopt;
    std::unordered_map<Bytes, Bytes> psp_clumps;
    for (auto &g : b.order)
        if (b.asset(g).type == "rwID_CLUMP")
        {
            Bytes k = lower(short_path(b.asset(g)));
            if (!psp_clumps.count(k))
                psp_clumps[k] = g;
        }
    ODict<Bytes, Bytes> new_payloads;
    std::set<Bytes> textures;
    for (auto &g : a.order)
    {
        const Asset &x = a.asset(g);
        if (x.type != "rwID_CLUMP")
            continue;
        Bytes key = lower(short_path(x));
        auto it = psp_clumps.find(key);
        if (it == psp_clumps.end())
            continue;
        auto hr = psp_payload(ps2_data, g);
        Bytes rw1 = psp_payload(psp_data, it->second).second;
        std::pair<Bytes, bool> r;
        try
        {
            if (full)
                r = convert_clump_full(hr.second, rw1, log, name + " " + short_path(x), false, true);
            else
            {
                r = convert_clump(hr.second, rw1, log, name + " " + short_path(x));
                // port 8305: a zone's own prop (a member without a class) whose PSP skeleton has another frame count
                // (the kitchen's, the walkway pool's, the charnel house key, the theatre's store and lobby) also with
                // PSP ITEMS alone: on the PS2's skeleton as CHARACTER MODELS puts it (8304)
                if (!r.second && name.find('.') == Bytes::npos)
                {
                    auto r2 = convert_clump_full(hr.second, rw1, log, name + " " + short_path(x), false, true);
                    if (r2.second)
                        r = r2;
                }
            }

        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct, Exc::Index, Exc::Key, Exc::Value, Exc::Attribute, Exc::Assertion}))
                throw;
            r = {Bytes(exc_name(e.kind)) + ": " + e.what(), false};
        }
        if (!r.second)
        {
            // port 8304: why, in the log (PSP_TOOL_GEO_LOG), as tools\psp's geo_models.py says it
            if (full)
            {
                log("  " + name + ": not the PSP's whole models (" + short_path(x) + ": " + r.first + "), trying the PSP meshes alone");
                return std::nullopt;
            }
            log("  " + name + " " + short_path(x) + ": the PS2's model kept (" + r.first + ")");
            continue;
        }

        new_payloads[g] = hr.first + r.first;
        for (auto &t : material_textures(r.first))
            textures.insert(t);
    }
    if (full && !new_payloads.empty())
    {
        std::unordered_map<Bytes, Bytes> by_guid;
        for (auto &g : b.order)
            by_guid[b.asset(g).guid] = g;
        for (auto &g : a.order)
        {
            const Asset &x = a.asset(g);
            bool want = false;
            for (auto *t : FULL_TYPES_3306)
                if (x.type == t)
                    want = true;
            if (!want)
                continue;
            auto it = by_guid.find(x.guid);
            if (it == by_guid.end() || b.asset(it->second).type != x.type)
                continue;
            new_payloads[g] = psp_payload(ps2_data, g).first + psp_payload(psp_data, it->second).second;
        }
    }
    if (new_payloads.empty())
        return std::nullopt;
    // port 4445: the PSP textures looked for in every texture dictionary of the PSP member (not only the first:
    // youngtravis's teeth / eye), and a member without a dictionary of its own (a zone's object: th_2_catwalk's
    // TH_Circuit_breaker) hands its textures to port_game for the zone's TXDs (LAST_HOMELESS)
    LAST_HOMELESS.clear();
    std::optional<Bytes> td;
    for (auto &g : a.order)
        if (a.asset(g).type == "rwID_TEXDICTIONARY")
        {
            td = g;
            break;
        }
    struct Own
    {
        std::shared_ptr<const Bytes> txd;
        int64_t s, e;
    };
    std::unordered_map<Bytes, Own> psp_own;
    for (auto &g : b.order)
        if (b.asset(g).type == "rwID_TEXDICTIONARY")
        {
            auto ptxd = std::make_shared<const Bytes>(psp_payload(psp_data, g).second);
            for (auto &t : txd_textures(*ptxd))
                psp_own.emplace(lower(std::get<0>(t)), Own{ptxd, std::get<1>(t), std::get<2>(t)}); // setdefault
        }
    // a PS2 texture chunk for texture t (the PS2's own of that name, else the PSP's converted), or none
    auto tex_chunk = [&](const Bytes &t) -> std::optional<Bytes>
    {
        Bytes tl = lower(t);
        if (ps2_lib.by_name.count(tl))
            return ps2_lib.chunk(tl);
        std::shared_ptr<Tex> pt;
        auto oi = psp_own.find(tl);
        if (oi != psp_own.end())
            pt = psp_texture(*oi->second.txd, oi->second.s, oi->second.e);
        else
        {
            auto li = psp_lib.by_name.find(tl);
            if (li != psp_lib.by_name.end())
                pt = psp_texture(*psp_lib.members.get(li->second.m), li->second.s, li->second.e);
        }
        std::optional<Template> tm;
        if (pt)
            tm = ps2_lib.tmpl(pt->w, pt->h, pt->depth);
        if (pt && !tm && pt->depth == 4)
        {
            tm = ps2_lib.tmpl(pt->w, pt->h, 8);
            if (tm)
            {
                auto p2 = std::make_shared<Tex>(*pt);
                p2->depth = 8;
                for (int i = 0; i < 240; i++)
                    p2->pal.push_back(Bytes(4, '\0'));
                pt = p2;
            }
        }
        if (!tm)
            return std::nullopt;
        return ps2_texture_chunk(*pt, t, *tm);
    };
    if (td)
    {
        auto hr = psp_payload(ps2_data, *td);
        const Bytes &txd = hr.second;
        std::set<Bytes> have;
        for (auto &t : txd_textures(txd))
            have.insert(lower(std::get<0>(t)));
        std::vector<Bytes> add;
        for (auto &t : textures)
        {
            Bytes tl = lower(t);
            if (have.count(tl))
                continue;
            auto ch = tex_chunk(t);
            if (!ch)
                continue;
            add.push_back(*ch);
            have.insert(tl);
        }
        if (!add.empty())
            new_payloads[*td] = hr.first + txd_add(txd, add);
    }
    else
        for (auto &t : textures)
        {
            auto ch = tex_chunk(t);
            if (ch)
                LAST_HOMELESS.push_back({t, *ch});
        }
    LAST_TEXTURES.clear();
    for (auto &t : textures)
        LAST_TEXTURES.insert(lower(t));
    return rebuild_stream(ps2_data, new_payloads);
}

std::optional<Bytes> convert_member(const Bytes &name, const Bytes &ps2_data, const Bytes &psp_data, const TexLib &ps2_lib,
                                    const TexLib &psp_lib, const Log &log, bool full)
{
    LAST_FULL = false;
    LAST_TEXTURES.clear();
    if (full)
    {
        auto out = convert_member_(name, ps2_data, psp_data, ps2_lib, psp_lib, log, true);
        if (out)
        {
            LAST_FULL = true;
            return out;
        }
    }
    return convert_member_(name, ps2_data, psp_data, ps2_lib, psp_lib, log, false);
}

// ---------------------------------------------------------------------------------------------- animations (3308)
static int64_t q12(double v) { return std::max<int64_t>(1, std::min<int64_t>(4095, py_round(v * 2047.0) + 2048)); }

struct Key
{
    double t;
    std::vector<double> q, p;
};
using Tracks = std::map<int64_t, std::vector<Key>>;

struct A1103
{
    double dur;
    std::vector<std::pair<uint32_t, Key>> keys; // (prev word, key)
    int64_t n;
};
static std::optional<A1103> decode_anim_1103(const Bytes &p)
{
    if (p.size() < 56)
        return std::nullopt;
    uint32_t scheme = u32(p, 16), nk = u32(p, 20);
    double dur = f32(p, 28);
    if (scheme != 0x1103 || (int64_t)p.size() < 56 + 20 * (int64_t)nk)
        return std::nullopt;
    double mn[3] = {f32(p, 32), f32(p, 36), f32(p, 40)};
    double sc[3] = {f32(p, 44), f32(p, 48), f32(p, 52)};
    A1103 a;
    a.dur = dur;
    int64_t o = 56 + 8 * (int64_t)nk;
    for (uint32_t i = 0; i < nk; i++)
    {
        uint32_t pw_ = u32(p, 56 + 8 * (int64_t)i);
        double pt_ = f32(p, 60 + 8 * (int64_t)i);
        need(p, o + 12 * (int64_t)i, 12);
        uint32_t w = u32(p, o + 12 * i);
        uint16_t c = u16(p, o + 12 * i + 4), h[3] = {u16(p, o + 12 * i + 6), u16(p, o + 12 * i + 8), u16(p, o + 12 * i + 10)};
        int64_t parts[4] = {(w >> 20) & 0xFFF, (w >> 8) & 0xFFF, ((int64_t)(w & 0xFF) << 4) | (c >> 12), c & 0xFFF};
        Key k;
        k.t = pt_;
        for (int64_t x : parts)
            k.q.push_back((double)(x - 2048) / 2047.0);
        for (int j = 0; j < 3; j++)
            k.p.push_back(h[j] / 65535.0 * sc[j] + mn[j]);
        a.keys.push_back({pw_, k});
    }
    a.n = -1;
    for (uint32_t i = 1; i < nk; i++)
        if (a.keys[i].first == 0x14 * i)
        {
            a.n = i;
            break;
        }
    if (a.n < 0)
        return std::nullopt;
    return a;
}

static std::optional<Tracks> anim_tracks_1103(const std::vector<std::pair<uint32_t, Key>> &keys, int64_t n)
{
    std::vector<int64_t> node;
    for (size_t i = 0; i < keys.size(); i++)
    {
        if ((int64_t)i < n)
        {
            node.push_back((int64_t)i);
            continue;
        }
        uint32_t k0 = keys[i].first;
        if (k0 % 0x14)
            return std::nullopt;
        int64_t prev = (int64_t)i - k0 / 0x14;
        if (!(0 <= prev && prev < (int64_t)i))
            return std::nullopt;
        node.push_back(node[(size_t)prev]);
    }
    Tracks tr;
    for (size_t i = 0; i < keys.size(); i++)
        tr[node[i]].push_back(keys[i].second);
    return tr;
}

struct A1101
{
    double dur;
    Tracks tr;
    int64_t nch;
};
static std::optional<A1101> decode_anim_1101(const Bytes &p)
{
    if (p.size() < 52)
        return std::nullopt;
    uint32_t scheme = u32(p, 16), nk = u32(p, 20);
    double dur = f32(p, 28);
    if (scheme != 0x1101)
        return std::nullopt;
    uint32_t nch = u32(p, 36), s1 = u32(p, 40), s2 = u32(p, 44);
    int64_t o = 52;
    if (nch > 100 || s1 != 24 * nch || o + (int64_t)s1 + (int64_t)s2 > (int64_t)p.size())
        return std::nullopt;
    std::vector<std::array<double, 6>> ranges;
    for (uint32_t k = 0; k < nch; k++)
    {
        std::array<double, 6> r;
        for (int j = 0; j < 6; j++)
            r[j] = f32(p, o + 24 * k + 4 * j);
        ranges.push_back(r);
    }
    Bytes b = sl(p, o + s1, o + s1 + s2);
    int64_t at_ = 0;
    auto rdH = [&]() -> int64_t {
        int64_t v = u16(b, at_);
        at_ += 2;
        return v;
    };
    auto rdh = [&]() -> int64_t {
        int64_t v = i16(b, at_);
        at_ += 2;
        return v;
    };
    const int64_t NONE = INT64_MIN;
    std::vector<std::array<int64_t, 7>> recs(100, {NONE, 0, 0, 0, 0, 0, 0});
    A1101 a;
    a.dur = dur;
    a.nch = nch;
    double t = 0.0;
    int64_t dist = 0;
    for (uint32_t i = 0; i < nk; i++)
    {
        int64_t fl = rdH();
        if (fl & 1)
        {
            int64_t tt = rdH();
            t = tt == 0xFFFF ? dur : tt / 65535.0 * dur;
        }
        if (fl & 2)
            dist = rdh();
        int64_t r;
        if (i < nch)
            r = i;
        else
        {
            r = -1;
            for (int k = 0; k < 100; k++)
                if (recs[k][0] != NONE && recs[k][0] == (int64_t)i - dist)
                {
                    r = k;
                    break;
                }
            if (r < 0)
                return std::nullopt;
        }
        auto &R_ = recs[(size_t)r];
        R_[0] = i;
        static const int bits[6][3] = {{4, 1, 1}, {8, 2, 1}, {0x10, 3, 1}, {0x40, 4, 0}, {0x80, 5, 0}, {0x100, 6, 0}};
        for (auto &bs : bits)
            if (fl & bs[0])
                R_[bs[1]] = bs[2] ? rdh() : rdH();
        double x = R_[1] / 32767.0, y = R_[2] / 32767.0, z = R_[3] / 32767.0;
        double w = pw(std::max(0.0, 1.0 - x * x - y * y - z * z), 0.5);
        if (fl & 0x20)
            w = -w;
        double ln = pw(x * x + y * y + z * z + w * w, 0.5);
        if (ln == 0.0)
            ln = 1.0;
        std::array<double, 6> rg = r < (int64_t)nch ? ranges[(size_t)r] : std::array<double, 6>{0, 0, 0, 0, 0, 0};
        Key k;
        k.t = t;
        k.q = {x / ln, y / ln, z / ln, w / ln};
        for (int c = 0; c < 3; c++)
            k.p.push_back(R_[4 + c] / 65535.0 * rg[3 + c] + rg[c]);
        a.tr[r].push_back(k);
    }
    return a;
}

static Bytes encode_anim_1103(const Bytes &head12, double dur, Tracks &tracks, int64_t n, const std::vector<uint32_t> &first_words)
{
    std::vector<const std::vector<double> *> allp;
    for (int64_t c = 0; c < n; c++)
    {
        auto it = tracks.find(c);
        if (it == tracks.end())
            raise(Exc::Key, "channel");
        for (auto &k : it->second)
            allp.push_back(&k.p);
    }
    if (allp.empty())
        raise(Exc::Value, "min() arg is an empty sequence");
    double mn[3], sc[3];
    for (int k = 0; k < 3; k++)
    {
        double lo = (*allp[0])[k], hi = lo;
        for (auto *p : allp)
        {
            if ((*p)[k] < lo)
                lo = (*p)[k];
            if ((*p)[k] > hi)
                hi = (*p)[k];
        }
        mn[k] = lo;
        sc[k] = (hi - lo) != 0.0 ? (hi - lo) : 1.0;
    }
    std::vector<std::pair<int64_t, int64_t>> order;
    for (int64_t c = 0; c < n; c++)
        order.push_back({c, 0});
    for (int64_t c = 0; c < n; c++)
        order.push_back({c, 1});
    std::vector<std::tuple<double, int64_t, int64_t>> rest;
    for (int64_t c = 0; c < n; c++)
        for (size_t j = 2; j < tracks[c].size(); j++)
            rest.push_back({tracks[c][j - 1].t, c, (int64_t)j});
    std::sort(rest.begin(), rest.end());
    for (auto &r : rest)
        order.push_back({std::get<1>(r), std::get<2>(r)});
    std::map<std::pair<int64_t, int64_t>, int64_t> index;
    struct K2
    {
        uint32_t word;
        const Key *k;
    };
    std::vector<K2> keys;
    for (size_t i = 0; i < order.size(); i++)
    {
        auto cj = order[i];
        index[cj] = (int64_t)i;
        auto &trk = tracks[cj.first];
        if (cj.second >= (int64_t)trk.size())
            raise(Exc::Index, "list index out of range");
        const Key &k = trk[(size_t)cj.second];
        uint32_t word;
        if (cj.second == 0)
            word = cj.first < (int64_t)first_words.size() ? first_words[(size_t)cj.first] : 0;
        else
        {
            auto it = index.find({cj.first, cj.second - 1});
            if (it == index.end())
                raise(Exc::Key, "key");
            word = (uint32_t)(0x14 * ((int64_t)i - it->second));
        }
        keys.push_back({word, &k});
    }
    Bytes body;
    pu32(body, 0x100);
    pu32(body, 0x1103);
    pu32(body, (uint32_t)keys.size());
    pu32(body, 0);
    pk_f(body, dur);
    for (int k = 0; k < 3; k++)
        pk_f(body, mn[k]);
    for (int k = 0; k < 3; k++)
        pk_f(body, sc[k]);
    for (auto &k : keys)
    {
        pu32(body, k.word);
        pk_f(body, k.k->t);
    }
    for (auto &k : keys)
    {
        auto &q = k.k->q;
        int64_t a = q12(q.at(0)), b_ = q12(q.at(1)), c_ = q12(q.at(2)), d = q12(q.at(3));
        uint32_t word = (uint32_t)((a << 20) | (b_ << 8) | (c_ >> 4));
        uint16_t half = (uint16_t)(((c_ & 0xF) << 12) | d);
        pu32(body, word);
        pu16(body, half);
        for (int j = 0; j < 3; j++)
        {
            int64_t h = std::max<int64_t>(0, std::min<int64_t>(65535, py_round((k.k->p.at(j) - mn[j]) / sc[j] * 65535.0)));
            pu16(body, (uint16_t)h);
        }
    }
    Bytes out;
    pu32(out, u32(head12, 0));
    pu32(out, (uint32_t)body.size());
    pu32(out, u32(head12, 8));
    return out + body;
}

static std::vector<Key> span(std::vector<Key> tr, double dur)
{
    std::stable_sort(tr.begin(), tr.end(), [](const Key &a, const Key &b) { return a.t < b.t; });
    if (tr.empty())
        raise(Exc::Index, "list index out of range");
    if (tr[0].t > 0)
        tr.insert(tr.begin(), Key{0.0, tr[0].q, tr[0].p});
    if (tr.back().t < dur)
        tr.push_back(Key{dur, tr.back().q, tr.back().p});
    for (auto &k : tr)
        k.t = std::min(std::max(k.t, 0.0), dur);
    return tr;
}

// port 11606: why11606 = which test turned it down (1 PS2 animation unreadable, 2 its bone count isn't the PS2
// skeleton's, 3 PSP animation unreadable, 4 its channel count isn't the PSP skeleton's)
static std::optional<Bytes> retarget_anim(const Bytes &p2, const Bytes &p1, const std::vector<uint32_t> &ids2, const std::vector<uint32_t> &ids1,
                                          int *why11606 = nullptr)
{
    int dummy11606 = 0;
    int &why = why11606 ? *why11606 : dummy11606;
    why = 1;
    auto a = decode_anim_1103(p2);
    if (!a)
        return std::nullopt;
    why = 2;
    if (a->n != (int64_t)ids2.size())
        return std::nullopt;
    auto tr2 = anim_tracks_1103(a->keys, a->n);
    why = 1;
    if (!tr2)
        return std::nullopt;
    why = 3;
    auto b = decode_anim_1101(p1);
    if (!b)
        return std::nullopt;
    why = 4;
    if (b->nch != (int64_t)ids1.size() || (int64_t)b->tr.size() != b->nch)
        return std::nullopt;
    why = 0;
    std::map<uint32_t, int64_t> k1;
    for (size_t i = 0; i < ids1.size(); i++)
        k1[ids1[i]] = (int64_t)i;
    Tracks out;
    for (size_t j = 0; j < ids2.size(); j++)
    {
        auto it = k1.find(ids2[j]);
        if (it != k1.end())
        {
            auto ti = b->tr.find(it->second);
            if (ti == b->tr.end())
                raise(Exc::Key, "channel");
            out[(int64_t)j] = span(ti->second, b->dur);
        }
        else
        {
            double f = a->dur > 0 ? b->dur / a->dur : 1.0;
            auto ti = tr2->find((int64_t)j);
            if (ti == tr2->end())
                raise(Exc::Key, "channel");
            std::vector<Key> s;
            for (auto &k : ti->second)
                s.push_back(Key{k.t * f, k.q, k.p});
            out[(int64_t)j] = span(s, b->dur);
        }
    }
    std::vector<uint32_t> fw;
    for (int64_t i = 0; i < a->n; i++)
        fw.push_back(a->keys[(size_t)i].first);
    return encode_anim_1103(sl(p2, 0, 12), b->dur, out, a->n, fw);
}

static std::optional<std::vector<uint32_t>> skeleton_ids(const Bytes &data)
{
    Member m("x", data, false);
    for (auto &g : m.order)
    {
        if (m.asset(g).type != "rwID_CLUMP")
            continue;
        Bytes rw = psp_payload(data, g).second;
        std::optional<Skel> sk;
        try
        {
            sk = skeleton(Node::parse1(rw, true));
        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct, Exc::Index, Exc::Key, Exc::Value, Exc::Attribute}))
                throw;
        }
        if (sk)
            return sk->nodes;
    }
    return std::nullopt;
}

std::optional<Bytes> convert_anims(const Bytes &name, const Bytes &ps2_data, const Bytes &psp_data, const Log &log)
{
    // port 11606 (12-24: turn PSP animations on; the audit showed the option made nothing at all): each
    // member's reason is logged (PSP_TOOL_GEO_LOG, and psp_tool --audit's dry run)
    auto ids2 = skeleton_ids(ps2_data), ids1 = skeleton_ids(psp_data);
    if (!ids2 || ids2->empty() || !ids1 || ids1->empty())
    {
        log(fmt("  %s: animations: no %s skeleton found (port 11606)", name.c_str(),
                (!ids2 || ids2->empty()) ? ((!ids1 || ids1->empty()) ? "PS2 or PSP" : "PS2") : "PSP"));
        return std::nullopt;
    }
    {
        int missing = 0;
        uint32_t first = 0;
        for (uint32_t nid : *ids1)
            if (std::find(ids2->begin(), ids2->end(), nid) == ids2->end())
                if (missing++ == 0)
                    first = nid;
        if (missing)
        {
            log(fmt("  %s: animations: %d of the PSP skeleton's %d bone ids aren't in the PS2's %d (first 0x%X): kept PS2 "
                    "(port 11606)", name.c_str(), missing, (int)ids1->size(), (int)ids2->size(), first));
            return std::nullopt;
        }
    }
    int tried11606 = 0, noTwin11606 = 0, why11606[6] = {};
    Member a(name, ps2_data, false), b(name, psp_data, false);
    std::unordered_map<Bytes, Bytes> by_guid;
    for (auto &g : b.order)
        if (b.asset(g).type == "rwID_HANIMANIMATION")
            by_guid[b.asset(g).guid] = g;
    ODict<Bytes, Bytes> nw;
    for (auto &g : a.order)
    {
        if (a.asset(g).type != "rwID_HANIMANIMATION")
            continue;
        ++tried11606;
        auto it = by_guid.find(a.asset(g).guid);
        if (it == by_guid.end())
        {
            ++noTwin11606;
            continue;
        }
        auto hr = psp_payload(ps2_data, g);
        Bytes p1 = psp_payload(psp_data, it->second).second;
        std::optional<Bytes> nb;
        try
        {
            int w = 0;
            nb = retarget_anim(hr.second, p1, *ids2, *ids1, &w);
            if (!nb)
                why11606[std::min(std::max(w, 1), 4)]++;
        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct, Exc::Index, Exc::Key, Exc::Value, Exc::ZeroDiv}))
                throw;
            why11606[5]++;
        }
        if (!nb)
            continue;
        nw[g] = hr.first + *nb;
    }
    log(fmt("  %s: animations: %d of %d the PSP's (left PS2: %d no PSP twin, %d PS2 unreadable, %d PS2 bone count, %d PSP "
            "unreadable, %d PSP channel count, %d failed) (port 11606)",
            name.c_str(), (int)nw.size(), tried11606, noTwin11606, why11606[1], why11606[2], why11606[3], why11606[4],
            why11606[5]));
    if (nw.empty())
        return std::nullopt;
    return rebuild_stream(ps2_data, nw);
}

// port 8307: PSP ROOMS: a zone's pieces kept in an rwID_RWS asset (a clump with its animation: the burning house's
// stair planks that break in the stairs cutscene, its floor pieces that give way, the hospital lift's doors, the
// stage's set pieces) stayed the PS2's: only clumps were brought over. The upstairs floor piece kept the PS2's
// remade picture (da_wood_floor_ps2) on the PSP's floorboards (da_floorboards01) and looked PS2 (12-11). Now a
// piece whose PSP model uses a texture of the PSP room has its clump brought over (convert_clump_full on the PS2's
// skeleton, as the zone props of 8304), the rest of the asset (its animation, physics) the PS2's. Its textures must
// all be the room's or the PS2 piece's own (else it is left as it was), so it finds them in the zone's TXDs, and
// 4406 / 8306's same-texture match (piece texture = room texture) holds.
std::optional<Bytes> rws_pieces8307(const Bytes &zone, const Bytes &ps2_data, const Bytes &psp_data,
                                    const std::set<Bytes> &room_tex, const std::map<Bytes, Bytes> &renamed, const Log &log)
{
    Member a(zone, ps2_data, false), b(zone, psp_data, false);
    if (!(a.studio && b.studio))
        return std::nullopt;
    std::set<Bytes> room;
    for (auto &t : room_tex)
        room.insert(lower(t));
    std::unordered_map<Bytes, Bytes> psp_rws;
    for (auto &g : b.order)
        if (b.asset(g).type == "rwID_RWS")
            psp_rws.emplace(lower(short_path(b.asset(g))), g);
    auto clumps = [](const Bytes &r) {
        std::vector<Chunk> out;
        for (auto &c : chunks(r))
            if (c.cid == 0x10)
                out.push_back(c);
        return out;
    };
    ODict<Bytes, Bytes> nw;
    for (auto &g : a.order)
    {
        if (a.asset(g).type != "rwID_RWS")
            continue;
        Bytes sp = short_path(a.asset(g));
        auto it = psp_rws.find(lower(sp));
        if (it == psp_rws.end())
            continue;
        auto hr = psp_payload(ps2_data, g);
        Bytes r1 = psp_payload(psp_data, it->second).second;
        const Bytes &r0 = hr.second;
        auto k0 = clumps(r0), k1 = clumps(r1);
        if (k0.size() != 1 || k1.size() != 1)
            continue;
        Bytes c0 = sl(r0, k0[0].s - 12, k0[0].e), c1 = sl(r1, k1[0].s - 12, k1[0].e);
        std::set<Bytes> t0, t1;
        try
        {
            for (auto &t : material_textures(c0))
                t0.insert(lower(t));
            for (auto &t : material_textures(c1))
                t1.insert(lower(t));
        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct, Exc::Index, Exc::Key, Exc::Value, Exc::Attribute}))
                throw;
            continue;
        }
        bool shares = false, homeless = false, renamed_any = false;
        for (auto &t : t1)
        {
            if (room.count(t))
                shares = true;
            else if (!t0.count(t))
                homeless = true;
            if (renamed.count(t))
                renamed_any = true;
        }
        if (!shares)
            continue;
        Bytes nm = zone + " " + sp;
        if (homeless || renamed_any)
        {
            log("  " + nm + ": the PS2's piece kept (" + (homeless ? "a texture neither the room's nor its own" : "a texture renamed in the room") + ") (port 8307)");
            continue;
        }
        std::pair<Bytes, bool> r;
        try
        {
            r = convert_clump_full(c0, c1, log, nm, false, true);
        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct, Exc::Index, Exc::Key, Exc::Value, Exc::Attribute, Exc::Assertion}))
                throw;
            r = {Bytes(exc_name(e.kind)) + ": " + e.what(), false};
        }
        if (!r.second)
        {
            log("  " + nm + ": the PS2's piece kept (" + r.first + ") (port 8307)");
            continue;
        }
        nw[g] = hr.first + sl(r0, 0, k0[0].s - 12) + r.first + sl(r0, k0[0].e, (int64_t)r0.size());
        log("  " + nm + ": the PSP's piece (" + r.first.substr(0, 0) + fmt("%zu textures", t1.size()) + ") (port 8307)");
    }
    if (nw.empty())
        return std::nullopt;
    return rebuild_stream(ps2_data, nw);
}
} // namespace gm

} // namespace pt
