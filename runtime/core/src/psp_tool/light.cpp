// light_port.py and room_light_port.py, line for line (see light.h).
#include "light.h"

#include <cmath>
#include <algorithm>
#include <array>
#include <map>
#include <tuple>

namespace pt
{
namespace
{
struct C
{
    uint32_t cid;
    int64_t s, e;
};
// light_port.chunks / room_light_port.chunks: stops at a chunk that runs past the end
static std::vector<C> chunks(const Bytes &b, int64_t o = 0, int64_t end = -1)
{
    if (end < 0)
        end = (int64_t)b.size();
    std::vector<C> out;
    while (o + 12 <= end)
    {
        uint32_t cid = u32(b, o), size = u32(b, o + 4);
        if ((int64_t)size > end - o - 12)
            break;
        out.push_back({cid, o + 12, o + 12 + size});
        o += 12 + size;
    }
    return out;
}

static Bytes cstr0(const Bytes &d) { return d.substr(0, d.find('\0')); } // d.split(b"\0")[0]

static const std::vector<Bytes> EFFECTS = {"CFogConfig", "CBloomCfg"};
static const std::vector<Bytes> LIGHTING = {"CColorLight", "CFastLightSource", "CSpotLightSurface", "CBaseLight"};
static std::vector<Bytes> classes()
{
    std::vector<Bytes> c = EFFECTS;
    c.insert(c.end(), LIGHTING.begin(), LIGHTING.end());
    return c;
}
static bool is_effect(const Bytes &c) { return std::find(EFFECTS.begin(), EFFECTS.end(), c) != EFFECTS.end(); }

struct Rec
{
    Bytes section;
    uint32_t tag;
    Bytes d;
};
struct Ent
{
    Bytes cls;
    std::vector<Rec> recs;
};

static void entity(const Bytes &p, Bytes &cls, Bytes &guid, std::vector<Rec> &recs)
{
    int64_t o = 4;
    Bytes section;
    while (o + 8 <= (int64_t)p.size())
    {
        uint32_t size = u32(p, o), tag = u32(p, o + 4);
        if (size < 8 || o + size > (int64_t)p.size())
            break;
        Bytes d = sl(p, o + 8, o + size);
        if (tag == 0x20000000)
            cls = cstr0(d);
        else if (tag == 0x40000000)
            guid = hex(sl(d, 0, 16));
        else if (tag == 0x80000000)
            section = cstr0(d);
        else
            recs.push_back({section, tag, d});
        o += size;
    }
}

static ODict<Bytes, Ent> zone_entities(const Bytes &data)
{
    static const auto CL = classes();
    ODict<Bytes, Ent> out;
    for (auto &c : chunks(data))
    {
        if (c.cid != 0x704)
            continue;
        Bytes cls, guid;
        std::vector<Rec> recs;
        try
        {
            entity(sl(data, c.s, c.e), cls, guid, recs);
        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct}))
                throw;
            continue;
        }
        if (!guid.empty() && std::find(CL.begin(), CL.end(), cls) != CL.end())
            out[guid] = Ent{cls, recs};
    }
    return out;
}

static bool is_text(const Bytes &d)
{
    Bytes s = cstr0(d);
    if (s.size() < 2)
        return false;
    for (unsigned char c : s)
        if (c < 32 || c >= 127)
            return false;
    return true;
}

struct Val
{
    Bytes s;
    uint32_t t;
    Bytes x, y;
};
static std::vector<Val> values(const std::vector<Rec> &a, const std::vector<Rec> &b)
{
    std::map<std::pair<Bytes, uint32_t>, const Bytes *> da;
    for (auto &r : a)
        da[{r.section, r.tag}] = &r.d;
    std::vector<Val> out;
    for (auto &r : b)
    {
        auto it = da.find({r.section, r.tag});
        if (it == da.end())
            continue;
        const Bytes &x = *it->second;
        if (x.size() == r.d.size() && x != r.d && r.d.size() != 16 && !(is_text(r.d) || is_text(x)))
            out.push_back({r.section, r.tag, x, r.d});
    }
    return out;
}

static std::vector<Bytes> zone_names(const Game &g)
{
    std::vector<Bytes> z;
    for (auto &n : g.names())
        if (n.find('.') == Bytes::npos)
            z.push_back(n);
    return z;
}
} // namespace

Bytes light_build(const Game &A, const Game &B, const Log &log)
{
    static const auto CL = classes();
    std::vector<Bytes> zones;
    {
        auto nb = zone_names(B);
        std::set<Bytes> sb(nb.begin(), nb.end());
        for (auto &n : zone_names(A))
            if (sb.count(n))
                zones.push_back(n);
    }
    std::vector<Bytes> lines;
    std::map<std::tuple<Bytes, Bytes, uint32_t, Bytes>, Bytes> seen;
    std::map<Bytes, int64_t> stats;
    std::set<std::pair<Bytes, Bytes>> objs; // (guid, category)
    for (auto &n : zones)
    {
        ODict<Bytes, Ent> ea, eb;
        try
        {
            ea = zone_entities(*A.get(n));
            eb = zone_entities(*B.get(n));
        }
        catch (std::exception &ex)
        {
            log(fmt("  %s: can't read (%s)", n.c_str(), ex.what()));
            continue;
        }
        std::vector<std::pair<Bytes, Bytes>> pairs;
        for (auto &kv : ea)
        {
            const Ent *b = eb.get(kv.first);
            if (b && kv.second.cls == b->cls)
                pairs.push_back({kv.first, kv.first});
        }
        for (auto &cls : CL)
        {
            std::vector<Bytes> oa, ob;
            for (auto &kv : ea)
                if (!eb.contains(kv.first) && kv.second.cls == cls)
                    oa.push_back(kv.first);
            for (auto &kv : eb)
                if (!ea.contains(kv.first) && kv.second.cls == cls)
                    ob.push_back(kv.first);
            for (size_t i = 0; i < oa.size() && i < ob.size(); i++)
                pairs.push_back({oa[i], ob[i]});
        }
        for (auto &pr : pairs)
        {
            const Ent &a = ea.at(pr.first), &b = eb.at(pr.second);
            for (auto &v : values(a.recs, b.recs))
            {
                auto key = std::make_tuple(pr.first, v.s, v.t, v.x);
                auto it = seen.find(key);
                if (it != seen.end())
                {
                    if (it->second != v.y)
                        stats["conflicting (kept the first)"]++;
                    continue;
                }
                seen[key] = v.y;
                Bytes cat = is_effect(a.cls) ? "effects" : "lighting";
                lines.push_back(fmt("%s %s %s %u %s %s  # %s %s", pr.first.c_str(), cat.c_str(), v.s.c_str(), v.t,
                                    hex(v.x).c_str(), hex(v.y).c_str(), n.c_str(), a.cls.c_str()));
                stats[cat + " values"]++;
                objs.insert({pr.first, cat});
            }
        }
        stats["zones"]++;
    }
    int64_t ol = 0, oe = 0;
    for (auto &o : objs)
        (o.second == "lighting" ? ol : oe)++;
    int64_t conf = stats["conflicting (kept the first)"];
    log(fmt("[light] %lld zones: %lld lighting values in %lld objects, %lld effects values in %lld objects%s",
            (long long)stats["zones"], (long long)stats["lighting values"], (long long)ol, (long long)stats["effects values"],
            (long long)oe, conf ? fmt("; %lld conflicting", (long long)conf).c_str() : ""));
    Bytes out = "# sho psp_lighting 1: guid category section tag ps2-bytes psp-bytes (light_port.py; one line per value)\n";
    for (size_t i = 0; i < lines.size(); i++)
    {
        if (i)
            out += "\n";
        out += lines[i];
    }
    return out + "\n";
}

// ---------------------------------------------------------------------------------------------- room light
namespace
{
struct RV
{
    float x, y, z;
    Bytes c;
};

static void native_vertices(const Bytes &p, int64_t s, int64_t e, std::vector<RV> &out)
{
    if (e - s < 16 || u32(p, s + 12) != 0x0A)
        return;
    int64_t base = s + 12, tab = base + 12, data0 = base + 4;
    int64_t n = 0;
    while (n < 4096 && tab + 32 * n + 32 <= e)
    {
        uint32_t r[8];
        for (int i = 0; i < 8; i++)
            r[i] = u32(p, tab + 32 * n + 4 * i);
        if (r[0] != 0xFFFFFFFF || r[3] != 4)
            break;
        n++;
        int64_t cnt = r[5], off = r[7];
        if (cnt > 65536 || data0 + off + 36 * cnt > e)
            continue;
        for (int64_t k = 0; k < cnt; k++)
        {
            int64_t o = data0 + off + 36 * k;
            out.push_back({(float)f32(p, o + 24), (float)f32(p, o + 28), (float)f32(p, o + 32), sl(p, o + 8, o + 12)});
        }
    }
}

static void world_vertices(const Bytes &p, int64_t s, int64_t e, std::vector<RV> &out)
{
    for (auto &c : chunks(p, s, e))
    {
        if (c.cid == 0x510)
            native_vertices(p, c.s, c.e, out);
        else if (c.cid == 0x0B || c.cid == 0x0A || c.cid == 0x09 || c.cid == 0x03)
            world_vertices(p, c.s, c.e, out);
    }
}

static std::vector<RV> zone_vertices(const Bytes &data)
{
    std::vector<RV> best;
    for (auto &c : chunks(data))
    {
        if (c.cid != 0x716)
            continue;
        Bytes p = sl(data, c.s, c.e);
        Bytes typ;
        int64_t off;
        try
        {
            uint32_t hsize = u32(p, 0);
            int64_t o = 4;
            uint32_t nl = u32(p, o);
            o += 4 + nl + 16;
            uint32_t tl = u32(p, o);
            typ = cstr0(sl(p, o + 4, o + 4 + tl));
            off = (int64_t)hsize + 8;
        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct}))
                throw;
            continue;
        }
        if (typ != "rwID_WORLD")
            continue;
        std::vector<RV> v;
        for (auto &c2 : chunks(p, off))
            if (c2.cid == 0x0B)
                world_vertices(p, c2.s, c2.e, v);
        if (v.size() > best.size())
            best = std::move(v);
    }
    return best;
}

// round(x * 1000) as Python does it (ValueError on nan, OverflowError on inf)
static double round_k(float x)
{
    double v = (double)x * 1000;
    if (std::isnan(v))
        raise(Exc::Value, "cannot convert float NaN to integer");
    if (std::isinf(v))
        raise(Exc::Value, "cannot convert float infinity to integer");
    double r = std::nearbyint(v); // ties to even (the default rounding mode)
    return r == 0 ? 0.0 : r;
}
} // namespace

Bytes room_light_build(const Game &B, const std::set<Bytes> *only, const Log &log)
{
    std::vector<Bytes> zones;
    for (auto &n : zone_names(B))
        if (!only || only->count(n))
            zones.push_back(n);
    Bytes parts;
    int64_t nz = 0, nv = 0, np = 0;
    for (auto &n : zones)
    {
        std::vector<RV> v;
        try
        {
            v = zone_vertices(*B.get(n));
        }
        catch (std::exception &ex)
        {
            log(fmt("  %s: can't read (%s)", n.c_str(), ex.what()));
            continue;
        }
        if (v.empty())
            continue;
        std::set<std::array<double, 3>> seen;
        Bytes keep, part;
        int64_t kept = 0;
        for (auto &q : v)
        {
            std::array<double, 3> k = {round_k(q.x), round_k(q.y), round_k(q.z)};
            if (seen.insert(k).second)
            {
                put<float>(keep, q.x);
                put<float>(keep, q.y);
                put<float>(keep, q.z);
                keep += q.c;
                kept++;
            }
        }
        Bytes name = sl(lower(n), 0, 255);
        part += (char)(uint8_t)name.size();
        part += name;
        pu32(part, (uint32_t)kept);
        part += keep;
        parts += part;
        np++;
        nz++;
        nv += kept;
    }
    log(fmt("[room light] %lld zones, %lld vertices", (long long)nz, (long long)nv));
    Bytes out = "SHRL";
    pu32(out, 1);
    pu32(out, (uint32_t)np);
    return out + parts;
}
} // namespace pt
