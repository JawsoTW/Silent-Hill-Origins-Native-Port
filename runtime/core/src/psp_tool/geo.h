// geo_port.py (PSP GEOMETRY / ROOMS / SKY DOMES / TEXTURES, prop collision) and geo_models.py (PSP models and
// animations): the changed SH.ARC members of one PSP option build.
#pragma once
#include "disc.h"
#include "node.h"
#include <functional>
#include <optional>
#include <set>

namespace pt
{
// word 8 of a pak's header (geo_port.CONTENT_*)
enum : uint32_t
{
    CONTENT_PROPS = 1,
    CONTENT_ROOMS = 2,
    CONTENT_MODELS = 4,
    CONTENT_ANIMS = 8,
    CONTENT_SKY = 16,
    CONTENT_TEXTURES = 32,
    CONTENT_CHARS = 64,
    CONTENT_ITEMS = 128,
    CONTENT_TRAVIS = 256,
    CONTENT_MONSTERS = 512,
    CONTENT_PSP_ANIMS = 1024,
};

// a palette texture (geo_port.psp_texture / ps2_decode dicts)
struct Raster // ps2_raster
{
    int32_t w = 0, h = 0, depth = 0;
    uint16_t fmt = 0;
    int16_t ver = 0;
    uint32_t pixsize = 0, palsize = 0, mipval = 0;
    int64_t pix_at = 0, pal_at = 0;
    Bytes pix, pal;
};
struct Tex
{
    Bytes name;
    int64_t w = 0, h = 0, depth = 0;
    std::vector<Bytes> pal; // colour tuples (a PSP palette's last ones can be short)
    std::vector<int64_t> idx;
    uint32_t fa = 0;
    bool has_fa = true;
    // ps2_decode only
    uint32_t mip = 0;
    std::shared_ptr<Raster> r;
};

std::vector<std::tuple<Bytes, int64_t, int64_t>> txd_textures(const Bytes &d);
std::shared_ptr<Raster> ps2_raster(const Bytes &d, int64_t s, int64_t e);
std::shared_ptr<Tex> psp_texture(const Bytes &d, int64_t s, int64_t e);
using Template = std::pair<Bytes, std::shared_ptr<Raster>>;
Bytes ps2_texture_chunk(const Tex &t, const Bytes &name, const Template &tmpl);
Bytes txd_add(const Bytes &d, const std::vector<Bytes> &chunks_);
std::pair<Bytes, Bytes> psp_payload(const Bytes &data, const Bytes &guid); // KeyError
Bytes rebuild_stream(const Bytes &data, const ODict<Bytes, Bytes> &new_payloads);

struct TexLib
{
    struct Ref
    {
        Bytes m;
        int64_t s, e;
        Bytes name;
    };
    const Members &members;
    std::unordered_map<Bytes, Ref> by_name;
    std::map<std::array<int64_t, 3>, std::tuple<Bytes, int64_t, int64_t>> templates;
    TexLib(const Members &m, bool ps2);
    Bytes chunk(const Bytes &key) const;
    std::optional<Template> tmpl(int64_t w, int64_t h, int64_t depth) const;
};

// geo_models
namespace gm
{
extern std::map<Bytes, Bytes> TEMPLATES; // _TEMPLATES: "skinned" / "rigid" -> geometry bytes
extern bool LAST_FULL;
extern std::set<Bytes> LAST_TEXTURES;
extern std::vector<std::pair<Bytes, Bytes>> LAST_HOMELESS; // port 4445: (texture, PS2 texture chunk) of the last member without a TXD
void remember_templates(const NP &clump, std::map<Bytes, Bytes> *into = nullptr);
// (bytes, ok); ok false = None (why in the bytes)
std::pair<Bytes, bool> convert_clump_full(const Bytes &rw2, const Bytes &rw1, const Log &log, const Bytes &name,
                                          bool own_templates = false, bool onto_ps2 = false);
std::optional<Bytes> convert_member(const Bytes &name, const Bytes &ps2_data, const Bytes &psp_data, const TexLib &ps2_lib,
                                    const TexLib &psp_lib, const Log &log, bool full);
std::optional<Bytes> convert_anims(const Bytes &name, const Bytes &ps2_data, const Bytes &psp_data, const Log &log);
// port 8307: a zone's rwID_RWS pieces textured with the PSP room's textures, their clumps the PSP's
std::optional<Bytes> rws_pieces8307(const Bytes &zone, const Bytes &ps2_data, const Bytes &psp_data,
                                    const std::set<Bytes> &room_tex, const std::map<Bytes, Bytes> &renamed, const Log &log);
} // namespace gm

// port 11600: PSP AUDIT (psp_tool --audit): swap_textures' tests on one PS2 / PSP texture pair, and its helpers
struct TexCompare11600
{
    bool ps2_read = false, psp_read = false, same_size = false;
    int64_t w = 0, h = 0, pw = 0, ph = 0;
    double diff = 99.0, layout = 0.0; // picture_diff (99: sizes differ), layout_match
};
TexCompare11600 tex_compare11600(const Bytes &ps2_txd, int64_t s, int64_t e, const Bytes &psp_txd, int64_t ps, int64_t pe);
std::vector<std::pair<std::optional<Bytes>, Bytes>> tex_dicts11600(const Bytes &member, const Bytes &data); // [(asset guid or none, txd)]
bool keep_ps2_texture11600(const Bytes &member, const Bytes &lower_name);
bool is_2d_picture11600(const Bytes &member, const Bytes &name);
double layout_min11600(bool picture2d);
int audit11600(const std::string &ps2, const std::string &psp, const std::string &pak, const std::string &ini,
              const std::string &out, const Log &log);

// geo_port.port_game: {member: new bytes}
std::map<Bytes, Bytes> port_game(const Members &ps2, const Members &psp, const Log &log, uint32_t content);
} // namespace pt
