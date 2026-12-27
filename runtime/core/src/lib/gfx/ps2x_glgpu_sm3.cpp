// port 6650: SPIR-V made into HLSL shader model 3 for DIRECTX 9 (ps2x_gpu9.cpp); see Sm3Info in ps2x_glgpu_hlsl.h.
#include "ps2x_glgpu_hlsl.h"
#include <cstdio>
#include <spirv_hlsl.hpp>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <map>
#include <stdexcept>

namespace ps2x::glgpu
{
namespace
{
bool identChar(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; }

// one member of SPIRV-Cross's cbuffer: "    [row_major ]type name[[n]] : packoffset(cR[.c]);"
struct Member
{
    std::string name, base; // base: float / int / uint / bool
    int vec = 1;            // components (a vector's), or a matrix's columns
    int rows = 0;           // a matrix's rows (0: not a matrix)
    int arr = 0;            // array size (0: not an array)
    uint32_t reg = 0, comp = 0;   // where std140 has it
    uint32_t nreg = 0, ncomp = 0; // where the registers have it
    bool packed = false;          // port 6651: a scalar array, 4 to a register
    bool affine = false;          // port 6652: a mat4 array kept as its 3 top rows (bones: the 4th is 0 0 0 1)
    int stride() const { return rows ? rows : 1; } // registers per array element (std140)
    int nstride() const { return affine ? 3 : stride(); } // (the registers')
};

bool parseMember(const std::string &line, Member &m)
{
    std::string s = line;
    const size_t po = s.find(": packoffset(c");
    if (po == std::string::npos)
        return false;
    const char *q = s.c_str() + po + 14;
    char *end = nullptr;
    m.reg = static_cast<uint32_t>(std::strtoul(q, &end, 10));
    m.comp = 0;
    if (end && *end == '.')
        m.comp = static_cast<uint32_t>(std::string("xyzw").find(end[1]));
    std::string decl = s.substr(0, po);
    while (!decl.empty() && std::isspace(static_cast<unsigned char>(decl.back())))
        decl.pop_back();
    size_t b = 0;
    while (b < decl.size() && std::isspace(static_cast<unsigned char>(decl[b])))
        ++b;
    decl = decl.substr(b);
    bool rowMajor = false;
    if (decl.rfind("row_major ", 0) == 0)
    {
        rowMajor = true;
        decl = decl.substr(10);
    }
    const size_t sp = decl.find(' ');
    if (sp == std::string::npos)
        return false;
    std::string type = decl.substr(0, sp), name = decl.substr(sp + 1);
    const size_t br = name.find('[');
    if (br != std::string::npos)
    {
        m.arr = std::atoi(name.c_str() + br + 1);
        name = name.substr(0, br);
    }
    m.name = name;
    for (const char *base : {"float", "int", "uint", "bool", "half"})
        if (type.rfind(base, 0) == 0)
        {
            m.base = base;
            const std::string rest = type.substr(std::strlen(base));
            if (rest.empty())
                m.vec = 1;
            else if (rest.size() == 1 && rest[0] >= '1' && rest[0] <= '4')
                m.vec = rest[0] - '0';
            else if (rest.size() == 3 && rest[1] == 'x')
            {
                if (!rowMajor) // (SPIRV-Cross writes GLSL's column-major matrices as row_major)
                    return false;
                m.rows = rest[0] - '0';
                m.vec = rest[2] - '0';
            }
            else
                return false;
            if (m.base == "half")
                m.base = "float";
            return true;
        }
    return false;
}

// the member's value (r: its register, an array element's already worked out; idx: a packed array's index)
std::string valueAt(const Member &m, const std::string &r, const std::string &idx)
{
    static const char *xyzw = "xyzw";
    if (m.affine) // port 6652
        return "ps2x9Affine(ps2xC[" + r + "], ps2xC[" + r + " + 1], ps2xC[" + r + " + 2])";
    if (m.rows)
    {
        std::string e = "float" + std::to_string(m.rows) + "x" + std::to_string(m.vec) + "(";
        for (int i = 0; i < m.rows; ++i)
        {
            e += (i ? ", " : "") + std::string("ps2xC[") + r + " + " + std::to_string(i) + "]";
            if (m.vec < 4)
                e += "." + std::string(xyzw, xyzw + m.vec);
        }
        return e + ")";
    }
    std::string e;
    if (m.packed) // port 6651
    {
        const std::string q = "int(floor(float(" + idx + ") * 0.25))";
        e = "ps2x9Pick(ps2xC[" + std::to_string(m.nreg) + " + " + q + "], int(" + idx + ") - 4 * " + q + ")";
    }
    else
        e = "ps2xC[" + r + "]." + std::string(xyzw + m.ncomp, xyzw + m.ncomp + m.vec);
    if (m.base != "float")
        e = m.base + (m.vec > 1 ? std::to_string(m.vec) : "") + "(" + e + ")";
    return "(" + e + ")";
}

size_t closeBracket(const std::string &s, size_t open)
{
    int depth = 0;
    for (size_t i = open; i < s.size(); ++i)
    {
        if (s[i] == '[')
            ++depth;
        else if (s[i] == ']' && --depth == 0)
            return i;
    }
    return std::string::npos;
}

// the lines of a struct ("struct NAME\n{ ... };"): [first line, end of the "};")
bool structSpan(const std::string &s, const std::string &name, size_t &a, size_t &b)
{
    a = s.find("struct " + name + "\n");
    if (a == std::string::npos)
        return false;
    b = s.find("};", a);
    return b != std::string::npos;
}
// the struct's members: name -> (semantic index (TEXCOORDn), whole line)
struct IoMember
{
    std::string name, line;
    int texcoord = -1;
    bool noPersp = false;
};
std::vector<IoMember> ioMembers(const std::string &s, const std::string &st)
{
    std::vector<IoMember> out;
    size_t a, b;
    if (!structSpan(s, st, a, b))
        return out;
    size_t at = s.find('{', a) + 1;
    while (at < b)
    {
        size_t e = s.find('\n', at);
        if (e == std::string::npos || e > b)
            e = b;
        const std::string line = s.substr(at, e - at);
        at = e + 1;
        const size_t colon = line.find(" : ");
        if (colon == std::string::npos)
            continue;
        size_t ne = colon, nb = colon;
        while (nb > 0 && identChar(line[nb - 1]))
            --nb;
        IoMember m;
        m.name = line.substr(nb, ne - nb);
        m.line = line;
        const size_t tc = line.find("TEXCOORD", colon);
        if (tc != std::string::npos)
            m.texcoord = std::atoi(line.c_str() + tc + 8);
        m.noPersp = line.find("noperspective ") != std::string::npos;
        out.push_back(m);
    }
    return out;
}
void eraseLine(std::string &s, size_t at)
{
    const size_t ls = s.rfind('\n', at) + 1, le = s.find('\n', at);
    s.erase(ls, (le == std::string::npos ? s.size() : le + 1) - ls);
}
void replaceAll(std::string &s, const std::string &from, const std::string &to)
{
    for (size_t at = s.find(from); at != std::string::npos; at = s.find(from, at + to.size()))
        s.replace(at, from.size(), to);
}
} // namespace

bool spirvToHlsl30(const std::vector<uint32_t> &spirv, std::string &hlsl, Sm3Info &info, std::string &log, const std::vector<uint32_t> *fsSpirv)
{
    info = Sm3Info{};
    try
    {
        spirv_cross::CompilerHLSL c(spirv);
        spirv_cross::CompilerHLSL::Options o;
        o.shader_model = 30;
        o.point_size_compat = true;
        o.flatten_matrix_vertex_input_semantics = true;
        c.set_hlsl_options(o);
        spirv_cross::CompilerGLSL::Options g = c.get_common_options();
        g.vertex.flip_vert_y = false;     // (as DirectX 12: 6620's shaders already turn y over for SDL_GPU)
        g.vertex.fixup_clipspace = false; // (and already move z to 0..1)
        c.set_common_options(g);
        // each texture's SDL_GPU slot (its binding in its descriptor set)
        std::map<std::string, uint32_t> slots;
        for (const auto &r : c.get_shader_resources().sampled_images)
            slots[c.get_name(r.id)] = c.get_decoration(r.id, spv::DecorationBinding);
        const bool vertex = c.get_execution_model() == spv::ExecutionModelVertex;
        hlsl = c.compile();
        replaceAll(hlsl, "\r\n", "\n");

        // port 6651: a vertex shader's outputs its pixel shader doesn't read left out (shader model 3 passes 10)
        if (vertex && fsSpirv)
        {
            std::string ps, why;
            Sm3Info pi;
            if (!spirvToHlsl30(*fsSpirv, ps, pi, why))
                throw std::runtime_error("the pixel shader: " + why);
            std::vector<int> read;
            for (const IoMember &m : ioMembers(ps, "SPIRV_Cross_Input"))
                if (m.texcoord >= 0 && m.name != "ps2x9W")
                    read.push_back(m.texcoord);
            for (const IoMember &m : ioMembers(hlsl, "SPIRV_Cross_Output"))
                if (m.texcoord >= 0 && std::find(read.begin(), read.end(), m.texcoord) == read.end())
                {
                    size_t a, b;
                    structSpan(hlsl, "SPIRV_Cross_Output", a, b);
                    const size_t at = hlsl.find(m.line, a);
                    if (at != std::string::npos && at < b)
                        eraseLine(hlsl, at);
                    const size_t f = hlsl.find("stage_output." + m.name + " = ");
                    if (f != std::string::npos)
                        eraseLine(hlsl, f);
                }
        }
        // port 6651: shader model 3 has no noperspective: the value is sent times w, with w, and divided by it again in
        // the pixel shader (interpolated so, it comes out straight across the screen, as noperspective does), on
        // TEXCOORD15 (ps2x9W)
        {
            const bool out = vertex;
            const std::string st = out ? "SPIRV_Cross_Output" : "SPIRV_Cross_Input";
            std::vector<IoMember> ms = ioMembers(hlsl, st);
            bool any = false, used15 = false;
            for (const IoMember &m : ms)
            {
                any = any || m.noPersp;
                used15 = used15 || m.texcoord == 15;
            }
            // port 10521 (12-19, DIRECTX 9: "missing in-door shadows"): the torch's shadow map pass (vMapHeld4) had
            // TEXCOORD15 taken by another varying, so the program wasn't made and the map stayed empty. Now w goes on
            // the first TEXCOORD the stage doesn't use (the vertex shader's outputs are its pixel shader's inputs by
            // then, so both pick the same one). PS2X_10521_OFF=1: refused as before
            int wSlot = 15;
            static const bool off10521 = [] {
                const char *e = std::getenv("PS2X_10521_OFF");
                return e && e[0] == '1';
            }();
            if (any && used15 && !off10521)
                for (int k = 0; k < 15; ++k)
                {
                    bool taken = false;
                    for (const IoMember &m : ms)
                        taken = taken || m.texcoord == k;
                    if (!taken)
                    {
                        wSlot = k;
                        used15 = false;
                        break;
                    }
                }
            // port 10527 (12-19, DIRECTX 9: indoor shadows still missing after 10521/10524; laptop log: programs 24,
            // 25, 38 "error X5622: Too many output registers declared (12) ... 11 o# registers are available"): with 10
            // or more values already passed, w doesn't get a register of its own: it rides in the spare part of one
            // that's passed with perspective (a float, float2 or float3: widened by one; the vertex and pixel shader
            // pick the same one, their lists being the same by then). PS2X_10527_OFF=1: a register of its own, as before
            std::string wRef = "stage_input.ps2x9W", hostName, hostType, hostPart;
            static const bool off10527 = [] {
                const char *e = std::getenv("PS2X_10527_OFF");
                return e && e[0] == '1';
            }();
            int passed = 0;
            for (const IoMember &m : ms)
                passed += m.texcoord >= 0 ? 1 : 0;
            if (any && passed >= 10 && !off10527)
            {
                const IoMember *host = nullptr;
                for (const IoMember &m : ms)
                    if (m.texcoord >= 0 && !m.noPersp && (!host || m.texcoord < host->texcoord))
                    {
                        const size_t t = m.line.find_first_not_of(" \t");
                        const std::string ty = t == std::string::npos ? "" : m.line.substr(t, m.line.find(' ', t) - t);
                        if (ty == "float" || ty == "float2" || ty == "float3")
                            host = &m;
                    }
                if (host)
                {
                    const size_t t = host->line.find_first_not_of(" \t");
                    hostType = host->line.substr(t, host->line.find(' ', t) - t);
                    hostName = host->name;
                    const char *wide = hostType == "float" ? "float2" : hostType == "float2" ? "float3" : "float4";
                    hostPart = hostType == "float" ? "x" : hostType == "float2" ? "xy" : "xyz";
                    const char wPart = hostType == "float" ? 'y' : hostType == "float2" ? 'z' : 'w';
                    std::string nl = host->line;
                    nl.replace(t, hostType.size(), wide);
                    const size_t at = hlsl.find(host->line);
                    hlsl.replace(at, host->line.size(), nl);
                    if (out)
                    {
                        const std::string from = "stage_output." + hostName + " = " + hostName + ";";
                        if (hlsl.find(from) == std::string::npos)
                            throw std::runtime_error("port 10527: no output line for " + hostName);
                        replaceAll(hlsl, from, std::string("stage_output.") + hostName + " = " + wide + "(" + hostName + ", gl_Position.w);");
                    }
                    else
                    {
                        const std::string from = hostName + " = stage_input." + hostName + ";";
                        if (hlsl.find(from) == std::string::npos)
                            throw std::runtime_error("port 10527: no input line for " + hostName);
                        replaceAll(hlsl, from, hostName + " = stage_input." + hostName + "." + hostPart + ";");
                    }
                    wRef = "stage_input." + hostName + "." + std::string(1, wPart);
                    used15 = false;
                    static int said;
                    if (said < 4)
                    {
                        ++said;
                        std::fprintf(stderr, "[gfx] port 10527: DIRECTX 9: %d values passed: w rides in %s (%s)\n", passed, hostName.c_str(), out ? "vertex" : "pixel");
                    }
                }
            }
            if (any && used15)
                throw std::runtime_error("noperspective varyings and TEXCOORD15 both used");
            if (any)
            {
                for (const IoMember &m : ms)
                    if (m.noPersp)
                    {
                        std::string nl = m.line;
                        replaceAll(nl, "noperspective ", "");
                        const size_t at = hlsl.find(m.line);
                        hlsl.replace(at, m.line.size(), nl);
                        if (out)
                            replaceAll(hlsl, "stage_output." + m.name + " = " + m.name + ";",
                                       "stage_output." + m.name + " = " + m.name + " * gl_Position.w;");
                        else
                            replaceAll(hlsl, m.name + " = stage_input." + m.name + ";",
                                       m.name + " = stage_input." + m.name + " / " + wRef + ";");
                    }
                size_t a, b;
                structSpan(hlsl, st, a, b);
                if (hostName.empty())
                    hlsl.insert(b, "    float ps2x9W : TEXCOORD" + std::to_string(wSlot) + ";\n");
                if (out && hostName.empty())
                {
                    const std::string pos = "stage_output.gl_Position = gl_Position;";
                    const size_t at = hlsl.find(pos);
                    if (at == std::string::npos)
                        throw std::runtime_error("no gl_Position output");
                    hlsl.insert(at + pos.size(), "\n    stage_output.ps2x9W = gl_Position.w;");
                }
            }
            replaceAll(hlsl, "nointerpolation ", ""); // (flat: not in shader model 3; the corners agree anyway)
            replaceAll(hlsl, "centroid ", "");
        }

        // the uniform block
        std::vector<Member> members;
        const size_t cb = hlsl.find("cbuffer ");
        if (cb != std::string::npos)
        {
            const size_t open = hlsl.find('{', cb), close = open == std::string::npos ? open : hlsl.find("};", open);
            if (close == std::string::npos)
                throw std::runtime_error("cbuffer not closed");
            const std::string body = hlsl.substr(open + 1, close - open - 1);
            size_t at = 0;
            while (at < body.size())
            {
                size_t e = body.find('\n', at);
                if (e == std::string::npos)
                    e = body.size();
                const std::string line = body.substr(at, e - at);
                at = e + 1;
                if (line.find_first_not_of(" \t\r") == std::string::npos)
                    continue;
                Member m;
                if (!parseMember(line, m))
                    throw std::runtime_error("uniform not understood for shader model 3: " + line);
                members.push_back(m);
            }
            if (hlsl.find("cbuffer ", close) != std::string::npos)
                throw std::runtime_error("more than one uniform block");
            size_t end = close + 2;
            while (end < hlsl.size() && (hlsl[end] == '\r' || hlsl[end] == '\n'))
                ++end;
            hlsl.erase(cb, end - cb);
            const uint32_t limit = vertex ? 254 : 223; // (the last registers: 6652's viewport fix, gl_HalfPixel)
            // as std140 has it
            uint32_t span = 0;
            for (Member &m : members)
            {
                const uint32_t elems = m.arr ? static_cast<uint32_t>(m.arr) : 1;
                span = std::max(span, m.reg + elems * static_cast<uint32_t>(m.stride()));
                m.nreg = m.reg;
                m.ncomp = m.comp;
            }
            info.identity = span <= limit;
            if (!info.identity)
            {
                // port 6651: too big: laid out again, scalar arrays 4 to a register (12321's 256-entry table)
                // port 6652: still too big (librw's skin shader: 64 bone matrices): mat4 arrays as 3 rows each
                uint32_t at = 0; // floats
                for (int pass = 0; pass < 2; ++pass)
                {
                at = 0;
                for (Member &m : members)
                {
                    m.affine = pass == 1 && m.arr && m.rows == 4 && m.vec == 4;
                    const uint32_t elems = m.arr ? static_cast<uint32_t>(m.arr) : 1;
                    if (m.arr || m.rows || (at % 4) + static_cast<uint32_t>(m.vec) > 4)
                        at = (at + 3) & ~3u;
                    m.nreg = at / 4;
                    m.ncomp = at % 4;
                    if (m.arr && !m.rows && m.vec == 1)
                    {
                        m.packed = true;
                        at += elems;
                    }
                    else if (m.arr || m.rows)
                        at += elems * static_cast<uint32_t>(m.nstride()) * 4;
                    else
                        at += static_cast<uint32_t>(m.vec);
                }
                if ((at + 3) / 4 <= limit)
                    break;
                }
                info.regs = (at + 3) / 4;
            }
            else
                info.regs = span;
            for (const Member &m : members)
            {
                const uint32_t elems = m.arr ? static_cast<uint32_t>(m.arr) : 1;
                const bool isInt = m.base != "float";
                if (m.affine) // port 6652: register k = the matrix's row k (std140 has its columns)
                {
                    for (uint32_t e = 0; e < elems; ++e)
                        for (uint32_t col = 0; col < 4; ++col)
                            for (uint32_t k = 0; k < 3; ++k)
                                info.moves.push_back({(m.reg + e * 4 + col) * 4 + k, (m.nreg + e * 3 + k) * 4 + col, false});
                    continue;
                }
                for (uint32_t e = 0; e < elems; ++e)
                    for (int row = 0; row < (m.rows ? m.rows : 1); ++row)
                        for (int k = 0; k < m.vec; ++k)
                        {
                            const uint32_t src = (m.reg + e * static_cast<uint32_t>(m.stride()) + static_cast<uint32_t>(row)) * 4 + m.comp +
                                                 static_cast<uint32_t>(k);
                            uint32_t dst;
                            if (m.packed)
                                dst = m.nreg * 4 + e;
                            else
                                dst = (m.nreg + e * static_cast<uint32_t>(m.stride()) + static_cast<uint32_t>(row)) * 4 + m.ncomp + static_cast<uint32_t>(k);
                            if (!info.identity || isInt)
                                info.moves.push_back({src, dst, isInt && !m.rows});
                        }
            }
            if (info.regs > limit)
                throw std::runtime_error("uniforms need " + std::to_string(info.regs) + " registers (shader model 3: " + std::to_string(limit) + ")");
            std::string decl = "uniform float4 ps2xC[" + std::to_string(std::max(info.regs, 1u)) + "] : register(c0);\n";
            for (const Member &m : members)
                if (m.packed)
                {
                    decl += "float ps2x9Pick(float4 v, int k)\n{\n    return k == 0 ? v.x : (k == 1 ? v.y : (k == 2 ? v.z : v.w));\n}\n";
                    break;
                }
            for (const Member &m : members)
                if (m.affine) // port 6652
                {
                    decl += "float4x4 ps2x9Affine(float4 a, float4 b, float4 c)\n{\n    return float4x4(float4(a.x, b.x, c.x, 0.0f), float4(a.y, b.y, c.y, 0.0f), "
                            "float4(a.z, b.z, c.z, 0.0f), float4(a.w, b.w, c.w, 1.0f));\n}\n";
                    break;
                }
            hlsl.insert(cb, decl + "\n");
        }
        // every use of a member, last first (an array index's own uses are done by then)
        if (!members.empty())
        {
            std::vector<std::pair<size_t, const Member *>> uses;
            for (size_t i = 0; i < hlsl.size(); ++i)
            {
                if (!identChar(hlsl[i]) || (i > 0 && identChar(hlsl[i - 1])))
                    continue;
                size_t e = i;
                while (e < hlsl.size() && identChar(hlsl[e]))
                    ++e;
                const std::string w = hlsl.substr(i, e - i);
                for (const Member &m : members)
                    if (m.name == w)
                    {
                        uses.push_back({i, &m});
                        break;
                    }
                i = e - 1;
            }
            for (auto it = uses.rbegin(); it != uses.rend(); ++it)
            {
                const size_t at = it->first;
                const Member &m = *it->second;
                size_t end = at + m.name.size();
                std::string reg = std::to_string(m.nreg), idx;
                if (m.arr)
                {
                    size_t b = end;
                    while (b < hlsl.size() && hlsl[b] == ' ')
                        ++b;
                    if (b >= hlsl.size() || hlsl[b] != '[')
                        throw std::runtime_error("a uniform array used whole: " + m.name);
                    const size_t cl = closeBracket(hlsl, b);
                    if (cl == std::string::npos)
                        throw std::runtime_error("bracket not closed after " + m.name);
                    idx = hlsl.substr(b + 1, cl - b - 1);
                    reg = std::to_string(m.nreg) + " + " + (m.nstride() > 1 ? std::to_string(m.nstride()) + " * " : "") + "int(" + idx + ")";
                    end = cl + 1;
                }
                hlsl.replace(at, end - at, valueAt(m, reg, idx));
            }
        }
        // the samplers' registers
        for (const auto &[name, slot] : slots)
        {
            const std::string decl = "uniform sampler2D " + name + ";";
            const size_t at = hlsl.find(decl);
            if (at == std::string::npos)
                continue;
            hlsl.replace(at, decl.size(), "uniform sampler2D " + name + " : register(s" + std::to_string(slot) + ");");
        }
        if (!vertex)
            loopSafeSm3(hlsl); // port 6651 (6642's way: FXC unrolls loops that sample with gradients)
        // SPIRV-Cross's half-pixel fix: its register past the block's
        const std::string hp = "uniform float4 gl_HalfPixel;";
        if (const size_t at = hlsl.find(hp); at != std::string::npos)
        {
            info.halfPixelReg = vertex ? 255 : 223;
            hlsl.replace(at, hp.size(), "uniform float4 gl_HalfPixel : register(c" + std::to_string(info.halfPixelReg) + ");");
        }
        // port 6652: a viewport past its target (Direct3D 9 refuses one): the target's part is set, and the position
        // scaled / moved here (c254: x scale, y scale, x offset, y offset; 1 1 0 0 when it fits)
        if (vertex)
        {
            const std::string mark = "    SPIRV_Cross_Output stage_output;";
            const size_t at = hlsl.find(mark);
            if (at == std::string::npos)
                throw std::runtime_error("no stage_output in the vertex shader");
            hlsl.insert(at, "    gl_Position.xy = gl_Position.xy * ps2x9Vp.xy + ps2x9Vp.zw * gl_Position.w;\n");
            const size_t fn = hlsl.find("\nstatic ");
            hlsl.insert(fn == std::string::npos ? 0 : fn + 1, "uniform float4 ps2x9Vp : register(c254);\n");
            info.viewportReg = 254;
        }
        return true;
    }
    catch (const std::exception &e)
    {
        log = std::string("HLSL (shader model 3): ") + e.what();
        return false;
    }
}
} // namespace ps2x::glgpu
