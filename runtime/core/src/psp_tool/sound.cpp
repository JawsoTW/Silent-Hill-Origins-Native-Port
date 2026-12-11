#include "sound.h"

#include <algorithm>
#include <set>

namespace pt
{
static const uint32_t RWA_VER = 0x1C020037;

std::vector<TopChunk> split_top(const Bytes &d, Bytes *tail)
{
    std::vector<TopChunk> out;
    size_t o = 0;
    while (o + 12 <= d.size())
    {
        uint32_t cid = u32(d, o), size = u32(d, o + 4), ver = u32(d, o + 8);
        if (o + 12 + (uint64_t)size > d.size())
            break;
        out.push_back({cid, ver, d.substr(o + 12, size)});
        o += 12 + (size_t)size;
    }
    if (tail)
        *tail = d.substr(std::min(o, d.size()));
    return out;
}

Bytes chunk_bytes(uint32_t cid, const Bytes &body, uint32_t ver)
{
    Bytes o;
    o.reserve(12 + body.size());
    pu32(o, cid);
    pu32(o, (uint32_t)body.size());
    pu32(o, ver);
    o += body;
    return o;
}

static bool cls_char(char c) { return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'; }

Bytes resource_kind(const Bytes &body)
{
    Bytes w = body.substr(0, std::min<size_t>(80, body.size()));
    for (size_t p = 0; p < w.size(); p++)
    {
        if (w[p] != 'r' || p + 1 >= w.size() || w[p + 1] != 'w')
            continue;
        for (int opt = 1; opt >= 0; opt--) // rwa?ID_: the 'a' when it's there (greedy), else without
        {
            size_t q = p + 2;
            if (opt)
            {
                if (q >= w.size() || w[q] != 'a')
                    continue;
                q++;
            }
            if (q + 3 > w.size() || w.compare(q, 3, "ID_") != 0)
                continue;
            q += 3;
            size_t e = q;
            while (e < w.size() && cls_char(w[e]))
                e++;
            if (e > q)
                return w.substr(p, e - p);
        }
    }
    return Bytes();
}

static std::vector<Bytes> printable_runs(const Bytes &b, size_t minlen)
{
    std::vector<Bytes> out;
    size_t i = 0;
    while (i < b.size())
    {
        if ((uint8_t)b[i] >= 0x20 && (uint8_t)b[i] <= 0x7e)
        {
            size_t j = i;
            while (j < b.size() && (uint8_t)b[j] >= 0x20 && (uint8_t)b[j] <= 0x7e)
                j++;
            if (j - i >= minlen)
                out.push_back(b.substr(i, j - i));
            i = j;
        }
        else
            i++;
    }
    return out;
}

static Bytes strip(const Bytes &s)
{
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r' || s[a] == '\x0b' || s[a] == '\x0c'))
        a++;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\n' || s[b - 1] == '\r' || s[b - 1] == '\x0b' || s[b - 1] == '\x0c'))
        b--;
    return s.substr(a, b - a);
}

std::vector<std::pair<Bytes, std::vector<Bytes>>> audio_objects(const Bytes &data)
{
    static const std::set<Bytes> AUDIO_CLASSES = {"CAudioLocatorBehaviour", "CAudioLocatorBehaviour2D", "MusicTrigger",
                                                  "CIGCTrigger", "AudioGroup", "AudioGlobalMixer", "AudioReverb",
                                                  "AudioSound3D", "AudioStream", "CAudioTransitions", "CAudioUI"};
    std::vector<std::pair<Bytes, std::vector<Bytes>>> out;
    for (auto &c : split_top(data, nullptr))
    {
        if (c.cid != 0x704)
            continue;
        auto s = printable_runs(c.body, 3);
        for (size_t k = 0; k < s.size() && k < 3; k++)
        {
            Bytes x = strip(s[k]);
            if (AUDIO_CLASSES.count(x))
            {
                out.push_back({x, s});
                break;
            }
        }
    }
    return out;
}

// ------------------------------------------------------------------ a member: resources (0x716)
struct Resource
{
    Bytes header, data, tail, kind;
    explicit Resource(const Bytes &body)
    {
        uint32_t hl = u32(body, 0);
        header = sl(body, 0, 4 + (int64_t)hl);
        uint32_t dl = u32(body, 4 + (int64_t)hl);
        data = sl(body, 8 + (int64_t)hl, 8 + (int64_t)hl + dl);
        tail = sl_from(body, 8 + (int64_t)hl + dl);
        kind = resource_kind(body);
    }
    Bytes bytes() const
    {
        Bytes o = header;
        pu32(o, (uint32_t)data.size());
        return o + data + tail;
    }
};

struct Cue
{
    Bytes name;
    std::array<uint32_t, 12> words;
    std::vector<Bytes> waves;
};

static int64_t pyfind(const Bytes &b, const Bytes &needle)
{
    size_t p = b.find(needle);
    return p == Bytes::npos ? -1 : (int64_t)p;
}

struct CueSet
{
    uint32_t ver;
    Bytes after, prefix, rest;
    std::vector<Cue> cues;
    explicit CueSet(const Bytes &data)
    {
        uint32_t cid = u32(data, 0), size = u32(data, 4);
        ver = u32(data, 8);
        if (cid != 0xF00)
            raise(Exc::Value, fmt("cue data isn't a 0xF00 chunk (0x%X)", cid));
        Bytes body = sl(data, 12, 12 + (int64_t)size);
        after = sl_from(data, 12 + (int64_t)size);
        int64_t i = pyfind(body, Bytes("\xfd\xff\xff\xff", 4));
        uint32_t n = u32(body, i + 4);
        prefix = sl(body, 0, i + 12);
        int64_t o = i + 12;
        for (uint32_t c = 0; c < n; c++)
        {
            uint32_t ln = u32(body, o);
            Cue cue;
            cue.name = sl(body, o + 4, o + 4 + ln);
            o += 4 + (int64_t)ln;
            for (int k = 0; k < 12; k++)
                cue.words[k] = u32(body, o + 4 * k);
            o += 48;
            for (uint32_t w = 0; w < cue.words[11]; w++)
            {
                uint32_t l2 = u32(body, o);
                cue.waves.push_back(sl(body, o + 4, o + 4 + l2));
                o += 4 + (int64_t)l2;
            }
            cues.push_back(std::move(cue));
        }
        rest = sl_from(body, o);
    }
    Bytes data() const
    {
        Bytes body = prefix;
        for (auto &c : cues)
        {
            pu32(body, (uint32_t)c.name.size());
            body += c.name;
            for (int k = 0; k < 12; k++)
                pu32(body, k == 11 ? (uint32_t)c.waves.size() : c.words[k]);
            for (auto &w : c.waves)
            {
                pu32(body, (uint32_t)w.size());
                body += w;
            }
        }
        body += rest;
        return chunk_bytes(0xF00, body, ver) + after;
    }
};

static Bytes wave_header(const Bytes &w802)
{
    size_t o = 12;
    while (o + 12 <= w802.size())
    {
        uint32_t cid = u32(w802, o), size = u32(w802, o + 4);
        if (cid == 0x803)
            return sl(w802, (int64_t)o + 12, (int64_t)o + 12 + size);
        o += 12 + (size_t)size;
    }
    return Bytes();
}

static Bytes wave_name(const Bytes &w802)
{
    Bytes h = wave_header(w802);
    if (h.size() < 0x80)
        return Bytes();
    return cstr(sl(h, 0x70, std::max<int64_t>(0x80, (int64_t)h.size() - 0x20)));
}

static std::pair<uint32_t, uint32_t> wave_info(const Bytes &w802)
{
    Bytes h = wave_header(w802);
    if (h.size() >= 0x10)
        return {u32(h, 4), u32(h, 0xC)};
    return {0, 0};
}

struct WaveDict
{
    uint32_t ver, lver;
    Bytes after, head, list_after, list_rest;
    std::vector<Bytes> waves;
    explicit WaveDict(const Bytes &data)
    {
        uint32_t cid = u32(data, 0), size = u32(data, 4);
        ver = u32(data, 8);
        if (cid != 0x809)
            raise(Exc::Value, "wave dictionary data isn't a 0x809 chunk");
        Bytes body = sl(data, 12, 12 + (int64_t)size);
        after = sl_from(data, 12 + (int64_t)size);
        uint32_t hsize = u32(body, 4);
        (void)u32(body, 8);
        head = sl(body, 0, 12 + (int64_t)hsize);
        int64_t o = 12 + (int64_t)hsize;
        uint32_t lid = u32(body, o), lsize = u32(body, o + 4);
        lver = u32(body, o + 8);
        if (lid != 0x80C)
            raise(Exc::Value, "no wave list (0x80C) in a wave dictionary");
        Bytes lbody = sl(body, o + 12, o + 12 + lsize);
        list_after = sl_from(body, o + 12 + lsize);
        uint32_t count = u32(lbody, 0);
        int64_t p = 4;
        for (uint32_t k = 0; k < count; k++)
        {
            uint32_t wid = u32(lbody, p), wsize = u32(lbody, p + 4);
            (void)u32(lbody, p + 8);
            if (wid != 0x802)
                raise(Exc::Value, fmt("unexpected chunk 0x%X in a wave list", wid));
            waves.push_back(sl(lbody, p, p + 12 + wsize));
            p += 12 + (int64_t)wsize;
        }
        list_rest = sl_from(lbody, p);
    }
    std::set<Bytes> names() const
    {
        std::set<Bytes> s;
        for (auto &w : waves)
            s.insert(lower(wave_name(w)));
        return s;
    }
    Bytes data() const
    {
        Bytes lbody;
        pu32(lbody, (uint32_t)waves.size());
        for (auto &w : waves)
            lbody += w;
        lbody += list_rest;
        Bytes body = head + chunk_bytes(0x80C, lbody, lver) + list_after;
        return chunk_bytes(0x809, body, ver) + after;
    }
};

struct SMember
{
    std::vector<TopChunk> top;
    Bytes tail;
    std::map<size_t, Resource> res;
    std::map<size_t, CueSet> cuesets;
    std::map<size_t, WaveDict> dicts;
    explicit SMember(const Bytes &data)
    {
        top = split_top(data, &tail);
        for (size_t i = 0; i < top.size(); i++)
            if (top[i].cid == 0x716)
            {
                Bytes k = resource_kind(top[i].body);
                if (k == "rwID_AUDIOCUES" || k == "rwaID_WAVEDICT")
                    res.emplace(i, Resource(top[i].body));
            }
        for (auto &kv : res)
            if (kv.second.kind == "rwID_AUDIOCUES")
                cuesets.emplace(kv.first, CueSet(kv.second.data));
        for (auto &kv : res)
            if (kv.second.kind == "rwaID_WAVEDICT")
                dicts.emplace(kv.first, WaveDict(kv.second.data));
    }
    // cue name (lower) -> the cue (later cue sets win)
    std::map<Bytes, Cue> cues() const
    {
        std::map<Bytes, Cue> out;
        for (auto &kv : cuesets)
            for (auto &c : kv.second.cues)
                out[lower(c.name)] = c;
        return out;
    }
    std::set<Bytes> wave_names() const
    {
        std::set<Bytes> s;
        for (auto &kv : dicts)
            for (auto &n : kv.second.names())
                s.insert(n);
        return s;
    }
    std::map<Bytes, Bytes> waves() const
    {
        std::map<Bytes, Bytes> out;
        for (auto &kv : dicts)
            for (auto &w : kv.second.waves)
                out.emplace(lower(wave_name(w)), w); // setdefault
        return out;
    }
    Bytes build()
    {
        Bytes out;
        for (size_t i = 0; i < top.size(); i++)
        {
            Bytes body = top[i].body;
            auto c = cuesets.find(i);
            auto d = dicts.find(i);
            if (c != cuesets.end())
            {
                res.at(i).data = c->second.data();
                body = res.at(i).bytes();
            }
            else if (d != dicts.end())
            {
                res.at(i).data = d->second.data();
                body = res.at(i).bytes();
            }
            out += chunk_bytes(top[i].cid, body, top[i].ver);
        }
        return out + tail;
    }
};

// ------------------------------------------------------------------ the port
static Bytes same_wave_id(const Bytes &src, const Bytes &ps2)
{
    Bytes hs = wave_header(src), hp = wave_header(ps2);
    if (hs.size() != hp.size() || hs.size() < 0x90 || sl_from(hs, -32) == sl_from(hp, -32))
        return src;
    size_t o = 12;
    while (o + 12 <= src.size())
    {
        uint32_t cid = u32(src, o), size = u32(src, o + 4);
        if (cid == 0x803)
            return sl(src, 0, (int64_t)o + 12 + size - 32) + sl_from(hp, -32) + sl_from(src, (int64_t)o + 12 + size);
        o += 12 + (size_t)size;
    }
    return src;
}

static const Bytes *lookup(const std::map<Bytes, Bytes> &a, const std::map<Bytes, Bytes> &b, const Bytes &k)
{
    auto it = a.find(k);
    if (it != a.end() && !it->second.empty())
        return &it->second;
    auto jt = b.find(k);
    if (jt != b.end() && !jt->second.empty())
        return &jt->second;
    return nullptr;
}

static bool port_member(const Bytes &name, const Bytes &ps2_data, const Bytes *psp_data,
                        const std::map<Bytes, Bytes> &psp_any_wave, const Log &log, bool full, Bytes &result)
{
    SMember m(ps2_data);
    if (m.cuesets.empty() && !(full && !m.dicts.empty()))
        return false;
    std::set<Bytes> used;
    for (auto &o : audio_objects(ps2_data))
        for (auto &x : o.second)
            used.insert(lower(x));
    std::unique_ptr<SMember> p;
    if (psp_data && !psp_data->empty())
        p.reset(new SMember(*psp_data));
    std::set<Bytes> have = m.wave_names();
    std::map<Bytes, Cue> psp_cues;
    std::map<Bytes, Bytes> psp_waves;
    if (p)
    {
        psp_cues = p->cues();
        psp_waves = p->waves();
    }
    std::vector<std::string> changes;
    ODict<Bytes, Bytes> need;
    for (auto &kv : m.cuesets)
    {
        for (auto &cue : kv.second.cues)
        {
            Bytes cname = lower(cue.name);
            std::vector<Bytes> mine;
            for (auto &w : cue.waves)
                mine.push_back(lower(w));
            auto th = psp_cues.find(cname);
            if (th != psp_cues.end())
            {
                std::vector<Bytes> tw;
                for (auto &w : th->second.waves)
                    tw.push_back(lower(w));
                std::set<Bytes> stw(tw.begin(), tw.end());
                bool subset = true;
                for (auto &w : mine)
                    if (!stw.count(w))
                        subset = false;
                if (tw.size() > mine.size() && subset)
                {
                    std::vector<Bytes> missing;
                    for (auto &w : tw)
                        if (!have.count(w) && !need.contains(w))
                            missing.push_back(w);
                    ODict<Bytes, const Bytes *> src;
                    bool all = true;
                    for (auto &w : missing)
                        src[w] = lookup(psp_waves, psp_any_wave, w);
                    for (auto &s : src)
                        if (!s.second)
                            all = false;
                    if (all)
                    {
                        for (auto &s : src)
                            need[s.first] = *s.second;
                        cue.waves = th->second.waves;
                        std::string ms;
                        for (size_t k = 0; k < missing.size(); k++)
                            ms += (k ? ", " : "") + missing[k];
                        changes.push_back(fmt("cue %s: %d -> %d clips (+%s)", cue.name.c_str(), (int)mine.size(),
                                              (int)tw.size(), missing.empty() ? "clips already here" : ms.c_str()));
                        continue;
                    }
                }
            }
            for (auto &w : mine)
            {
                if ((w == "door_wood" || w == "teleport") && used.count(cname) && !have.count(w) && !need.contains(w))
                {
                    const Bytes *s = lookup(psp_waves, psp_any_wave, w);
                    if (s)
                    {
                        need[w] = *s;
                        changes.push_back(fmt("cue %s: clip '%s' (missing on the PS2 disc) added from the PSP",
                                              cue.name.c_str(), w.c_str()));
                    }
                }
            }
        }
    }
    int upgraded = 0;
    if (full)
    {
        for (auto &kv : m.dicts)
            for (auto &w : kv.second.waves)
            {
                Bytes wn = lower(wave_name(w));
                const Bytes *s = lookup(psp_waves, psp_any_wave, wn);
                if (s && wave_info(*s).first > wave_info(w).first)
                {
                    w = same_wave_id(*s, w);
                    upgraded++;
                }
            }
        if (upgraded)
            changes.push_back(fmt("%d clips at the PSP's rate", upgraded));
    }
    if (need.empty() && changes.empty())
        return false;
    if (!need.empty())
    {
        if (m.dicts.empty())
        {
            log(fmt("  %s: needs %d clips but has no wave dictionary: skipped", name.c_str(), (int)need.size()));
            return false;
        }
        auto &d = m.dicts.begin()->second;
        for (auto &w : need)
            d.waves.push_back(w.second);
    }
    Bytes out = m.build();
    SMember chk(out);
    auto names = chk.wave_names();
    for (auto &w : need)
        if (!names.count(w.first))
            raise(Exc::Runtime, fmt("%s: clip %s missing after the rebuild", name.c_str(), w.first.c_str()));
    std::string cs;
    for (size_t k = 0; k < changes.size(); k++)
        cs += (k ? "; " : "") + changes[k];
    log(fmt("  %s: %s; %+d bytes", name.c_str(), cs.c_str(), (int)((int64_t)out.size() - (int64_t)ps2_data.size())));
    result = std::move(out);
    return true;
}

static Bytes renamed_wave(const Bytes &w802, const Bytes &name)
{
    size_t o = 12;
    while (o + 12 <= w802.size())
    {
        uint32_t cid = u32(w802, o), size = u32(w802, o + 4);
        if (cid == 0x803)
        {
            Bytes h = sl(w802, (int64_t)o + 12, (int64_t)o + 12 + size);
            int64_t end = std::max<int64_t>(0x80, (int64_t)h.size() - 0x20);
            if ((int64_t)name.size() >= end - 0x70)
                raise(Exc::Value, "name " + name + " too long for the clip header");
            Bytes nf = name + zeros((size_t)(end - 0x70 - (int64_t)name.size()));
            // h[0x70:end] = ...
            Bytes nh = sl(h, 0, 0x70) + nf + sl_from(h, end);
            size_t k = nh.size() - 0x20;
            if (k >= nh.size())
                raise(Exc::Index, "bytearray index out of range");
            nh[k] = (char)((uint8_t)nh[k] ^ 0x5A);
            return sl(w802, 0, (int64_t)o + 12) + nh + sl_from(w802, (int64_t)o + 12 + size);
        }
        o += 12 + (size_t)size;
    }
    raise(Exc::Value, "clip without a header");
}

static bool skip_ext(const Bytes &n)
{
    return ends(n, ".txd") || ends(n, ".jpg") || ends(n, ".xml") || ends(n, ".png") || ends(n, ".lst") ||
           starts(n, "cinventoryitemdef");
}

static void all_waves(const Game &g, const Log &log, std::map<Bytes, Bytes> &any_wave, std::map<Bytes, std::shared_ptr<const Bytes>> &data)
{
    for (auto &n : g.names())
    {
        if (skip_ext(n))
            continue;
        auto d = g.get(n);
        if (!has(*d, "rwaID_WAVEDICT") && !has(*d, "rwID_AUDIOCUES"))
            continue;
        data[n] = d;
        try
        {
            for (auto &kv : SMember(*d).waves())
                any_wave.emplace(kv.first, kv.second);
        }
        catch (const PyError &e)
        {
            if (!is(e, {Exc::Value, Exc::Struct}))
                throw;
            log(fmt("  %s: can't read its sound data (%s)", n.c_str(), e.what()));
        }
    }
}

std::map<Bytes, Bytes> sound_build(const Game &ps2, const Game *psp, const Log &log, bool teleport_standin)
{
    if (!ps2.arc)
        raise(Exc::Value, "no SH.ARC found in " + ps2.path);
    bool full = psp != nullptr;
    std::map<Bytes, Bytes> ps2_any, psp_any;
    std::map<Bytes, std::shared_ptr<const Bytes>> ps2_data, psp_data;
    all_waves(ps2, log, ps2_any, ps2_data);
    if (full)
    {
        log(fmt("PS2: %s (%d files)\nPSP: %s (%d files)", ps2.path.c_str(), (int)ps2.members.size(), psp->path.c_str(),
                (int)psp->members.size()));
        bool ok = false;
        for (auto &n : psp->names())
            if (starts(n, "cenemybehaviour."))
                ok = true;
        if (!ok)
            raise(Exc::Value, psp->path + " doesn't look like Silent Hill: Origins (no SH.ARC with its files)");
        all_waves(*psp, log, psp_any, psp_data);
    }
    else
    {
        log(fmt("PS2: %s (%d files); bug fixes from its own clips", ps2.path.c_str(), (int)ps2.members.size()));
        const char *fx[2][2] = {{"door_wood", "ui_doorwoodo"}, {"teleport", "ui_teleportstart"}};
        for (auto &f : fx)
        {
            if (Bytes(f[0]) == "teleport" && !teleport_standin)
                continue;
            auto it = ps2_any.find(f[1]);
            if (it != ps2_any.end())
                psp_any[f[0]] = renamed_wave(it->second, f[0]);
            else
                log(fmt("  no PS2 clip %s for %s: not fixed", f[1], f[0]));
        }
    }
    std::map<Bytes, Bytes> replaced;
    int64_t total = 0;
    for (auto &kv : ps2_data)
    {
        const Bytes &n = kv.first;
        const Bytes &d = *kv.second;
        if (!has(d, "rwID_AUDIOCUES") && !(full && has(d, "rwaID_WAVEDICT")))
            continue;
        Bytes out;
        bool changed;
        try
        {
            auto it = psp_data.find(n);
            changed = port_member(n, d, it != psp_data.end() ? it->second.get() : nullptr, psp_any, log, full, out);
        }
        catch (const PyError &e)
        {
            if (!is(e, {Exc::Value, Exc::Struct}))
                throw;
            log(fmt("  %s: skipped, can't read its sound data (%s)", n.c_str(), e.what()));
            continue;
        }
        if (changed)
        {
            total += (int64_t)out.size() - (int64_t)d.size();
            replaced[n] = std::move(out);
        }
    }
    log(fmt("%d files changed, %+lld bytes in all", (int)replaced.size(), (long long)total));
    return replaced;
}
} // namespace pt
