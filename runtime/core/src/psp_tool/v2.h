// pak_v2.py: SH_psp_v2.pak, every PSP option and their combinations in one file (see pak_v2.py's notes).
#pragma once
#include "disc.h"

#include <array>
#include <chrono>
#include <unordered_map>

namespace pt
{
// an option build's changed members, read when asked (pak_v2.pak_changed's getters)
struct View
{
    virtual ~View() = default;
    virtual bool has(const Bytes &m) const = 0;
    virtual Bytes get(const Bytes &m) const = 0;
    virtual std::vector<Bytes> names() const = 0;
    bool empty() const { return names().empty(); }
};
std::shared_ptr<View> pak_view(const Game &ps2, const std::string &pak_path); // a 0153 pak (the Python option builds)
std::shared_ptr<View> work_view(const std::string &path);                    // psp_tool's own option build file
void write_work(const std::string &path, const std::map<Bytes, Bytes> &changed); // via path.part

// (dim, value): ("sound", 1) ...
using Opt = std::pair<Bytes, int>;
extern const std::vector<Bytes> DIMS;
extern const std::vector<int> RADIX;
extern const std::vector<Opt> ORDER;
extern const std::vector<std::pair<Opt, Opt>> PAIRS;
Bytes opt_name(const Opt &o); // "geo2"
uint32_t opt_content(const Opt &o); // geo_port content flags (0 for sound)

// one member's recipes (V2Builder::member), before the blobs and recipes get their numbers
struct MemberOut
{
    uint32_t idx = 0, dims = 0;
    struct Run
    {
        bool disc = false;
        uint32_t off = 0, len = 0;
        Bytes hash; // a blob's sha1
    };
    struct Slot
    {
        bool disc = false; // the disc's file as it is
        uint64_t data_len = 0;
        std::vector<Run> seq;
    };
    std::vector<Slot> slots;
    std::map<Bytes, Bytes> blobs; // sha1 -> bytes
    Bytes save() const;
    static MemberOut load(const Bytes &b, size_t &o);
};

struct V2Builder;
// numbers the blobs and recipes in member order, then writes the file (pak_v2.Builder.build's second half)
struct Assembler
{
    const V2Builder &b;
    std::string out_path;
    int comp, level, threads;
    std::chrono::steady_clock::time_point t0;
    std::vector<Bytes> blobs;
    std::unordered_map<Bytes, uint32_t> blob_id;
    struct Recipe
    {
        uint32_t first, cnt;
        uint64_t size;
    };
    std::vector<Recipe> recipes;
    std::unordered_map<Bytes, uint32_t> recipe_id;
    std::vector<std::array<uint32_t, 3>> runs;
    struct Mem
    {
        uint32_t idx, dims;
        std::vector<uint32_t> slots;
    };
    std::vector<Mem> mems;
    Assembler(const V2Builder &b, std::string out_path, int comp, int level, int threads);
    void add(size_t n, MemberOut &mo);
    void finish();
    double secs() const;
};

struct V2Builder
{
    const Game &ps2;
    Log log;
    std::map<Bytes, size_t> index;
    std::map<std::vector<Opt>, std::shared_ptr<View>> views;
    std::vector<Bytes> members;
    // views: {[opt] or [a, b]: its changed members}; a missing one = nothing changed
    V2Builder(const Game &ps2, std::map<std::vector<Opt>, std::shared_ptr<View>> views, Log log);
    MemberOut member(size_t n) const; // thread-safe
    void build(const std::string &out_path, int comp, int level = 19, int threads = 1); // comp 1 zstd, 2 zlib
};
} // namespace pt
