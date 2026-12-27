// port 6627: see ps2x_glgpu_hlsl.h.
#include "ps2x_glgpu_hlsl.h"
#include <spirv_hlsl.hpp>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <exception>
#include <stdexcept>
#ifdef _WIN32
#include <SDL3/SDL_loadso.h>
#include <SDL3/SDL_filesystem.h> // port 6639
#include <SDL3/SDL_timer.h>
#include <chrono>             // port 6656
#include <condition_variable> // port 6656
#include <memory>             // port 6656
#include <mutex>              // port 6656
#include <thread>             // port 6656
#include <cstdio>
#include <cstdlib>
#endif

namespace ps2x::glgpu
{
namespace
{
// port 6642: DirectX 12's shader compiler (FXC) never finished librw's big lit pixel shader on the Ally (6641: over
// 150 s on that one shader, even without its optimiser). FXC must unroll any loop that samples a texture with the
// usual Sample (it needs the pixel's neighbours for the mip level), and this shader has 3x3 and 16-light loops with
// samples inside, nested, so the unrolled shader explodes. Here: a Sample inside a loop (or in a function a loop
// calls) becomes SampleLevel(..., 0) -- the top level, which is what the torch / shadow maps read there anyway (they
// have no smaller levels) -- and every loop left with no gradient work is marked [loop] so FXC keeps it a loop.
// PS2X_6642_OFF=1: the HLSL as SPIRV-Cross wrote it
size_t matchClose(const std::string &s, size_t open) // the ) / } that closes s[open]
{
    const char o = s[open], c = o == '(' ? ')' : '}';
    int depth = 0;
    for (size_t i = open; i < s.size(); ++i)
    {
        if (s[i] == o)
            ++depth;
        else if (s[i] == c && --depth == 0)
            return i;
    }
    return std::string::npos;
}
bool isIdent(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; }
struct Range
{
    size_t a, b; // [a, b)
};
void loopSafe(std::string &s, int &samplesChanged, int &loopsMarked, bool sm3 = false)
{
    // the functions: "name(...)\n{ ... }" at the top level
    struct Fn
    {
        std::string name;
        Range body;
    };
    std::vector<Fn> fns;
    for (size_t i = 0; i < s.size(); ++i)
    {
        if (s[i] == '{')
        {
            size_t j = i;
            while (j > 0 && std::isspace(static_cast<unsigned char>(s[j - 1])))
                --j;
            const size_t close = matchClose(s, i);
            if (close == std::string::npos)
                return;
            if (j > 0 && s[j - 1] == ')')
            {
                // the name before the matching (
                int depth = 0;
                size_t k = j - 1;
                for (;; --k)
                {
                    if (s[k] == ')')
                        ++depth;
                    else if (s[k] == '(' && --depth == 0)
                        break;
                    if (k == 0)
                        return;
                }
                size_t e = k;
                while (e > 0 && std::isspace(static_cast<unsigned char>(s[e - 1])))
                    --e;
                size_t b = e;
                while (b > 0 && isIdent(s[b - 1]))
                    --b;
                fns.push_back({s.substr(b, e - b), {i, close + 1}});
            }
            i = close; // (top level only)
        }
    }
    // the loops in each function: for / while ( ... ) { ... } and do { ... }
    std::vector<Range> loops;
    std::vector<size_t> loopHeads;
    for (const Fn &f : fns)
        for (size_t i = f.body.a; i < f.body.b; ++i)
        {
            if (!isIdent(s[i]) || (i > 0 && isIdent(s[i - 1])))
                continue;
            size_t e = i;
            while (e < s.size() && isIdent(s[e]))
                ++e;
            const std::string w = s.substr(i, e - i);
            if (w != "for" && w != "while" && w != "do")
                continue;
            size_t p = e;
            while (p < s.size() && std::isspace(static_cast<unsigned char>(s[p])))
                ++p;
            if (w != "do")
            {
                if (p >= s.size() || s[p] != '(')
                    continue;
                p = matchClose(s, p);
                if (p == std::string::npos)
                    continue;
                ++p;
                while (p < s.size() && std::isspace(static_cast<unsigned char>(s[p])))
                    ++p;
            }
            if (p >= s.size() || s[p] != '{')
                continue; // (a do-while's own "while (...);")
            const size_t close = matchClose(s, p);
            if (close == std::string::npos)
                continue;
            loops.push_back({p, close + 1});
            if (w != "do")
                loopHeads.push_back(i);
        }
    auto inAny = [](const std::vector<Range> &rs, size_t at) {
        for (const Range &r : rs)
            if (at >= r.a && at < r.b)
                return true;
        return false;
    };
    // the functions called inside a loop, and what they call (all their samples count as in a loop)
    std::vector<Range> hot = loops;
    std::vector<bool> fnHot(fns.size(), false);
    for (bool more = true; more;)
    {
        more = false;
        for (size_t f = 0; f < fns.size(); ++f)
        {
            if (fnHot[f] || fns[f].name.empty() || fns[f].name == "main")
                continue;
            const std::string &nm = fns[f].name;
            for (size_t at = s.find(nm); at != std::string::npos; at = s.find(nm, at + 1))
            {
                if ((at > 0 && isIdent(s[at - 1])) || at + nm.size() >= s.size() || isIdent(s[at + nm.size()]) || at == fns[f].body.a)
                    continue;
                size_t p = at + nm.size();
                while (p < s.size() && s[p] == ' ')
                    ++p;
                if (p >= s.size() || s[p] != '(' || !inAny(hot, at) || (at >= fns[f].body.a && at < fns[f].body.b))
                    continue;
                fnHot[f] = true;
                hot.push_back(fns[f].body);
                more = true;
                break;
            }
        }
    }
    // the samples in them, last first (the text moves after each change)
    std::vector<size_t> samples;
    const std::string key = sm3 ? "tex2D(" : ".Sample("; // port 6651: shader model 3's tex2D the same way
    for (size_t at = s.find(key); at != std::string::npos; at = s.find(key, at + 1))
        if (inAny(hot, at) && !(sm3 && at > 0 && isIdent(s[at - 1])))
            samples.push_back(at);
    // the loops to mark [loop]: no gradient work left in them once the samples are changed
    std::vector<size_t> marks;
    for (size_t h : loopHeads)
    {
        // its body: the { after the header
        size_t p = s.find('(', h);
        p = p == std::string::npos ? p : matchClose(s, p);
        if (p == std::string::npos)
            continue;
        p = s.find('{', p);
        const size_t close = p == std::string::npos ? p : matchClose(s, p);
        if (close == std::string::npos)
            continue;
        const std::string body = s.substr(p, close - p);
        bool grad = body.find("ddx") != std::string::npos || body.find("ddy") != std::string::npos || body.find("fwidth") != std::string::npos ||
                    body.find(".SampleBias(") != std::string::npos || body.find(".SampleCmp(") != std::string::npos ||
                    body.find("tex2Dbias(") != std::string::npos || body.find("tex2Dproj(") != std::string::npos; // (6651)
        // (its Sample calls all become SampleLevel; a function it calls is hot, so its samples do too; but its gradient
        // work (ddx...) isn't changed)
        for (size_t f = 0; f < fns.size() && !grad; ++f)
            if (fnHot[f])
            {
                const std::string fb = s.substr(fns[f].body.a, fns[f].body.b - fns[f].body.a);
                if (body.find(fns[f].name + "(") != std::string::npos &&
                    (fb.find("ddx") != std::string::npos || fb.find("ddy") != std::string::npos || fb.find("fwidth") != std::string::npos))
                    grad = true;
            }
        if (!grad)
            marks.push_back(h);
    }
    // apply, from the end of the text back
    std::vector<std::pair<size_t, int>> edits; // position, 0 = a sample, 1 = a loop mark
    for (size_t at : samples)
        edits.push_back({at, 0});
    for (size_t at : marks)
        edits.push_back({at, 1});
    std::sort(edits.begin(), edits.end(), [](const auto &x, const auto &y) { return x.first > y.first; });
    for (const auto &[at, kind] : edits)
    {
        if (kind == 1)
        {
            s.insert(at, "[loop] ");
            ++loopsMarked;
            continue;
        }
        const size_t open = at + key.size() - 1;
        const size_t close = matchClose(s, open);
        if (close == std::string::npos)
            continue;
        if (sm3) // port 6651: tex2D(s, uv) -> tex2Dlod(s, float4(uv, 0.0f, 0.0f))
        {
            int depth = 0;
            size_t comma = std::string::npos;
            for (size_t i = open + 1; i < close && comma == std::string::npos; ++i)
            {
                if (s[i] == '(' || s[i] == '[')
                    ++depth;
                else if (s[i] == ')' || s[i] == ']')
                    --depth;
                else if (s[i] == ',' && depth == 0)
                    comma = i;
            }
            if (comma == std::string::npos)
                continue;
            s.insert(close, ", 0.0f, 0.0f)");
            s.insert(comma + 1, " float4(");
            s.replace(at, key.size(), "tex2Dlod(");
            ++samplesChanged;
            continue;
        }
        s.insert(close, ", 0.0f");
        s.replace(at, key.size(), ".SampleLevel(");
        ++samplesChanged;
    }
}
} // namespace

// port 6651: shader model 3's pixel shaders the same way (ps2x_glgpu_sm3.cpp)
void loopSafeSm3(std::string &hlsl)
{
    static const bool off6642 = [] {
        const char *e = std::getenv("PS2X_6642_OFF");
        return e && *e == '1';
    }();
    if (off6642)
        return;
    int samples = 0, loops = 0;
    loopSafe(hlsl, samples, loops, true);
}

bool spirvToHlsl(const std::vector<uint32_t> &spirv, std::string &hlsl, std::string &log, const std::vector<uint32_t> *fsSpirv)
{
    try
    {
        spirv_cross::CompilerHLSL c(spirv);
        // port 6643: DirectX 12 wants the pixel shader's inputs laid out exactly as the vertex shader's outputs: an
        // output the pixel shader doesn't read (librw's lit vertex shader's vMapHeld4) pushed the position one register
        // further in the vertex shader than in the pixel shader, and D3D12 refused the pipeline (the Ally: "Could not
        // create graphics pipeline state ... The parameter is incorrect", the hospital's 3D missing). Outputs the
        // fragment shader doesn't read are left out of the vertex shader now. PS2X_6643_OFF=1: as before
        static const bool off6643 = [] {
            const char *e = std::getenv("PS2X_6643_OFF");
            return e && *e == '1';
        }();
        std::vector<uint32_t> unread6643; // (left out of the HLSL text below: its HLSL writer has no switch for it)
        if (fsSpirv && !off6643)
        {
            // (what the pixel shader's HLSL takes in: its input struct's TEXCOORDn, as SPIRV-Cross writes it)
            std::vector<uint32_t> read;
            std::string fsHlsl, fsWhy;
            if (!spirvToHlsl(*fsSpirv, fsHlsl, fsWhy))
                throw std::runtime_error("the fragment shader: " + fsWhy);
            const size_t st = fsHlsl.find("struct SPIRV_Cross_Input");
            const size_t en = st == std::string::npos ? st : fsHlsl.find("};", st);
            for (size_t at = st == std::string::npos ? st : fsHlsl.find(": TEXCOORD", st); at != std::string::npos && at < en; at = fsHlsl.find(": TEXCOORD", at + 1))
                read.push_back(static_cast<uint32_t>(std::atoi(fsHlsl.c_str() + at + 10)));
            for (const auto &r : c.get_shader_resources().stage_outputs)
                if (c.has_decoration(r.id, spv::DecorationLocation))
                {
                    const uint32_t loc = c.get_decoration(r.id, spv::DecorationLocation);
                    if (std::find(read.begin(), read.end(), loc) == read.end())
                        unread6643.push_back(loc);
                }
        }
        spirv_cross::CompilerHLSL::Options o;
        o.shader_model = 51;
        o.point_size_compat = true;
        o.flatten_matrix_vertex_input_semantics = true;
        c.set_hlsl_options(o);
        spirv_cross::CompilerGLSL::Options g = c.get_common_options();
        g.vertex.flip_vert_y = false;   // (6620's shaders already turn y over for SDL_GPU)
        g.vertex.fixup_clipspace = false; // (and already move z to 0..1)
        c.set_common_options(g);
        hlsl = c.compile();
        for (const uint32_t loc : unread6643) // port 6643: the output's member and the line that fills it
        {
            const size_t st = hlsl.find("struct SPIRV_Cross_Output");
            const size_t en = st == std::string::npos ? st : hlsl.find("};", st);
            if (en == std::string::npos)
                break;
            const std::string sem = " : TEXCOORD" + std::to_string(loc) + ";";
            const size_t at = hlsl.find(sem, st);
            if (at == std::string::npos || at > en)
                continue;
            const size_t ls = hlsl.rfind('\n', at) + 1, le = hlsl.find('\n', at);
            size_t ne = at;
            while (ne > ls && hlsl[ne - 1] == ' ')
                --ne;
            size_t nb = ne;
            while (nb > ls && (std::isalnum(static_cast<unsigned char>(hlsl[nb - 1])) || hlsl[nb - 1] == '_'))
                --nb;
            const std::string member = hlsl.substr(nb, ne - nb);
            hlsl.erase(ls, le - ls + 1);
            const std::string fill = "stage_output." + member + " = ";
            const size_t f = hlsl.find(fill);
            if (f != std::string::npos)
            {
                const size_t fs = hlsl.rfind('\n', f) + 1, fe = hlsl.find('\n', f);
                hlsl.erase(fs, fe - fs + 1);
            }
        }
        static const bool off6642 = [] {
            const char *e = std::getenv("PS2X_6642_OFF");
            return e && *e == '1';
        }();
        if (!off6642 && c.get_execution_model() == spv::ExecutionModelFragment) // port 6642
        {
            int samples = 0, loops = 0;
            loopSafe(hlsl, samples, loops);
            (void)samples;
            (void)loops;
        }
        return true;
    }
    catch (const std::exception &e)
    {
        log = std::string("HLSL: ") + e.what();
        return false;
    }
}

#ifdef _WIN32
namespace
{
struct Blob // ID3DBlob, as far as it is used here
{
    struct VT
    {
        long(__stdcall *QueryInterface)(Blob *, const void *, void **);
        unsigned long(__stdcall *AddRef)(Blob *);
        unsigned long(__stdcall *Release)(Blob *);
        void *(__stdcall *GetBufferPointer)(Blob *);
        size_t(__stdcall *GetBufferSize)(Blob *);
    } *vt;
};
using D3DCompileFn = long(__stdcall *)(const void *src, size_t len, const char *name, const void *defines, void *include, const char *entry,
                                      const char *target, unsigned flags1, unsigned flags2, Blob **code, Blob **errors);
D3DCompileFn compileFn()
{
    static SDL_SharedObject *dll = nullptr;
    static D3DCompileFn fn = nullptr;
    static bool tried = false;
    if (!tried)
    {
        tried = true;
        dll = SDL_LoadObject("d3dcompiler_47.dll");
        if (dll)
            fn = reinterpret_cast<D3DCompileFn>(SDL_LoadFunction(dll, "D3DCompile"));
    }
    return fn;
}
} // namespace

bool hlslToDxbc(const std::string &hlsl, bool vertex, std::vector<uint8_t> &dxbc, std::string &log)
{
    return hlslToBytecode(hlsl, vertex ? "vs_5_1" : "ps_5_1", dxbc, log);
}

// port 6650: any target (vs_5_1 / ps_5_1: DirectX 12; vs_3_0 / ps_3_0: DirectX 9)
bool hlslToBytecode(const std::string &hlsl, const char *target, std::vector<uint8_t> &dxbc, std::string &log)
{
    const bool vertex = target[0] == 'v';
    const bool sm3 = target[3] == '3'; // port 6650
    D3DCompileFn fn = compileFn();
    if (!fn)
    {
        log = "d3dcompiler_47.dll (D3DCompile) not found";
        return false;
    }
    // port 6639: DirectX 12 with librw showed no frame at all on the Ally: the shader compiler (FXC) at its highest
    // optimisation unrolls every loop of librw's lit shader (16 lights, the torch's samples), which can take minutes
    // for one shader. Now the default level and loops kept as loops (D3DCOMPILE_PREFER_FLOW_CONTROL), each compile
    // over 0.2 s logged, and the result kept on disk (gs_shaders/dxbc_<hash>.bin, as 4438 keeps OpenGL's) so the
    // next start doesn't compile at all
    // port 6641: one shader's compile never ended on the Ally (6640: the game thread stayed in it for minutes, with
    // 6639's flags too). Now compiled without FXC's optimiser (D3DCOMPILE_SKIP_OPTIMIZATION: the GPU driver optimises
    // the shader again anyway), and its text written to gs_shaders\pending_<hash>.hlsl while it compiles (removed
    // after), so a compile that still never ends leaves the shader to look at. PS2X_6641_OPT=1: 6639's flags
    static const bool opt6639 = [] {
        const char *e = std::getenv("PS2X_6641_OPT");
        return e && *e == '1';
    }();
    // port 6650: shader model 3 (DirectX 9) with the optimiser (its register and instruction limits are tight), loops
    // kept as loops
    const unsigned kFlags = sm3 ? (1u << 10) : opt6639 ? (1u << 10) : ((1u << 2) | (1u << 10)); // SKIP_OPTIMIZATION | PREFER_FLOW_CONTROL
    uint64_t h = 1469598103934665603ull;
    auto mixIn = [&](const void *p, size_t n) {
        for (size_t i = 0; i < n; ++i)
        {
            h ^= static_cast<const uint8_t *>(p)[i];
            h *= 1099511628211ull;
        }
    };
    mixIn(hlsl.data(), hlsl.size());
    mixIn(target, 6);
    mixIn(&kFlags, sizeof kFlags);
    char path[64];
    std::snprintf(path, sizeof path, sm3 ? "gs_shaders/sm3_%016llx.bin" : "gs_shaders/dxbc_%016llx.bin", static_cast<unsigned long long>(h));
    if (std::FILE *f = std::fopen(path, "rb"))
    {
        std::fseek(f, 0, SEEK_END);
        const long n = std::ftell(f);
        std::fseek(f, 0, SEEK_SET);
        if (n > 0)
        {
            dxbc.resize(static_cast<size_t>(n));
            const bool ok = std::fread(dxbc.data(), 1, dxbc.size(), f) == dxbc.size();
            std::fclose(f);
            if (ok)
                return true;
        }
        else
            std::fclose(f);
        dxbc.clear();
    }
    char pending[64];
    std::snprintf(pending, sizeof pending, "gs_shaders/pending_%016llx.hlsl", static_cast<unsigned long long>(h));
    // port 10519 (12-19, DIRECTX 9 on the laptop: "hangs at the start ... plays the main menu for a second and then
    // freezes again"): 6656 gave up on the big lit pixel shader after 30 s on EVERY start (the window waiting each
    // time) and the compile it let go was thrown away. Now a give-up is remembered (gs_shaders\giveup_<hash>.txt): the
    // next start doesn't wait for that shader at all (the program isn't drawn, as after 6656's give-up) but compiles
    // it again quietly on a thread of its own; any compile let go that does end now keeps its result
    // (gs_shaders\sm3_<hash>.bin / dxbc_<hash>.bin), so the start after that loads it. PS2X_10519_OFF=1: as before
    static const bool off10519 = [] {
        const char *e = std::getenv("PS2X_10519_OFF");
        return e && e[0] == '1';
    }();
    char giveup10519[64];
    std::snprintf(giveup10519, sizeof giveup10519, "gs_shaders/giveup_%016llx.txt", static_cast<unsigned long long>(h));
    // (a compile let go: when it ends, its result is kept for the next start)
    auto keepLater10519 = [](std::string bin, std::string marker, std::string pend, long r, Blob *c, Blob *e) {
        if (e)
            e->vt->Release(e);
        if (r >= 0 && c)
        {
            if (std::FILE *f = std::fopen(bin.c_str(), "wb"))
            {
                std::fwrite(c->vt->GetBufferPointer(c), 1, c->vt->GetBufferSize(c), f);
                std::fclose(f);
                std::remove(marker.c_str());
                std::remove(pend.c_str());
                std::fprintf(stderr, "[gfx] port 10519: a shader given up on has finished compiling after all; kept as %s for the next start\n", bin.c_str());
            }
        }
        else
            std::fprintf(stderr, "[gfx] port 10519: a shader given up on ended without a result (%s stays: not tried again; delete it to retry)\n", marker.c_str());
        if (c)
            c->vt->Release(c);
    };
    if (!off10519)
        if (std::FILE *f = std::fopen(giveup10519, "rb"))
        {
            std::fclose(f);
            static std::mutex busyM;
            static std::vector<uint64_t> busy; // (one quiet compile per shader per run)
            bool start = false;
            {
                std::lock_guard<std::mutex> lock(busyM);
                if (std::find(busy.begin(), busy.end(), h) == busy.end())
                {
                    busy.push_back(h);
                    start = true;
                }
            }
            if (start)
            {
                std::fprintf(stderr, "[gfx] port 10519: a DirectX %s %s shader was given up on before (%s): not waited for, compiling it quietly meanwhile\n",
                             sm3 ? "9" : "12", vertex ? "vertex" : "pixel", giveup10519);
                std::thread([text = hlsl, fn, vertex, target, kFlags, bin = std::string(path), marker = std::string(giveup10519), pend = std::string(pending), keepLater10519] {
                    Blob *c = nullptr, *e = nullptr;
                    const long r = fn(text.data(), text.size(), vertex ? "vs" : "ps", nullptr, nullptr, "main", target, kFlags, 0, &c, &e);
                    keepLater10519(bin, marker, pend, r, c, e);
                }).detach();
            }
            log = "the shader compiler took too long before (port 10519: given up)";
            return false;
        }
    SDL_CreateDirectory("gs_shaders");
    if (std::FILE *f = std::fopen(pending, "wb"))
    {
        std::fwrite(hlsl.data(), 1, hlsl.size(), f);
        std::fclose(f);
    }
    Blob *code = nullptr, *errors = nullptr;
    const Uint64 t0 = SDL_GetTicksNS();
    // port 6654: shader model 3 can't index an array it writes with a loop's counter unless the loop is unrolled
    // (FXC X3531 on the Ally: "[loop] for k < 4 ... hv[k] ="): such a loop's [loop] becomes [unroll] and the shader
    // is compiled again (up to 8 loops)
    std::string src = hlsl;
    long hr = 0;
    for (int attempt = 0;; ++attempt)
    {
        code = errors = nullptr;
        // port 6656: the compile on a thread of its own, given up after 30 s (PS2X_6656_COMPILE_S): FXC unrolling a
        // big loop on DIRECTX 9 never returned (the Ally, 6654: the game stuck at start-up for minutes). A compile given
        // up on is left to end by itself (its thread let go) and the shader counts as failed: that program isn't drawn
        {
            struct Job
            {
                std::mutex m;
                std::condition_variable cv;
                bool done = false;
                bool letGo10519 = false; // port 10519
                std::string text;
                long hr = -1;
                Blob *code = nullptr, *errors = nullptr;
            };
            auto job = std::make_shared<Job>();
            job->text = src;
            const char *entryTarget = target; // (a string literal: lives for the program)
            std::thread([job, fn, vertex, entryTarget, kFlags, bin = std::string(path), marker = std::string(giveup10519), pend = std::string(pending), keepLater10519] {
                Blob *c = nullptr, *e = nullptr;
                const long r = fn(job->text.data(), job->text.size(), vertex ? "vs" : "ps", nullptr, nullptr, "main", entryTarget, kFlags, 0, &c, &e);
                std::lock_guard<std::mutex> lock(job->m);
                if (job->letGo10519) // port 10519: given up on: keep the result for the next start
                {
                    keepLater10519(bin, marker, pend, r, c, e);
                    return;
                }
                job->hr = r;
                job->code = c;
                job->errors = e;
                job->done = true;
                job->cv.notify_all();
            }).detach();
            static const int limitS = [] {
                const char *e = std::getenv("PS2X_6656_COMPILE_S");
                const int v = e ? std::atoi(e) : 0;
                return v > 0 ? v : 30;
            }();
            std::unique_lock<std::mutex> lock(job->m);
            if (!job->cv.wait_for(lock, std::chrono::seconds(limitS), [&] { return job->done; }))
            {
                std::fprintf(stderr, "[gfx] port 6656: a DirectX %s %s shader's compile was given up after %d s (its text: %s)\n", sm3 ? "9" : "12",
                             vertex ? "vertex" : "pixel", limitS, pending);
                log = "the shader compiler took too long (given up)";
                if (!off10519) // port 10519: remembered; the compile let go keeps its result if it ends
                {
                    job->letGo10519 = true;
                    if (std::FILE *f = std::fopen(giveup10519, "wb"))
                    {
                        std::fprintf(f, "port 10519: this shader's compile was given up on after %d s; the game doesn't wait for it again\n", limitS);
                        std::fclose(f);
                    }
                }
                return false; // (pending_<hash>.hlsl kept to look at)
            }
            hr = job->hr;
            code = job->code;
            errors = job->errors;
        }
        log.clear();
        if (errors)
        {
            log.assign(static_cast<const char *>(errors->vt->GetBufferPointer(errors)), errors->vt->GetBufferSize(errors));
            errors->vt->Release(errors);
            errors = nullptr;
        }
        if (!sm3 || (hr >= 0 && code) || attempt >= 8)
            break;
        const size_t x = log.find("error X3531");
        if (x == std::string::npos)
            break;
        // ("...\\ps(641,9-24): error X3531: ...": the line of the loop)
        const size_t open = log.rfind('(', x);
        const int line = open == std::string::npos ? 0 : std::atoi(log.c_str() + open + 1);
        if (line <= 0)
            break;
        size_t lineStart = 0;
        for (int l = 1; l < line && lineStart != std::string::npos; ++l)
        {
            lineStart = src.find('\n', lineStart);
            if (lineStart != std::string::npos)
                ++lineStart;
        }
        if (lineStart == std::string::npos)
            break;
        const size_t lineEnd = src.find('\n', lineStart);
        size_t mark = src.rfind("[loop]", lineEnd == std::string::npos ? src.size() : lineEnd);
        if (mark == std::string::npos || (lineStart > 400 && mark < lineStart - 400))
            break;
        if (code)
            code->vt->Release(code);
        code = nullptr;
        src.replace(mark, 6, "[unroll]");
        std::fprintf(stderr, "[gfx] port 6654: a DirectX 9 loop (line %d) unrolled: it writes an array by its counter\n", line);
    }
    const double ms = static_cast<double>(SDL_GetTicksNS() - t0) / 1e6;
    std::remove(pending); // (port 6641: it ended)
    if (ms > 200.0)
        std::fprintf(stderr, "[gfx] port 6639: a DirectX %s %s shader took %.0f ms to compile (%zu bytes of HLSL)\n", sm3 ? "9" : "12",
                     vertex ? "vertex" : "pixel", ms, hlsl.size());
    if (hr < 0 || !code)
    {
        if (code)
            code->vt->Release(code);
        if (log.empty())
            log = "D3DCompile failed";
        return false;
    }
    const uint8_t *p = static_cast<const uint8_t *>(code->vt->GetBufferPointer(code));
    dxbc.assign(p, p + code->vt->GetBufferSize(code));
    code->vt->Release(code);
    SDL_CreateDirectory("gs_shaders"); // port 6639: kept for next time
    if (std::FILE *f = std::fopen(path, "wb"))
    {
        std::fwrite(dxbc.data(), 1, dxbc.size(), f);
        std::fclose(f);
    }
    return true;
}
#else
bool hlslToDxbc(const std::string &, bool, std::vector<uint8_t> &, std::string &log)
{
    log = "DirectX 12 shaders are made on Windows only";
    return false;
}
bool hlslToBytecode(const std::string &, const char *, std::vector<uint8_t> &, std::string &log)
{
    log = "DirectX shaders are made on Windows only";
    return false;
}
#endif
} // namespace ps2x::glgpu
