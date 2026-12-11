// psp_tool (sho-origins-native port 3500): the PSP file tools (tools\psp\*.py) in C++, so a build needs no Python.
// Every function here is a line-for-line port of the Python tool named in its comment; the output files are meant to
// be byte for byte the Python tools' own. This header: Python's bytes / struct / round / dict semantics.
#pragma once

#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace pt
{
using Bytes = std::string; // Python bytes (latin-1 strings too: one char per byte)

// ---------------------------------------------------------------------------------------------- Python exceptions
// The tools catch some exception kinds and not others; the same kinds are thrown here at the same places.
enum class Exc
{
    Struct,    // struct.error (a read past the end)
    Index,     // IndexError
    Key,       // KeyError
    Value,     // ValueError
    ZeroDiv,   // ZeroDivisionError
    Attribute, // AttributeError (None.find ...)
    Assertion, // AssertionError
    StopIter,  // StopIteration (next() of nothing)
    Runtime,   // RuntimeError
    OS,        // OSError
};

struct PyError : std::runtime_error
{
    Exc kind;
    PyError(Exc k, const std::string &m) : std::runtime_error(m), kind(k) {}
};

[[noreturn]] inline void raise(Exc k, const std::string &m = "") { throw PyError(k, m); }
const char *exc_name(Exc k);
inline bool is(const PyError &e, std::initializer_list<Exc> ks)
{
    for (Exc k : ks)
        if (e.kind == k)
            return true;
    return false;
}

// ---------------------------------------------------------------------------------------------- struct
template <class T>
inline T rd(const Bytes &b, int64_t o)
{
    if (o < 0 || o + (int64_t)sizeof(T) > (int64_t)b.size())
        raise(Exc::Struct, "unpack_from requires a buffer of at least " + std::to_string(o + sizeof(T)) + " bytes");
    T v;
    std::memcpy(&v, b.data() + o, sizeof(T));
    return v;
}
inline uint32_t u32(const Bytes &b, int64_t o) { return rd<uint32_t>(b, o); }
inline int32_t i32(const Bytes &b, int64_t o) { return rd<int32_t>(b, o); }
inline uint16_t u16(const Bytes &b, int64_t o) { return rd<uint16_t>(b, o); }
inline int16_t i16(const Bytes &b, int64_t o) { return rd<int16_t>(b, o); }
inline double f32(const Bytes &b, int64_t o) { return (double)rd<float>(b, o); }
// check that [o, o + n) is readable (struct.unpack_from of n bytes)
inline void need(const Bytes &b, int64_t o, int64_t n)
{
    if (o < 0 || o + n > (int64_t)b.size())
        raise(Exc::Struct, "unpack_from requires a buffer of at least " + std::to_string(o + n) + " bytes");
}
inline uint8_t at(const Bytes &b, int64_t i) // b[i] (IndexError)
{
    if (i < 0)
        i += (int64_t)b.size();
    if (i < 0 || i >= (int64_t)b.size())
        raise(Exc::Index, "index out of range");
    return (uint8_t)b[(size_t)i];
}

template <class T>
inline void put(Bytes &b, T v)
{
    b.append((const char *)&v, sizeof(T));
}
inline void pu32(Bytes &b, uint32_t v) { put<uint32_t>(b, v); }
inline void pi32(Bytes &b, int32_t v) { put<int32_t>(b, v); }
inline void pu16(Bytes &b, uint16_t v) { put<uint16_t>(b, v); }
inline void pf32(Bytes &b, double v) { put<float>(b, (float)v); } // struct.pack("<f"): rounded to nearest
inline void pu64(Bytes &b, uint64_t v) { put<uint64_t>(b, v); }
template <class T>
inline void poke(Bytes &b, int64_t o, T v) // struct.pack_into
{
    if (o < 0 || o + (int64_t)sizeof(T) > (int64_t)b.size())
        raise(Exc::Struct, "pack_into out of range");
    std::memcpy(&b[(size_t)o], &v, sizeof(T));
}
inline uint32_t f32bits(double x)
{
    float f = (float)x;
    uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}

// Python slicing b[s:e] (clamped; negative = from the end)
inline Bytes sl(const Bytes &b, int64_t s, int64_t e)
{
    int64_t n = (int64_t)b.size();
    if (s < 0)
        s = std::max<int64_t>(0, s + n);
    if (e < 0)
        e = std::max<int64_t>(0, e + n);
    if (s > n)
        s = n;
    if (e > n)
        e = n;
    if (e <= s)
        return Bytes();
    return b.substr((size_t)s, (size_t)(e - s));
}
inline Bytes sl_from(const Bytes &b, int64_t s) { return sl(b, s, (int64_t)b.size()); }
inline Bytes zeros(size_t n) { return Bytes(n, '\0'); }

// ---------------------------------------------------------------------------------------------- text
Bytes hex(const Bytes &b);                 // bytes.hex()
Bytes unhex(const Bytes &s);               // bytes.fromhex()
Bytes lower(const Bytes &s);               // str.lower() of a latin-1 string
Bytes upper(const Bytes &s);               // str.upper() of a latin-1 string
inline Bytes cstr(const Bytes &d)          // d.split(b"\0")[0]
{
    size_t z = d.find('\0');
    return z == Bytes::npos ? d : d.substr(0, z);
}
inline bool starts(const Bytes &s, const Bytes &p) { return s.size() >= p.size() && s.compare(0, p.size(), p) == 0; }
inline bool ends(const Bytes &s, const Bytes &p) { return s.size() >= p.size() && s.compare(s.size() - p.size(), p.size(), p) == 0; }
inline bool has(const Bytes &s, const Bytes &p) { return s.find(p) != Bytes::npos; }
std::string fmt(const char *f, ...);
Bytes replace_all(Bytes s, const Bytes &a, const Bytes &b);
Bytes bare_name(const Bytes &arc_name); // e[0].replace("\\", "/").split("/")[-1].lower()

// ---------------------------------------------------------------------------------------------- numbers
// round(x) (an int, ties to even)
inline int64_t py_round(double x)
{
    if (std::isnan(x) || std::isinf(x))
        raise(Exc::Value, "cannot convert float to integer");
    return (int64_t)std::nearbyint(x);
}
// round(x, nd): the double nearest the correctly rounded decimal (CPython's dtoa), for nd 1..6
double py_round_nd(double x, int nd);
inline int64_t py_floor(double x) { return (int64_t)std::floor(x); }
inline int64_t floordiv(int64_t a, int64_t b) // a // b
{
    if (b == 0)
        raise(Exc::ZeroDiv, "integer division or modulo by zero");
    int64_t q = a / b;
    if ((a % b != 0) && ((a < 0) != (b < 0)))
        q -= 1;
    return q;
}
inline int64_t pymod(int64_t a, int64_t b) // a % b
{
    if (b == 0)
        raise(Exc::ZeroDiv, "integer division or modulo by zero");
    int64_t m = a % b;
    if (m != 0 && ((m < 0) != (b < 0)))
        m += b;
    return m;
}
inline double fdiv(double a, double b) // a / b (ZeroDivisionError)
{
    if (b == 0.0)
        raise(Exc::ZeroDiv, "float division by zero");
    return a / b;
}
inline double pw(double a, double b) { return std::pow(a, b); } // x ** y (floats)

using V3 = std::array<double, 3>;
using Tri = std::array<V3, 3>;

struct V3Hash
{
    size_t operator()(const V3 &v) const
    {
        uint64_t h = 1469598103934665603ull;
        for (double d : v)
        {
            uint64_t u;
            if (d == 0.0)
                d = 0.0; // -0.0 == 0.0
            std::memcpy(&u, &d, 8);
            h = (h ^ u) * 1099511628211ull;
        }
        return (size_t)h;
    }
};

// a Python dict that keeps insertion order (assignment to an existing key keeps its place)
template <class K, class V, class H = std::hash<K>>
struct ODict
{
    std::vector<std::pair<K, V>> items;
    std::unordered_map<K, size_t, H> idx;
    V &operator[](const K &k)
    {
        auto it = idx.find(k);
        if (it != idx.end())
            return items[it->second].second;
        idx.emplace(k, items.size());
        items.emplace_back(k, V());
        return items.back().second;
    }
    bool contains(const K &k) const { return idx.count(k) != 0; }
    const V *get(const K &k) const
    {
        auto it = idx.find(k);
        return it == idx.end() ? nullptr : &items[it->second].second;
    }
    V *get(const K &k)
    {
        auto it = idx.find(k);
        return it == idx.end() ? nullptr : &items[it->second].second;
    }
    const V &at(const K &k) const
    {
        auto it = idx.find(k);
        if (it == idx.end())
            raise(Exc::Key, "key");
        return items[it->second].second;
    }
    void setdefault(const K &k, const V &v)
    {
        if (!contains(k))
            (*this)[k] = v;
    }
    size_t size() const { return items.size(); }
    bool empty() const { return items.empty(); }
    auto begin() { return items.begin(); }
    auto end() { return items.end(); }
    auto begin() const { return items.begin(); }
    auto end() const { return items.end(); }
};

// ---------------------------------------------------------------------------------------------- compression, hashes
Bytes zlib_compress(const Bytes &d, int level);  // zlib.compress(d, level)
bool zlib_decompress(const Bytes &d, Bytes &out); // zlib.decompress(d); false = zlib.error
Bytes zstd_compress(const Bytes &d, int level);   // zstandard.ZstdCompressor(level).compress(d)
bool zstd_decompress(const Bytes &d, size_t size, Bytes &out);
std::array<uint8_t, 20> sha1(const Bytes &d);
std::string sha256_hex_file(const std::string &path);
std::string sha256_hex(const Bytes &d);

// ---------------------------------------------------------------------------------------------- log
using Log = std::function<void(const std::string &)>;
void say(const std::string &s); // print, flushed
} // namespace pt
