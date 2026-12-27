// geo_port.py, second half (included by geo_port.cpp inside namespace pt): textures for props / rooms, PSP
// TEXTURES (0183), sky domes (0169), prop collision, port_game.

static std::vector<Bytes> ps2_names_for(const Bytes &t0)
{
    Bytes t = lower(t0);
    return {t, t + "_ps2", "ps2_" + t, "ps_2_" + t, t + "_ps2b"};
}

static std::vector<Bytes> zone_txds(const Bytes &zone, const Members &members)
{
    Bytes z = lower(zone);
    std::vector<Bytes> out;
    for (auto &m : members.names())
        if (m == z + ".txd" || ends(m, "-" + z + ".txd"))
            out.push_back(m);
    return out; // (names() is sorted)
}

struct OwnTex
{
    std::shared_ptr<const Bytes> txd;
    int64_t s, e;
    Bytes name;
};
static std::unordered_map<Bytes, OwnTex> zone_own_textures(const Bytes *psp_data)
{
    std::unordered_map<Bytes, OwnTex> out;
    if (!psp_data || psp_data->empty())
        return out;
    const Bytes &d = *psp_data;
    for (auto &c : chunks(d))
    {
        if (c.cid != 0x716)
            continue;
        Bytes p = d.substr((size_t)c.s, (size_t)(c.e - c.s));
        AssetHeader h;
        try
        {
            h = asset_header(p);
        }
        catch (PyError &e)
        {
            if (e.kind != Exc::Struct)
                throw;
            continue;
        }
        if (h.type != "rwID_TEXDICTIONARY")
            continue;
        auto txd = std::make_shared<const Bytes>(sl_from(p, h.off));
        for (auto &t : txd_textures(*txd))
        {
            Bytes k = lower(std::get<0>(t));
            if (!out.count(k))
                out[k] = {txd, std::get<1>(t), std::get<2>(t), std::get<0>(t)};
        }
    }
    return out;
}

struct Resolved
{
    std::map<Bytes, Bytes> rename;
    ODict<Bytes, std::vector<Bytes>> add;
};

static Resolved resolve_textures(const Bytes &zone, const std::set<Bytes> &textures, const Members &ps2_members,
                                 const TexLib &ps2_lib, const TexLib &psp_lib, const Log &log, bool exact,
                                 const Bytes *psp_data)
{
    auto own = zone_own_textures(psp_data);
    auto txds = zone_txds(zone, ps2_members);
    std::map<Bytes, std::unordered_map<Bytes, Bytes>> have;
    for (auto &m : txds)
    {
        auto d = ps2_members.get(m);
        auto &hm = have[m];
        for (auto &t : txd_textures(*d))
            hm[lower(std::get<0>(t))] = std::get<0>(t);
    }
    std::unordered_map<Bytes, Bytes> in_zone;
    for (auto &m : txds)
        for (auto &kv : have[m])
            in_zone[kv.first] = kv.second;
    Resolved res;
    for (auto &t : textures) // sorted(textures)
    {
        if (starts(t, "(untextured "))
        {
            res.rename[t] = t;
            continue;
        }
        std::vector<Bytes> cands = exact ? std::vector<Bytes>{lower(t)} : ps2_names_for(t);
        const Bytes *hit = nullptr;
        for (auto &c : cands)
            if (in_zone.count(c))
            {
                hit = &c;
                break;
            }
        if (hit)
        {
            res.rename[t] = in_zone[*hit];
            continue;
        }
        for (auto &c : cands)
            if (ps2_lib.by_name.count(c))
            {
                hit = &c;
                break;
            }
        Bytes ch, name;
        if (hit)
        {
            ch = ps2_lib.chunk(*hit);
            name = ps2_lib.by_name.at(*hit).name;
        }
        else
        {
            std::shared_ptr<Tex> pt;
            Bytes srcname;
            bool found = false;
            auto oi = own.find(lower(t));
            if (oi != own.end())
            {
                pt = psp_texture(*oi->second.txd, oi->second.s, oi->second.e);
                srcname = oi->second.name;
                found = true;
            }
            else
            {
                auto li = psp_lib.by_name.find(lower(t));
                if (li != psp_lib.by_name.end())
                {
                    pt = psp_texture(*psp_lib.members.get(li->second.m), li->second.s, li->second.e);
                    srcname = li->second.name;
                    found = true;
                }
            }
            if (!pt)
            {
                if (found) // port 4444: there but not readable
                    log(fmt("  %s: texture %s is in the PSP files but its format can't be read, its triangles left out",
                            zone.c_str(), t.c_str()));
                else
                    log(fmt("  %s: texture %s not found in the PSP files, its triangles left out", zone.c_str(), t.c_str()));
                continue;
            }
            auto tm = ps2_lib.tmpl(pt->w, pt->h, pt->depth);
            if (!tm && pt->depth == 4)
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
            {
                log(fmt("  %s: no PS2 texture of size %lldx%lld %lld-bit to build %s on, its triangles left out", zone.c_str(),
                        (long long)pt->w, (long long)pt->h, (long long)pt->depth, t.c_str()));
                continue;
            }
            name = srcname;
            ch = ps2_texture_chunk(*pt, name, *tm);
        }
        res.rename[t] = name;
        for (auto &m : txds)
            if (!have[m].count(lower(name)))
                res.add[m].push_back(ch);
    }
    return res;
}

// ---------------------------------------------------------------------------------------------- PSP TEXTURES (0183)
static const double LAYOUT_MIN = 0.8, LAYOUT_2D_MIN = 0.5;

static std::shared_ptr<Tex> ps2_decode(const Bytes &d, int64_t s, int64_t e)
{
    auto r = ps2_raster(d, s, e);
    if (!r || (r->fmt != 0x4504 && r->fmt != 0x2504) || (r->depth != 4 && r->depth != 8))
        return nullptr;
    int64_t w = r->w, h = r->h, dep = r->depth;
    auto order = ps2_index_order(w, h, dep);
    Bytes img = sl_from(r->pix, 80);
    if (order.empty())
        raise(Exc::Value, "max() arg is an empty sequence");
    int64_t mx = *std::max_element(order.begin(), order.end());
    if ((int64_t)img.size() * 8 < mx * dep + dep)
        return nullptr;
    auto t = std::make_shared<Tex>();
    t->idx.reserve((size_t)(w * h));
    for (int64_t i = 0; i < w * h; i++)
        t->idx.push_back(get_px(img, order[(size_t)i], dep));
    int64_t n = dep == 4 ? 16 : 256;
    Bytes raw = sl(r->pal, 80, 80 + 4 * n);
    std::vector<Bytes> cols;
    for (int64_t i = 0; i < n; i++)
        cols.push_back(sl(raw, 4 * i, 4 * i + 4));
    if (n == 256)
    {
        std::vector<Bytes> c2(256);
        for (int i = 0; i < 256; i++)
            c2[i] = ((i & 0x18) == 0x08 || (i & 0x18) == 0x10) ? cols[i ^ 0x18] : cols[i];
        cols = c2;
    }
    for (auto &c : cols)
    {
        if (c.size() == 4)
        {
            int64_t a = std::min<int64_t>(255, (int64_t)(uint8_t)c[3] * 255 / 128);
            c[3] = (char)a;
        }
        else
            c = Bytes(4, '\0');
    }
    auto ch = chunks(d, s + 12, e);
    if (ch.empty())
        raise(Exc::Index, "list index out of range");
    t->w = w;
    t->h = h;
    t->depth = dep;
    t->pal = cols;
    t->fa = u32(d, ch[0].s + 4);
    t->mip = r->mipval;
    t->r = r;
    return t;
}

static const Bytes &pal_at(const Tex &t, int64_t i)
{
    static const Bytes z(4, '\0');
    return (i >= 0 && i < (int64_t)t.pal.size()) ? t.pal[(size_t)i] : z;
}

static std::vector<int64_t> scale_idx(const Tex &t, int64_t W, int64_t H)
{
    std::vector<int64_t> out;
    out.reserve((size_t)std::max<int64_t>(0, W * H));
    for (int64_t y = 0; y < H; y++)
        for (int64_t x = 0; x < W; x++)
        {
            int64_t i = floordiv(y * t.h, H) * t.w + floordiv(x * t.w, W);
            if (i < 0)
                i += (int64_t)t.idx.size();
            if (i < 0 || i >= (int64_t)t.idx.size())
                raise(Exc::Index, "list index out of range");
            out.push_back(t.idx[(size_t)i]);
        }
    return out;
}

static double picture_diff(const Tex &a, const Tex &b)
{
    int64_t W = std::max(a.w, b.w), H = std::max(a.h, b.h);
    auto ia = scale_idx(a, W, H), ib = scale_idx(b, W, H);
    int64_t t = 0;
    size_t n = std::min(ia.size(), ib.size());
    for (size_t i = 0; i < n; i++)
    {
        const Bytes &p = pal_at(a, ia[i]), &q = pal_at(b, ib[i]);
        t += std::llabs(comp(p, 0) - comp(q, 0)) + std::llabs(comp(p, 1) - comp(q, 1)) + std::llabs(comp(p, 2) - comp(q, 2)) +
             std::llabs(comp(p, 3) - comp(q, 3)) / 2;
    }
    return (double)t / (3.5 * (double)std::max<int64_t>(1, (int64_t)ia.size()));
}

static std::vector<double> luma16(const Tex &t)
{
    std::vector<double> acc(256, 0.0);
    std::vector<int64_t> cnt(256, 0);
    for (int64_t y = 0; y < t.h; y++)
    {
        int64_t gy = floordiv(y * 16, t.h);
        for (int64_t x = 0; x < t.w; x++)
        {
            int64_t i = y * t.w + x;
            if (i >= (int64_t)t.idx.size())
                break; // (the row slice ends with the pixels)
            const Bytes &p = pal_at(t, t.idx[(size_t)i]);
            int64_t k = gy * 16 + floordiv(x * 16, t.w);
            acc[(size_t)k] += (0.3 * comp(p, 0) + 0.59 * comp(p, 1) + 0.11 * comp(p, 2)) * comp(p, 3) / 255.0;
            cnt[(size_t)k] += 1;
        }
    }
    std::vector<double> out(256);
    for (int k = 0; k < 256; k++)
        out[k] = cnt[k] ? acc[k] / (double)cnt[k] : 0.0;
    return out;
}

static double layout_match(const Tex &a, const Tex &b)
{
    auto A = luma16(a), B = luma16(b);
    PySum sa, sb;
    for (double x : A)
        sa.add(x);
    for (double x : B)
        sb.add(x);
    double ma = sa.get() / 256.0, mb = sb.get() / 256.0;
    for (auto &x : A)
        x -= ma;
    for (auto &x : B)
        x -= mb;
    PySum sab, saa, sbb;
    for (int i = 0; i < 256; i++)
        sab.add(A[i] * B[i]);
    for (double x : A)
        saa.add(x * x);
    for (double y : B)
        sbb.add(y * y);
    double vab = sab.get(), vaa = saa.get(), vbb = sbb.get();
    if (vaa < 1e-6 || vbb < 1e-6)
        return (vaa < 1e-6 && vbb < 1e-6) ? 1.0 : 0.0;
    return vab / pw(vaa * vbb, 0.5);
}

static Tex to16(const Tex &t)
{
    ODict<int64_t, int64_t> use;
    for (int64_t i : t.idx)
        use[i] += 1;
    std::vector<std::pair<int64_t, int64_t>> items(use.items.begin(), use.items.end());
    std::stable_sort(items.begin(), items.end(), [](const auto &x, const auto &y) { return x.second > y.second; });
    std::vector<int64_t> keep;
    for (size_t i = 0; i < items.size() && i < 16; i++)
        keep.push_back(items[i].first);
    auto palx = [&](int64_t i) -> const Bytes & {
        if (i < 0)
            i += (int64_t)t.pal.size();
        if (i < 0 || i >= (int64_t)t.pal.size())
            raise(Exc::Index, "list index out of range");
        return t.pal[(size_t)i];
    };
    std::vector<Bytes> cols;
    for (int64_t i : keep)
        cols.push_back(palx(i));
    while (cols.size() < 16)
        cols.push_back(Bytes(4, '\0'));
    std::unordered_map<int64_t, int64_t> near;
    for (auto &kv : use)
    {
        const Bytes &c = palx(kv.first);
        if (keep.empty())
            raise(Exc::Value, "min() arg is an empty sequence");
        int64_t best = 0, bd = 0;
        for (size_t j = 0; j < keep.size(); j++)
        {
            int64_t s = 0;
            for (int k = 0; k < 4; k++)
            {
                int64_t dlt = comp(c, k) - comp(cols[j], k);
                s += dlt * dlt;
            }
            if (j == 0 || s < bd)
            {
                best = (int64_t)j;
                bd = s;
            }
        }
        near[kv.first] = best;
    }
    Tex o = t;
    o.depth = 4;
    o.pal = cols;
    o.idx.clear();
    for (int64_t i : t.idx)
        o.idx.push_back(near[i]);
    return o;
}

static std::optional<Bytes> ps2_chunk_for(const Tex &pt, const Bytes &name, const TexLib &ps2_lib, const Tex *like,
                                          const Bytes *own, std::optional<uint32_t> fa)
{
    Tex t = pt;
    t.fa = fa ? *fa : (pt.has_fa ? pt.fa : 0x1102);
    std::vector<std::array<int64_t, 3>> tries{{t.w, t.h, t.depth}};
    if (t.depth == 4)
        tries.push_back({t.w, t.h, 8});
    if (like)
    {
        tries.push_back({like->w, like->h, like->depth});
        tries.push_back({like->w, like->h, like->depth == 4 ? 8 : 4});
    }
    for (auto &tr : tries)
    {
        int64_t W = tr[0], H = tr[1], D = tr[2];
        auto tm = ps2_lib.tmpl(W, H, D);
        if (!tm && own && like && W == like->w && H == like->h && D == like->depth && like->mip == 0 && like->r->ver == 2)
            tm = Template{*own, ps2_raster(*own, 0, (int64_t)own->size())};
        if (!tm)
            continue;
        Tex u = t;
        if (W != t.w || H != t.h)
        {
            u.idx = scale_idx(u, W, H);
            u.w = W;
            u.h = H;
        }
        if (D == 4 && u.depth == 8)
            u = to16(u);
        else if (D == 8 && u.depth == 4)
        {
            u.depth = 8;
            while (u.pal.size() < 256)
                u.pal.push_back(Bytes(4, '\0'));
        }
        return ps2_texture_chunk(u, name, *tm);
    }
    return std::nullopt;
}

static Bytes txd_replace(const Bytes &d, const std::unordered_map<Bytes, Bytes> &nw)
{
    auto sub = chunks(d, 12, 12 + (int64_t)u32(d, 4));
    Bytes body;
    for (auto &c : sub)
    {
        Bytes piece = sl(d, c.s - 12, c.e);
        if (c.cid == 0x15)
        {
            Bytes one;
            pu16(one, 1);
            pu16(one, 0);
            auto tt = txd_textures(chunk(0x16, chunk(0x01, one) + piece));
            Bytes nm = tt.empty() ? Bytes() : std::get<0>(tt[0]);
            auto it = nw.find(lower(nm));
            if (it != nw.end())
                piece = it->second;
        }
        body += piece;
    }
    return chunk(0x16, body, u32(d, 8));
}

// [(asset guid or None, txd bytes)]
static std::vector<std::pair<std::optional<Bytes>, Bytes>> tex_dicts(const Bytes &name, const Bytes &data)
{
    std::vector<std::pair<std::optional<Bytes>, Bytes>> out;
    if (ends(name, ".txd"))
    {
        if (data.compare(0, 4, Bytes("\x16\0\0\0", 4)) == 0 && data.size() >= 4)
            out.push_back({std::nullopt, data});
        return out;
    }
    if (!has(data, "rwID_TEXDICTIONARY"))
        return out;
    for (auto &c : chunks(data))
        if (c.cid == 0x716)
        {
            Bytes p = data.substr((size_t)c.s, (size_t)(c.e - c.s));
            AssetHeader h = asset_header(p);
            if (h.type == "rwID_TEXDICTIONARY")
                out.push_back({h.guid, sl_from(p, h.off)});
        }
    return out;
}

static bool keep_ps2_texture(const Bytes &member, const Bytes &n)
{
    static const std::set<Bytes> names{"cross_on", "cross_off", "circle_on", "circle_off", "square_on", "square_off",
                                       "triangle_on", "triangle_off"};
    return member == "globalstream" && names.count(n);
}
static bool is_2d_picture(const Bytes &member, const Bytes &name)
{
    Bytes n = lower(name);
    return member == "globalstream" || starts(n, "icon_") || starts(n, "sho_");
}

using Want = std::function<bool(const Bytes &, double)>; // want(n, lm) (the other arguments aren't used)

// port 8304: force: textures given the PSP's picture even where the PS2's can't be read to compare (a 32-bit one:
// Sad Daddy's tongue)
// port 11601: psp_all: a name the PSP doesn't keep in this file is looked up in every PSP TXD file (the game draws one
// picture per name, so the PSP's picture is the one for every file that has the name)
static std::optional<Bytes> swap_textures(const Bytes &member, const Bytes &data, const Bytes &psp_data, const TexLib &ps2_lib,
                                          const Want &want, const std::set<Bytes> *force = nullptr,
                                          const TexLib *psp_all = nullptr)
{
    struct Src
    {
        std::shared_ptr<const Bytes> txd;
        int64_t s, e;
    };
    std::unordered_map<Bytes, Src> psp;
    for (auto &gt : tex_dicts(member, psp_data))
    {
        auto txd = std::make_shared<const Bytes>(gt.second);
        for (auto &t : txd_textures(*txd))
        {
            const Bytes &n = std::get<0>(t);
            if (!n.empty() && !psp.count(lower(n)))
                psp[lower(n)] = {txd, std::get<1>(t), std::get<2>(t)};
        }
    }
    if (psp.empty() && !psp_all)
        return std::nullopt;
    std::vector<std::shared_ptr<const Bytes>> kept11601; // (the other files' TXDs, while their textures are used)
    ODict<Bytes, Bytes> new_payloads;
    std::optional<Bytes> new_file;
    for (auto &gt : tex_dicts(member, data))
    {
        const Bytes &txd = gt.second;
        std::unordered_map<Bytes, Bytes> rep;
        for (auto &t : txd_textures(txd))
        {
            const Bytes &n = std::get<0>(t);
            int64_t s = std::get<1>(t), e = std::get<2>(t);
            auto si = psp.find(lower(n));
            if (si == psp.end() && psp_all) // port 11601
            {
                auto li = psp_all->by_name.find(lower(n));
                if (li != psp_all->by_name.end())
                {
                    try
                    {
                        auto d = psp_all->members.get(li->second.m);
                        kept11601.push_back(d);
                        si = psp.emplace(lower(n), Src{d, li->second.s, li->second.e}).first;
                    }
                    catch (PyError &)
                    {
                    }
                }
            }
            if (si == psp.end())
                continue;
            auto a = ps2_decode(txd, s, e);
            auto b = psp_texture(*si->second.txd, si->second.s, si->second.e);
            if (!a && b && force && force->count(lower(n))) // port 8304
            {
                auto chs = chunks(txd, s + 12, e);
                std::optional<uint32_t> fa;
                if (!chs.empty())
                    fa = u32(txd, chs[0].s + 4);
                auto ch = ps2_chunk_for(*b, n, ps2_lib, nullptr, nullptr, fa);
                if (ch)
                    rep[lower(n)] = *ch;
                continue;
            }
            if (!a || !b)
                continue;
            double dv = (a->w == b->w && a->h == b->h) ? picture_diff(*a, *b) : 99.0;
            if (dv < 2)
                continue;
            double lm = layout_match(*a, *b);
            if (!want(n, lm))
                continue;
            Bytes own = sl(txd, s, e);
            auto ch = ps2_chunk_for(*b, n, ps2_lib, a.get(), &own, a->fa);
            if (!ch)
                continue;
            rep[lower(n)] = *ch;
        }
        if (!rep.empty())
        {
            Bytes nt = txd_replace(txd, rep);
            if (!gt.first)
                new_file = nt;
            else
            {
                Bytes hdr = psp_payload(data, *gt.first).first;
                new_payloads[*gt.first] = hdr + nt;
            }
        }
    }
    if (new_file)
        return new_file;
    if (!new_payloads.empty())
        return rebuild_stream(data, new_payloads);
    return std::nullopt;
}

// port 11600: PSP AUDIT (psp_tool --audit, audit.cpp): the same texture tests swap_textures makes, for the audit's
// report of what PSP mode still shows from the PS2 disc
TexCompare11600 tex_compare11600(const Bytes &ps2_txd, int64_t s, int64_t e, const Bytes &psp_txd, int64_t ps, int64_t pe)
{
    TexCompare11600 r;
    std::shared_ptr<Tex> a, b;
    try
    {
        a = ps2_decode(ps2_txd, s, e);
    }
    catch (PyError &)
    {
        a = nullptr;
    }
    try
    {
        b = psp_texture(psp_txd, ps, pe);
    }
    catch (PyError &)
    {
        b = nullptr;
    }
    r.ps2_read = a != nullptr;
    r.psp_read = b != nullptr;
    if (!a || !b)
        return r;
    r.same_size = a->w == b->w && a->h == b->h;
    r.w = a->w;
    r.h = a->h;
    r.pw = b->w;
    r.ph = b->h;
    try
    {
        r.diff = r.same_size ? picture_diff(*a, *b) : 99.0;
        r.layout = layout_match(*a, *b);
    }
    catch (PyError &)
    {
    }
    return r;
}
std::vector<std::pair<std::optional<Bytes>, Bytes>> tex_dicts11600(const Bytes &member, const Bytes &data)
{
    return tex_dicts(member, data);
}
bool keep_ps2_texture11600(const Bytes &member, const Bytes &lower_name) { return keep_ps2_texture(member, lower_name); }
bool is_2d_picture11600(const Bytes &member, const Bytes &name) { return is_2d_picture(member, name); }
double layout_min11600(bool picture2d) { return picture2d ? LAYOUT_2D_MIN : LAYOUT_MIN; }

// ---------------------------------------------------------------------------------------------- sky domes (0169)
struct EntHead
{
    Bytes cls, guid, link;
};
static EntHead entity_head(const Bytes &p)
{
    EntHead h;
    Bytes section;
    int64_t o = 4;
    while (o + 8 <= (int64_t)p.size())
    {
        uint32_t size = u32(p, o), tag = u32(p, o + 4);
        if (size < 8 || o + (int64_t)size > (int64_t)p.size())
            break;
        Bytes d = p.substr((size_t)o + 8, size - 8);
        if (tag == 0x20000000)
            h.cls = cstr(d);
        else if (tag == 0x40000000)
            h.guid = hex(sl(d, 0, 16));
        else if (tag == 0x80000000)
            section = cstr(d);
        else if (tag == 0 && section == "CSystemCommands" && d.size() >= 16 && h.link.empty())
            h.link = hex(sl(d, 0, 16));
        o += size;
    }
    return h;
}

// port 4431: in PSP ROOMS the pickups (CPickupItem, CDynamicHealthItem) with a twin (same guid) in the PSP zone get
// the PSP's position: only the 3 position floats of their CSystemCommands matrix (attribute 1, 64 bytes, the last
// one); the PS2's rotation / scale and every other byte kept (ho_2_room205's letter inside the PSP table)
static bool placed_class(const Bytes &c) { return c == "CPickupItem" || c == "CDynamicHealthItem"; }

// offset in entity payload p of its CSystemCommands matrix (the last 64-byte attribute 1 there), or -1
static int64_t item_matrix_at(const Bytes &p)
{
    int64_t o = 4, at = -1;
    Bytes sec;
    while (o + 8 <= (int64_t)p.size())
    {
        uint32_t size = u32(p, o), tag = u32(p, o + 4);
        if (size < 8 || o + (int64_t)size > (int64_t)p.size())
            break;
        if (tag == 0x80000000)
            sec = cstr(p.substr((size_t)o + 8, size - 8));
        else if (sec == "CSystemCommands" && tag == 1 && size - 8 == 64)
            at = o + 8;
        o += size;
    }
    return at;
}

static Bytes place_items_as_psp(const Bytes &data, const Bytes &psp_data, int64_t &moved)
{
    std::map<Bytes, Bytes> twins;
    for (auto &c : chunks(psp_data))
        if (c.cid == 0x704)
        {
            Bytes p = psp_data.substr((size_t)c.s, (size_t)(c.e - c.s));
            EntHead h = entity_head(p);
            int64_t at = placed_class(h.cls) ? item_matrix_at(p) : -1;
            if (at >= 0)
                twins[h.guid] = p.substr((size_t)at + 48, 12);
        }
    Bytes out = data;
    moved = 0;
    for (auto &c : chunks(data))
    {
        if (c.cid != 0x704)
            continue;
        Bytes p = data.substr((size_t)c.s, (size_t)(c.e - c.s));
        EntHead h = entity_head(p);
        auto tw = twins.find(h.guid);
        if (!placed_class(h.cls) || tw == twins.end())
            continue;
        int64_t at = item_matrix_at(p);
        if (at < 0 || p.substr((size_t)at + 48, 12) == tw->second)
            continue;
        out.replace((size_t)(c.s + at + 48), 12, tw->second);
        moved++;
    }
    return out;
}

struct Sky
{
    Bytes guid, ep, ap;
    int64_t off;
};
static std::vector<Sky> zone_skies(const Bytes &data)
{
    std::unordered_map<Bytes, std::pair<Bytes, int64_t>> assets;
    std::vector<Sky> out;
    for (auto &c : chunks(data))
    {
        Bytes p = data.substr((size_t)c.s, (size_t)(c.e - c.s));
        if (c.cid == 0x716)
        {
            AssetHeader h = asset_header(p);
            if (h.type == "rwID_RWS")
                assets[h.guid] = {p, h.off};
        }
        else if (c.cid == 0x704 && has(p, "CSkyDome"))
        {
            EntHead e = entity_head(p);
            auto it = assets.find(e.link);
            if (e.cls == "CSkyDome" && it != assets.end())
                out.push_back({e.guid, p, it->second.first, it->second.second});
        }
    }
    return out;
}

static std::optional<Bytes> sky_template(const Members &ps2_members)
{
    for (auto &z : ps2_members.names())
    {
        if (has(z, "."))
            continue;
        std::shared_ptr<const Bytes> d;
        try
        {
            d = ps2_members.get(z);
        }
        catch (PyError &)
        {
            continue;
        }
        if (!has(*d, "CSkyDome"))
            continue;
        for (auto &sk : zone_skies(*d))
            for (auto &c : chunks(sk.ap, sk.off))
                if (c.cid == 0x10)
                    return sl(sk.ap, c.s - 12, c.e);
    }
    return std::nullopt;
}

struct PiTex
{
    Bytes name;
    int64_t w, h, dep;
    std::vector<int64_t> idx;
    std::vector<Bytes> pal;
    uint32_t fa;
};
static std::vector<PiTex> pi_textures(const Bytes &b)
{
    std::vector<PiTex> out;
    int64_t start = 4;
    for (int64_t o = 0; o < std::min<int64_t>((int64_t)b.size(), 32); o += 4)
        if (sl(b, o, o + 4) == Bytes("\x18\0\0\0", 4))
        {
            start = o;
            break;
        }
    struct Img
    {
        int64_t w, h, dep, stride;
        Bytes px;
        std::vector<Bytes> pal;
    };
    std::optional<Img> img;
    for (auto &c : chunks(b, start))
    {
        if (c.cid == 0x18)
        {
            auto ch = chunks(b, c.s, c.e);
            if (!ch.empty() && ch[0].cid == 0x01)
            {
                need(b, ch[0].s, 16);
                int64_t w = u32(b, ch[0].s), h = u32(b, ch[0].s + 4), dep = u32(b, ch[0].s + 8), stride = u32(b, ch[0].s + 12);
                Bytes px = sl(b, ch[0].e, ch[0].e + stride * h);
                int64_t n = dep == 4 ? 16 : dep == 8 ? 256 : 0;
                std::vector<Bytes> pal;
                for (int64_t i = 0; i < n; i++)
                    pal.push_back(sl(b, ch[0].e + stride * h + 4 * i, ch[0].e + stride * h + 4 * i + 4));
                if (n && stride >= w * dep / 8)
                    img = Img{w, h, dep, stride, px, pal};
                else
                    img.reset();
            }
        }
        else if (c.cid == 0x06 && img)
        {
            auto ch = chunks(b, c.s, c.e);
            uint32_t fa = (!ch.empty() && ch[0].cid == 0x01) ? (u32(b, ch[0].s) & 0xFFFF) : 0x1102;
            Bytes name = ch.size() > 1 ? cstr(sl(b, ch[1].s, ch[1].e)) : Bytes();
            PiTex t{name, img->w, img->h, img->dep, {}, img->pal, fa};
            for (int64_t y = 0; y < img->h; y++)
                for (int64_t x = 0; x < img->w; x++)
                {
                    if (img->dep == 4 && img->stride < img->w)
                        t.idx.push_back((at(img->px, y * img->stride + x / 2) >> (4 * (x & 1))) & 15);
                    else
                        t.idx.push_back(at(img->px, y * img->stride + x) & (img->dep == 4 ? 15 : 255));
                }
            out.push_back(std::move(t));
            img.reset();
        }
    }
    return out;
}

static std::optional<Bytes> ps2_texture_from_image(const PiTex &p, const TexLib &ps2_lib)
{
    std::vector<std::array<int64_t, 3>> sizes{{p.w, p.h, p.dep}, {p.w, p.h, 8}};
    std::vector<std::array<int64_t, 3>> sq;
    for (auto &kv : ps2_lib.templates)
        if (kv.first[0] == kv.first[1] && kv.first[0] >= std::max(p.w, p.h))
            sq.push_back(kv.first);
    std::sort(sq.begin(), sq.end(), [](const auto &a, const auto &b) { return std::make_pair(a[0], a[2]) < std::make_pair(b[0], b[2]); });
    sizes.insert(sizes.end(), sq.begin(), sq.end());
    for (auto &sz : sizes)
    {
        int64_t W = sz[0], H = sz[1], D = sz[2];
        auto tm = ps2_lib.tmpl(W, H, D);
        if (!tm)
            continue;
        std::vector<Bytes> p2 = p.pal;
        int64_t want = D == 8 ? 256 : 16;
        while ((int64_t)p2.size() < want)
            p2.push_back(Bytes(4, '\0'));
        if (D == 4 && p.pal.size() > 16)
            continue;
        Tex t;
        t.name = p.name;
        t.w = W;
        t.h = H;
        t.depth = D;
        t.pal.assign(p2.begin(), p2.begin() + std::min<size_t>(p2.size(), (size_t)want));
        for (int64_t y = 0; y < H; y++)
            for (int64_t x = 0; x < W; x++)
            {
                int64_t i = floordiv(y * p.h, H) * p.w + floordiv(x * p.w, W);
                if (i < 0)
                    i += (int64_t)p.idx.size();
                if (i < 0 || i >= (int64_t)p.idx.size())
                    raise(Exc::Index, "list index out of range");
                t.idx.push_back(p.idx[(size_t)i]);
            }
        t.fa = p.fa;
        return ps2_texture_chunk(t, p.name, *tm);
    }
    return std::nullopt;
}

static Bytes class_table_add(const Bytes &p, const Bytes &cls, const Bytes &after)
{
    uint32_t n = u32(p, 0);
    int64_t o = 4;
    std::vector<std::pair<Bytes, int64_t>> rows;
    for (uint32_t i = 0; i < n; i++)
    {
        size_t j = p.find('\0', (size_t)o);
        if (j == Bytes::npos || (int64_t)j < o)
            raise(Exc::Value, "subsection not found");
        Bytes name = p.substr((size_t)o, j - (size_t)o);
        o = ((int64_t)j + 1 + 3) & ~(int64_t)3;
        rows.push_back({name, u32(p, o)});
        o += 4;
    }
    Bytes tail = sl_from(p, o);
    bool hit = false;
    for (auto &r : rows)
        if (r.first == cls)
        {
            r.second += 1;
            hit = true;
            break;
        }
    if (!hit)
    {
        size_t at_ = rows.size();
        for (size_t i = 0; i < rows.size(); i++)
            if (rows[i].first == after)
            {
                at_ = i + 1;
                break;
            }
        rows.insert(rows.begin() + (int64_t)at_, {cls, 1});
    }
    Bytes out;
    pu32(out, (uint32_t)rows.size());
    for (auto &r : rows)
    {
        Bytes nm = r.first + Bytes(1, '\0');
        out += nm + Bytes((4 - nm.size() % 4) % 4, '\xbf');
        pu32(out, (uint32_t)r.second);
    }
    return out + tail;
}

// (new zone bytes, texture chunks) or nullopt
static std::optional<std::pair<Bytes, std::vector<Bytes>>> sky_zone(const Bytes &name, const Bytes &ps2_data,
                                                                    const Bytes &psp_data, const std::optional<Bytes> &tmpl,
                                                                    const TexLib &ps2_lib, const Log &log)
{
    std::set<Bytes> have;
    for (auto &s : zone_skies(ps2_data))
        have.insert(s.guid);
    std::vector<Sky> add;
    for (auto &s : zone_skies(psp_data))
        if (!have.count(s.guid))
            add.push_back(s);
    if (add.empty())
        return std::nullopt;
    if (!tmpl)
        return std::nullopt;
    std::vector<std::pair<Bytes, Bytes>> new_chunks;
    std::vector<Bytes> tex;
    for (auto &sk : add)
    {
        Bytes rw;
        for (auto &c : chunks(sk.ap, sk.off))
        {
            if (c.cid == 0x23)
            {
                for (auto &t : pi_textures(sl(sk.ap, c.s, c.e)))
                {
                    auto ch = ps2_texture_from_image(t, ps2_lib);
                    if (!ch)
                        return std::nullopt;
                    tex.push_back(*ch);
                }
                continue;
            }
            Bytes body = sl(sk.ap, c.s - 12, c.e);
            if (c.cid == 0x10)
            {
                auto r = gm::convert_clump_full(*tmpl, body, log, name + " sky dome", true);
                if (!r.second)
                {
                    log("  " + name + ": sky dome left out (" + r.first + ")");
                    return std::nullopt;
                }
                body = r.first;
            }
            rw += body;
        }
        Bytes hdr = replace_all(sl(sk.ap, 0, sk.off), "\\PSP\\", "\\PS2\\");
        poke<uint32_t>(hdr, sk.off - 4, (uint32_t)rw.size());
        new_chunks.push_back({hdr + rw, sk.ep});
    }
    Bytes out;
    bool placed = false;
    for (auto &c : chunks(ps2_data))
    {
        Bytes p = ps2_data.substr((size_t)c.s, (size_t)(c.e - c.s));
        if (c.cid == 0x71C)
            for (size_t i = 0; i < new_chunks.size(); i++)
                p = class_table_add(p, "CSkyDome", "CZoneCollision");
        out += packI({c.cid, (uint32_t)p.size(), c.ver}) + p;
        if (!placed && c.cid == 0x704 && entity_head(p).cls == "CZoneCollision")
        {
            for (auto &ae : new_chunks)
                out += packI({0x716, (uint32_t)ae.first.size(), c.ver}) + ae.first + packI({0x704, (uint32_t)ae.second.size(), c.ver}) +
                       ae.second;
            placed = true;
        }
    }
    if (!placed)
        return std::nullopt;
    return std::make_pair(out, tex);
}

// ---------------------------------------------------------------------------------------------- prop collision
static const size_t COLL_LEAF = 4;
using Tri4 = std::array<int64_t, 4>;

static Bytes colltree_bytes(const std::vector<V3> &pos, const std::vector<Tri4> &tris, uint32_t ver)
{
    std::vector<std::pair<V3, V3>> boxes;
    for (auto &t : tris)
    {
        const V3 *p[3] = {&pos.at((size_t)t[0]), &pos.at((size_t)t[1]), &pos.at((size_t)t[2])};
        V3 lo, hi;
        for (int j = 0; j < 3; j++)
        {
            lo[j] = std::min(std::min((*p[0])[j], (*p[1])[j]), (*p[2])[j]);
            hi[j] = std::max(std::max((*p[0])[j], (*p[1])[j]), (*p[2])[j]);
        }
        boxes.push_back({lo, hi});
    }
    struct Split
    {
        int ax;
        int64_t l1, l2;
        double lv;
        int64_t r1, r2;
        double rv;
    };
    std::vector<std::optional<Split>> splits;
    std::vector<int64_t> order;
    std::function<int64_t(std::vector<int64_t>)> split;
    auto node = [&](const std::vector<int64_t> &ids) -> std::array<int64_t, 3> {
        if (ids.size() <= COLL_LEAF)
        {
            int64_t first = (int64_t)order.size();
            order.insert(order.end(), ids.begin(), ids.end());
            return {0, (int64_t)ids.size(), first};
        }
        return {0, 0xFF, split(ids)};
    };
    split = [&](std::vector<int64_t> ids) -> int64_t {
        std::unordered_map<int64_t, V3> cen;
        for (int64_t i : ids)
            for (int j = 0; j < 3; j++)
                cen[i][j] = (boxes[(size_t)i].first[j] + boxes[(size_t)i].second[j]) / 2;
        V3 ext;
        for (int j = 0; j < 3; j++)
        {
            double mx = cen[ids[0]][j], mn = cen[ids[0]][j];
            for (int64_t i : ids)
            {
                if (cen[i][j] > mx)
                    mx = cen[i][j];
                if (cen[i][j] < mn)
                    mn = cen[i][j];
            }
            ext[j] = mx - mn;
        }
        double em = ext[0];
        for (int j = 1; j < 3; j++)
            if (ext[j] > em)
                em = ext[j];
        int ax = 0;
        while (!(ext[ax] == em))
            ax++;
        std::stable_sort(ids.begin(), ids.end(), [&](int64_t a, int64_t b) { return cen[a][ax] < cen[b][ax]; });
        size_t h = ids.size() / 2;
        std::vector<int64_t> lo(ids.begin(), ids.begin() + (int64_t)h), hi(ids.begin() + (int64_t)h, ids.end());
        int64_t me = (int64_t)splits.size();
        splits.push_back(std::nullopt);
        double lv = boxes[(size_t)lo[0]].second[ax];
        for (int64_t i : lo)
            if (boxes[(size_t)i].second[ax] > lv)
                lv = boxes[(size_t)i].second[ax];
        double rv = boxes[(size_t)hi[0]].first[ax];
        for (int64_t i : hi)
            if (boxes[(size_t)i].first[ax] < rv)
                rv = boxes[(size_t)i].first[ax];
        auto ln = node(lo);
        auto rn = node(hi);
        splits[(size_t)me] = Split{ax, ln[1], ln[2], lv, rn[1], rn[2], rv};
        return me;
    };
    if (tris.size() <= COLL_LEAF)
    {
        for (size_t i = 0; i < tris.size(); i++)
            order.push_back((int64_t)i);
    }
    else
    {
        std::vector<int64_t> all;
        for (size_t i = 0; i < tris.size(); i++)
            all.push_back((int64_t)i);
        split(all);
    }
    if (boxes.empty())
        raise(Exc::Value, "min() arg is an empty sequence");
    V3 lo = boxes[0].first, hi = boxes[0].second;
    for (auto &b : boxes)
        for (int j = 0; j < 3; j++)
        {
            if (b.first[j] < lo[j])
                lo[j] = b.first[j];
            if (b.second[j] > hi[j])
                hi[j] = b.second[j];
        }
    Bytes body;
    pu32(body, 1);
    for (int j = 0; j < 3; j++)
        pf(body, lo[j]);
    for (int j = 0; j < 3; j++)
        pf(body, hi[j]);
    pu32(body, (uint32_t)tris.size());
    pu32(body, (uint32_t)splits.size());
    for (auto &s : splits)
    {
        body.push_back((char)(s->ax * 4 + 1));
        body.push_back((char)s->l1);
        pu16(body, (uint16_t)s->l2);
        pf(body, s->lv);
        body.push_back((char)(s->ax * 4));
        body.push_back((char)s->r1);
        pu16(body, (uint16_t)s->r2);
        pf(body, s->rv);
    }
    for (int64_t x : order)
        pu16(body, (uint16_t)x);
    Bytes out;
    pu32(out, 0x37002);
    return out + chunk(0x2C, chunk(0x01, body, ver), ver);
}

struct SecInfo
{
    Bytes head;
    std::vector<V3> pos;
    std::vector<std::pair<int64_t, Bytes>> extra;
    std::vector<Tri4> tris;
    Bytes tail;
};
static SecInfo sector_read(const NP &sec, uint32_t fmt_)
{
    const Bytes &b = R(R(sec).find(0x01)).data;
    need(b, 0, 12);
    int32_t nt = i32(b, 4), nv = i32(b, 8);
    SecInfo s;
    int64_t o = 44;
    for (int32_t i = 0; i < nv; i++)
    {
        need(b, o + 12 * (int64_t)i, 12);
        s.pos.push_back({f32(b, o + 12 * i), f32(b, o + 12 * i + 4), f32(b, o + 12 * i + 8)});
    }
    o += 12 * (int64_t)std::max(0, nv);
    int64_t nvp = std::max(0, nv);
    for (auto bs : {std::make_pair(0x10u, 4), std::make_pair(0x08u, 4)})
        if (fmt_ & bs.first)
        {
            s.extra.push_back({bs.second, sl(b, o, o + bs.second * nv)});
            o += bs.second * (int64_t)nv;
        }
    int64_t ntex = (fmt_ >> 16) & 0xFF;
    if (!ntex)
        ntex = (fmt_ & 0x80) ? 2 : ((fmt_ & 0x04) ? 1 : 0);
    for (int64_t k = 0; k < ntex; k++)
    {
        s.extra.push_back({8, sl(b, o, o + 8 * (int64_t)nv)});
        o += 8 * (int64_t)nv;
    }
    (void)nvp;
    for (int32_t i = 0; i < nt; i++)
    {
        need(b, o + 8 * (int64_t)i, 8);
        s.tris.push_back({u16(b, o + 8 * i), u16(b, o + 8 * i + 2), u16(b, o + 8 * i + 4), u16(b, o + 8 * i + 6)});
    }
    s.head = sl(b, 0, 44);
    s.tail = sl_from(b, o + 8 * (int64_t)nt);
    return s;
}

static const V3 &vat(const std::vector<V3> &v, int64_t i)
{
    if (i < 0)
        i += (int64_t)v.size();
    if (i < 0 || i >= (int64_t)v.size())
        raise(Exc::Index, "list index out of range");
    return v[(size_t)i];
}

static std::optional<double> floor_y(const std::vector<SecInfo> &sectors, double x, double z, double below)
{
    std::optional<double> best;
    for (auto &s : sectors)
        for (auto &t : s.tris)
        {
            const V3 &a = vat(s.pos, t[0]), &b = vat(s.pos, t[1]), &c = vat(s.pos, t[2]);
            V3 u = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
            V3 v = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
            V3 n = {u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]};
            if (n[1] <= 0 || n[1] * n[1] < 0.5 * (pw(n[0], 2) + pw(n[1], 2) + pw(n[2], 2)))
                continue;
            double d = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2]);
            if (std::fabs(d) < 1e-9)
                continue;
            double l1 = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / d;
            double l2 = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / d;
            double l3 = 1 - l1 - l2;
            if (std::min(std::min(l1, l2), l3) < -1e-4)
                continue;
            double y = l1 * a[1] + l2 * b[1] + l3 * c[1];
            if (y <= below && (!best || y > *best))
                best = y;
        }
    return best;
}

static std::vector<std::pair<V3, V3>> merge_boxes(std::vector<std::pair<V3, V3>> boxes, double gap = 0.15)
{
    bool merged = true;
    while (merged)
    {
        merged = false;
        for (size_t i = 0; i < boxes.size(); i++)
        {
            for (size_t j = i + 1; j < boxes.size(); j++)
            {
                auto &a = boxes[i], &b = boxes[j];
                bool touch = true;
                for (int k = 0; k < 3; k++)
                    if (!(a.first[k] - gap <= b.second[k] && b.first[k] - gap <= a.second[k]))
                    {
                        touch = false;
                        break;
                    }
                if (touch)
                {
                    std::pair<V3, V3> m;
                    for (int k = 0; k < 3; k++)
                    {
                        m.first[k] = std::min(a.first[k], b.first[k]);
                        m.second[k] = std::max(a.second[k], b.second[k]);
                    }
                    boxes[i] = m;
                    boxes.erase(boxes.begin() + (int64_t)j);
                    merged = true;
                    break;
                }
            }
            if (merged)
                break;
        }
    }
    return boxes;
}

static std::optional<Bytes> collision_world_guid(const Member &m)
{
    for (auto &g : m.order)
    {
        const Asset &x = m.asset(g);
        if (x.type == "rwID_WORLD" && x.world && !x.world->points.empty() && x.world->all_collision())
            return g;
    }
    return std::nullopt;
}

static void fix_plane_extents(const NP &world);

// (zone bytes, boxes) or nullopt
static std::optional<std::pair<Bytes, int64_t>> zone_add_collision(const Bytes &name, const Bytes &data,
                                                                   const std::vector<const Group *> &groups, const Log &log)
{
    Member m(name, data);
    std::optional<Bytes> g;
    if (m.studio)
        g = collision_world_guid(m);
    if (!g)
        return std::nullopt;
    auto hr = psp_payload(data, *g);
    NP world = Node::parse1(hr.second, false);
    NP ws = world->find(0x01);
    Bytes wsd = R(ws).data;
    uint32_t fmt_ = u32(wsd, 36);
    auto secs = world_sectors(world);
    if (secs.empty())
        return std::nullopt;
    for (auto &s : secs)
        if (!s->find(0x01))
            return std::nullopt;
    if (fmt_ & 0x01000000)
        return std::nullopt;
    std::vector<SecInfo> info;
    for (auto &s : secs)
        info.push_back(sector_read(s, fmt_));
    ODict<int64_t, int64_t> walls;
    for (auto &s : info)
        for (auto &t : s.tris)
        {
            const V3 &a = vat(s.pos, t[0]), &b = vat(s.pos, t[1]), &c = vat(s.pos, t[2]);
            V3 u = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
            V3 v = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
            double ny = u[2] * v[0] - u[0] * v[2];
            double x0 = u[1] * v[2] - u[2] * v[1], x2 = u[0] * v[1] - u[1] * v[0];
            PySum ps;
            ps.add(x0 * x0);
            ps.add(ny * ny);
            ps.add(x2 * x2);
            double L = pw(ps.get(), 0.5);
            if (L == 0.0)
                L = 1;
            if (std::fabs(ny / L) < 0.3)
                walls[t[3]] += 1;
        }
    if (walls.empty())
        for (auto &s : info)
            for (auto &t : s.tris)
                walls[t[3]] += 1;
    if (walls.empty())
        raise(Exc::Index, "list index out of range");
    int64_t wall_mat = walls.items[0].first, wbest = walls.items[0].second;
    for (auto &kv : walls)
        if (kv.second > wbest)
        {
            wall_mat = kv.first;
            wbest = kv.second;
        }
    auto leaf_of = [&](const V3 &p) -> size_t {
        NP root;
        for (auto &c : kids_of(world))
            if (R(c).cid == 0x09 || c->cid == 0x0A)
            {
                root = c;
                break;
            }
        if (!root)
            raise(Exc::StopIter, "");
        NP node = root;
        while (node->cid == 0x0A)
        {
            const Bytes &d = R(node->find(0x01)).data;
            int32_t t = i32(d, 0);
            double val = f32(d, 4);
            std::vector<NP> kids;
            for (auto &c : kids_of(node))
                if (R(c).cid == 0x09 || c->cid == 0x0A)
                    kids.push_back(c);
            int64_t ix = floordiv(t, 4);
            if (ix < 0)
                ix += 3;
            if (ix < 0 || ix >= 3)
                raise(Exc::Index, "tuple index out of range");
            bool left = p[(size_t)ix] < val;
            if (left)
            {
                if (kids.empty())
                    raise(Exc::Index, "list index out of range");
                node = kids[0];
            }
            else
            {
                if (kids.size() < 2)
                    raise(Exc::Index, "list index out of range");
                node = kids[1];
            }
        }
        for (size_t i = 0; i < secs.size(); i++)
            if (secs[i] == node)
                return i;
        raise(Exc::Value, "is not in list");
    };
    std::map<size_t, std::vector<std::pair<V3, V3>>> boxes; // (each sector's own boxes; the order of sectors doesn't matter)
    std::vector<std::pair<V3, V3>> in;
    for (auto *gr : groups)
        in.push_back({gr->lo, gr->hi});
    int64_t total = 0;
    for (auto &bx : merge_boxes(in))
    {
        const V3 &lo = bx.first, &hi = bx.second;
        double w = hi[0] - lo[0], h = hi[1] - lo[1], dz = hi[2] - lo[2];
        if (h < 0.3 || h > 3.0)
            continue;
        if (std::max(w, dz) > 5.0 || std::min(w, dz) < 0.05)
            continue;
        double cx = (lo[0] + hi[0]) / 2, cz = (lo[2] + hi[2]) / 2;
        std::vector<double> fys;
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 5; j++)
            {
                auto y = floor_y(info, lo[0] + (hi[0] - lo[0]) * i / 4, lo[2] + (hi[2] - lo[2]) * j / 4, lo[1] + 0.3);
                if (y)
                    fys.push_back(*y);
            }
        if (fys.empty())
            continue;
        double fy = fys[0];
        for (double y : fys)
            if (y > fy)
                fy = y;
        if (lo[1] - fy > 0.3)
            continue;
        size_t k = leaf_of({cx, (lo[1] + hi[1]) / 2, cz});
        boxes[k].push_back({{lo[0], fy - 0.05, lo[2]}, {hi[0], hi[1], hi[2]}});
        total++;
    }
    if (!total)
        return std::nullopt;
    uint32_t ver = ws->ver;
    int64_t add_t = 0, add_v = 0;
    for (auto &kv : boxes)
    {
        SecInfo &s = info[kv.first];
        std::vector<V3> pos = s.pos;
        std::vector<Tri4> tris = s.tris;
        auto extra = s.extra;
        for (auto &bx : kv.second)
        {
            double x0 = bx.first[0], y0 = bx.first[1], z0 = bx.first[2];
            double x1 = bx.second[0], y1 = bx.second[1], z1 = bx.second[2];
            struct Face
            {
                V3 c[4];
                int n[3];
            };
            Face faces[5] = {
                {{{x0, y0, z0}, {x0, y1, z0}, {x1, y1, z0}, {x1, y0, z0}}, {0, 0, -127}},
                {{{x1, y0, z1}, {x1, y1, z1}, {x0, y1, z1}, {x0, y0, z1}}, {0, 0, 127}},
                {{{x0, y0, z1}, {x0, y1, z1}, {x0, y1, z0}, {x0, y0, z0}}, {-127, 0, 0}},
                {{{x1, y0, z0}, {x1, y1, z0}, {x1, y1, z1}, {x1, y0, z1}}, {127, 0, 0}},
                {{{x0, y1, z0}, {x0, y1, z1}, {x1, y1, z1}, {x1, y1, z0}}, {0, 127, 0}},
            };
            for (auto &f : faces)
            {
                int64_t b0 = (int64_t)pos.size();
                for (auto &c : f.c)
                    pos.push_back(c);
                for (size_t i = 0; i < extra.size(); i++)
                {
                    auto &sd = extra[i];
                    if (sd.first == 4 && i == 0 && (fmt_ & 0x10))
                    {
                        for (int q = 0; q < 4; q++)
                        {
                            sd.second.push_back((char)(int8_t)f.n[0]);
                            sd.second.push_back((char)(int8_t)f.n[1]);
                            sd.second.push_back((char)(int8_t)f.n[2]);
                            sd.second.push_back('\0');
                        }
                    }
                    else
                        sd.second += Bytes((size_t)sd.first * 4, '\0');
                }
                static const int tri_ix[2][3] = {{0, 1, 2}, {0, 2, 3}};
                for (auto &ti : tri_ix)
                {
                    int a = ti[0], b = ti[1], c = ti[2];
                    const V3 &p0 = f.c[a], &p1 = f.c[b], &p2 = f.c[c];
                    V3 u = {p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]};
                    V3 v = {p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2]};
                    V3 cr = {u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]};
                    PySum dsum;
                    for (int j = 0; j < 3; j++)
                        dsum.add(cr[j] * f.n[j]);
                    if (dsum.get() < 0)
                        std::swap(b, c);
                    tris.push_back({b0 + a, b0 + b, b0 + c, wall_mat});
                }
            }
        }
        if (pos.size() > 0xFFFF)
            return std::nullopt;
        add_t += (int64_t)tris.size() - (int64_t)s.tris.size();
        add_v += (int64_t)pos.size() - (int64_t)s.pos.size();
        V3 lo3 = pos[0], hi3 = pos[0];
        for (auto &q : pos)
            for (int j = 0; j < 3; j++)
            {
                if (q[j] < lo3[j])
                    lo3[j] = q[j];
                if (q[j] > hi3[j])
                    hi3[j] = q[j];
            }
        Bytes head = s.head;
        Bytes hv;
        pi32(hv, (int32_t)tris.size());
        pi32(hv, (int32_t)pos.size());
        for (int j = 0; j < 3; j++)
            pf(hv, lo3[j]);
        for (int j = 0; j < 3; j++)
            pf(hv, hi3[j]);
        if ((int64_t)head.size() < 4 + (int64_t)hv.size())
            raise(Exc::Struct, "pack_into requires a buffer");
        head.replace(4, hv.size(), hv);
        Bytes body = head;
        for (auto &q : pos)
            for (int j = 0; j < 3; j++)
                pf(body, q[j]);
        for (auto &sd : extra)
            body += sd.second;
        for (auto &t : tris)
            for (int j = 0; j < 4; j++)
            {
                if (t[j] < 0 || t[j] > 0xFFFF)
                    raise(Exc::Struct, "ushort format requires 0 <= number <= 65535");
                pu16(body, (uint16_t)t[j]);
            }
        body += s.tail;
        NP sec = secs[kv.first];
        sec->find(0x01)->data = body;
        NP ext = sec->find(0x03);
        NP bm = R(ext).find(0x50E);
        if (bm)
        {
            need(bm->data, 0, 12);
            uint32_t flags = u32(bm->data, 0), nmesh = u32(bm->data, 4), nidx = u32(bm->data, 8);
            size_t nn = tris.size() - s.tris.size();
            Bytes add;
            for (size_t i = s.tris.size(); i < tris.size(); i++)
                add += packI({3, (uint32_t)tris[i][3], (uint32_t)tris[i][0], (uint32_t)tris[i][1], (uint32_t)tris[i][2]});
            bm->data = packI({flags, nmesh + (uint32_t)nn, nidx + 3 * (uint32_t)nn}) + sl_from(bm->data, 12) + add;
        }
        NP ct = ext->find(0x11D);
        Bytes tree = colltree_bytes(pos, tris, ver);
        if (!ct)
        {
            auto n = std::make_shared<Node>();
            n->cid = 0x11D;
            n->ver = ver;
            n->data = tree;
            kids_of(ext);
            ext->kids.push_back(n);
        }
        else
            ct->data = tree;
    }
    need(wsd, 16, 8);
    int32_t nt0 = i32(wsd, 16), nv0 = i32(wsd, 20);
    poke<int32_t>(wsd, 16, (int32_t)(nt0 + add_t));
    poke<int32_t>(wsd, 20, (int32_t)(nv0 + add_v));
    std::vector<V3> allp;
    for (auto &s : secs)
    {
        const Bytes &d = s->find(0x01)->data;
        int32_t n = i32(d, 8);
        for (int32_t i = 0; i < n; i++)
        {
            need(d, 44 + 12 * (int64_t)i, 12);
            allp.push_back({f32(d, 44 + 12 * i), f32(d, 48 + 12 * i), f32(d, 52 + 12 * i)});
        }
    }
    if (allp.empty())
        raise(Exc::Value, "max() arg is an empty sequence");
    V3 mx = allp[0], mn = allp[0];
    for (auto &q : allp)
        for (int j = 0; j < 3; j++)
        {
            if (q[j] > mx[j])
                mx[j] = q[j];
            if (q[j] < mn[j])
                mn[j] = q[j];
        }
    for (int j = 0; j < 3; j++)
    {
        poke<float>(wsd, 40 + 4 * j, (float)mx[j]);
        poke<float>(wsd, 52 + 4 * j, (float)mn[j]);
    }
    ws->data = wsd;
    fix_plane_extents(world);
    ODict<Bytes, Bytes> np;
    np[*g] = hr.first + world->bytes();
    Bytes out = rebuild_stream(data, np);
    Bytes keep;
    for (auto &c : chunks(out))
    {
        if (c.cid == 0x716 && asset_header(out.substr((size_t)c.s, (size_t)(c.e - c.s))).type == "rwID_CBSP")
            continue;
        keep += sl(out, c.s - 12, c.e);
    }
    log(fmt("  %s: %lld prop collision boxes", name.c_str(), (long long)total));
    return std::make_pair(keep, total);
}

static std::pair<V3, V3> plane_box(const NP &node)
{
    if (R(node).cid == 0x09)
    {
        const Bytes &b = R(node->find(0x01)).data;
        return sector_lohi(b);
    }
    NP stn = node->find(0x01);
    Bytes st = R(stn).data;
    int64_t t = floordiv(i32(st, 0), 4);
    std::vector<NP> kids;
    for (auto &c : kids_of(node))
        if (R(c).cid == 0x09 || c->cid == 0x0A)
            kids.push_back(c);
    if (kids.size() < 2)
        raise(Exc::Index, "list index out of range");
    auto bl = plane_box(kids[0]), br = plane_box(kids[1]);
    need(st, 16, 8);
    double lv = f32(st, 16), rv = f32(st, 20);
    int64_t ti = t < 0 ? t + 3 : t;
    if (ti < 0 || ti >= 3)
        raise(Exc::Index, "list index out of range");
    poke<float>(st, 16, (float)std::max(lv, bl.second[(size_t)ti]));
    poke<float>(st, 20, (float)std::min(rv, br.first[(size_t)ti]));
    stn->data = st;
    std::pair<V3, V3> out;
    for (int j = 0; j < 3; j++)
    {
        out.first[j] = std::min(bl.first[j], br.first[j]);
        out.second[j] = std::max(bl.second[j], br.second[j]);
    }
    return out;
}

static void fix_plane_extents(const NP &world)
{
    for (auto &c : kids_of(world))
        if (R(c).cid == 0x09 || c->cid == 0x0A)
        {
            plane_box(c);
            return;
        }
}

// ---------------------------------------------------------------------------------------------- whole game
static std::vector<Bytes> zone_names(const Members &ps2, const Members &psp)
{
    std::vector<Bytes> out;
    for (auto &n : ps2.names())
        if (!has(n, ".") && psp.has(n))
            out.push_back(n);
    return out;
}

static void seed_templates(const Members &ps2, const Members &psp)
{
    if (gm::TEMPLATES.count("skinned") && gm::TEMPLATES.count("rigid"))
        return;
    for (auto &m : ps2.names())
    {
        if (ends(m, ".txd") || !psp.has(m))
            continue;
        auto ap = ps2.get(m);
        const Bytes &a = *ap;
        if (!has(a, "rwID_CLUMP"))
            continue;
        for (auto &c : chunks(a))
        {
            if (c.cid != 0x716)
                continue;
            Bytes p = a.substr((size_t)c.s, (size_t)(c.e - c.s));
            try
            {
                AssetHeader h = asset_header(p);
                if (h.type != "rwID_CLUMP")
                    continue;
                NP cl = Node::parse1(sl_from(p, h.off), true);
                if (cl->cid == 0x10)
                    gm::remember_templates(cl);
            }
            catch (PyError &e)
            {
                if (!is(e, {Exc::Struct, Exc::Index, Exc::Key, Exc::Value, Exc::Assertion, Exc::Attribute}))
                    throw;
                continue;
            }
            if (gm::TEMPLATES.count("skinned") && gm::TEMPLATES.count("rigid"))
                return;
        }
    }
}

static Bytes model_group(const Bytes &m)
{
    if (starts(m, "cplayerbehaviour.travis") || m == "cigccharacter.travismirror")
        return "travis";
    if (starts(m, "cenemybehaviour."))
        return "monsters";
    return "characters";
}
static Bytes model_kind(const Bytes &m)
{
    if (starts(m, "cplayerbehaviour.") || starts(m, "cenemybehaviour.") || starts(m, "cigccharacter."))
        return "character";
    if (starts(m, "cinventoryitemdef."))
        return "item";
    return "room";
}

static bool caught(const PyError &e, std::initializer_list<Exc> ks) { return is(e, ks); }

// port 11601: ONE PICTURE PER NAME (12-23: "a PSP texture must always win over the PS2 one, wherever a PSP copy
// exists"; "We should definitely do an overall fix"). The game draws one picture per texture name (the bridge's
// ps2xLibrwPreviewTexture: the dictionary loaded last wins), and the PS2 disc keeps many textures in several files (a
// zone's TXD, its doorway TXDs, the props' and characters' own). This build gave some of those copies the PSP's
// picture (a PSP room's, a PSP model's, PSP TEXTURES') and left the others the PS2's, so whichever loaded last showed:
// the PS2 picture came back when a neighbour's dictionary loaded (windows, the stair railing). Now every other copy of
// that same PS2 picture (same name, same pixels and palette) gets the same PSP picture, in every file. A texture of the
// same name with other pixels (the PS2's own different picture) is left alone. PSP_TOOL_11601_OFF=1 when psp_tool runs:
// as before.
static Bytes pic_key11601(const Bytes &txd, int64_t s, int64_t e)
{
    std::shared_ptr<Raster> r;
    try
    {
        r = ps2_raster(txd, s, e);
    }
    catch (PyError &)
    {
        r = nullptr;
    }
    if (!r)
        return Bytes();
    auto h = sha1(fmt("%d,%d,%d,%u:", r->w, r->h, r->depth, (unsigned)r->fmt) + r->pix + "|" + r->pal);
    return Bytes((const char *)h.data(), h.size());
}

static void one_picture_per_name11601(const Members &ps2_members, std::map<Bytes, Bytes> &changed, const Log &log)
{
    struct Pic
    {
        Bytes chunk, name, from;
    };
    // (lower name, the PS2 picture it replaced) -> the new texture chunk
    std::map<std::pair<Bytes, Bytes>, Pic> made;
    for (auto &kv : changed)
    try
    {
        if (kv.second.empty() || !ps2_members.has(kv.first))
            continue;
        auto orig = ps2_members.get(kv.first);
        std::map<Bytes, const Bytes *> was;
        auto od = tex_dicts(kv.first, *orig);
        for (auto &t : od)
            was[t.first ? *t.first : Bytes("(file)")] = &t.second;
        for (auto &t : tex_dicts(kv.first, kv.second))
        {
            auto wi = was.find(t.first ? *t.first : Bytes("(file)"));
            if (wi == was.end())
                continue;
            std::unordered_map<Bytes, std::pair<int64_t, int64_t>> old;
            for (auto &x : txd_textures(*wi->second))
                old[lower(std::get<0>(x))] = {std::get<1>(x), std::get<2>(x)};
            for (auto &x : txd_textures(t.second))
            {
                const Bytes ln = lower(std::get<0>(x));
                auto oi = old.find(ln);
                if (oi == old.end())
                    continue;
                Bytes now = sl(t.second, std::get<1>(x), std::get<2>(x));
                if (now == sl(*wi->second, oi->second.first, oi->second.second))
                    continue;
                Bytes k = pic_key11601(*wi->second, oi->second.first, oi->second.second);
                if (k.empty())
                    continue;
                made.emplace(std::make_pair(ln, k), Pic{now, std::get<0>(x), kv.first});
            }
        }
    }
    catch (PyError &e) // (a file it can't read: left out of the rule)
    {
        log("  " + kv.first + ": pictures not compared (" + exc_name(e.kind) + ") (port 11601)");
    }
    if (made.empty())
        return;
    std::set<Bytes> names;
    for (auto &kv : made)
        names.insert(kv.first.first);
    int files = 0, textures = 0;
    for (auto &m : ps2_members.names())
    try
    {
        std::shared_ptr<const Bytes> base;
        auto ci = changed.find(m);
        try
        {
            base = ci != changed.end() && !ci->second.empty() ? std::make_shared<const Bytes>(ci->second) : ps2_members.get(m);
        }
        catch (PyError &)
        {
            continue;
        }
        const Bytes &data = *base;
        if (!(ends(m, ".txd") || has(data, "rwID_TEXDICTIONARY")))
            continue;
        ODict<Bytes, Bytes> new_payloads;
        std::optional<Bytes> new_file;
        for (auto &gt : tex_dicts(m, data))
        {
            const Bytes &txd = gt.second;
            std::unordered_map<Bytes, Bytes> rep;
            for (auto &x : txd_textures(txd))
            {
                const Bytes ln = lower(std::get<0>(x));
                if (!names.count(ln))
                    continue;
                const Bytes k = pic_key11601(txd, std::get<1>(x), std::get<2>(x));
                auto it = made.find(std::make_pair(ln, k));
                if (k.empty() || it == made.end())
                    continue; // (already the new picture, or another picture of that name)
                Bytes ch = it->second.chunk;
                if (std::get<0>(x) != it->second.name) // the name as this file spells it
                {
                    std::shared_ptr<Tex> t;
                    try
                    {
                        t = ps2_decode(ch, 0, (int64_t)ch.size());
                    }
                    catch (PyError &)
                    {
                        t = nullptr;
                    }
                    if (!t)
                        continue;
                    ch = ps2_texture_chunk(*t, std::get<0>(x), Template{ch, ps2_raster(ch, 0, (int64_t)ch.size())});
                }
                rep[ln] = ch;
            }
            if (rep.empty())
                continue;
            textures += (int)rep.size();
            Bytes nt = txd_replace(txd, rep);
            if (!gt.first)
                new_file = nt;
            else
                new_payloads[*gt.first] = psp_payload(data, *gt.first).first + nt;
        }
        if (new_file)
            changed[m] = *new_file;
        else if (!new_payloads.empty())
            changed[m] = rebuild_stream(data, new_payloads);
        else
            continue;
        files++;
    }
    catch (PyError &e) // (as above: this file keeps its pictures)
    {
        log("  " + m + ": pictures not given the PSP's (" + exc_name(e.kind) + ") (port 11601)");
    }
    if (textures)
        log(fmt("  %d copies of %zu PS2 pictures in %d files given the PSP picture their twin got (port 11601)", textures,
                names.size(), files));
}

std::map<Bytes, Bytes> port_game(const Members &ps2_members, const Members &psp_members, const Log &log, uint32_t content)
{
    bool rooms = content & CONTENT_ROOMS;
    log("indexing textures ...");
    TexLib ps2_lib(ps2_members, true);
    TexLib psp_lib(psp_members, false);
    std::map<Bytes, Bytes> changed;
    ODict<Bytes, std::vector<Bytes>> tex_adds;
    std::map<Bytes, std::set<Bytes>> mesh_tex;
    ODict<Bytes, std::vector<std::pair<Bytes, Bytes>>> model_tex_adds; // port 4445: TXD member -> [(texture, chunk)]
    auto cur = [&](const Bytes &m) -> std::shared_ptr<const Bytes> {
        auto it = changed.find(m);
        if (it != changed.end() && !it->second.empty())
            return std::make_shared<const Bytes>(it->second);
        return ps2_members.get(m);
    };
    std::vector<Bytes> zones;
    if (content & (CONTENT_PROPS | CONTENT_ROOMS))
        zones = zone_names(ps2_members, psp_members);
    for (auto &z : zones)
    {
        std::shared_ptr<const Bytes> ap, bp;
        try
        {
            ap = ps2_members.get(z);
            bp = psp_members.get(z);
        }
        catch (PyError &e)
        {
            log("  " + z + ": can't read");
            continue;
        }
        const Bytes &a = *ap, &b = *bp;
        if (!has(a, "rwID_WORLD") || !has(b, "rwID_WORLD"))
            continue;
        std::optional<Bytes> out;
        Resolved rv;
        ZoneProps found;
        try
        {
            if (rooms)
            {
                auto rt = room_textures(z, a, b);
                if (rt.second.empty() || rt.first.empty())
                    continue;
                rv = resolve_textures(z, rt.first, ps2_members, ps2_lib, psp_lib, log, true, &b);
                Rename rn = [&](const Bytes &t) -> std::optional<Bytes> {
                    auto it = rv.rename.find(t);
                    if (it == rv.rename.end())
                        return std::nullopt;
                    return it->second;
                };
                out = room_zone(z, a, b, log, rn, rt.second);
                if (out) // port 8307: the zone's breakable / animated pieces (rwID_RWS) textured as the PSP room
                {
                    std::map<Bytes, Bytes> rnl;
                    for (auto &kv : rv.rename) // (the ones given another name: a PS2 texture has theirs)
                        if (!kv.second.empty() && lower(kv.second) != lower(kv.first))
                            rnl[lower(kv.first)] = kv.second;
                    static const bool off8307 = [] { const char *e = std::getenv("PSP_TOOL_8307_OFF"); return e && *e == '1'; }();
                    if (!off8307) // (PSP_TOOL_8307_OFF=1 when psp_tool runs: the pieces stay the PS2's)
                        if (auto o2 = gm::rws_pieces8307(z, *out, b, rt.first, rnl, log))
                            out = o2;

                }
                for (auto &m : zone_txds(z, ps2_members))
                    for (auto &t : rt.first)
                        mesh_tex[m].insert(lower(t));
            }
            else
            {
                found = zone_props(z, a, b);
                if (found.found.empty())
                    continue;
                std::set<Bytes> textures;
                for (auto &f : found.found)
                    for (auto &kv : f.props)
                        textures.insert(kv.first);
                rv = resolve_textures(z, textures, ps2_members, ps2_lib, psp_lib, log, false, &b);
                Rename rn = [&](const Bytes &t) -> std::optional<Bytes> {
                    auto it = rv.rename.find(t);
                    if (it == rv.rename.end())
                        return std::nullopt;
                    return it->second;
                };
                out = port_zone(z, a, found, rn, log).first;
            }
        }
        catch (PyError &e)
        {
            if (!caught(e, {Exc::Value, Exc::Key, Exc::Index, Exc::Struct, Exc::ZeroDiv}))
                throw;
            log("  " + z + ": skipped (" + exc_name(e.kind) + ": " + e.what() + ")");
            continue;
        }
        if (!out)
            continue;
        auto renamed = [&](const Bytes &t) {
            auto it = rv.rename.find(t);
            return it != rv.rename.end() && !it->second.empty();
        };
        try
        {
            std::vector<const Group *> gs;
            ZoneProps pg;
            if (rooms)
            {
                pg = zone_props(z, a, b);
                for (auto &f : pg.found)
                    for (auto &g : f.groups)
                        gs.push_back(&g);
            }
            else
            {
                for (auto &f : found.found)
                    for (auto &g : f.groups)
                    {
                        bool any = false;
                        for (auto &t : g.tex)
                            if (renamed(t))
                            {
                                any = true;
                                break;
                            }
                        if (any)
                            gs.push_back(&g);
                    }
            }
            auto co = zone_add_collision(z, *out, gs, log);
            if (co)
                out = co->first;
        }
        catch (PyError &e)
        {
            if (!caught(e, {Exc::Value, Exc::Key, Exc::Index, Exc::Struct, Exc::ZeroDiv, Exc::Attribute, Exc::StopIter}))
                throw;
            log("  " + z + ": prop collision skipped (" + exc_name(e.kind) + ": " + e.what() + ")");
        }
        changed[z] = *out;
        for (auto &kv : rv.add)
        {
            auto &dst = tex_adds[kv.first];
            dst.insert(dst.end(), kv.second.begin(), kv.second.end());
        }
    }
    Bytes one;
    pu16(one, 1);
    pu16(one, 0);
    auto chunk_name = [&](const Bytes &ch) {
        auto tt = txd_textures(chunk(0x16, chunk(0x01, one) + ch));
        if (tt.empty())
            raise(Exc::Index, "list index out of range");
        return lower(std::get<0>(tt[0]));
    };
    if (content & CONTENT_SKY)
    {
        auto tmpl = sky_template(ps2_members);
        for (auto &z : zone_names(ps2_members, psp_members))
        {
            std::optional<std::pair<Bytes, std::vector<Bytes>>> r;
            try
            {
                auto bp = psp_members.get(z);
                if (!has(*bp, "CSkyDome"))
                    continue;
                auto ap = cur(z);
                r = sky_zone(z, *ap, *bp, tmpl, ps2_lib, log);
            }
            catch (PyError &e)
            {
                if (!caught(e, {Exc::Value, Exc::Key, Exc::Index, Exc::Struct, Exc::ZeroDiv, Exc::Attribute}))
                    throw;
                log("  " + z + ": sky dome skipped (" + exc_name(e.kind) + ": " + e.what() + ")");
                continue;
            }
            if (!r)
                continue;
            changed[z] = r->first;
            for (auto &m : zone_txds(z, ps2_members))
            {
                std::set<Bytes> names;
                for (auto &t : txd_textures(*ps2_members.get(m)))
                    names.insert(lower(std::get<0>(t)));
                for (auto &ch : r->second)
                    if (!names.count(chunk_name(ch)))
                        tex_adds[m].push_back(ch);
            }
        }
    }
    for (auto &kv : tex_adds)
    {
        std::set<Bytes> seen;
        std::vector<Bytes> uniq;
        for (auto &ch : kv.second)
        {
            Bytes nm = chunk_name(ch);
            if (seen.insert(nm).second)
                uniq.push_back(ch);
        }
        changed[kv.first] = txd_add(*ps2_members.get(kv.first), uniq);
    }
    if (content & (CONTENT_MODELS | CONTENT_ANIMS | CONTENT_CHARS | CONTENT_ITEMS | CONTENT_TRAVIS | CONTENT_MONSTERS))
    {
        bool full_all = content & CONTENT_ANIMS;
        seed_templates(ps2_members, psp_members);
        for (auto &m : ps2_members.names())
        {
            if (ends(m, ".txd") || !psp_members.has(m))
                continue;
            Bytes kind = model_kind(m);
            bool full;
            if (content & (CONTENT_MODELS | CONTENT_ANIMS))
                full = full_all;
            else if (kind == "character")
            {
                Bytes grp = model_group(m);
                uint32_t gc_ = grp == "travis" ? CONTENT_TRAVIS : grp == "monsters" ? CONTENT_MONSTERS : CONTENT_CHARS;
                if (!(content & gc_))
                    continue;
                full = true;
            }
            else if (kind == "item")
            {
                if (!(content & CONTENT_ITEMS))
                    continue;
                full = true;
            }
            else if (content & CONTENT_CHARS)
                full = true;
            else if (content & CONTENT_ITEMS)
                full = false;
            else
                continue;
            std::optional<Bytes> out;
            try
            {
                auto ap = cur(m);
                const Bytes &a = *ap;
                auto any_kind = [&](const Bytes &d) {
                    if (has(d, "rwID_CLUMP"))
                        return true;
                    return full && (has(d, "rwID_HANIMANIMATION") || has(d, "rwID_DMORPHANIMATION"));
                };
                if (!any_kind(a))
                    continue;
                auto bp = psp_members.get(m);
                if (!any_kind(*bp))
                    continue;
                out = gm::convert_member(m, a, *bp, ps2_lib, psp_lib, log, full);
            }
            catch (PyError &e)
            {
                if (!caught(e, {Exc::Value, Exc::Key, Exc::Index, Exc::Struct, Exc::ZeroDiv, Exc::Attribute}))
                    throw;
                log("  " + m + ": models skipped (" + exc_name(e.kind) + ": " + e.what() + ")");
                continue;
            }
            if (!out)
                continue;
            changed[m] = *out;
            mesh_tex[m].insert(gm::LAST_TEXTURES.begin(), gm::LAST_TEXTURES.end());
            // port 4445: a member without a texture dictionary of its own (a zone's objects): the textures its new
            // models use go into the zone's TXDs that lack them (th_2_catwalk: TH_Circuit_breaker drew white)
            if (!gm::LAST_HOMELESS.empty())
            {
                auto txds = zone_txds(m, ps2_members);
                if (txds.empty())
                    log("  " + m + ": no TXD to add its models' textures to");
                for (auto &tm : txds)
                {
                    auto &v = model_tex_adds[tm];
                    v.insert(v.end(), gm::LAST_HOMELESS.begin(), gm::LAST_HOMELESS.end());
                }
            }
        }
    }
    for (auto &kv : model_tex_adds) // port 4445
    {
        const Bytes &tm = kv.first;
        auto base = cur(tm);
        std::set<Bytes> names;
        for (auto &t : txd_textures(*base))
            names.insert(lower(std::get<0>(t)));
        std::vector<Bytes> uniq;
        for (auto &tc : kv.second)
            if (!names.count(lower(tc.first)))
            {
                names.insert(lower(tc.first));
                uniq.push_back(tc.second);
            }
        if (!uniq.empty())
        {
            changed[tm] = txd_add(*base, uniq);
            log(fmt("  %s: %zu textures of the zone's new models added (port 4445)", tm.c_str(), uniq.size()));
        }
    }
    // port 8304: MONSTER MODELS: Sad Daddy's tongue keeps the PS2's mesh (its skeleton is another) with the PSP's
    // picture (12-11: "more like paper instead of flesh", fine), stretched over the PS2's longer tongue
    std::map<Bytes, std::set<Bytes>> force8304;
    if ((content & CONTENT_MONSTERS) && psp_members.has("cenemybehaviour.saddaddytongue") &&
        ps2_members.has("cenemybehaviour.saddaddytongue"))
    {
        mesh_tex["cenemybehaviour.saddaddytongue"].insert("sd_tongue");
        force8304["cenemybehaviour.saddaddytongue"].insert("sd_tongue");
    }
    if (content & CONTENT_PSP_ANIMS)
    {
        log("animations ...");
        for (auto &m : ps2_members.names())
        {
            if (ends(m, ".txd") || !psp_members.has(m))
                continue;
            std::optional<Bytes> out;
            try
            {
                auto ap = cur(m);
                if (!has(*ap, "rwID_HANIMANIMATION"))
                    continue;
                auto bp = psp_members.get(m);
                if (!has(*bp, "rwID_HANIMANIMATION"))
                    continue;
                out = gm::convert_anims(m, *ap, *bp, log);
            }
            catch (PyError &e)
            {
                if (!caught(e, {Exc::Value, Exc::Key, Exc::Index, Exc::Struct, Exc::ZeroDiv, Exc::Attribute}))
                    throw;
                log("  " + m + ": animations skipped (" + exc_name(e.kind) + ": " + e.what() + ")");
                continue;
            }
            if (out)
                changed[m] = *out;
        }
    }
    bool tex_all = content & CONTENT_TEXTURES;
    static const bool on11601 = [] { const char *e = std::getenv("PSP_TOOL_11601_OFF"); return !(e && *e == '1'); }();
    if (tex_all || !mesh_tex.empty())
    {
        log("textures ...");
        for (auto &m : ps2_members.names())
        {
            // port 11601: with PSP TEXTURES, every PS2 file with a TXD (its pictures from any PSP TXD file), not only
            // the ones the PSP has too
            if (!(psp_members.has(m) || (on11601 && tex_all)) || !(tex_all || mesh_tex.count(m)))
                continue;
            static const std::set<Bytes> none;
            auto mi = mesh_tex.find(m);
            const std::set<Bytes> &mine = mi == mesh_tex.end() ? none : mi->second;
            Want want = [&](const Bytes &n, double lm) {
                Bytes nl = lower(n);
                if (keep_ps2_texture(m, nl))
                    return false;
                if (mine.count(nl) && (lm < LAYOUT_MIN || tex_all))
                    return true;
                return tex_all && (lm >= LAYOUT_MIN || (is_2d_picture(m, n) && lm >= LAYOUT_2D_MIN));
            };
            std::optional<Bytes> out;
            try
            {
                auto ap = cur(m);
                if (!(ends(m, ".txd") || has(*ap, "rwID_TEXDICTIONARY")))
                    continue;
                auto f8 = force8304.find(m); // port 8304
                static const Bytes none11601;
                auto bp = psp_members.has(m) ? psp_members.get(m) : nullptr;
                out = swap_textures(m, *ap, bp ? *bp : none11601, ps2_lib, want, f8 == force8304.end() ? nullptr : &f8->second,
                                    on11601 && tex_all ? &psp_lib : nullptr); // port 11601

            }
            catch (PyError &e)
            {
                if (!caught(e, {Exc::Value, Exc::Key, Exc::Index, Exc::Struct, Exc::ZeroDiv, Exc::Attribute}))
                    throw;
                log("  " + m + ": textures skipped (" + exc_name(e.kind) + ": " + e.what() + ")");
                continue;
            }
            if (out)
                changed[m] = *out;
        }
    }
    if (on11601) // port 11601
        one_picture_per_name11601(ps2_members, changed, log);
    return changed;
}
