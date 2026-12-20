// port 6620: see ps2x_glgpu_shader.h.
#include "ps2x_glgpu_shader.h"

#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <SPIRV/GlslangToSpv.h>

#include <algorithm>
#include <cctype>
#include <cstring>
#include <map>
#include <mutex>
#include <regex>

namespace ps2x::glgpu
{
namespace
{
std::once_flag g_glslangInit;

// ---- the source as OpenGL has it -> as the Vulkan compile needs it ----
// vertex: the depth range is OpenGL's (-1..1 after the divide); Vulkan's is 0..1, so z is moved at the end of main
std::string vertexSource(const std::string &src, const std::vector<std::pair<std::string, int>> &attribs)
{
    std::string s = src;
    for (const auto &[name, loc] : attribs) // glBindAttribLocation: the input gets that location
    {
        const std::regex re("(^|[;\\n}])(\\s*)in(\\s+\\w+\\s+" + name + "\\s*;)");
        s = std::regex_replace(s, re, "$1$2layout(location = " + std::to_string(loc) + ") in$3", std::regex_constants::format_first_only);
    }
    const std::regex mainRe("\\bvoid\\s+main\\s*\\(");
    s = std::regex_replace(s, mainRe, "void ps2x_main_6620(");
    s += "\nvoid main()\n{\n    ps2x_main_6620();\n    gl_Position.y = -gl_Position.y;\n    gl_Position.z = (gl_Position.z + gl_Position.w) * 0.5;\n}\n";
    return s;
}

// port 6632: SDL_GPU can't sample an integer texture (its debug mode stops on one, and some GPUs give 0 for it), so a
// usampler2D / isampler2D becomes a sampler2D over an R8 0..1 texture, and texelFetch on it gives the byte back as an integer
void intTextures(std::string &s, std::vector<std::string> &names)
{
    const std::regex declRe("uniform\\s+(?:(?:lowp|mediump|highp)\\s+)?([iu])sampler2D\\s+(\\w+)\\s*;");
    std::smatch m;
    std::string out, rest = s;
    std::vector<std::pair<std::string, char>> found;
    while (std::regex_search(rest, m, declRe))
    {
        const char kind = m[1].str()[0];
        const std::string name = m[2].str();
        const std::string vec = kind == 'u' ? "uvec4" : "ivec4";
        out += m.prefix().str();
        out += "uniform sampler2D " + name + ";\n" + vec + " ps2x_fetch6632_" + name + "(sampler2D s, ivec2 p, int l)\n{\n    return " + vec +
               "(texelFetch(s, p, l) * 255.0 + 0.5);\n}\n";
        rest = m.suffix().str();
        found.push_back({name, kind});
    }
    s = out + rest;
    for (const auto &[name, kind] : found)
    {
        const std::regex useRe("\\btexelFetch\\s*\\(\\s*" + name + "\\s*,");
        s = std::regex_replace(s, useRe, "ps2x_fetch6632_" + name + "(" + name + ",");
        names.push_back(name);
    }
}

// port 6651: DIRECTX 9 (shader model 3) has no texelFetch / textureSize: a texture read either way gets a size uniform
// of its own (vec4 ps2x9Size_<name>: width, height, 1 / width, 1 / height; filled at each draw by ps2x_glgpu.cpp), and
// texelFetch becomes a textureLod at the texel's centre (the same texel, whatever the filter), textureSize the size
// worked out from it. An integer texture (usampler2D / isampler2D) is made a sampler2D here (as 6632 would) with the
// byte given back as an integer.
bool g_sm3 = false;
void sm3Textures(std::string &s, std::vector<std::string> &names)
{
    const std::regex declRe("uniform\\s+(?:(?:lowp|mediump|highp)\\s+)?([iu]?)sampler2D\\s+(\\w+)\\s*;");
    std::smatch m;
    std::string out, rest = s;
    std::vector<std::string> done;
    while (std::regex_search(rest, m, declRe))
    {
        const std::string kind = m[1].str(), name = m[2].str(), whole = m.str();
        out += m.prefix().str();
        rest = m.suffix().str(); // (m points into the old rest: nothing read from it after this)
        const std::regex fetchRe("\\btexelFetch\\s*\\(\\s*" + name + "\\s*,"), sizeRe("\\btextureSize\\s*\\(\\s*" + name + "\\s*,");
        if (!std::regex_search(rest, fetchRe) && !std::regex_search(rest, sizeRe))
        {
            out += whole;
            continue;
        }
        const std::string vec = kind == "u" ? "uvec4" : kind == "i" ? "ivec4" : "vec4";
        const std::string lod = "textureLod(" + name + ", (vec2(p) + 0.5) / ps2x9Lv_" + name + "(l), float(l))";
        out += "uniform sampler2D " + name + ";\nuniform vec4 ps2x9Size_" + name + ";\n";
        out += "vec2 ps2x9Lv_" + name + "(int l)\n{\n    return max(floor(ps2x9Size_" + name + ".xy / exp2(float(l))), vec2(1.0));\n}\n";
        out += "ivec2 ps2x9Sz_" + name + "(int l)\n{\n    return ivec2(ps2x9Lv_" + name + "(l));\n}\n";
        out += vec + " ps2x9Fetch_" + name + "(ivec2 p, int l)\n{\n    return " +
               (kind.empty() ? lod : vec + "(" + lod + " * 255.0 + 0.5)") + ";\n}\n";
        rest = std::regex_replace(rest, fetchRe, "ps2x9Fetch_" + name + "(");
        rest = std::regex_replace(rest, sizeRe, "ps2x9Sz_" + name + "(");
        if (!kind.empty())
            names.push_back(name);
    }
    s = out + rest;
}

// port 6652: shader model 3 has no bitwise operators (FXC: X3535 on the light loop's "fl & uMask", the shadow
// code's "gDbgFlags |= 128", the palette's "b >> 4u"): on DIRECTX 9 each a & b, a | b, a >> b, a << b, a &= b,
// a |= b becomes a call to a helper doing it with float arithmetic (24 bits; a negative value counts as all of them
// set above its bits, as -1 does). Comments are blanked first (a | in one is not an operator)
void blankComments(std::string &s)
{
    for (size_t i = 0; i + 1 < s.size(); ++i)
    {
        if (s[i] == '/' && s[i + 1] == '/')
        {
            while (i < s.size() && s[i] != '\n')
                s[i++] = ' ';
        }
        else if (s[i] == '/' && s[i + 1] == '*')
        {
            size_t e = s.find("*/", i + 2);
            e = e == std::string::npos ? s.size() : e + 2;
            for (; i < e; ++i)
                if (s[i] != '\n')
                    s[i] = ' ';
            --i;
        }
    }
}
bool identCh(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.'; }
// the operand ending just before at (an identifier / number with its calls, indexes and fields, or a bracket)
size_t operandStart(const std::string &s, size_t at)
{
    size_t i = at;
    while (i > 0 && s[i - 1] == ' ')
        --i;
    for (;;)
    {
        if (i > 0 && (s[i - 1] == ')' || s[i - 1] == ']'))
        {
            const char c = s[i - 1], o = c == ')' ? '(' : '[';
            int depth = 0;
            size_t k = i - 1;
            for (;; --k)
            {
                if (s[k] == c)
                    ++depth;
                else if (s[k] == o && --depth == 0)
                    break;
                if (k == 0)
                    return std::string::npos;
            }
            i = k;
            continue;
        }
        if (i > 0 && identCh(s[i - 1]))
        {
            while (i > 0 && identCh(s[i - 1]))
                --i;
            if (i > 0 && (s[i - 1] == ')' || s[i - 1] == ']')) // (a field of a call's result)
                continue;
            if (i > 0 && s[i] == '.')
                continue;
            break;
        }
        break;
    }
    return i;
}
// the operand starting at or after at (its end)
size_t operandEnd(const std::string &s, size_t at)
{
    size_t i = at;
    while (i < s.size() && s[i] == ' ')
        ++i;
    for (;;)
    {
        if (i < s.size() && (s[i] == '(' || s[i] == '['))
        {
            const char o = s[i], c = o == '(' ? ')' : ']';
            int depth = 0;
            for (; i < s.size(); ++i)
            {
                if (s[i] == o)
                    ++depth;
                else if (s[i] == c && --depth == 0)
                    break;
            }
            if (i >= s.size())
                return std::string::npos;
            ++i;
            if (i < s.size() && (s[i] == '.' || s[i] == '['))
                continue;
            return i;
        }
        if (i < s.size() && identCh(s[i]))
        {
            while (i < s.size() && identCh(s[i]))
                ++i;
            if (i < s.size() && (s[i] == '(' || s[i] == '['))
                continue;
            return i;
        }
        return i;
    }
}
// port 6654: FXC takes a uint in shader model 3 only where it can tell the value is never negative (X3548 on the Ally:
// the palette's "uint4(tex2Dlod(...) * 255 + 0.5)"): on DIRECTX 9 every uint / uvecN becomes an int / ivecN and the
// u is taken off number literals (the values here are bytes and flags, well inside an int)
void sm3NoUint(std::string &s)
{
    static const std::regex typeRe("\\buint\\b"), vecRe("\\buvec([234])\\b"), litRe("\\b(0[xX][0-9a-fA-F]+|[0-9]+)[uU]\\b");
    s = std::regex_replace(s, typeRe, "int");
    s = std::regex_replace(s, vecRe, "ivec$1");
    s = std::regex_replace(s, litRe, "$1");
}

void sm3Bitwise(std::string &s)
{
    blankComments(s);
    bool any = false;
    for (int guard = 0; guard < 4096; ++guard)
    {
        // the first operator (compound ones first: a |= b; up to the ;)
        size_t at = std::string::npos;
        std::string op;
        for (size_t i = 0; i + 1 < s.size() && at == std::string::npos; ++i)
        {
            const char c = s[i], n = s[i + 1];
            if (s[i] == '#') // (preprocessor lines: #if A && B)
            {
                while (i < s.size() && s[i] != '\n')
                    ++i;
                continue;
            }
            if ((c == '&' || c == '|') && n == '=')
                at = i, op = std::string(1, c) + "=";
            else if ((c == '>' || c == '<') && n == c)
                at = i, op = std::string(2, c);
            else if ((c == '&' || c == '|') && n != c && (i == 0 || s[i - 1] != c))
                at = i, op = std::string(1, c);
        }
        if (at == std::string::npos)
            break;
        any = true;
        const char *fn = op[0] == '&' ? "ps2x9And" : op[0] == '|' ? "ps2x9Or" : op[0] == '>' ? "ps2x9Shr" : "ps2x9Shl";
        const size_t a = operandStart(s, at);
        if (a == std::string::npos)
            break;
        std::string left = s.substr(a, at - a);
        while (!left.empty() && left.back() == ' ')
            left.pop_back();
        if (op.size() == 2 && op[1] == '=') // a op= b;
        {
            const size_t semi = s.find(';', at);
            if (semi == std::string::npos)
                break;
            const std::string right = s.substr(at + 2, semi - at - 2);
            s.replace(a, semi - a, left + " = " + fn + "(" + left + ", (" + right + "))");
            continue;
        }
        const size_t e = operandEnd(s, at + op.size());
        if (e == std::string::npos)
            break;
        const std::string right = s.substr(at + op.size(), e - at - op.size());
        s.replace(a, e - a, std::string(fn) + "(" + left + ", " + right + ")");
    }
    if (!any)
        return;
    static const char *helpers =
        "float ps2x9Bits(float a) { return a < 0.0 ? a + 16777216.0 : a; }\n"
        "float ps2x9AndF(float a, float b, bool orr)\n{\n    a = ps2x9Bits(a);\n    b = ps2x9Bits(b);\n    float r = 0.0, bit = 1.0;\n"
        "    for (int i = 0; i < 24; ++i)\n    {\n        float x = mod(floor(a / bit), 2.0), y = mod(floor(b / bit), 2.0);\n"
        "        r += (orr ? max(x, y) : x * y) * bit;\n        bit *= 2.0;\n        if (bit > a && bit > b)\n            break;\n    }\n    return r;\n}\n"
        "int ps2x9And(int a, int b) { return int(ps2x9AndF(float(a), float(b), false)); }\n"
        "int ps2x9Or(int a, int b) { return int(ps2x9AndF(float(a), float(b), true)); }\n"
        "int ps2x9Shr(int a, int n) { return int(floor(ps2x9Bits(float(a)) / exp2(float(n)))); }\n"
        "int ps2x9Shl(int a, int n) { return int(float(a) * exp2(float(n))); }\n"
        ; // (port 6654: no uint ones: on DIRECTX 9 every uint is an int, sm3NoUint)
    // (after the #version / #extension / #define lines at the top)
    size_t ins = 0;
    for (size_t i = 0; i < s.size();)
    {
        size_t j = i;
        while (j < s.size() && (s[j] == ' ' || s[j] == '\t'))
            ++j;
        const size_t e = s.find('\n', i);
        if (j < s.size() && (s[j] == '#' || s[j] == '\n' || s[j] == '\r'))
        {
            if (s.compare(j, 8, "#version") == 0 || s.compare(j, 10, "#extension") == 0 || s.compare(j, 7, "#define") == 0 ||
                s[j] == '\n' || s[j] == '\r')
                ins = e == std::string::npos ? s.size() : e + 1;
            else
                break;
            i = ins;
            continue;
        }
        if (s.compare(j, 9, "precision") == 0)
        {
            ins = e == std::string::npos ? s.size() : e + 1;
            i = ins;
            continue;
        }
        break;
    }
    s.insert(ins, helpers);
}

// port 6637: the vertex shader's outputs and the fragment shader's inputs matched BY NAME, as OpenGL links them. glslang
// numbers each stage's in / out in the order they are written, so two shaders declaring them in another order (librw's
// lit vertex shader and the game's preview fragment shader) had them crossed: the Ally's validation layer named
// fragment inputs with no output at their location and a vec4 output read as a vec2, and the 3D came out wrong. Now
// each name gets one location in both; a fragment input the vertex shader lacks gets an output set to 0 (OpenGL
// drivers give 0 or garbage there); one whose type differs is read as the vertex shader writes it and converted.
// A shader that places them itself (layout(location)) is left alone.
struct Varying
{
    std::string qual, type, name, array; // array: "[n]" or ""
    int slots = 1;
};
int typeSlots(const std::string &t)
{
    if (t.rfind("mat", 0) == 0 && t.size() >= 4 && t[3] >= '2' && t[3] <= '4')
        return t[3] - '0';
    if (t.rfind("dmat", 0) == 0 || t.rfind("dvec", 0) == 0)
        return 2;
    return 1;
}
int typeComps(const std::string &t) // (a scalar or vector's components; 0: something else)
{
    static const std::regex vecRe("^[iub]?vec([234])$");
    std::smatch m;
    if (t == "float" || t == "int" || t == "uint" || t == "bool")
        return 1;
    if (std::regex_match(t, m, vecRe))
        return m[1].str()[0] - '0';
    return 0;
}
// the declarations of `dir` (in / out) at the top level (each statement, comments and # lines passed over); false:
// one places itself (layout(location)): the shader is left alone
bool findVaryings(const std::string &src, const char *dir, std::vector<Varying> &out, std::vector<std::pair<size_t, size_t>> &spans)
{
    static const std::regex declRe("^(layout\\s*\\([^)]*\\)\\s*)?((?:(?:flat|noperspective|smooth|centroid|invariant)\\s+)*)(in|out|VSOUT|FSIN)\\s+(\\w+)\\s+([^;{}()]+)$");
    int depth = 0;
    size_t start = std::string::npos; // the statement's first character
    for (size_t i = 0; i < src.size(); ++i)
    {
        const char c = src[i];
        if (c == '/' && i + 1 < src.size() && src[i + 1] == '/')
        {
            i = src.find('\n', i);
            if (i == std::string::npos)
                break;
            continue;
        }
        if (c == '/' && i + 1 < src.size() && src[i + 1] == '*')
        {
            i = src.find("*/", i + 2);
            if (i == std::string::npos)
                break;
            ++i;
            continue;
        }
        if (c == '#' && start == std::string::npos)
        {
            i = src.find('\n', i);
            if (i == std::string::npos)
                break;
            continue;
        }
        if (c == '{')
        {
            ++depth;
            start = std::string::npos;
            continue;
        }
        if (c == '}')
        {
            depth = std::max(0, depth - 1);
            start = std::string::npos;
            continue;
        }
        if (depth > 0)
            continue;
        if (start == std::string::npos)
        {
            if (!std::isspace(static_cast<unsigned char>(c)))
                start = i;
            if (c != ';')
                continue;
        }
        if (c != ';')
            continue;
        const std::string stmt = src.substr(start, i - start);
        const size_t stmtAt = start;
        start = std::string::npos;
        std::smatch m;
        if (!std::regex_match(stmt, m, declRe))
            continue;
        const std::string d = m[3].str() == "VSOUT" ? "out" : m[3].str() == "FSIN" ? "in" : m[3].str(); // (librw's own words for them)
        if (d != dir)
            continue;
        if (m[1].matched)
            return false;
        const std::string qual = m[2].str(), type = m[4].str();
        const std::string names = m[5].str();
        size_t p = 0;
        while (p <= names.size())
        {
            size_t cpos = names.find(',', p);
            if (cpos == std::string::npos)
                cpos = names.size();
            std::string nm = names.substr(p, cpos - p);
            nm.erase(0, nm.find_first_not_of(" \t\r\n"));
            nm.erase(nm.find_last_not_of(" \t\r\n") + 1);
            if (!nm.empty())
            {
                Varying v{qual, type, nm, ""};
                if (const size_t br = nm.find('['); br != std::string::npos)
                {
                    v.name = nm.substr(0, br);
                    v.name.erase(v.name.find_last_not_of(" \t") + 1);
                    v.array = nm.substr(br);
                    v.slots = typeSlots(type) * std::max(1, std::atoi(nm.c_str() + br + 1));
                }
                else
                    v.slots = typeSlots(type);
                out.push_back(v);
            }
            p = cpos + 1;
        }
        spans.push_back({stmtAt, i - stmtAt + 1});
    }
    return true;
}
std::string declare(const Varying &v, int loc, const std::string &name, const char *dir)
{
    return "layout(location = " + std::to_string(loc) + ") " + v.qual + dir + " " + v.type + " " + name + v.array + ";";
}
void matchVaryings(std::string &vs, std::string &fs, std::string &log)
{
    std::vector<Varying> outs, ins;
    std::vector<std::pair<size_t, size_t>> outSpans, inSpans;
    if (!findVaryings(vs, "out", outs, outSpans) || !findVaryings(fs, "in", ins, inSpans))
        return;
    if (ins.empty())
        return;
    std::map<std::string, int> loc;
    int next = 0;
    std::string vsExtra, vsInit, fsGlobals, fsInit;
    std::map<std::string, std::string> fsDecl; // name -> the declaration(s) that replace the fragment shader's
    for (const Varying &i : ins)
    {
        auto o = std::find_if(outs.begin(), outs.end(), [&](const Varying &x) { return x.name == i.name; });
        const int l = next;
        loc[i.name] = l;
        if (o == outs.end())
        {
            next += i.slots;
            vsExtra += declare(i, l, i.name, "out") + "\n";
            if (i.array.empty())
                vsInit += "    " + i.name + " = " + i.type + "(0);\n";
            fsDecl[i.name] = declare(i, l, i.name, "in");
            log += "(fragment input " + i.name + " has no vertex output: 0) ";
            continue;
        }
        next += std::max(i.slots, o->slots);
        const int ci = typeComps(i.type), co = typeComps(o->type);
        if (o->type == i.type || !i.array.empty() || !o->array.empty() || !ci || !co)
        {
            fsDecl[i.name] = declare(i, l, i.name, "in");
            continue;
        }
        // (types differ: read as written, converted)
        const std::string tmp = "ps2x_v6637_" + i.name;
        fsDecl[i.name] = declare(*o, l, tmp, "in") + "\n" + i.type + " " + i.name + ";";
        std::string conv;
        if (co >= ci)
            conv = i.type + "(" + tmp + ")";
        else
        {
            conv = i.type + "(" + tmp;
            for (int k = co; k < ci; ++k)
                conv += ", 0";
            conv += ")";
        }
        fsInit += "    " + i.name + " = " + conv + ";\n";
        log += "(varying " + i.name + ": " + o->type + " out, " + i.type + " in) ";
    }
    for (const Varying &o : outs)
        if (!loc.count(o.name))
        {
            loc[o.name] = next;
            next += o.slots;
        }
    // the vertex shader's declarations rewritten (each name its own, with its location)
    for (size_t s = outSpans.size(); s-- > 0;)
    {
        std::vector<Varying> one;
        std::vector<std::pair<size_t, size_t>> dummy;
        findVaryings(vs.substr(outSpans[s].first, outSpans[s].second), "out", one, dummy);
        std::string rep;
        for (const Varying &v : one)
            rep += declare(v, loc[v.name], v.name, "out") + " ";
        vs.replace(outSpans[s].first, outSpans[s].second, rep);
    }
    for (size_t s = inSpans.size(); s-- > 0;)
    {
        std::vector<Varying> one;
        std::vector<std::pair<size_t, size_t>> dummy;
        findVaryings(fs.substr(inSpans[s].first, inSpans[s].second), "in", one, dummy);
        std::string rep;
        for (const Varying &v : one)
            rep += fsDecl[v.name] + " ";
        fs.replace(inSpans[s].first, inSpans[s].second, rep);
    }
    // (GLSL 3.30 places an in / out only with this; Vulkan's own rules take it as written)
    for (std::string *s : {&vs, &fs})
    {
        const size_t v = s->find("#version");
        const size_t eol = v == std::string::npos ? std::string::npos : s->find('\n', v);
        if (eol != std::string::npos)
            s->insert(eol + 1, "#extension GL_ARB_separate_shader_objects : enable\n");
    }
    if (!vsExtra.empty())
    {
        const std::string tail = "\nvoid main()\n{\n    ps2x_main_6620();";
        const size_t at = vs.rfind(tail);
        if (at != std::string::npos)
        {
            vs.insert(at + tail.size() - std::strlen("    ps2x_main_6620();"), vsInit);
            vs.insert(at, "\n" + vsExtra);
        }
    }
    if (!fsInit.empty())
    {
        const std::regex mainRe("\\bvoid\\s+main\\s*\\(");
        fs = std::regex_replace(fs, mainRe, "void ps2x_fmain_6637(");
        fs += "\nvoid main()\n{\n" + fsInit + "    ps2x_fmain_6637();\n}\n";
    }
}

bool parseStage(glslang::TShader &sh, const std::string &src, EShLanguage lang, std::string &log)
{
    const char *text = src.c_str();
    sh.setStrings(&text, 1);
    sh.setEnvInput(glslang::EShSourceGlsl, lang, glslang::EShClientVulkan, 100);
    sh.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_0);
    sh.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_0);
    sh.setEnvInputVulkanRulesRelaxed();
    sh.setAutoMapBindings(true);
    sh.setAutoMapLocations(true);
    sh.setGlobalUniformBlockName(lang == EShLangVertex ? "ps2xVsLoose" : "ps2xFsLoose"); // (one per stage: they differ)
    sh.setGlobalUniformSet(lang == EShLangVertex ? 1 : 3);
    sh.setGlobalUniformBinding(0);
    const EShMessages msg = static_cast<EShMessages>(EShMsgSpvRules | EShMsgVulkanRules);
    if (!sh.parse(GetDefaultResources(), 330, false, msg))
    {
        log += lang == EShLangVertex ? "vertex: " : "fragment: ";
        log += sh.getInfoLog();
        return false;
    }
    return true;
}

// ---- SPIR-V: read the layout and renumber the descriptor sets / bindings to SDL_GPU's ----
enum : uint32_t
{
    OpName = 5,
    OpMemberName = 6,
    OpTypeBool = 20,
    OpTypeInt = 21,
    OpTypeFloat = 22,
    OpTypeVector = 23,
    OpTypeMatrix = 24,
    OpTypeImage = 25,
    OpTypeSampledImage = 27,
    OpTypeArray = 28,
    OpTypeStruct = 30,
    OpTypePointer = 32,
    OpConstant = 43,
    OpVariable = 59,
    OpDecorate = 71,
    OpMemberDecorate = 72,
};
enum : uint32_t
{
    DecBlock = 2,
    DecArrayStride = 6,
    DecMatrixStride = 7,
    DecLocation = 30,
    DecBinding = 33,
    DecDescriptorSet = 34,
    DecOffset = 35,
};
enum : uint32_t
{
    ScUniformConstant = 0,
    ScInput = 1,
    ScUniform = 2,
};

struct Spv
{
    std::vector<uint32_t> &w;
    std::map<uint32_t, std::string> names;
    std::map<std::pair<uint32_t, uint32_t>, std::string> memberNames;
    std::map<uint32_t, std::vector<uint32_t>> types; // id -> the type instruction's words (opcode first)
    std::map<uint32_t, uint32_t> constants;          // id -> 32-bit value
    std::map<uint32_t, uint32_t> arrayStride;
    std::map<std::pair<uint32_t, uint32_t>, uint32_t> memberOffset, memberMatrixStride;
    std::map<uint32_t, uint32_t> location;
    std::map<uint32_t, size_t> setWord, bindingWord; // where the literal is, to rewrite it
    std::map<uint32_t, bool> isBlock;
    struct Var
    {
        uint32_t id, type, storage;
    };
    std::vector<Var> vars;

    explicit Spv(std::vector<uint32_t> &words) : w(words)
    {
        for (size_t i = 5; i < w.size();)
        {
            const uint32_t op = w[i] & 0xFFFFu, n = w[i] >> 16;
            if (n == 0)
                break;
            const uint32_t *a = &w[i + 1];
            switch (op)
            {
            case OpName: names[a[0]] = reinterpret_cast<const char *>(&a[1]); break;
            case OpMemberName: memberNames[{a[0], a[1]}] = reinterpret_cast<const char *>(&a[2]); break;
            case OpTypeBool:
            case OpTypeInt:
            case OpTypeFloat:
            case OpTypeVector:
            case OpTypeMatrix:
            case OpTypeImage:
            case OpTypeSampledImage:
            case OpTypeArray:
            case OpTypeStruct:
            case OpTypePointer: types[a[0]] = std::vector<uint32_t>(&w[i], &w[i] + n); break;
            case OpConstant: constants[a[1]] = a[2]; break;
            case OpVariable: vars.push_back({a[1], a[0], a[2]}); break;
            case OpDecorate:
                if (a[1] == DecArrayStride)
                    arrayStride[a[0]] = a[2];
                else if (a[1] == DecLocation)
                    location[a[0]] = a[2];
                else if (a[1] == DecDescriptorSet)
                    setWord[a[0]] = i + 3;
                else if (a[1] == DecBinding)
                    bindingWord[a[0]] = i + 3;
                else if (a[1] == DecBlock)
                    isBlock[a[0]] = true;
                break;
            case OpMemberDecorate:
                if (a[2] == DecOffset)
                    memberOffset[{a[0], a[1]}] = a[3];
                else if (a[2] == DecMatrixStride)
                    memberMatrixStride[{a[0], a[1]}] = a[3];
                break;
            default: break;
            }
            i += n;
        }
    }
    const std::vector<uint32_t> *type(uint32_t id) const
    {
        auto it = types.find(id);
        return it == types.end() ? nullptr : &it->second;
    }
    uint32_t pointee(uint32_t ptrType) const
    {
        const auto *t = type(ptrType);
        return (t && ((*t)[0] & 0xFFFFu) == OpTypePointer) ? (*t)[3] : 0;
    }
    // the scalar kind and shape of a member type (arrays unwrapped by the caller)
    void shape(uint32_t id, UMember &m) const
    {
        const auto *t = type(id);
        if (!t)
            return;
        switch ((*t)[0] & 0xFFFFu)
        {
        case OpTypeBool: m.kind = UKind::Bool; break;
        case OpTypeInt: m.kind = (*t)[3] ? UKind::Int : UKind::UInt; break;
        case OpTypeFloat: m.kind = UKind::Float; break;
        case OpTypeVector:
            shape((*t)[2], m);
            m.rows = (*t)[3];
            break;
        case OpTypeMatrix:
            shape((*t)[2], m);
            m.columns = (*t)[3];
            break;
        default: break;
        }
    }
    uint32_t structSize(uint32_t structId) const // (the end of its last member, rounded to 16)
    {
        const auto *t = type(structId);
        if (!t)
            return 0;
        uint32_t end = 0;
        const uint32_t count = static_cast<uint32_t>(t->size()) - 2;
        for (uint32_t m = 0; m < count; ++m)
        {
            auto it = memberOffset.find({structId, m});
            const uint32_t off = it == memberOffset.end() ? 0 : it->second;
            end = std::max(end, off + typeSize((*t)[2 + m], structId, m));
        }
        return (end + 15u) & ~15u;
    }
    uint32_t typeSize(uint32_t id, uint32_t parent, uint32_t member) const
    {
        const auto *t = type(id);
        if (!t)
            return 4;
        switch ((*t)[0] & 0xFFFFu)
        {
        case OpTypeVector: return 4 * (*t)[3];
        case OpTypeMatrix:
        {
            auto it = memberMatrixStride.find({parent, member});
            return (*t)[3] * (it == memberMatrixStride.end() ? 16 : it->second);
        }
        case OpTypeArray:
        {
            auto s = arrayStride.find(id);
            auto c = constants.find((*t)[3]);
            return (s == arrayStride.end() ? 16 : s->second) * (c == constants.end() ? 1 : c->second);
        }
        case OpTypeStruct: return structSize(id);
        default: return 4;
        }
    }
};

bool readStage(std::vector<uint32_t> &words, bool vertex, Stage &st, std::vector<std::pair<std::string, int>> *inputs, std::string &log)
{
    Spv s(words);
    const uint32_t texSet = vertex ? 0 : 2, uboSet = vertex ? 1 : 3;
    uint32_t nextSampler = 0, nextBlock = 1;
    for (const auto &v : s.vars)
    {
        const uint32_t ty = s.pointee(v.type);
        const auto *t = s.type(ty);
        if (!t)
            continue;
        const uint32_t op = (*t)[0] & 0xFFFFu;
        if (v.storage == ScInput && inputs)
        {
            auto loc = s.location.find(v.id);
            auto nm = s.names.find(v.id);
            if (loc != s.location.end() && nm != s.names.end() && nm->second.rfind("gl_", 0) != 0)
                inputs->push_back({nm->second, static_cast<int>(loc->second)});
        }
        else if (v.storage == ScUniformConstant && (op == OpTypeSampledImage || op == OpTypeArray))
        {
            if (op == OpTypeArray)
            {
                log += "an array of textures isn't supported yet; ";
                return false;
            }
            const uint32_t slot = nextSampler++;
            auto nm = s.names.find(v.id);
            st.samplers.push_back({nm == s.names.end() ? std::string() : nm->second, slot});
            // (the image's sampled type: float, or an int / uint texture)
            const auto *img = s.type((*t)[2]);
            bool isInt = false;
            if (img)
                if (const auto *sampled = s.type((*img)[2]))
                    isInt = ((*sampled)[0] & 0xFFFFu) == OpTypeInt;
            st.samplerIsInt.push_back(isInt);
            st.samplerIsArr9951.push_back(img && img->size() > 5u && (*img)[5] != 0u); // port 9951: (OpTypeImage's Arrayed)
            if (s.setWord.count(v.id))
                words[s.setWord[v.id]] = texSet;
            if (s.bindingWord.count(v.id))
                words[s.bindingWord[v.id]] = slot;
        }
        else if (v.storage == ScUniform && op == OpTypeStruct)
        {
            auto bn = s.names.find(ty);
            auto vn = s.names.find(v.id);
            const std::string blockName = bn == s.names.end() ? std::string() : bn->second;
            const bool loose = blockName == "ps2xVsLoose" || blockName == "ps2xFsLoose" || (vn != s.names.end() && (vn->second == "ps2xVsLoose" || vn->second == "ps2xFsLoose"));
            uint32_t slot;
            if (loose)
            {
                slot = 0;
                st.uniformSize = s.structSize(ty);
                const uint32_t count = static_cast<uint32_t>(t->size()) - 2;
                for (uint32_t m = 0; m < count; ++m)
                {
                    UMember um;
                    auto mn = s.memberNames.find({ty, m});
                    um.name = mn == s.memberNames.end() ? std::string() : mn->second;
                    auto off = s.memberOffset.find({ty, m});
                    um.offset = off == s.memberOffset.end() ? 0 : off->second;
                    uint32_t mt = (*t)[2 + m];
                    const auto *mtt = s.type(mt);
                    if (mtt && ((*mtt)[0] & 0xFFFFu) == OpTypeArray)
                    {
                        auto c = s.constants.find((*mtt)[3]);
                        um.arraySize = c == s.constants.end() ? 1 : c->second;
                        auto as = s.arrayStride.find(mt);
                        um.arrayStride = as == s.arrayStride.end() ? 16 : as->second;
                        mt = (*mtt)[2];
                    }
                    s.shape(mt, um);
                    if (um.columns > 1)
                    {
                        auto ms = s.memberMatrixStride.find({ty, m});
                        um.matrixStride = ms == s.memberMatrixStride.end() ? 16 : ms->second;
                    }
                    st.members.push_back(um);
                }
            }
            else
            {
                slot = nextBlock++;
                UBlock b;
                b.name = blockName;
                b.size = s.structSize(ty);
                b.slot = slot;
                if (s.bindingWord.count(v.id))
                    b.glBinding = static_cast<int>(words[s.bindingWord[v.id]]);
                st.blocks.push_back(b);
            }
            if (s.setWord.count(v.id))
                words[s.setWord[v.id]] = uboSet;
            if (s.bindingWord.count(v.id))
                words[s.bindingWord[v.id]] = slot;
            st.numUniformBuffers = std::max(st.numUniformBuffers, slot + 1);
        }
    }
    if (st.uniformSize == 0 && st.numUniformBuffers > 0)
        log += "(a stage has uniform blocks but no loose uniforms: slot 0 unused) ";
    return true;
}
} // namespace

bool compileProgram(const std::string &vsSrc, const std::string &fsSrc, const std::vector<std::pair<std::string, int>> &attribs, Program &out,
                    std::string &log)
{
    std::call_once(g_glslangInit, [] { glslang::InitializeProcess(); });
    std::string vs = vertexSource(vsSrc, attribs), fs = fsSrc;
    matchVaryings(vs, fs, log); // port 6637
    std::vector<std::string> intNames; // port 6632
    if (g_sm3) // port 6651
    {
        sm3Textures(vs, intNames);
        sm3Textures(fs, intNames);
        for (std::string *s : {&vs, &fs}) // (a shader may do it another way there: #ifdef PS2X_SM3)
        {
            sm3Bitwise(*s); // port 6652
            const size_t v = s->find("#version");
            const size_t e = v == std::string::npos ? std::string::npos : s->find('\n', v);
            s->insert(e == std::string::npos ? 0 : e + 1, "#define PS2X_SM3 1\n");
        }
    }
    intTextures(vs, intNames);
    intTextures(fs, intNames);
    if (g_sm3) // port 6654
    {
        sm3NoUint(vs);
        sm3NoUint(fs);
    }
    glslang::TShader v(EShLangVertex), f(EShLangFragment);
    if (!parseStage(v, vs, EShLangVertex, log) || !parseStage(f, fs, EShLangFragment, log))
        return false;
    glslang::TProgram p;
    p.addShader(&v);
    p.addShader(&f);
    const EShMessages msg = static_cast<EShMessages>(EShMsgSpvRules | EShMsgVulkanRules);
    if (!p.link(msg) || !p.mapIO())
    {
        log += "link: ";
        log += p.getInfoLog();
        return false;
    }
    glslang::SpvOptions opt;
    opt.disableOptimizer = true;
    glslang::GlslangToSpv(*p.getIntermediate(EShLangVertex), out.vs.spirv, &opt);
    glslang::GlslangToSpv(*p.getIntermediate(EShLangFragment), out.fs.spirv, &opt);
    out.inputs.clear();
    if (!readStage(out.vs.spirv, true, out.vs, &out.inputs, log) || !readStage(out.fs.spirv, false, out.fs, nullptr, log))
        return false;
    for (Stage *st : {&out.vs, &out.fs}) // port 6632: still integer textures to the game (glGetActiveUniform, the texture check)
        for (size_t i = 0; i < st->samplers.size(); ++i)
            if (std::find(intNames.begin(), intNames.end(), st->samplers[i].first) != intNames.end())
                st->samplerIsInt[i] = true;
    return true;
}
void setShaderModel3(bool on) { g_sm3 = on; } // port 6651
} // namespace ps2x::glgpu
