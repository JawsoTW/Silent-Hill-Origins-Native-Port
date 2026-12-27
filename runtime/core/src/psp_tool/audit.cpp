// port 11600: PSP AUDIT (12-23: "do a test against all of the assets that we have that are getting used on PSP
// mode actually that are getting overwritten by the PS2 ones"). psp_tool --audit reads the PS2 disc, the PSP copy and
// the SH_psp_v2.pak the game uses, and, for the PSP settings in sho_pc.ini and for everything PSP, goes through every
// SH.ARC file the game gets: every texture (by name), every model, room, RWS piece, sound bank and animation (by
// asset id) that the PSP has in a different form. Each one is the PSP's (converted), or the PS2's still. A PS2 one is
// listed with the reason swap_textures / the option builds have for it, under "to fix" or "kept on purpose" (the
// button prompts, characters the bone check keeps, collision and paths). It also lists every texture name the game
// gets two different pictures for (the game draws one picture per name: whichever loaded last), and the files outside
// SH.ARC. Nothing is changed: it only writes build\pc\logs\psp_audit.txt. Plain C++ like the rest of psp_tool.
#include "geo.h"
#include "gc.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <unordered_map>

namespace pt
{
namespace
{
constexpr uint32_t kNone11600 = 0xFFFFFFFFu;
const int kRadix11600[9] = {3, 3, 2, 2, 2, 2, 2, 2, 2}; // v2.cpp RADIX: sound geo sky items chars textures travis monsters anims
const char *const kDim11600[9] = {"sound", "geo", "sky", "items", "chars", "textures", "travis", "monsters", "anims"};

// SH_psp_v2.pak, read the way the game's ps2_pak_v2.cpp reads it (only what the audit needs)
struct Pak11600
{
    std::shared_ptr<RFile> f;
    uint32_t discSize = 0, count = 0, comp = 0, present = 0;
    struct Mem
    {
        uint16_t dims = 0;
        std::vector<uint32_t> slots;
    };
    std::map<uint32_t, Mem> mems; // by SH.ARC entry
    struct Rec
    {
        uint32_t first = 0, count = 0;
        uint64_t size = 0;
    };
    std::vector<Rec> recs;
    std::vector<std::array<uint32_t, 3>> runs; // blob, offset, length
    struct Blob
    {
        uint64_t off = 0;
        uint32_t stored = 0, size = 0;
    };
    std::vector<Blob> blobs;
    uint32_t lastBlob = kNone11600;
    Bytes lastBlobBytes;

    bool open(const std::string &path, std::string &why)
    {
        if (!is_file(path))
        {
            why = "not there";
            return false;
        }
        f = std::make_shared<RFile>(path);
        Bytes h = f->read(0, 96);
        if (h.size() != 96 || h.substr(0, 4) != "SHP2" || u32(h, 4) != 1u)
        {
            why = "isn't a v2 PSP file";
            return false;
        }
        discSize = u32(h, 8);
        count = u32(h, 12);
        comp = u32(h, 16);
        const uint32_t nm = u32(h, 20), nr = u32(h, 24), nrun = u32(h, 28), nb = u32(h, 32);
        present = u32(h, 36);
        const uint64_t offMem = rd<uint64_t>(h, 40), offRec = rd<uint64_t>(h, 48), offRun = rd<uint64_t>(h, 56),
                       offBlob = rd<uint64_t>(h, 64);
        if (offRec < offMem || offRec - offMem > (256u << 20))
        {
            why = "is damaged";
            return false;
        }
        Bytes b = f->read(offMem, offRec - offMem);
        size_t o = 0;
        for (uint32_t i = 0; i < nm; ++i)
        {
            if (o + 8 > b.size())
            {
                why = "is damaged";
                return false;
            }
            const uint32_t entry = u32(b, (int64_t)o);
            Mem m;
            m.dims = u16(b, (int64_t)o + 4);
            const uint32_t ns = u16(b, (int64_t)o + 6);
            o += 8;
            if (o + 4ull * ns > b.size())
            {
                why = "is damaged";
                return false;
            }
            for (uint32_t k = 0; k < ns; ++k)
                m.slots.push_back(u32(b, (int64_t)(o + 4ull * k)));
            o += 4ull * ns;
            mems[entry] = std::move(m);
        }
        Bytes r = f->read(offRec, 16ull * nr);
        Bytes u = f->read(offRun, 12ull * nrun);
        Bytes l = f->read(offBlob, 16ull * nb);
        if (r.size() != 16ull * nr || u.size() != 12ull * nrun || l.size() != 16ull * nb)
        {
            why = "can't be read";
            return false;
        }
        for (uint32_t i = 0; i < nr; ++i)
            recs.push_back({u32(r, 16ll * i), u32(r, 16ll * i + 4), rd<uint64_t>(r, 16ll * i + 8)});
        for (uint32_t i = 0; i < nrun; ++i)
            runs.push_back({u32(u, 12ll * i), u32(u, 12ll * i + 4), u32(u, 12ll * i + 8)});
        for (uint32_t i = 0; i < nb; ++i)
            blobs.push_back({rd<uint64_t>(l, 16ll * i), u32(l, 16ll * i + 8), u32(l, 16ll * i + 12)});
        return true;
    }

    // port 11603: true when this layout serves SH.ARC entry `entry` from the PSP data (the game's table points past
    // the disc's SH.ARC for it; ps2_pak_v2.cpp layout())
    bool moved(uint32_t entry, const int v[9]) const
    {
        auto it = mems.find(entry);
        if (it == mems.end())
            return false;
        uint32_t k = 0, mul = 1;
        for (int d = 0; d < 9; ++d)
            if (it->second.dims >> d & 1u)
            {
                k += (uint32_t)std::max(0, std::min(v[d], kRadix11600[d] - 1)) * mul;
                mul *= (uint32_t)kRadix11600[d];
            }
        return k < it->second.slots.size() && it->second.slots[k] != kNone11600;
    }

    // the bytes the game gets for SH.ARC entry `entry` with these settings; false = the disc's own file
    // port 11604: why served() gave what it gave (0 no PSP version at all, 1 none for these settings, 2 the PSP
    // data's recipe didn't put together, 3 served)
    int why11604 = 0;
    bool served(uint32_t entry, const int v[9], const Bytes &disc, Bytes &out)
    {
        why11604 = 0;
        auto it = mems.find(entry);
        if (it == mems.end())
            return false;
        why11604 = 1;
        uint32_t k = 0, mul = 1;
        for (int d = 0; d < 9; ++d)
            if (it->second.dims >> d & 1u)
            {
                k += (uint32_t)std::max(0, std::min(v[d], kRadix11600[d] - 1)) * mul;
                mul *= (uint32_t)kRadix11600[d];
            }
        if (k >= it->second.slots.size() || it->second.slots[k] == kNone11600 || it->second.slots[k] >= recs.size())
            return false;
        const Rec &rc = recs[it->second.slots[k]];
        why11604 = 2;
        out.clear();
        out.reserve((size_t)rc.size);
        for (uint32_t i = rc.first; i < rc.first + rc.count && i < runs.size(); ++i)
        {
            const auto &rn = runs[i];
            const Bytes *src = &disc;
            if (rn[0] != kNone11600)
            {
                if (rn[0] >= blobs.size())
                    return false;
                if (lastBlob != rn[0])
                {
                    const Blob &bl = blobs[rn[0]];
                    Bytes c = f->read(bl.off, bl.stored), d;
                    const bool ok = comp == 1u ? zstd_decompress(c, bl.size, d) : zlib_decompress(c, d);
                    if (!ok || d.size() != bl.size)
                        return false;
                    lastBlobBytes = std::move(d);
                    lastBlob = rn[0];
                }
                src = &lastBlobBytes;
            }
            if ((uint64_t)rn[1] + rn[2] > src->size())
                return false;
            out.append(*src, rn[1], rn[2]);
        }
        if (out.size() != rc.size)
            return false;
        why11604 = 3;
        return true;
    }
};

std::string iniValue11600(const std::string &path, const std::string &key)
{
    std::ifstream f(P(path), std::ios::binary);
    std::string line;
    while (std::getline(f, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const size_t nb = line.find_first_not_of(" \t");
        if (nb == std::string::npos || line[nb] == '#')
            continue;
        const size_t eq = line.find('=');
        if (eq == std::string::npos)
            continue;
        std::string k = line.substr(nb, eq - nb);
        while (!k.empty() && (k.back() == ' ' || k.back() == '\t'))
            k.pop_back();
        if (k != key)
            continue;
        std::string v = line.substr(eq + 1);
        const size_t c = v.find("  #");
        if (c != std::string::npos)
            v = v.substr(0, c);
        const size_t a = v.find_first_not_of(" \t"), z = v.find_last_not_of(" \t");
        return a == std::string::npos ? "" : v.substr(a, z - a + 1);
    }
    return "";
}

// the combination the game picks (ps2_iso.cpp useV2 + pspGeometryContentWanted), from sho_pc.ini
void iniCombo11600(const std::string &ini, uint32_t has, int v[9])
{
    auto on = [&](const char *k, const char *old, const char *old2 = nullptr) {
        std::string s = iniValue11600(ini, k);
        if (s.empty() && old)
            s = iniValue11600(ini, old);
        if (s.empty() && old2)
            s = iniValue11600(ini, old2);
        return !s.empty() && s[0] == '1';
    };
    const std::string snd = iniValue11600(ini, "psp_sounds"), fix = iniValue11600(ini, "ps2_fixes");
    v[0] = (has & 2u) && (snd.empty() || snd != "0") ? 2 : (has & 1u) && (fix.empty() || fix != "0") ? 1 : 0;
    const bool rooms = on("psp_rooms", nullptr), geo = on("psp_geometry", nullptr);
    v[1] = (has & 8u) && rooms ? 2 : (has & 4u) && !rooms && geo ? 1 : 0;
    v[2] = (has & 16u) && on("psp_skydomes", nullptr) ? 1 : 0;
    v[3] = (has & 32u) && on("psp_item_models", "psp_models") ? 1 : 0;
    v[4] = (has & 64u) && on("psp_character_models", "psp_animations") ? 1 : 0;
    v[5] = (has & 128u) && on("psp_textures", nullptr) ? 1 : 0;
    v[6] = (has & 256u) && on("psp_travis_model", "psp_character_models", "psp_animations") ? 1 : 0;
    v[7] = (has & 512u) && on("psp_monster_models", "psp_character_models", "psp_animations") ? 1 : 0;
    v[8] = (has & 1024u) && on("psp_character_animations", nullptr) ? 1 : 0;
}

void allPsp11600(uint32_t has, int v[9])
{
    v[0] = (has & 2u) ? 2 : (has & 1u) ? 1 : 0;
    v[1] = (has & 8u) ? 2 : (has & 4u) ? 1 : 0;
    for (int d = 2; d < 9; ++d)
        v[d] = (has >> (d + 3)) & 1u ? 1 : 0; // ORDER bits: sky 4, items 5, chars 6, textures 7, travis 8, monsters 9, anims 10
}

std::string comboText11600(const int v[9])
{
    std::string s;
    for (int d = 0; d < 9; ++d)
        s += fmt("%s%s=%d", d ? " " : "", kDim11600[d], v[d]);
    return s;
}

// a picture's identity: its raster's size, format, pixels and palette (one texture copied into two dictionaries has
// the same one, whatever its flags)
Bytes picKey11600(const Bytes &txd, int64_t s, int64_t e)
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
    Bytes k;
    if (r)
        k = fmt("%d,%d,%d,%u:", r->w, r->h, r->depth, (unsigned)r->fmt) + r->pix + "|" + r->pal;
    else
        k = sl(txd, s, e);
    auto h = sha1(k);
    return Bytes((const char *)h.data(), h.size());
}

struct PspTex11600
{
    Bytes member;
    std::shared_ptr<const Bytes> txd;
    int64_t s = 0, e = 0;
};

struct Row11600
{
    Bytes member, kind, name, why;
};

// the asset pieces of a Studio stream file (top-level 0x716 chunks): id (guid + n) -> (type, whole chunk bytes)
std::map<Bytes, std::pair<Bytes, Bytes>> assets11600(const Bytes &d)
{
    std::map<Bytes, std::pair<Bytes, Bytes>> out;
    std::map<Bytes, int> seen;
    std::vector<Chunk> cs;
    try
    {
        cs = chunks(d);
    }
    catch (PyError &)
    {
        return out;
    }
    for (auto &c : cs)
    {
        if (c.cid != 0x716)
            continue;
        Bytes body = sl(d, c.s, c.e);
        AssetHeader h;
        try
        {
            h = asset_header(body);
        }
        catch (PyError &)
        {
            continue;
        }
        if (h.type == "rwID_TEXDICTIONARY") // (its textures are compared one by one)
            continue;
        const int n = ++seen[h.guid];
        out[h.guid + "#" + std::to_string(n)] = {h.type, sl(d, c.s - 12, c.e)};
    }
    return out;
}

Bytes kindOf11600(const Bytes &type)
{
    if (type == "rwID_CLUMP")
        return "model";
    if (type == "rwID_WORLD")
        return "room";
    if (type == "rwID_RWS")
        return "RWS piece / effect";
    if (type == "rwaID_WAVEDICT")
        return "sounds";
    if (type == "rwID_HANIMANIMATION" || type == "rwID_DMORPHANIMATION")
        return "animation";
    return type;
}

bool gameplayData11600(const Bytes &type)
{
    return type == "rwID_CBSP" || type == "rwID_POLYAREA" || type == "rwID_AINAVMESH" || type == "rwID_AUDIOCUES" ||
           type == "rwID_SPLINE" || type == "rwID_COLLISION" ||
           // port 11604: fight hit boxes, state machines, physics bodies: how the game plays, the PS2's on purpose
           type == "rwID_COMBATCOLLISION" || type == "rwID_STATETRANSITION" || type == "rwpID_BODYDEF";
}

// port 11604: the frontend's screens (.xml), its text (strings.*), the map screens' layouts (mp_*.cmi), the inventory
// list and the tips / accolades pictures: the PSP's are laid out for its 480x272 screen and name its buttons
bool ui11604(const Bytes &m)
{
    auto ends = [&](const char *x) { const size_t n = std::strlen(x); return m.size() >= n && m.compare(m.size() - n, n, x) == 0; };
    return ends(".xml") || ends(".jpg") || ends(".cmi") || starts(m, "strings.") || m == "inventory.arc" || m == "inventory.lst";
}

bool isCharacter11600(const Bytes &m)
{
    return starts(m, "cplayerbehaviour.") || starts(m, "cenemybehaviour.") || starts(m, "cigccharacter.");
}

struct Report11600
{
    std::vector<Row11600> fix, kept;
    int texSame = 0, texPsp = 0, assetSame = 0, assetPsp = 0, pspOnlyAssets = 0, pspOnlyMembers = 0;
    std::vector<Bytes> collisions;
    int ps2OwnTwins = 0;
    std::vector<Bytes> ps2OwnExamples;
    int whyCount11604[4] = {};             // port 11604: files by served() result
    std::vector<Bytes> noSlot11604, bad11604; // files the PSP has a version of but not for these settings / that didn't put together
};

Report11600 auditCombo11600(const Game &ps2, const Game &psp, Pak11600 &pak, const int v[9],
                          const std::unordered_map<Bytes, PspTex11600> &pspAll)
{
    Report11600 rep;
    std::unique_ptr<Member> mem11605; // port 11605: the PS2 file's worlds, read once per file when needed
    // name -> picture -> (converted?, members)
    std::map<Bytes, std::map<Bytes, std::pair<bool, std::set<Bytes>>>> served;
    const auto &ents = ps2.arc->entries;
    std::set<Bytes> ps2Names;
    for (size_t i = 0; i < ents.size(); ++i)
    {
        const Bytes m = bare_name(ents[i].name);
        ps2Names.insert(m);
        Bytes disc = ps2.arc->read(ents[i]), got;
        const bool changed = pak.served((uint32_t)i, v, disc, got);
        rep.whyCount11604[pak.why11604]++;
        if (pak.why11604 == 1)
            rep.noSlot11604.push_back(m);
        else if (pak.why11604 == 2)
            rep.bad11604.push_back(m);
        const Bytes &S = changed ? got : disc;
        std::shared_ptr<const Bytes> pp;
        if (psp.has(m))
        {
            try
            {
                pp = psp.get(m);
            }
            catch (PyError &)
            {
                pp = nullptr;
            }
        }
        // textures
        auto dD = tex_dicts11600(m, disc);
        if (!dD.empty())
        {
            auto dS = tex_dicts11600(m, S);
            std::map<Bytes, const Bytes *> sBy;
            for (auto &t : dS)
                sBy[t.first ? *t.first : Bytes("(file)")] = &t.second;
            std::unordered_map<Bytes, PspTex11600> here;
            if (pp)
                for (auto &t : tex_dicts11600(m, *pp))
                {
                    auto keep = std::make_shared<const Bytes>(t.second);
                    for (auto &x : txd_textures(*keep))
                    {
                        const Bytes ln = lower(std::get<0>(x));
                        if (!ln.empty() && !here.count(ln))
                            here[ln] = {m, keep, std::get<1>(x), std::get<2>(x)};
                    }
                }
            for (auto &t : dD)
            {
                const Bytes key = t.first ? *t.first : Bytes("(file)");
                auto si = sBy.find(key);
                const Bytes &D = t.second;
                std::unordered_map<Bytes, std::pair<int64_t, int64_t>> sTex;
                if (si != sBy.end())
                    for (auto &x : txd_textures(*si->second))
                        sTex[lower(std::get<0>(x))] = {std::get<1>(x), std::get<2>(x)};
                for (auto &x : txd_textures(D))
                {
                    const Bytes n = std::get<0>(x), ln = lower(n);
                    const int64_t s = std::get<1>(x), e = std::get<2>(x);
                    auto st = sTex.find(ln);
                    bool conv = false;
                    Bytes pic = picKey11600(D, s, e);
                    if (st != sTex.end() && si != sBy.end())
                    {
                        conv = sl(*si->second, st->second.first, st->second.second) != sl(D, s, e);
                        if (conv)
                            pic = picKey11600(*si->second, st->second.first, st->second.second);
                    }
                    auto &slot = served[ln][pic];
                    slot.first = slot.first || conv;
                    slot.second.insert(m);
                    const PspTex11600 *pt = nullptr;
                    bool elsewhere = false;
                    auto hi = here.find(ln);
                    if (hi != here.end())
                        pt = &hi->second;
                    else
                    {
                        auto gi = pspAll.find(ln);
                        if (gi != pspAll.end())
                        {
                            pt = &gi->second;
                            elsewhere = true;
                        }
                    }
                    if (!pt)
                        continue; // the PSP has no texture of that name
                    TexCompare11600 c = tex_compare11600(D, s, e, *pt->txd, pt->s, pt->e);
                    if (c.ps2_read && c.psp_read && c.diff < 2)
                    {
                        rep.texSame++;
                        continue;
                    }
                    if (conv)
                    {
                        rep.texPsp++;
                        continue;
                    }
                    Row11600 row{m, "texture", n, ""};
                    const bool pic2d = is_2d_picture11600(m, n);
                    if (keep_ps2_texture11600(m, ln))
                    {
                        row.why = "button prompt (the PS2's buttons are kept)";
                        rep.kept.push_back(row);
                        continue;
                    }
                    if (st == sTex.end())
                        row.why = "not in the file the game gets";
                    else if (!c.psp_read)
                        row.why = "the PSP picture's format can't be read";
                    else if (!v[5] && !v[1] && !v[3] && !v[4] && !v[6] && !v[7])
                        row.why = "PSP TEXTURES is off (and no PSP model or room uses it here)";
                    else if (!c.ps2_read)
                        row.why = "the PS2 picture isn't a 4 / 8-bit palette one, so it is never compared or swapped";
                    else if (elsewhere)
                        row.why = "the PSP keeps this picture in another file (" + pt->member + "), not in " + m;
                    else if (!v[5])
                        row.why = "PSP TEXTURES is off";
                    else if (c.layout < layout_min11600(pic2d))
                        row.why = fmt("laid out differently on the PSP (layout match %.2f, PS2 %lldx%lld, PSP %lldx%lld): kept "
                                      "for the PS2 models' texture spots",
                                      c.layout, (long long)c.w, (long long)c.h, (long long)c.pw, (long long)c.ph);
                    else
                        row.why = fmt("no PS2 texture of the PSP's size to build it on (PSP %lldx%lld)", (long long)c.pw,
                                      (long long)c.ph);
                    rep.fix.push_back(row);
                }
            }
        }
        if (!pp)
            continue;
        // models, rooms, RWS pieces, sounds, animations (by asset id)
        auto aD = assets11600(disc), aP = assets11600(*pp);
        auto aS = changed ? assets11600(S) : aD;
        if (aD.empty() && dD.empty())
        {
            // a file that isn't a stream of assets: as a whole
            if (*pp != disc)
            {
                if (S != disc)
                    rep.assetPsp++;
                else if (ui11604(m))
                    rep.kept.push_back({m, "whole file", "", "menu / text / screen picture made for the PSP's screen and "
                                                                 "buttons: the PS2's on purpose (port 11604)"});
                else
                    rep.fix.push_back({m, "whole file", "", "the PSP's file differs; the game gets the PS2's"});
            }
            else
                rep.assetSame++;
            continue;
        }
        for (auto &kv : aP)
            if (!aD.count(kv.first))
                rep.pspOnlyAssets++;
        for (auto &kv : aD)
        {
            auto pi = aP.find(kv.first);
            if (pi == aP.end())
                continue;
            if (pi->second.second == kv.second.second)
            {
                rep.assetSame++;
                continue;
            }
            auto si = aS.find(kv.first);
            if (si != aS.end() && si->second.second != kv.second.second)
            {
                rep.assetPsp++;
                continue;
            }
            const Bytes &type = kv.second.first;
            Row11600 row{m, kindOf11600(type), kv.first.substr(0, kv.first.find('#')), ""};
            if (gameplayData11600(type))
            {
                row.why = "game data (collision, paths, cues), not drawn: the PS2's on purpose";
                rep.kept.push_back(row);
                continue;
            }
            // port 11605 (audit on Ally build 637: 194 rooms "kept PS2" though their files are served from the PSP
            // data): PSP ROOMS converts the zone's drawn worlds only (room_level_worlds skips a world whose points are
            // all collision, geo_port.cpp), so the collision world, where Travis can walk, stays the PS2's
            if (type == "rwID_WORLD" && v[1] == 2 && !std::getenv("PSP_TOOL_11605_OFF"))
            {
                if (!mem11605 || mem11605->name != m)
                {
                    try
                    {
                        mem11605 = std::make_unique<Member>(m, disc);
                    }
                    catch (PyError &)
                    {
                        mem11605.reset();
                    }
                }
                const Asset *wa = mem11605 ? mem11605->assets.get(row.name) : nullptr;
                if (wa && wa->world && !wa->world->points.empty() && wa->world->all_collision())
                {
                    row.why = "collision world (where Travis can walk; PSP ROOMS converts the drawn world only): the "
                              "PS2's on purpose (port 11605)";
                    rep.kept.push_back(row);
                    continue;
                }
                if (wa && wa->world)
                    row.why = "drawn room world kept PS2 by PSP ROOMS (see the import log) (port 11605)";
            }
            // port 11605: PSP SOUNDS takes a PSP clip only when its sample rate is higher, and a cue's extra clips
            // when the PSP's cue has more (sound.cpp port_member); the bank's other clips stay the PS2's by that rule
            if (type == "rwaID_WAVEDICT" && v[0] == 2 && pak.why11604 == 3 && !std::getenv("PSP_TOOL_11605_OFF"))
            {
                row.why = "sound bank: PSP SOUNDS took the PSP clips that are at a higher rate or missing on the PS2; "
                          "the rest stay the PS2's by that rule (port 11605)";
                rep.kept.push_back(row);
                continue;
            }
            const bool chr = isCharacter11600(m);
            if (type == "rwID_CLUMP" && chr && (v[4] || v[6] || v[7]))
            {
                row.why = "character the converter keeps PS2 (bone check 3306 / other reason in the import log)";
                rep.kept.push_back(row);
                continue;
            }
            if (type == "rwID_CLUMP" && chr)
                row.why = "CHARACTER / TRAVIS / MONSTER MODELS are off";
            else if (type == "rwID_CLUMP" && starts(m, "cinventoryitemdef."))
                row.why = v[3] ? "item model kept PS2 by the converter (see the import log)" : "ITEM MODELS is off";
            else if (type == "rwID_WORLD")
            {
                if (row.why.empty())
                    row.why = v[1] == 2 ? "room kept PS2 by PSP ROOMS (see the import log)" : "PSP ROOMS is off";
            }
            else if (type == "rwaID_WAVEDICT")
                row.why = v[0] == 2 ? "sound bank kept PS2 by PSP SOUNDS" : "PSP SOUNDS is off";
            else if (type == "rwID_HANIMANIMATION" || type == "rwID_DMORPHANIMATION")
                row.why = v[8] ? "animation kept PS2 by ANIMATIONS (see the import log)" : "ANIMATIONS is off";
            else
                row.why = "no PSP option converts this kind";
            {
                static const char *const k11604[4] = {"no PSP version of the file", "no PSP version for these settings",
                                                      "PSP version didn't put together", "file served from the PSP data"};
                row.why += std::string(" [") + k11604[pak.why11604 & 3] + "]"; // port 11604
            }
            rep.fix.push_back(row);
        }
    }
    for (auto &n : psp.names())
        if (!ps2Names.count(n))
            rep.pspOnlyMembers++;
    for (auto &kv : served)
    {
        if (kv.second.size() < 2)
            continue;
        bool anyConv = false, anyOrig = false;
        for (auto &p : kv.second)
            (p.second.first ? anyConv : anyOrig) = true;
        if (!anyConv)
        {
            if (rep.ps2OwnExamples.size() < 40)
                rep.ps2OwnExamples.push_back(kv.first);
            rep.ps2OwnTwins++;
            continue;
        }
        std::string line = kv.first + ":";
        for (auto &p : kv.second)
        {
            line += p.second.first ? " PSP picture in" : " PS2 picture in";
            int k = 0;
            for (auto &mm : p.second.second)
            {
                if (k++ == 6)
                {
                    line += fmt(" (+%zu)", p.second.second.size() - 6);
                    break;
                }
                line += " " + mm;
            }
            line += ";";
        }
        rep.collisions.push_back(line);
    }
    return rep;
}

void writeReport11600(std::FILE *o, const char *title, const int v[9], const Report11600 &r)
{
    std::fprintf(o, "\n==================== %s ====================\n", title);
    std::fprintf(o, "settings: %s\n", comboText11600(v).c_str());
    std::fprintf(o,
                 "SUMMARY: textures with a different PSP picture: %d the PSP's, %zu still the PS2's (to fix: %zu, "
                 "on purpose: %zu); models / rooms / pieces / sounds that differ: %d the PSP's; same on both: %d "
                 "textures, %d assets; one name with two pictures: %zu (+%d the PS2 disc has itself); PSP-only: %d "
                 "assets, %d files\n",
                 r.texPsp, r.fix.size() + r.kept.size(), r.fix.size(), r.kept.size(), r.assetPsp, r.texSame,
                 r.assetSame, r.collisions.size(), r.ps2OwnTwins, r.pspOnlyAssets, r.pspOnlyMembers);
    std::fprintf(o, "\n-- the PS2's copy is used though the PSP's differs (to fix): %zu --\n", r.fix.size());
    std::map<Bytes, int> why;
    for (auto &x : r.fix)
        why[x.kind + ": " + (x.why.find(" (") != Bytes::npos && x.kind == "texture" ? x.why.substr(0, x.why.find(" (")) : x.why)]++;
    for (auto &kv : why)
        std::fprintf(o, "  %5d  %s\n", kv.second, kv.first.c_str());
    for (auto &x : r.fix)
        std::fprintf(o, "%s\t%s\t%s\t%s\n", x.member.c_str(), x.kind.c_str(), x.name.c_str(), x.why.c_str());
    std::fprintf(o, "\n-- the PS2's copy kept on purpose: %zu --\n", r.kept.size());
    for (auto &x : r.kept)
        std::fprintf(o, "%s\t%s\t%s\t%s\n", x.member.c_str(), x.kind.c_str(), x.name.c_str(), x.why.c_str());
    std::fprintf(o, "\n-- one texture name, two pictures served (the game draws one picture per name: whichever "
                    "dictionary loaded last): %zu --\n",
                 r.collisions.size());
    for (auto &x : r.collisions)
        std::fprintf(o, "%s\n", x.c_str());
    std::fprintf(o, "\n-- SH.ARC files by what the PSP data gives for these settings (port 11604): %d no PSP version, %d a PSP "
                    "version but none for these settings, %d a version that didn't put together (read as the disc's), "
                    "%d served from the PSP data --\n",
                 r.whyCount11604[0], r.whyCount11604[1], r.whyCount11604[2], r.whyCount11604[3]);
    std::fprintf(o, "none for these settings:");
    for (const auto &x : r.noSlot11604)
        std::fprintf(o, " %s", x.c_str());
    std::fprintf(o, "\ndidn't put together:");
    for (const auto &x : r.bad11604)
        std::fprintf(o, " %s", x.c_str());
    std::fprintf(o, "\n");
    std::fprintf(o, "\n-- names the PS2 disc itself has two pictures for (not from PSP mode): %d, e.g.", r.ps2OwnTwins);
    for (auto &x : r.ps2OwnExamples)
        std::fprintf(o, " %s", x.c_str());
    std::fprintf(o, "\n");
}
} // namespace

// port 11603 (autotest run 030_psp-vulkan, 11026: five game reads START inside the disc copy of a file the PSP data
// serves: introroad.txd, CPlayerBehaviour.TravisWithAlessaWeapons, GlobalStream, CInventoryItemDef.Weapons, Audiotest;
// the game seeks with the new table, so the question is whether another, KEPT entry's disc range covers the same
// bytes): every pair of SH.ARC entries whose disc ranges overlap, with which of them this layout serves from the PSP
// data. A kept entry overlapping a moved one = the same bytes reached by a second name that still gets the PS2 copy.
void overlaps11603(std::FILE *o, const Game &ps2, const Pak11600 &pak, const int v[9], const char *title)
{
    const auto &ents = ps2.arc->entries;
    std::vector<uint32_t> idx;
    for (uint32_t i = 0; i < (uint32_t)ents.size(); ++i)
        if (ents[i].size)
            idx.push_back(i);
    std::sort(idx.begin(), idx.end(), [&](uint32_t a, uint32_t b) {
        return ents[a].off != ents[b].off ? ents[a].off < ents[b].off : ents[a].size > ents[b].size;
    });
    std::vector<std::string> leak, other;
    std::vector<uint32_t> open; // entries whose range is still running
    for (uint32_t i : idx)
    {
        const uint64_t s = ents[i].off;
        open.erase(std::remove_if(open.begin(), open.end(),
                                  [&](uint32_t j) { return (uint64_t)ents[j].off + ents[j].size <= s; }),
                   open.end());
        for (uint32_t j : open)
        {
            const bool mi = pak.moved(i, v), mj = pak.moved(j, v);
            const std::string line =
                fmt("%s (entry %u, %u..%u, %s)  overlaps  %s (entry %u, %u..%u, %s)", bare_name(ents[j].name).c_str(), j,
                    ents[j].off, ents[j].off + ents[j].size, mj ? "PSP data" : "disc copy", bare_name(ents[i].name).c_str(),
                    i, ents[i].off, ents[i].off + ents[i].size, mi ? "PSP data" : "disc copy");
            (mi != mj ? leak : other).push_back(line);
        }
        open.push_back(i);
    }
    std::fprintf(o, "\n-- %s: SH.ARC entries sharing disc bytes, one served from the PSP data and one still the disc's "
                    "(a second name for the same file that gets the PS2 copy; port 11603): %zu --\n",
                 title, leak.size());
    for (const auto &x : leak)
        std::fprintf(o, "%s\n", x.c_str());
    std::fprintf(o, "-- %s: other SH.ARC entries sharing disc bytes (both the PSP's or both the disc's): %zu --\n", title,
                 other.size());
    for (const auto &x : other)
        std::fprintf(o, "%s\n", x.c_str());
}

int audit11600(const std::string &ps2Path, const std::string &pspPath, const std::string &pakPath, const std::string &ini,
              const std::string &out, const Log &log)
{
    Pak11600 pak;
    std::string why;
    if (!pak.open(pakPath, why))
    {
        log(fmt("[audit] %s %s: run Import PSP Files first (port 11600)", pakPath.c_str(), why.c_str()));
        return 1;
    }
    Game ps2(ps2Path, (size_t)768 << 20), psp(pspPath, (size_t)768 << 20);
    if (!ps2.arc || !psp.arc)
    {
        log("[audit] no SH.ARC in the PS2 disc or the PSP copy (port 11600)");
        return 1;
    }
    if (pak.discSize != ps2.arc_size || pak.count != ps2.arc->entries.size())
    {
        log("[audit] SH_psp_v2.pak was made for another PS2 disc: build it again (port 11600)");
        return 1;
    }
    log("[audit] indexing the PSP's textures ... (port 11600)");
    std::unordered_map<Bytes, PspTex11600> pspAll;
    for (auto &m : psp.names())
    {
        std::shared_ptr<const Bytes> d;
        try
        {
            d = psp.get(m);
        }
        catch (PyError &)
        {
            continue;
        }
        for (auto &t : tex_dicts11600(m, *d))
        {
            auto keep = std::make_shared<const Bytes>(t.second);
            for (auto &x : txd_textures(*keep))
            {
                const Bytes ln = lower(std::get<0>(x));
                if (!ln.empty() && !pspAll.count(ln))
                    pspAll[ln] = {m, keep, std::get<1>(x), std::get<2>(x)};
            }
        }
    }
    int mine[9] = {}, all[9] = {};
    iniCombo11600(ini, pak.present, mine);
    allPsp11600(pak.present, all);
    std::error_code ec;
    fs::create_directories(P(out).parent_path(), ec);
#if defined(_WIN32)
    std::FILE *o = _wfopen(P(out).c_str(), L"wb");
#else
    std::FILE *o = std::fopen(out.c_str(), "wb");
#endif
    if (!o)
    {
        log("[audit] can't write " + out + " (port 11600)");
        return 1;
    }
    const std::time_t now = std::time(nullptr);
    char when[64] = {};
    std::strftime(when, sizeof(when), "%Y-%m-%d %H:%M", std::localtime(&now));
    std::fprintf(o, "PSP AUDIT (psp_tool --audit, port 11600), %s\nPS2 disc: %s\nPSP copy: %s\nPSP data: %s\n", when,
                 ps2Path.c_str(), pspPath.c_str(), pakPath.c_str());
    std::fprintf(o, "Every SH.ARC file the game gets, compared with the PS2 disc's and the PSP's: textures by name, "
                    "models / rooms / RWS pieces / sounds / animations by asset id. Object placements are not compared.\n");
    std::fprintf(o, "Outside SH.ARC: IGC.ARC (the cutscenes' sound streams) is always the PS2's (no PSP option); movies "
                    "come from psp\\movies (Import PSP Files); a game started from a disc folder instead of the .iso "
                    "gets no PSP data at all.\n");
    log("[audit] your PSP settings ... (port 11600)");
    Report11600 r1 = auditCombo11600(ps2, psp, pak, mine, pspAll);
    writeReport11600(o, "YOUR SETTINGS (sho_pc.ini)", mine, r1);
    log("[audit] everything PSP ... (port 11600)");
    Report11600 r2 = auditCombo11600(ps2, psp, pak, all, pspAll);
    writeReport11600(o, "EVERYTHING PSP", all, r2);
    if (!std::getenv("PSP_TOOL_11603_OFF"))
    {
        overlaps11603(o, ps2, pak, mine, "YOUR SETTINGS");
        overlaps11603(o, ps2, pak, all, "EVERYTHING PSP");
    }
    if (!std::getenv("PSP_TOOL_11606_OFF"))
    {
        // port 11606 (12-24: turn PSP animations on; the PSP data had none): the ANIMATIONS converter run on
        // every file with animations, its result kept nowhere, its reasons listed (monsters first)
        log("[audit] PSP animations dry run ... (port 11606)");
        std::vector<std::string> lines[2];
        int got[2] = {}, files[2] = {};
        for (auto &m : ps2.names())
        {
            if (!psp.has(m))
                continue;
            std::shared_ptr<const Bytes> a, b;
            try
            {
                a = ps2.get(m);
                b = psp.get(m);
            }
            catch (PyError &)
            {
                continue;
            }
            if (!has(*a, "rwID_HANIMANIMATION") || !has(*b, "rwID_HANIMANIMATION"))
                continue;
            const int k = starts(m, "cenemybehaviour.") ? 0 : 1;
            ++files[k];
            std::string said;
            Log keep = [&](const std::string &x) { said += (said.empty() ? "" : " | ") + x; };
            std::optional<Bytes> r;
            try
            {
                r = gm::convert_anims(m, *a, *b, keep);
            }
            catch (PyError &e)
            {
                said += std::string(" | failed: ") + e.what();
            }
            if (r)
                ++got[k];
            lines[k].push_back(m + (r ? "  CONVERTED" : "  kept PS2") + "  " + said);
        }
        std::fprintf(o, "\n==================== PSP ANIMATIONS DRY RUN (port 11606) ====================\n");
        std::fprintf(o, "monsters (cenemybehaviour.*): %d of %d files would get PSP animations; the rest: %d of %d\n", got[0],
                     files[0], got[1], files[1]);
        for (int k = 0; k < 2; ++k)
            for (auto &x : lines[k])
                std::fprintf(o, "%s\n", x.c_str());
        log(fmt("[audit] PSP animations: monsters %d of %d files, others %d of %d (port 11606)", got[0], files[0], got[1],
                files[1]));
    }
    std::fclose(o);
    log(fmt("[audit] everything PSP: %zu PS2 copies to fix, %zu kept on purpose, %zu names with two pictures; your "
            "settings: %zu / %zu / %zu. Written to %s (port 11600)",
            r2.fix.size(), r2.kept.size(), r2.collisions.size(), r1.fix.size(), r1.kept.size(), r1.collisions.size(),
            out.c_str()));
    return 0;
}
} // namespace pt
