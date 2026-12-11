// audio_audit.py's Iso / Arc / Game and sound_port.py's ArcGame / PakView: the discs' files and SH.ARC members.
#pragma once
#include "common.h"

#include <cstdio>
#include <filesystem>
#include <mutex>

namespace pt
{
namespace fs = std::filesystem;
fs::path P(const std::string &utf8);      // a UTF-8 path
std::string S(const fs::path &p);         // back to UTF-8
bool is_file(const std::string &p);
bool is_dir(const std::string &p);
Bytes read_file(const std::string &p);
void write_file(const std::string &p, const Bytes &d); // via p.part, then replaced

// a file read from any thread (each read under a lock)
struct RFile
{
    FILE *f = nullptr;
    std::mutex m;
    explicit RFile(const std::string &path);
    ~RFile();
    Bytes read(uint64_t off, uint64_t n); // fewer at the end of the file
    uint64_t size();
};

// something read like a file: the disc's SH.ARC in an .iso, an SH.ARC file, or a 0153 pak over it (PakView)
struct Source
{
    virtual ~Source() = default;
    virtual Bytes read(uint64_t off, uint64_t n) = 0; // clamped to the source's size
};

struct FileSlice : Source
{
    std::shared_ptr<RFile> f;
    uint64_t start, size;
    FileSlice(std::shared_ptr<RFile> f_, uint64_t s, uint64_t n) : f(std::move(f_)), start(s), size(n) {}
    Bytes read(uint64_t off, uint64_t n) override;
};

struct BytesSource : Source
{
    std::shared_ptr<const Bytes> b;
    explicit BytesSource(std::shared_ptr<const Bytes> d) : b(std::move(d)) {}
    Bytes read(uint64_t off, uint64_t n) override;
};

struct Iso
{
    std::shared_ptr<RFile> f;
    ODict<Bytes, std::pair<uint32_t, uint32_t>> files; // "DIR/NAME.EXT" (upper) -> (lba, size), in walk order
    explicit Iso(const std::string &path);
    Bytes read(const Bytes &key);
    std::shared_ptr<Source> open_member(const Bytes &key);

private:
    void walk(uint32_t lba, uint32_t size, const Bytes &prefix, int depth);
};

struct ArcEntry
{
    Bytes name;
    uint32_t off, size, extra;
};

struct Arc
{
    std::shared_ptr<Source> f;
    uint64_t size = 0;
    std::vector<ArcEntry> entries;
    Arc(std::shared_ptr<Source> src, uint64_t sz);
    Bytes read(const ArcEntry &e) const; // inflated when it's packed (port 3301: a full size given)
    Bytes head_and_table() const;        // the first 20 + 16 * count bytes
};

// a game: SH.ARC members by bare lower-case name (aa.Game + sound_port.ArcGame: the archive kept)
struct Game
{
    std::string path;
    std::shared_ptr<Arc> arc;
    uint64_t arc_size = 0;
    std::vector<Bytes> disc;                 // every disc file ("DIR/NAME" upper), when it's a disc
    std::map<Bytes, size_t> members;         // bare lower name -> entry index (the last of that name)
    std::map<Bytes, std::string> loose;      // a folder of extracted files: name -> path
    explicit Game(const std::string &path, size_t cache_bytes = (size_t)1536 << 20);
    std::shared_ptr<const Bytes> get(const Bytes &name) const; // the member's bytes (KeyError when none)
    bool has(const Bytes &name) const { return members.count(name) || loose.count(name); }
    std::vector<Bytes> names() const; // sorted

private:
    mutable std::mutex m;
    mutable std::map<Bytes, std::pair<std::shared_ptr<const Bytes>, uint64_t>> cache;
    mutable uint64_t tick = 0, cached = 0;
    size_t budget;
};

// member getters: what geo_port's ps2_members / psp_members dicts hold (name -> bytes)
struct Members
{
    virtual ~Members() = default;
    virtual std::shared_ptr<const Bytes> get(const Bytes &name) const = 0;
    virtual bool has(const Bytes &name) const = 0;
    virtual std::vector<Bytes> names() const = 0; // sorted
};

struct GameMembers : Members
{
    const Game &g;
    explicit GameMembers(const Game &gm) : g(gm) {}
    std::shared_ptr<const Bytes> get(const Bytes &n) const override { return g.get(n); }
    bool has(const Bytes &n) const override { return g.has(n); }
    std::vector<Bytes> names() const override { return g.names(); }
};

Bytes iso_name_key(const Bytes &k); // k.split("/")[-1]
} // namespace pt
