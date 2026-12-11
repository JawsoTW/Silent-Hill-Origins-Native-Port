// geo_compare.py: RenderWare chunks, worlds, Studio streams (assets / entities), the PS2-vs-PSP shape check.
#pragma once
#include "common.h"

#include <optional>

namespace pt
{
struct Chunk
{
    uint32_t cid;
    int64_t s, e; // payload start, end
    uint32_t ver;
};

// gc.chunks(b, o, end): a generator; next() raises struct.error where the Python one would (only past b's end)
struct ChunkGen
{
    const Bytes &b;
    int64_t o, end;
    ChunkGen(const Bytes &b_, int64_t o_ = 0, int64_t end_ = -1) : b(b_), o(o_), end(end_ < 0 ? (int64_t)b_.size() : end_) {}
    bool next(Chunk &c);
};
std::vector<Chunk> chunks(const Bytes &b, int64_t o = 0, int64_t end = -1); // list(gc.chunks(...))
std::optional<Chunk> child(const Bytes &b, int64_t s, int64_t e, uint32_t cid);

// Python's sum() of floats (3.12: Neumaier-compensated), started from the int 0
struct PySum
{
    double f = 0.0, c = 0.0;
    bool any = false;
    void add(double x)
    {
        if (!any)
        {
            f = 0.0 + x; // 0 + x (an int start: -0.0 becomes 0.0)
            any = true;
            return;
        }
        double t = f + x;
        if (std::fabs(f) >= std::fabs(x))
            c += (f - t) + x;
        else
            c += (x - t) + f;
        f = t;
    }
    double get() const
    {
        if (!any)
            return 0.0;
        double r = f;
        if (c != 0.0 && std::isfinite(c))
            r += c;
        return r;
    }
};

Bytes read_string(const Bytes &b, int64_t s, int64_t e);
Bytes read_material(const Bytes &b, int64_t s, int64_t e);
std::vector<Bytes> read_matlist(const Bytes &b, int64_t s, int64_t e);
// (flags or -1 for None, [(mat, cnt)])
std::pair<int64_t, std::vector<std::pair<uint32_t, uint32_t>>> read_binmesh(const Bytes &b, int64_t s, int64_t e);

using Batch = std::vector<V3>;
// gc.ps2_meshes / psp_meshes: per mesh its batches; nullopt = None
std::optional<std::vector<std::vector<Batch>>> gc_ps2_meshes(const Bytes &b, int64_t s, int64_t e, size_t nmeshes);
std::optional<std::vector<std::vector<Batch>>> gc_psp_meshes(const Bytes &b, int64_t s, int64_t e, size_t nmeshes,
                                                             const V3 &lo, const V3 &hi);
void strip_tris(const Batch &bt, std::vector<Tri> &out);
double pt_tri(const V3 &p, const V3 &a, const V3 &b, const V3 &c); // ZeroDivisionError

struct TriGrid
{
    struct KH
    {
        size_t operator()(const std::array<int64_t, 3> &k) const
        {
            return (size_t)((uint64_t)k[0] * 73856093u ^ (uint64_t)k[1] * 19349663u ^ (uint64_t)k[2] * 83492791u);
        }
    };
    double cell;
    const std::vector<Tri> &tris;
    std::unordered_map<std::array<int64_t, 3>, std::vector<uint32_t>, KH> g;
    TriGrid(const std::vector<Tri> &t, double cell = 0.5);
    bool near(const V3 &p, double tol) const;
};

using Points = ODict<V3, Bytes, V3Hash>; // round3(pos) -> texture
inline V3 round3(const V3 &q) { return {py_round_nd(q[0], 3), py_round_nd(q[1], 3), py_round_nd(q[2], 3)}; }

struct Group // a leftovers() cluster: (n, lo, hi, Counter(texture))
{
    size_t n;
    V3 lo, hi;
    std::vector<Bytes> tex; // the Counter's keys, first seen first
};
std::vector<std::vector<size_t>> clusters(const std::vector<std::pair<V3, const Bytes *>> &points, double link = 0.6);
std::optional<std::vector<Group>> leftovers(const Points &pts, const std::vector<Tri> &other_tris);
bool big(const Group &c);
bool rebuilt_on_ps2(const Group &c, const Points &ps2_points, const Points &psp_points);

struct World
{
    int64_t tris = 0, verts = 0, sectors = 0, undecoded = 0;
    uint32_t format = 0;
    std::vector<Bytes> mats;
    std::vector<Tri> shape;
    Points points;
    bool all_collision() const; // all(v == "(collision)" for v in points.values()) (True when empty)
};
World read_world(const Bytes &b, int64_t s, int64_t e);

struct AssetHeader
{
    Bytes name, guid, type, path;
    int64_t off;
};
AssetHeader asset_header(const Bytes &p);
struct Entity
{
    Bytes cls, guid;
};
Entity parse_entity(const Bytes &p);

struct Asset
{
    Bytes name, type, path, guid;
    int64_t size = 0;
    std::shared_ptr<World> world; // "world" in a
};

struct Member
{
    Bytes name;
    ODict<Bytes, Asset> assets;
    std::vector<Bytes> order;
    std::vector<Bytes> entity_guids;
    bool studio = false;
    Member(const Bytes &name, const Bytes &data, bool worlds = true);
    const Asset &asset(const Bytes &g) const { return assets.at(g); }
};
Bytes short_path(const Asset &a);
struct Match
{
    std::vector<std::pair<Bytes, Bytes>> pairs;
    std::vector<Bytes> rest_a, rest_b;
};
Match match_assets(const Member &a, const Member &b);

constexpr double TOL = 0.1, MIN_SIZE = 0.3;
constexpr size_t MIN_POINTS = 10;
} // namespace pt
