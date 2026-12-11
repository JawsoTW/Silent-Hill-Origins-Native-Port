// pak_v2.py, line for line (see v2.h).
#include "v2.h"
#include "gc.h"
#include "geo.h"
#include "pak.h"
#include "sound.h"

#include <atomic>
#include <condition_variable>
#include <exception>
#include <functional>
#include <mutex>
#include <chrono>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <algorithm>

namespace pt
{
const std::vector<Bytes> DIMS = {"sound", "geo", "sky", "items", "chars", "textures", "travis", "monsters", "anims"};
const std::vector<int> RADIX = {3, 3, 2, 2, 2, 2, 2, 2, 2};
const std::vector<Opt> ORDER = {{"sound", 1}, {"sound", 2}, {"geo", 1},      {"geo", 2},      {"sky", 1},  {"items", 1},
                                {"chars", 1}, {"textures", 1}, {"travis", 1}, {"monsters", 1}, {"anims", 1}};
const std::vector<std::pair<Opt, Opt>> PAIRS = {
    {{"geo", 1}, {"sky", 1}},        {{"geo", 2}, {"sky", 1}},      {{"geo", 1}, {"textures", 1}},
    {{"geo", 2}, {"textures", 1}},   {{"sky", 1}, {"textures", 1}}, {{"items", 1}, {"textures", 1}},
    {{"chars", 1}, {"textures", 1}}, {{"travis", 1}, {"textures", 1}}, {{"monsters", 1}, {"textures", 1}}};
static const Bytes MAGIC = "SHP2";

Bytes opt_name(const Opt &o) { return o.first + std::to_string(o.second); }

uint32_t opt_content(const Opt &o)
{
    static const std::map<Opt, uint32_t> c = {
        {{"geo", 1}, CONTENT_PROPS},       {{"geo", 2}, CONTENT_ROOMS},     {{"sky", 1}, CONTENT_SKY},
        {{"items", 1}, CONTENT_ITEMS},     {{"chars", 1}, CONTENT_CHARS},   {{"textures", 1}, CONTENT_TEXTURES},
        {{"travis", 1}, CONTENT_TRAVIS},   {{"monsters", 1}, CONTENT_MONSTERS}, {{"anims", 1}, CONTENT_PSP_ANIMS}};
    auto it = c.find(o);
    return it == c.end() ? 0 : it->second;
}

// ---------------------------------------------------------------------------------------------- views
namespace
{
struct PakView : View
{
    std::shared_ptr<Arc> a;
    std::map<Bytes, ArcEntry> ents;
    bool has(const Bytes &m) const override { return ents.count(m) != 0; }
    Bytes get(const Bytes &m) const override
    {
        auto it = ents.find(m);
        if (it == ents.end())
            raise(Exc::Key, m);
        return a->read(it->second);
    }
    std::vector<Bytes> names() const override
    {
        std::vector<Bytes> v;
        for (auto &kv : ents)
            v.push_back(kv.first);
        return v;
    }
};
struct WorkView : View
{
    std::shared_ptr<RFile> f;
    struct E
    {
        uint64_t off, csize, size;
    };
    std::map<Bytes, E> ents;
    bool has(const Bytes &m) const override { return ents.count(m) != 0; }
    Bytes get(const Bytes &m) const override
    {
        auto it = ents.find(m);
        if (it == ents.end())
            raise(Exc::Key, m);
        Bytes c = f->read(it->second.off, it->second.csize), out;
        if (c.size() != it->second.csize || !zstd_decompress(c, (size_t)it->second.size, out) || out.size() != it->second.size)
            raise(Exc::Value, "a psp_tool work file is broken");
        return out;
    }
    std::vector<Bytes> names() const override
    {
        std::vector<Bytes> v;
        for (auto &kv : ents)
            v.push_back(kv.first);
        return v;
    }
};
} // namespace

std::shared_ptr<View> pak_view(const Game &ps2, const std::string &pak_path)
{
    auto src = std::make_shared<PakSource>(ps2.arc->f, pak_path);
    auto v = std::make_shared<PakView>();
    v->a = std::make_shared<Arc>(src, src->size);
    auto &e0s = ps2.arc->entries;
    for (size_t i = 0; i < e0s.size() && i < v->a->entries.size(); i++)
    {
        auto &e0 = e0s[i], &e1 = v->a->entries[i];
        if (e0.off != e1.off || e0.size != e1.size || e0.extra != e1.extra)
            v->ents[bare_name(e1.name)] = e1;
    }
    return v;
}

static const Bytes WORK_MAGIC = "PTW1";

void write_work(const std::string &path, const std::map<Bytes, Bytes> &changed)
{
    // "PTW1", u32 count, then per member: u32 name length, name, u64 size, u64 stored size, zstd data
    Bytes out = WORK_MAGIC;
    pu32(out, (uint32_t)changed.size());
    for (auto &kv : changed)
    {
        Bytes c = zstd_compress(kv.second, 3);
        pu32(out, (uint32_t)kv.first.size());
        out += kv.first;
        pu64(out, kv.second.size());
        pu64(out, c.size());
        out += c;
    }
    write_file(path, out);
}

std::shared_ptr<View> work_view(const std::string &path)
{
    auto v = std::make_shared<WorkView>();
    v->f = std::make_shared<RFile>(path);
    uint64_t o = 0;
    Bytes h = v->f->read(0, 8);
    if (h.size() != 8 || h.substr(0, 4) != WORK_MAGIC)
        raise(Exc::Value, path + " isn't a psp_tool work file");
    uint32_t n = u32(h, 4);
    o = 8;
    for (uint32_t i = 0; i < n; i++)
    {
        Bytes l = v->f->read(o, 4);
        need(l, 0, 4);
        uint32_t nl = u32(l, 0);
        Bytes rest = v->f->read(o + 4, nl + 16);
        need(rest, 0, nl + 16);
        WorkView::E e;
        e.size = rd<uint64_t>(rest, nl);
        e.csize = rd<uint64_t>(rest, nl + 8);
        e.off = o + 4 + nl + 16;
        v->ents[rest.substr(0, nl)] = e;
        o = e.off + e.csize;
    }
    return v;
}

// ---------------------------------------------------------------------------------------------- pieces
namespace
{
using Id = Bytes; // a piece's identity tuple, as one string
static Id ident(std::initializer_list<Bytes> parts)
{
    Id s;
    for (auto &p : parts)
    {
        s += p;
        s += '\0';
    }
    return s;
}
static Bytes num(int64_t n) { return std::to_string(n); }

struct Txd
{
    uint32_t ver = 0;
    Bytes st;
    std::vector<std::pair<Id, Bytes>> items;
    Bytes tail;
    bool operator==(const Txd &o) const { return ver == o.ver && st == o.st && items == o.items && tail == o.tail; }
};
enum Kind
{
    RAW,
    TXD,
    ATXD
};
struct Val // (kind, v)
{
    Kind kind = RAW;
    Bytes raw;                    // raw
    std::shared_ptr<const Txd> t; // txd / atxd
    uint32_t cid = 0, ver = 0;    // atxd
    Bytes head;                   // atxd
    bool operator==(const Val &o) const
    {
        if (kind != o.kind)
            return false;
        if (kind == RAW)
            return raw == o.raw;
        if (!(*t == *o.t))
            return false;
        return kind == TXD || (cid == o.cid && ver == o.ver && head == o.head);
    }
};
using Pieces = std::vector<std::pair<Id, Val>>;

static std::shared_ptr<Txd> txd_split(const Bytes &d)
{
    if (d.size() < 24 || u32(d, 0) != 0x16)
        return nullptr;
    auto t = std::make_shared<Txd>();
    t->ver = u32(d, 8);
    int64_t end = 12 + (int64_t)u32(d, 4);
    if (end > (int64_t)d.size())
        return nullptr;
    std::unordered_map<int64_t, Bytes> names;
    for (auto &x : txd_textures(d))
        names[std::get<1>(x)] = lower(std::get<0>(x));
    bool have_st = false;
    std::map<Bytes, int64_t> seen;
    ChunkGen g(d, 12, end);
    Chunk c;
    while (g.next(c))
    {
        if (c.cid == 0x01 && !have_st)
        {
            t->st = sl(d, c.s - 12, c.e);
            have_st = true;
        }
        else if (c.cid == 0x15)
        {
            auto it = names.find(c.s - 12);
            Bytes key = it == names.end() ? Bytes("\x01N") : "s" + it->second; // None or the name
            int64_t n = ++seen[key];
            t->items.push_back({ident({"tex", key, num(n)}), sl(d, c.s - 12, c.e)});
        }
        else
        {
            Bytes key = "c" + num(c.cid);
            int64_t n = ++seen[key];
            t->items.push_back({ident({"chunk", num(c.cid), num(n)}), sl(d, c.s - 12, c.e)});
        }
    }
    if (!have_st)
        return nullptr;
    t->tail = sl_from(d, end);
    return t;
}

static Pieces split_member(const Bytes &name, const Bytes &d)
{
    Pieces out;
    if (ends(name, ".txd"))
    {
        auto t = txd_split(d);
        Val v;
        if (t)
        {
            v.kind = TXD;
            v.t = t;
            out.push_back({ident({"txd"}), v});
        }
        else
        {
            v.raw = d;
            out.push_back({ident({"raw"}), v});
        }
        return out;
    }
    std::map<Bytes, int64_t> seen;
    Bytes tail;
    auto top = split_top(d, &tail);
    size_t o = 0;
    for (auto &tc : top)
    {
        Bytes whole = sl(d, (int64_t)o, (int64_t)(o + 12 + tc.body.size()));
        o += 12 + tc.body.size();
        Val raw;
        raw.raw = whole;
        if (tc.cid == 0x716)
        {
            bool okh = true;
            AssetHeader ah;
            try
            {
                ah = asset_header(tc.body);
            }
            catch (PyError &e)
            {
                if (!is(e, {Exc::Struct}))
                    throw;
                okh = false;
            }
            if (okh && ah.type == "rwID_TEXDICTIONARY")
            {
                auto t = txd_split(sl_from(tc.body, ah.off));
                if (t)
                {
                    Val v;
                    v.kind = ATXD;
                    v.cid = tc.cid;
                    v.ver = tc.ver;
                    v.head = sl(tc.body, 0, ah.off);
                    v.t = t;
                    out.push_back({ident({"asset", ah.guid}), v});
                    continue;
                }
            }
            if (okh)
            {
                int64_t n = ++seen["a" + ah.guid];
                out.push_back({ident({"asset", ah.guid, num(n)}), raw});
                continue;
            }
        }
        if (tc.cid == 0x704)
        {
            Bytes gid = parse_entity(tc.body).guid;
            int64_t n = ++seen["e" + gid];
            out.push_back({ident({"ent", gid, num(n)}), raw});
        }
        else
        {
            int64_t n = ++seen["c" + num(tc.cid)];
            out.push_back({ident({"chunk", num(tc.cid), num(n)}), raw});
        }
    }
    if (!tail.empty())
    {
        Val v;
        v.raw = tail;
        out.push_back({ident({"tail"}), v});
    }
    return out;
}

static void txd_runs(const Txd &t, std::vector<Bytes> &out)
{
    int64_t n = 0;
    for (auto &kv : t.items)
        if (starts(kv.first, Bytes("tex\0", 4)))
            n++;
    Bytes st = t.st;
    poke<uint16_t>(st, 12, (uint16_t)n);
    int64_t body_len = (int64_t)st.size();
    for (auto &kv : t.items)
        body_len += (int64_t)kv.second.size();
    Bytes h;
    pu32(h, 0x16);
    pu32(h, (uint32_t)body_len);
    pu32(h, t.ver);
    out.push_back(h + st);
    for (auto &kv : t.items)
        out.push_back(kv.second);
    if (!t.tail.empty())
        out.push_back(t.tail);
}

static std::vector<Bytes> member_runs(const Pieces &pieces)
{
    std::vector<Bytes> out;
    for (auto &p : pieces)
    {
        const Val &v = p.second;
        if (v.kind == RAW)
            out.push_back(v.raw);
        else if (v.kind == TXD)
            txd_runs(*v.t, out);
        else
        {
            std::vector<Bytes> runs;
            txd_runs(*v.t, runs);
            int64_t rw_len = 0;
            for (auto &r : runs)
                rw_len += (int64_t)r.size();
            Bytes head = sl(v.head, 0, std::max<int64_t>(0, (int64_t)v.head.size() - 4));
            pu32(head, (uint32_t)rw_len);
            int64_t body_len = (int64_t)head.size() + rw_len;
            Bytes h;
            pu32(h, v.cid);
            pu32(h, (uint32_t)body_len);
            pu32(h, v.ver);
            out.push_back(h + head);
            for (auto &r : runs)
                out.push_back(std::move(r));
        }
    }
    return out;
}

static Bytes join_member(const Pieces &p)
{
    Bytes s;
    for (auto &r : member_runs(p))
        s += r;
    return s;
}

template <class V>
static std::vector<std::pair<Id, V>> merge(const std::vector<std::pair<Id, V>> &orig, const std::vector<std::pair<Id, V>> &cur,
                                           const std::vector<std::pair<Id, V>> &opt)
{
    std::unordered_map<Id, const V *> o, c; // dict(): the last of a key wins
    for (auto &kv : orig)
        o[kv.first] = &kv.second;
    for (auto &kv : cur)
        c[kv.first] = &kv.second;
    std::vector<std::pair<Id, V>> res;
    for (auto &kv : opt)
    {
        auto io = o.find(kv.first);
        if (io != o.end() && *io->second == kv.second)
        {
            auto ic = c.find(kv.first);
            if (ic != c.end())
                res.push_back({kv.first, *ic->second});
        }
        else
            res.push_back(kv);
    }
    std::unordered_set<Id> have;
    for (auto &kv : res)
        have.insert(kv.first);
    for (size_t i = 0; i < cur.size(); i++)
    {
        const Id &k = cur[i].first;
        if (o.count(k) || have.count(k))
            continue;
        size_t at = 0;
        if (i)
        {
            const Id &prev = cur[i - 1].first;
            at = res.size();
            for (size_t j = 0; j < res.size(); j++)
                if (res[j].first == prev)
                {
                    at = j + 1;
                    break;
                }
        }
        res.insert(res.begin() + (ptrdiff_t)at, cur[i]);
        have.insert(k);
    }
    return res;
}

static Pieces merge_member(const Pieces &o, const Pieces &c, const Pieces &p)
{
    std::unordered_map<Id, const Val *> od, cd;
    for (auto &kv : o)
        od[kv.first] = &kv.second;
    for (auto &kv : c)
        cd[kv.first] = &kv.second;
    std::unordered_map<Id, Val> sub;
    for (auto &kv : p)
    {
        const Val &v = kv.second;
        if (v.kind == RAW)
            continue;
        auto io = od.find(kv.first), ic = cd.find(kv.first);
        if (io == od.end() || ic == cd.end() || io->second->kind != v.kind || ic->second->kind != v.kind)
            continue;
        const Txd &to = *io->second->t, &tc = *ic->second->t, &tp = *v.t;
        if (to.items == tp.items && to.st == tp.st && to.tail == tp.tail)
        {
            sub[kv.first] = *ic->second;
            continue;
        }
        auto nt = std::make_shared<Txd>(tp);
        nt->items = merge(to.items, tc.items, tp.items);
        Val nv = v;
        nv.t = nt;
        sub[kv.first] = nv;
    }
    Pieces p2;
    p2.reserve(p.size());
    for (auto &kv : p)
    {
        auto it = sub.find(kv.first);
        p2.push_back({kv.first, it == sub.end() ? kv.second : it->second});
    }
    return merge(o, c, p2);
}

static std::vector<std::map<Bytes, int>> combos(uint32_t dims_mask)
{
    std::vector<size_t> ds;
    for (size_t i = 0; i < DIMS.size(); i++)
        if (dims_mask >> i & 1)
            ds.push_back(i);
    int64_t total = 1;
    for (size_t i : ds)
        total *= RADIX[i];
    std::vector<std::map<Bytes, int>> res;
    for (int64_t n = 0; n < total; n++)
    {
        std::map<Bytes, int> c;
        int64_t k = n;
        for (size_t i : ds)
        {
            c[DIMS[i]] = (int)(k % RADIX[i]);
            k /= RADIX[i];
        }
        res.push_back(c);
    }
    return res;
}

static Bytes digest(const Bytes &r)
{
    auto h = sha1(r);
    return Bytes((const char *)h.data(), h.size());
}
} // namespace

// ---------------------------------------------------------------------------------------------- builder
Bytes MemberOut::save() const
{
    Bytes o;
    pu32(o, idx);
    pu32(o, dims);
    pu32(o, (uint32_t)slots.size());
    for (auto &s : slots)
    {
        pu32(o, s.disc);
        pu64(o, s.data_len);
        pu32(o, (uint32_t)s.seq.size());
        for (auto &r : s.seq)
        {
            pu32(o, r.disc);
            pu32(o, r.off);
            pu32(o, r.len);
            pu32(o, (uint32_t)r.hash.size());
            o += r.hash;
        }
    }
    pu32(o, (uint32_t)blobs.size());
    for (auto &kv : blobs)
    {
        Bytes c = zstd_compress(kv.second, 1);
        o += kv.first;
        pu64(o, kv.second.size());
        pu64(o, c.size());
        o += c;
    }
    return o;
}

MemberOut MemberOut::load(const Bytes &b, size_t &p)
{
    auto g32 = [&] { uint32_t v = u32(b, (int64_t)p); p += 4; return v; };
    auto g64 = [&] { uint64_t v = rd<uint64_t>(b, (int64_t)p); p += 8; return v; };
    MemberOut m;
    m.idx = g32();
    m.dims = g32();
    uint32_t ns = g32();
    for (uint32_t i = 0; i < ns; i++)
    {
        Slot s;
        s.disc = g32();
        s.data_len = g64();
        uint32_t nr = g32();
        for (uint32_t j = 0; j < nr; j++)
        {
            Run r;
            r.disc = g32();
            r.off = g32();
            r.len = g32();
            uint32_t hl = g32();
            r.hash = b.substr(p, hl);
            p += hl;
            s.seq.push_back(r);
        }
        m.slots.push_back(s);
    }
    uint32_t nb = g32();
    for (uint32_t i = 0; i < nb; i++)
    {
        Bytes h = b.substr(p, 20);
        p += 20;
        uint64_t size = g64(), cs = g64();
        Bytes d;
        if (!zstd_decompress(b.substr(p, cs), size, d))
            raise(Exc::Value, "broken part file");
        p += cs;
        m.blobs[h] = d;
    }
    return m;
}

V2Builder::V2Builder(const Game &g, std::map<std::vector<Opt>, std::shared_ptr<View>> v, Log lg)
    : ps2(g), log(std::move(lg)), views(std::move(v))
{
    for (size_t i = 0; i < ps2.arc->entries.size(); i++)
        index[bare_name(ps2.arc->entries[i].name)] = i;
    std::set<Bytes> all;
    for (auto &o : ORDER)
        if (!views[{o}])
            views[{o}] = nullptr;
    for (auto &kv : views)
        if (kv.second)
            for (auto &n : kv.second->names())
                all.insert(n);
    members.assign(all.begin(), all.end());
}

namespace
{
struct Ctx
{
    const V2Builder &b;
    const Bytes &m;
    Bytes disc;
    Pieces orig;
    std::map<std::vector<Opt>, Pieces> cache;
    std::map<std::vector<Opt>, bool> pairdiff;
    bool in(const std::vector<Opt> &key) const
    {
        auto it = b.views.find(key);
        return it != b.views.end() && it->second && it->second->has(m);
    }
    const Pieces &opt(const std::vector<Opt> &key)
    {
        auto it = cache.find(key);
        if (it == cache.end())
            it = cache.emplace(key, split_member(m, b.views.at(key)->get(m))).first;
        return it->second;
    }
    Pieces pieces_for(const std::map<Bytes, int> &combo)
    {
        std::set<Opt> on;
        for (auto &kv : combo)
            if (kv.second)
                on.insert({kv.first, kv.second});
        Pieces cur = orig;
        std::set<Opt> used;
        for (auto &pr : PAIRS)
        {
            std::vector<Opt> key = {pr.first, pr.second};
            if (on.count(pr.first) && on.count(pr.second) && in(key))
            {
                auto pd = pairdiff.find(key);
                if (pd == pairdiff.end())
                {
                    Pieces single = orig;
                    for (auto &o : ORDER)
                        if ((o == pr.first || o == pr.second) && in({o}))
                            single = merge_member(orig, single, opt({o}));
                    pd = pairdiff.emplace(key, join_member(single) != b.views.at(key)->get(m)).first;
                }
                const Pieces &pv = opt(key);
                if (pd->second)
                {
                    cur = merge_member(orig, cur, pv);
                    used.insert(pr.first);
                    used.insert(pr.second);
                }
            }
        }
        for (auto &o : ORDER)
            if (on.count(o) && !used.count(o) && in({o}))
                cur = merge_member(orig, cur, opt({o}));
        return cur;
    }
};
} // namespace

MemberOut V2Builder::member(size_t n) const
{
    const Bytes &m = members[n];
    MemberOut mo;
    mo.idx = (uint32_t)index.at(m);
    mo.dims = 0;
    for (auto &kv : views)
        if (kv.second && kv.second->has(m))
            for (auto &o : kv.first)
                mo.dims |= 1u << (std::find(DIMS.begin(), DIMS.end(), o.first) - DIMS.begin());
    Ctx cx{*this, m, {}, {}, {}, {}};
    cx.disc = *ps2.get(m);
    cx.orig = split_member(m, cx.disc);
    std::unordered_map<Bytes, uint64_t> disc_spans;
    bool have_spans = false;
    for (auto &combo : combos(mo.dims))
    {
        Pieces pieces = cx.pieces_for(combo);
        auto rs = member_runs(pieces);
        MemberOut::Slot sl_;
        sl_.data_len = 0;
        for (auto &r : rs)
            sl_.data_len += r.size();
        if (!have_spans)
        {
            have_spans = true;
            uint64_t o = 0;
            for (auto &r : member_runs(split_member(m, cx.disc)))
            {
                disc_spans.emplace(digest(r), o);
                o += r.size();
            }
        }
        {
            Bytes joined;
            joined.reserve(sl_.data_len);
            for (auto &r : rs)
                joined += r;
            if (joined == cx.disc)
            {
                sl_.disc = true;
                mo.slots.push_back(std::move(sl_));
                continue;
            }
        }
        for (auto &r : rs)
        {
            Bytes h = digest(r);
            auto ds = disc_spans.find(h);
            MemberOut::Run run;
            run.len = (uint32_t)r.size();
            if (ds != disc_spans.end())
            {
                auto &seq = sl_.seq;
                if (!seq.empty() && seq.back().disc && (uint64_t)seq.back().off + seq.back().len == ds->second)
                {
                    seq.back().len += (uint32_t)r.size();
                    continue;
                }
                run.disc = true;
                run.off = (uint32_t)ds->second;
            }
            else
            {
                run.hash = h;
                if (!mo.blobs.count(h))
                    mo.blobs[h] = r;
            }
            sl_.seq.push_back(std::move(run));
        }
        mo.slots.push_back(std::move(sl_));
    }
    return mo;
}

void V2Builder::build(const std::string &out_path, int comp, int level, int threads)
{
    std::atomic<size_t> next{0};
    std::vector<std::shared_ptr<MemberOut>> done(members.size());
    std::mutex mu;
    std::condition_variable cv;
    std::exception_ptr err;
    size_t window = (size_t)std::max(4, threads * 4), consumed = 0;
    auto work = [&] {
        for (;;)
        {
            size_t i;
            {
                std::unique_lock<std::mutex> lk(mu);
                cv.wait(lk, [&] { return err || next >= members.size() || next < consumed + window; });
                if (err || next >= members.size())
                    return;
                i = next++;
            }
            try
            {
                auto r = std::make_shared<MemberOut>(member(i));
                std::lock_guard<std::mutex> lk(mu);
                done[i] = r;
            }
            catch (...)
            {
                std::lock_guard<std::mutex> lk(mu);
                if (!err)
                    err = std::current_exception();
            }
            cv.notify_all();
        }
    };
    std::vector<std::thread> ts;
    for (int i = 0; i < std::max(1, threads); i++)
        ts.emplace_back(work);
    std::vector<std::shared_ptr<MemberOut>> outs;
    auto feed = [&](std::function<void(size_t, MemberOut &)> f) {
        for (size_t i = 0; i < members.size(); i++)
        {
            std::shared_ptr<MemberOut> r;
            {
                std::unique_lock<std::mutex> lk(mu);
                cv.wait(lk, [&] { return err || done[i]; });
                if (err)
                    break;
                r = std::move(done[i]);
                consumed = i + 1;
            }
            cv.notify_all();
            f(i, *r);
        }
    };
    Assembler as(*this, out_path, comp, level, threads);
    try
    {
        feed([&](size_t i, MemberOut &r) { as.add(i, r); });
    }
    catch (...)
    {
        std::lock_guard<std::mutex> lk(mu);
        if (!err)
            err = std::current_exception();
    }
    cv.notify_all();
    for (auto &t : ts)
        t.join();
    if (err)
        std::rethrow_exception(err);
    as.finish();
}

Assembler::Assembler(const V2Builder &b_, std::string out, int c, int lv, int th)
    : b(b_), out_path(std::move(out)), comp(c), level(lv), threads(th), t0(std::chrono::steady_clock::now())
{
}

double Assembler::secs() const { return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); }

void Assembler::add(size_t n, MemberOut &mo)
{
    std::vector<uint32_t> slots;
    for (auto &s : mo.slots)
    {
        if (s.disc)
        {
            slots.push_back(0xFFFFFFFF);
            continue;
        }
        std::vector<std::array<uint32_t, 3>> seq;
        for (auto &r : s.seq)
        {
            if (r.disc)
            {
                seq.push_back({0xFFFFFFFF, r.off, r.len});
                continue;
            }
            auto bi = blob_id.find(r.hash);
            if (bi == blob_id.end())
            {
                bi = blob_id.emplace(r.hash, (uint32_t)blobs.size()).first;
                blobs.push_back(std::move(mo.blobs.at(r.hash)));
            }
            seq.push_back({bi->second, 0, r.len});
        }
        Bytes key;
        for (auto &x : seq)
            for (uint32_t w : x)
                pu32(key, w);
        pu64(key, s.data_len);
        auto ri = recipe_id.find(key);
        if (ri == recipe_id.end())
        {
            ri = recipe_id.emplace(key, (uint32_t)recipes.size()).first;
            recipes.push_back({(uint32_t)runs.size(), (uint32_t)seq.size(), s.data_len});
            runs.insert(runs.end(), seq.begin(), seq.end());
        }
        slots.push_back(ri->second);
    }
    bool any = false;
    for (uint32_t s : slots)
        any |= s != 0xFFFFFFFF;
    if (any)
        mems.push_back({mo.idx, mo.dims, slots});
    if (n % 100 == 0)
        b.log(fmt("[v2] %d of %d files (%.0f s)", (int)n, (int)b.members.size(), secs()));
}

void Assembler::finish()
{
    auto &blobs = this->blobs;
    auto secs = [&] { return this->secs(); };
    auto &views = b.views;
    auto &ps2 = b.ps2;
    // the blobs, packed (on `threads` threads; the same bytes whatever the count)
    std::vector<Bytes> packed(blobs.size());
    std::vector<uint32_t> raw_size(blobs.size());
    {
        std::atomic<size_t> next{0};
        auto work = [&] {
            for (size_t i; (i = next++) < blobs.size();)
            {
                raw_size[i] = (uint32_t)blobs[i].size();
                packed[i] = comp == 1 ? zstd_compress(blobs[i], level) : zlib_compress(blobs[i], 9);
                Bytes().swap(blobs[i]);
            }
        };
        std::vector<std::thread> ts;
        for (int i = 1; i < threads; i++)
            ts.emplace_back(work);
        work();
        for (auto &t : ts)
            t.join();
    }
    Bytes out((size_t)96, '\0');
    uint64_t mem_off = out.size();
    for (auto &mm : mems)
    {
        pu32(out, mm.idx);
        pu16(out, (uint16_t)mm.dims);
        pu16(out, (uint16_t)mm.slots.size());
        for (uint32_t s : mm.slots)
            pu32(out, s);
    }
    uint64_t rec_off = out.size();
    for (auto &r : recipes)
    {
        pu32(out, r.first);
        pu32(out, r.cnt);
        pu64(out, r.size);
    }
    uint64_t run_off = out.size();
    for (auto &r : runs)
        for (uint32_t x : r)
            pu32(out, x);
    uint64_t blob_off = out.size();
    out.append(16 * packed.size(), '\0');
    uint64_t data_off = out.size();
    {
        Bytes bi;
        uint64_t pos = data_off;
        for (size_t i = 0; i < packed.size(); i++)
        {
            pu64(bi, pos);
            pu32(bi, (uint32_t)packed[i].size());
            pu32(bi, raw_size[i]);
            pos += packed[i].size();
        }
        out.replace((size_t)blob_off, bi.size(), bi);
    }
    uint32_t present = 0;
    for (size_t n = 0; n < ORDER.size(); n++)
    {
        auto it = views.find({ORDER[n]});
        if (it != views.end() && it->second && !it->second->empty())
            present |= 1u << n;
    }
    Bytes h = MAGIC;
    for (uint32_t w : {1u, (uint32_t)ps2.arc_size, (uint32_t)ps2.arc->entries.size(), (uint32_t)comp, (uint32_t)mems.size(),
                       (uint32_t)recipes.size(), (uint32_t)runs.size(), (uint32_t)packed.size(), present})
        pu32(h, w);
    for (uint64_t q : {mem_off, rec_off, run_off, blob_off, data_off})
        pu64(h, q);
    out.replace(0, h.size(), h);
    for (auto &p : packed)
    {
        out += p;
        Bytes().swap(p);
    }
    write_file(out_path, out);
    b.log(fmt("[v2] wrote %s: %d files, %d recipes, %d pieces, %.1f MB (%s) (%.0f s)", out_path.c_str(), (int)mems.size(),
            (int)recipes.size(), (int)packed.size(), out.size() / 1e6, comp == 1 ? "zstd" : "zlib", secs()));
}
} // namespace pt
