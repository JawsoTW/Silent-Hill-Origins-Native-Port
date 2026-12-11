#include "common.h"

#include <cstdarg>
#include <cstdio>
#include <fstream>

#include "zlib.h"
#include "zstd.h"

namespace pt
{
const char *exc_name(Exc k)
{
    switch (k)
    {
    case Exc::Struct: return "error";
    case Exc::Index: return "IndexError";
    case Exc::Key: return "KeyError";
    case Exc::Value: return "ValueError";
    case Exc::ZeroDiv: return "ZeroDivisionError";
    case Exc::Attribute: return "AttributeError";
    case Exc::Assertion: return "AssertionError";
    case Exc::StopIter: return "StopIteration";
    case Exc::Runtime: return "RuntimeError";
    case Exc::OS: return "OSError";
    }
    return "Exception";
}

Bytes hex(const Bytes &b)
{
    static const char *d = "0123456789abcdef";
    Bytes o;
    o.reserve(b.size() * 2);
    for (unsigned char c : b)
    {
        o += d[c >> 4];
        o += d[c & 15];
    }
    return o;
}

Bytes unhex(const Bytes &s)
{
    auto v = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        raise(Exc::Value, "non-hexadecimal number found in fromhex() arg");
    };
    Bytes o;
    size_t i = 0;
    while (i < s.size())
    {
        if (s[i] == ' ')
        {
            i++;
            continue;
        }
        if (i + 1 >= s.size())
            raise(Exc::Value, "non-hexadecimal number found in fromhex() arg");
        o += (char)(v(s[i]) * 16 + v(s[i + 1]));
        i += 2;
    }
    return o;
}

Bytes lower(const Bytes &s)
{
    Bytes o = s;
    for (auto &ch : o)
    {
        unsigned char c = (unsigned char)ch;
        if ((c >= 'A' && c <= 'Z') || (c >= 0xC0 && c <= 0xDE && c != 0xD7))
            ch = (char)(c + 0x20);
    }
    return o;
}

Bytes upper(const Bytes &s)
{
    Bytes o = s;
    for (auto &ch : o)
    {
        unsigned char c = (unsigned char)ch;
        if ((c >= 'a' && c <= 'z') || (c >= 0xE0 && c <= 0xFE && c != 0xF7))
            ch = (char)(c - 0x20);
    }
    return o;
}

std::string fmt(const char *f, ...)
{
    va_list a, b;
    va_start(a, f);
    va_copy(b, a);
    int n = vsnprintf(nullptr, 0, f, a);
    va_end(a);
    std::string s((size_t)std::max(n, 0), '\0');
    vsnprintf(&s[0], s.size() + 1, f, b);
    va_end(b);
    return s;
}

Bytes replace_all(Bytes s, const Bytes &a, const Bytes &b)
{
    if (a.empty())
        return s;
    size_t p = 0;
    while ((p = s.find(a, p)) != Bytes::npos)
    {
        s.replace(p, a.size(), b);
        p += b.size();
    }
    return s;
}

Bytes bare_name(const Bytes &n)
{
    Bytes s = replace_all(n, "\\", "/");
    size_t k = s.rfind('/');
    return lower(k == Bytes::npos ? s : s.substr(k + 1));
}

double py_round_nd(double x, int nd)
{
    if (x == 0.0 || std::isnan(x) || std::isinf(x))
        return x;
    int e;
    double m = std::frexp(std::fabs(x), &e); // |x| = m * 2^e, 0.5 <= m < 1
    uint64_t mi = (uint64_t)std::ldexp(m, 53);
    e -= 53; // |x| = mi * 2^e exactly
    if (e >= 0)
        return x; // an integer already
    unsigned __int128 p10 = 1;
    for (int i = 0; i < nd; i++)
        p10 *= 10;
    unsigned __int128 num = (unsigned __int128)mi * p10;
    int sh = -e;
    unsigned __int128 q;
    bool up;
    if (sh >= 120)
    {
        q = 0;
        up = false; // < 0.5
    }
    else
    {
        q = num >> sh;
        unsigned __int128 r = num - (q << sh);
        unsigned __int128 half = (unsigned __int128)1 << (sh - 1);
        up = r > half || (r == half && (q & 1));
    }
    if (up)
        q += 1;
    double res;
    if (q < ((unsigned __int128)1 << 53))
    {
        double p = 1.0;
        for (int i = 0; i < nd; i++)
            p *= 10.0;
        res = (double)(uint64_t)q / p;
    }
    else
    {
        char buf[64];
        uint64_t hi = (uint64_t)(q / (unsigned __int128)1000000000000000000ull);
        uint64_t lo = (uint64_t)(q % (unsigned __int128)1000000000000000000ull);
        if (hi)
            snprintf(buf, sizeof buf, "%llu%018llue-%d", (unsigned long long)hi, (unsigned long long)lo, nd);
        else
            snprintf(buf, sizeof buf, "%llue-%d", (unsigned long long)lo, nd);
        res = std::strtod(buf, nullptr);
    }
    return x < 0 ? -res : res;
}

Bytes zlib_compress(const Bytes &d, int level)
{
    uLongf n = compressBound((uLong)d.size());
    Bytes o(n, '\0');
    // Python's zlib.compress(data, level): deflateInit (wbits 15, memLevel 8, default strategy), one Z_FINISH
    z_stream s{};
    if (deflateInit(&s, level) != Z_OK)
        raise(Exc::Runtime, "deflateInit");
    s.next_in = (Bytef *)d.data();
    s.avail_in = (uInt)d.size();
    s.next_out = (Bytef *)&o[0];
    s.avail_out = (uInt)o.size();
    int r = deflate(&s, Z_FINISH);
    if (r != Z_STREAM_END)
        raise(Exc::Runtime, "deflate");
    o.resize(s.total_out);
    deflateEnd(&s);
    return o;
}

bool zlib_decompress(const Bytes &d, Bytes &out)
{
    z_stream s{};
    if (inflateInit(&s) != Z_OK)
        return false;
    out.clear();
    s.next_in = (Bytef *)d.data();
    s.avail_in = (uInt)d.size();
    char buf[1 << 16];
    int r;
    do
    {
        s.next_out = (Bytef *)buf;
        s.avail_out = sizeof buf;
        r = inflate(&s, Z_NO_FLUSH);
        if (r != Z_OK && r != Z_STREAM_END && !(r == Z_BUF_ERROR && s.avail_out == 0))
        {
            inflateEnd(&s);
            return false;
        }
        out.append(buf, sizeof buf - s.avail_out);
        if (r == Z_BUF_ERROR && s.avail_in == 0 && s.avail_out != 0)
            break;
    } while (r != Z_STREAM_END && (s.avail_in > 0 || s.avail_out == 0));
    inflateEnd(&s);
    return r == Z_STREAM_END; // "incomplete or truncated stream" otherwise
}

Bytes zstd_compress(const Bytes &d, int level)
{
    // python-zstandard 0.23 ZstdCompressor(level=19).compress(): content size written, no checksum, no dict id,
    // one ZSTD_compressStream2(ZSTD_e_end) with the source size pledged; ZSTD_compress2 does the same
    ZSTD_CCtx *c = ZSTD_createCCtx();
    ZSTD_CCtx_setParameter(c, ZSTD_c_compressionLevel, level);
    ZSTD_CCtx_setParameter(c, ZSTD_c_contentSizeFlag, 1);
    ZSTD_CCtx_setParameter(c, ZSTD_c_checksumFlag, 0);
    ZSTD_CCtx_setParameter(c, ZSTD_c_dictIDFlag, 0);
    Bytes o(ZSTD_compressBound(d.size()), '\0');
    size_t n = ZSTD_compress2(c, &o[0], o.size(), d.data(), d.size());
    ZSTD_freeCCtx(c);
    if (ZSTD_isError(n))
        raise(Exc::Runtime, "zstd compress");
    o.resize(n);
    return o;
}

bool zstd_decompress(const Bytes &d, size_t size, Bytes &out)
{
    out.assign(size, '\0');
    size_t n = ZSTD_decompress(&out[0], size, d.data(), d.size());
    return !ZSTD_isError(n) && n == size;
}

// ---- SHA-1 / SHA-256 (small, for hashing pieces and files)
namespace
{
inline uint32_t rol(uint32_t x, int n) { return (x << n) | (x >> (32 - n)); }
inline uint32_t ror(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }

struct Sha1
{
    uint32_t h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    void block(const uint8_t *p)
    {
        uint32_t w[80];
        for (int i = 0; i < 16; i++)
            w[i] = (uint32_t)p[4 * i] << 24 | (uint32_t)p[4 * i + 1] << 16 | (uint32_t)p[4 * i + 2] << 8 | p[4 * i + 3];
        for (int i = 16; i < 80; i++)
            w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; i++)
        {
            uint32_t f, k;
            if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999; }
            else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
            else { f = b ^ c ^ d; k = 0xCA62C1D6; }
            uint32_t t = rol(a, 5) + f + e + k + w[i];
            e = d; d = c; c = rol(b, 30); b = a; a = t;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
};

struct Sha256
{
    uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    uint8_t buf[64];
    size_t n = 0;
    uint64_t total = 0;
    void block(const uint8_t *p)
    {
        static const uint32_t K[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98,
            0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
            0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8,
            0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
            0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819,
            0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
            0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7,
            0xc67178f2};
        uint32_t w[64];
        for (int i = 0; i < 16; i++)
            w[i] = (uint32_t)p[4 * i] << 24 | (uint32_t)p[4 * i + 1] << 16 | (uint32_t)p[4 * i + 2] << 8 | p[4 * i + 3];
        for (int i = 16; i < 64; i++)
        {
            uint32_t s0 = ror(w[i - 15], 7) ^ ror(w[i - 15], 18) ^ (w[i - 15] >> 3);
            uint32_t s1 = ror(w[i - 2], 17) ^ ror(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
        for (int i = 0; i < 64; i++)
        {
            uint32_t S1 = ror(e, 6) ^ ror(e, 11) ^ ror(e, 25);
            uint32_t ch = (e & f) ^ (~e & g);
            uint32_t t1 = hh + S1 + ch + K[i] + w[i];
            uint32_t S0 = ror(a, 2) ^ ror(a, 13) ^ ror(a, 22);
            uint32_t mj = (a & b) ^ (a & c) ^ (b & c);
            uint32_t t2 = S0 + mj;
            hh = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
    }
    void update(const uint8_t *p, size_t len)
    {
        total += len;
        while (len)
        {
            size_t k = std::min(len, 64 - n);
            std::memcpy(buf + n, p, k);
            n += k;
            p += k;
            len -= k;
            if (n == 64)
            {
                block(buf);
                n = 0;
            }
        }
    }
    std::string hexdigest()
    {
        uint64_t bits = total * 8;
        uint8_t pad = 0x80;
        update(&pad, 1);
        uint8_t z = 0;
        while (n != 56)
            update(&z, 1);
        uint8_t L[8];
        for (int i = 0; i < 8; i++)
            L[i] = (uint8_t)(bits >> (56 - 8 * i));
        update(L, 8);
        char out[65];
        for (int i = 0; i < 8; i++)
            snprintf(out + 8 * i, 9, "%08x", h[i]);
        return std::string(out, 64);
    }
};
} // namespace

std::array<uint8_t, 20> sha1(const Bytes &d)
{
    Sha1 s;
    size_t n = d.size(), i = 0;
    const uint8_t *p = (const uint8_t *)d.data();
    for (; i + 64 <= n; i += 64)
        s.block(p + i);
    uint8_t last[128] = {0};
    size_t r = n - i;
    std::memcpy(last, p + i, r);
    last[r] = 0x80;
    size_t L = r + 1 + 8 <= 64 ? 64 : 128;
    uint64_t bits = (uint64_t)n * 8;
    for (int k = 0; k < 8; k++)
        last[L - 1 - k] = (uint8_t)(bits >> (8 * k));
    s.block(last);
    if (L == 128)
        s.block(last + 64);
    std::array<uint8_t, 20> out;
    for (int k = 0; k < 5; k++)
        for (int j = 0; j < 4; j++)
            out[4 * k + j] = (uint8_t)(s.h[k] >> (24 - 8 * j));
    return out;
}

std::string sha256_hex(const Bytes &d)
{
    Sha256 s;
    s.update((const uint8_t *)d.data(), d.size());
    return s.hexdigest();
}

std::string sha256_hex_file(const std::string &path)
{
    std::ifstream f(path, std::ios::binary);
    if (!f)
        raise(Exc::OS, "can't open " + path);
    Sha256 s;
    std::vector<char> buf(1 << 20);
    while (f)
    {
        f.read(buf.data(), (std::streamsize)buf.size());
        s.update((const uint8_t *)buf.data(), (size_t)f.gcount());
    }
    return s.hexdigest();
}

void say(const std::string &s)
{
    fwrite(s.data(), 1, s.size(), stdout);
    fputc('\n', stdout);
    fflush(stdout);
}
} // namespace pt
