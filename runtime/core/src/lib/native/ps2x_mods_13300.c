/* port 13300: the mod loader (see ps2x_mods_13300.h). Plain C. */
#include "ps2x_mods_13300.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#define SEP13300 '\\'
#else
#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>
#define SEP13300 '/'
#endif

/* ---- small helpers ---- */

static void copy13300(char *dst, size_t n, const char *src)
{
    size_t i = 0;
    if (!n)
        return;
    for (; src && src[i] && i + 1 < n; ++i)
        dst[i] = src[i];
    dst[i] = '\0';
}

static int join13300(char *out, size_t n, const char *a, const char *b)
{
    const size_t la = strlen(a);
    const int needSep = la > 0 && a[la - 1] != '/' && a[la - 1] != '\\';
    const int w = snprintf(out, n, "%s%s%s", a, needSep ? (SEP13300 == '\\' ? "\\" : "/") : "", b);
    return w > 0 && (size_t)w < n;
}

static char *trim13300(char *s)
{
    char *e;
    while (*s == ' ' || *s == '\t')
        ++s;
    e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n'))
        --e;
    *e = '\0';
    return s;
}

static int ieq13300(const char *a, const char *b)
{
    for (; *a && *b; ++a, ++b)
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
    return *a == *b;
}

#if defined(_WIN32)
static wchar_t *wide13300(const char *s)
{
    const int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, NULL, 0);
    wchar_t *w = n > 0 ? (wchar_t *)malloc(sizeof(wchar_t) * (size_t)n) : NULL;
    if (w)
        MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n);
    return w;
}
#endif

int ps2xMods13300IsFile(const char *path, unsigned long long *size)
{
#if defined(_WIN32)
    WIN32_FILE_ATTRIBUTE_DATA d;
    wchar_t *w = wide13300(path);
    int ok = w && GetFileAttributesExW(w, GetFileExInfoStandard, &d) && !(d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY);
    if (ok && size)
        *size = ((unsigned long long)d.nFileSizeHigh << 32) | d.nFileSizeLow;
    free(w);
    return ok;
#else
    struct stat st;
    if (stat(path, &st) != 0 || !S_ISREG(st.st_mode))
        return 0;
    if (size)
        *size = (unsigned long long)st.st_size;
    return 1;
#endif
}

int ps2xMods13300IsDir(const char *path)
{
#if defined(_WIN32)
    wchar_t *w = wide13300(path);
    const DWORD a = w ? GetFileAttributesW(w) : INVALID_FILE_ATTRIBUTES;
    free(w);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
#else
    struct stat st;
    return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
#endif
}

void *ps2xMods13300Open(const char *path)
{
#if defined(_WIN32)
    wchar_t *w = wide13300(path);
    FILE *f = w ? _wfopen(w, L"rb") : NULL;
    free(w);
    return f;
#else
    return fopen(path, "rb");
#endif
}

/* the names in a folder (files and folders), sorted, as one malloc'd array of 260-byte names */
typedef struct Names13300
{
    char (*name)[260];
    int *isDir;
    int count, cap;
} Names13300;

static void namesAdd13300(Names13300 *n, const char *s, int dir)
{
    if (n->count == n->cap)
    {
        const int cap = n->cap ? n->cap * 2 : 64;
        void *a = realloc(n->name, sizeof(*n->name) * (size_t)cap);
        void *b = a ? realloc(n->isDir, sizeof(int) * (size_t)cap) : NULL;
        if (!a || !b)
        {
            if (a)
                n->name = (char(*)[260])a;
            return;
        }
        n->name = (char(*)[260])a;
        n->isDir = (int *)b;
        n->cap = cap;
    }
    copy13300(n->name[n->count], 260, s);
    n->isDir[n->count] = dir;
    ++n->count;
}

static void namesSort13300(Names13300 *n)
{
    int i, j;
    for (i = 1; i < n->count; ++i) /* (folders hold few names: a plain insertion sort) */
        for (j = i; j > 0; --j)
        {
            char t[260];
            int d;
            const char *a = n->name[j - 1], *b = n->name[j];
            int c = 0;
            for (; *a && *b && !c; ++a, ++b)
                c = tolower((unsigned char)*a) - tolower((unsigned char)*b);
            if (!c)
                c = (unsigned char)*a - (unsigned char)*b;
            if (c <= 0)
                break;
            memcpy(t, n->name[j - 1], 260);
            memcpy(n->name[j - 1], n->name[j], 260);
            memcpy(n->name[j], t, 260);
            d = n->isDir[j - 1];
            n->isDir[j - 1] = n->isDir[j];
            n->isDir[j] = d;
        }
}

static void namesFree13300(Names13300 *n)
{
    free(n->name);
    free(n->isDir);
    memset(n, 0, sizeof *n);
}

static int listDir13300(const char *dir, Names13300 *out)
{
    memset(out, 0, sizeof *out);
#if defined(_WIN32)
    {
        char pat[1024];
        wchar_t *w;
        WIN32_FIND_DATAW fd;
        HANDLE h;
        if (!join13300(pat, sizeof pat, dir, "*"))
            return 0;
        w = wide13300(pat);
        h = w ? FindFirstFileW(w, &fd) : INVALID_HANDLE_VALUE;
        free(w);
        if (h == INVALID_HANDLE_VALUE)
            return 0;
        do
        {
            char u[260];
            if (!WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, u, sizeof u, NULL, NULL))
                continue;
            if (!strcmp(u, ".") || !strcmp(u, ".."))
                continue;
            namesAdd13300(out, u, (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0);
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
#else
    {
        DIR *d = opendir(dir);
        struct dirent *e;
        if (!d)
            return 0;
        while ((e = readdir(d)) != NULL)
        {
            char full[1024];
            if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, ".."))
                continue;
            if (!join13300(full, sizeof full, dir, e->d_name))
                continue;
            namesAdd13300(out, e->d_name, ps2xMods13300IsDir(full));
        }
        closedir(d);
    }
#endif
    namesSort13300(out);
    return 1;
}

/* root + rel (parts split on / and \), each part matched without case; isDirWanted: the end must be a folder */
static int resolve13300(const char *root, const char *rel, int isDirWanted, char *out, size_t outSize)
{
    char at[1024], part[260];
    const char *p = rel;
    copy13300(at, sizeof at, root);
    while (*p)
    {
        size_t k = 0;
        char next[1024];
        while (*p == '/' || *p == '\\')
            ++p;
        if (!*p)
            break;
        while (*p && *p != '/' && *p != '\\' && k + 1 < sizeof part)
            part[k++] = *p++;
        part[k] = '\0';
        if (!strcmp(part, ".") || !strcmp(part, "..") || strchr(part, ':'))
            return 0;
        if (!join13300(next, sizeof next, at, part))
            return 0;
#if !defined(_WIN32)
        if (!ps2xMods13300IsFile(next, NULL) && !ps2xMods13300IsDir(next))
        {
            Names13300 n;
            int i, found = 0;
            if (!listDir13300(at, &n))
                return 0;
            for (i = 0; i < n.count && !found; ++i)
                if (ieq13300(n.name[i], part))
                    found = join13300(next, sizeof next, at, n.name[i]);
            namesFree13300(&n);
            if (!found)
                return 0;
        }
#endif
        copy13300(at, sizeof at, next);
    }
    if (isDirWanted ? !ps2xMods13300IsDir(at) : !ps2xMods13300IsFile(at, NULL))
        return 0;
    copy13300(out, outSize, at);
    return 1;
}

static void eachFile13300(const char *dir, const char *relBase, int depth, Ps2xModsEach13300 fn, void *user)
{
    Names13300 n;
    int i;
    if (depth > 8 || !listDir13300(dir, &n))
        return;
    for (i = 0; i < n.count; ++i)
    {
        char full[1024], rel[1024];
        unsigned long long size = 0;
        if (!join13300(full, sizeof full, dir, n.name[i]))
            continue;
        snprintf(rel, sizeof rel, "%s%s%s", relBase, *relBase ? "/" : "", n.name[i]);
        if (n.isDir[i])
            eachFile13300(full, rel, depth + 1, fn, user);
        else if (ps2xMods13300IsFile(full, &size))
            fn(user, rel, full, size);
    }
    namesFree13300(&n);
}

void ps2xMods13300EachFile(const char *dir, Ps2xModsEach13300 fn, void *user)
{
    if (dir && fn)
        eachFile13300(dir, "", 0, fn, user);
}

/* ---- mod.ini and mod_order.txt ---- */

static void readIni13300(const char *path, Ps2xModInfo13300 *m)
{
    FILE *f = (FILE *)ps2xMods13300Open(path);
    char line[1024], section[32] = "";
    if (!f)
        return;
    m->hasIni = 1;
    while (fgets(line, sizeof line, f))
    {
        char *s = trim13300(line), *eq, *k, *v, *semi;
        if (s == line && (unsigned char)s[0] == 0xEF && (unsigned char)s[1] == 0xBB && (unsigned char)s[2] == 0xBF)
            s = trim13300(s + 3); /* a UTF-8 mark at the start */
        if (!*s || *s == ';' || *s == '#')
            continue;
        if (*s == '[')
        {
            char *e = strchr(s, ']');
            if (e)
                *e = '\0';
            copy13300(section, sizeof section, trim13300(s + 1));
            continue;
        }
        eq = strchr(s, '=');
        if (!eq)
            continue;
        *eq = '\0';
        k = trim13300(s);
        v = eq + 1;
        semi = strstr(v, " ;"); /* "option = x   ; note" */
        if (semi)
            *semi = '\0';
        v = trim13300(v);
        if (ieq13300(section, "mod"))
        {
            if (ieq13300(k, "id"))
                copy13300(m->id, sizeof m->id, v);
            else if (ieq13300(k, "name"))
                copy13300(m->name, sizeof m->name, v);
            else if (ieq13300(k, "version"))
                copy13300(m->version, sizeof m->version, v);
            else if (ieq13300(k, "author"))
                copy13300(m->author, sizeof m->author, v);
            else if (ieq13300(k, "description"))
                copy13300(m->description, sizeof m->description, v);
            else if (ieq13300(k, "game"))
                copy13300(m->game, sizeof m->game, v);
            else if (ieq13300(k, "needs_api"))
                m->needsApi = atoi(v);
        }
        else if (ieq13300(section, "needs") && ieq13300(k, "mod") && *v && m->needsCount < 4)
            copy13300(m->needs[m->needsCount++], sizeof m->needs[0], v);
    }
    fclose(f);
}

static int modsDir13300(const char *gameDir, char *out, size_t n)
{
    return join13300(out, n, gameDir ? gameDir : "", "mods");
}

int ps2xMods13300Scan(const char *gameDir, Ps2xModInfo13300 *out, int max, int *allOff, int *orderFile)
{
    char mods[1024], orderPath[1024];
    char order[PS2X_MODS_MAX_13300][128];
    int orderCount = 0, haveOrder = 0, off = 0, count = 0, i, j;
    Names13300 n;
    FILE *f;
    if (allOff)
        *allOff = 0;
    if (orderFile)
        *orderFile = 0;
    if (!out || max <= 0 || !modsDir13300(gameDir, mods, sizeof mods) || !ps2xMods13300IsDir(mods))
        return 0;
    if (join13300(orderPath, sizeof orderPath, mods, "mod_order.txt") && (f = (FILE *)ps2xMods13300Open(orderPath)) != NULL)
    {
        char line[512];
        haveOrder = 1;
        while (fgets(line, sizeof line, f))
        {
            char *s = trim13300(line), *hash = strchr(s, '#');
            if (s == line && (unsigned char)s[0] == 0xEF && (unsigned char)s[1] == 0xBB && (unsigned char)s[2] == 0xBF)
                s = trim13300(s + 3);
            if (hash)
                *hash = '\0';
            s = trim13300(s);
            if (!*s)
                continue;
            {
                /* "mods = off" (spaces don't matter) */
                char flat[64];
                size_t k = 0;
                const char *c;
                for (c = s; *c && k + 1 < sizeof flat; ++c)
                    if (*c != ' ' && *c != '\t')
                        flat[k++] = (char)tolower((unsigned char)*c);
                flat[k] = '\0';
                if (!strcmp(flat, "mods=off") || !strcmp(flat, "mods=0"))
                {
                    off = 1;
                    continue;
                }
                if (!strcmp(flat, "mods=on") || !strcmp(flat, "mods=1"))
                    continue;
            }
            if (orderCount < PS2X_MODS_MAX_13300)
            {
                for (j = 0; j < orderCount && !ieq13300(order[j], s); ++j)
                    ;
                if (j == orderCount)
                    copy13300(order[orderCount++], sizeof order[0], s);
            }
        }
        fclose(f);
    }
    if (allOff)
        *allOff = off;
    if (orderFile)
        *orderFile = haveOrder;
    if (!listDir13300(mods, &n))
        return 0;
    for (i = 0; i < n.count && count < max; ++i)
    {
        Ps2xModInfo13300 *m;
        char dir[1024], ini[1024];
        if (!n.isDir[i] || n.name[i][0] == '.')
            continue;
        m = &out[count];
        memset(m, 0, sizeof *m);
        copy13300(m->folder, sizeof m->folder, n.name[i]);
        m->listed = -1;
        m->needsApi = 1;
        if (!join13300(dir, sizeof dir, mods, n.name[i]) || !join13300(ini, sizeof ini, dir, "mod.ini"))
            continue;
        readIni13300(ini, m);
        if (!m->hasIni)
            continue; /* not a mod (no mod.ini) */
        if (!m->id[0])
            copy13300(m->id, sizeof m->id, m->folder);
        if (!m->name[0])
            copy13300(m->name, sizeof m->name, m->folder);
        for (j = 0; j < orderCount; ++j)
            if (ieq13300(order[j], m->folder))
                m->listed = j;
        if (m->game[0] && !ieq13300(m->game, "SLUS_217.31") && !ieq13300(m->game, "SLUS-21731"))
        {
            snprintf(m->problem, sizeof m->problem, "made for another game (%s), not this disc (SLUS_217.31)", m->game);
            m->skipped = 1;
        }
        else if (m->needsApi > PS2X_MODS_API_13300)
        {
            snprintf(m->problem, sizeof m->problem, "made for a newer version of the game (mod rules %d, this game has %d)", m->needsApi,
                     PS2X_MODS_API_13300);
            m->skipped = 1;
        }
        m->on = !m->skipped && (haveOrder ? m->listed >= 0 : 1);
        ++count;
    }
    namesFree13300(&n);
    /* load order: on ones by their line (no mod_order.txt: by name, as listed), then the rest by name */
    for (i = 1; i < count; ++i)
        for (j = i; j > 0; --j)
        {
            Ps2xModInfo13300 t;
            const Ps2xModInfo13300 *a = &out[j - 1], *b = &out[j];
            const int ka = a->on ? (a->listed >= 0 ? a->listed : 0) : 100000, kb = b->on ? (b->listed >= 0 ? b->listed : 0) : 100000;
            if (ka <= kb)
                break;
            t = out[j - 1];
            out[j - 1] = out[j];
            out[j] = t;
        }
    /* [needs]: a warning when the needed mod isn't on above this one */
    for (i = 0; i < count; ++i)
    {
        int k;
        if (!out[i].on || out[i].problem[0])
            continue;
        for (k = 0; k < out[i].needsCount; ++k)
        {
            int found = -1;
            for (j = 0; j < count; ++j)
                if (out[j].on && (ieq13300(out[j].id, out[i].needs[k]) || ieq13300(out[j].folder, out[i].needs[k])))
                    found = j;
            if (found < 0)
                snprintf(out[i].problem, sizeof out[i].problem, "needs the mod \"%s\", which isn't on", out[i].needs[k]);
            else if (found > i)
                snprintf(out[i].problem, sizeof out[i].problem, "needs \"%s\" above it in the list", out[i].needs[k]);
            if (out[i].problem[0])
                break;
        }
    }
    return count;
}

int ps2xMods13300WriteOrder(const char *gameDir, const char *const *onFolders, int count, int allOff)
{
    char mods[1024], path[1024], tmp[1100];
    FILE *f;
    int i, ok;
    if (!modsDir13300(gameDir, mods, sizeof mods) || !ps2xMods13300IsDir(mods) || !join13300(path, sizeof path, mods, "mod_order.txt"))
        return 0;
    snprintf(tmp, sizeof tmp, "%s.new", path);
#if defined(_WIN32)
    {
        wchar_t *w = wide13300(tmp);
        f = w ? _wfopen(w, L"wb") : NULL;
        free(w);
    }
#else
    f = fopen(tmp, "wb");
#endif
    if (!f)
        return 0;
    fputs("# Mods that are on, one folder name a line. The top one wins when two mods have the same file.\n", f);
    fputs("# Written by the launcher's Mods tab. \"mods = off\" turns every mod off. Read when the game starts.\n", f);
    if (allOff)
        fputs("mods = off\n", f);
    for (i = 0; i < count; ++i)
        if (onFolders[i] && onFolders[i][0])
            fprintf(f, "%s\n", onFolders[i]);
    ok = fclose(f) == 0;
#if defined(_WIN32)
    if (ok)
    {
        wchar_t *a = wide13300(tmp), *b = wide13300(path);
        ok = a && b && MoveFileExW(a, b, MOVEFILE_REPLACE_EXISTING);
        free(a);
        free(b);
    }
#else
    ok = ok && rename(tmp, path) == 0;
#endif
    return ok;
}

/* ---- the game's loaded list ---- */

static struct
{
    int done;
    int count;
    char dir[PS2X_MODS_MAX_13300][1024];
    char id[PS2X_MODS_MAX_13300][64];
} s_mods13300;

void ps2xMods13300Init(const char *gameDir)
{
    static Ps2xModInfo13300 list[PS2X_MODS_MAX_13300];
    char mods[1024];
    int n, i, allOff = 0, haveOrder = 0;
    const char *e = getenv("PS2X_13300_OFF");
    if (s_mods13300.done)
        return;
    s_mods13300.done = 1;
    if (e && e[0] == '1')
    {
        fprintf(stderr, "[mods] port 13300: PS2X_13300_OFF=1: no mods (the mods folder is not looked at)\n");
        return;
    }
    if (!modsDir13300(gameDir, mods, sizeof mods) || !ps2xMods13300IsDir(mods))
    {
        fprintf(stderr, "[mods] port 13300: no mods folder (%s): the game as it is\n", mods);
        return;
    }
    n = ps2xMods13300Scan(gameDir, list, PS2X_MODS_MAX_13300, &allOff, &haveOrder);
    if (allOff)
    {
        fprintf(stderr, "[mods] port 13300: mod_order.txt says mods = off: %d mod(s) found, none loaded\n", n);
        return;
    }
    for (i = 0; i < n; ++i)
    {
        const Ps2xModInfo13300 *m = &list[i];
        if (m->skipped)
            fprintf(stderr, "[mods] port 13300: %s (%s) not loaded: %s\n", m->name, m->folder, m->problem);
        else if (!m->on)
            fprintf(stderr, "[mods] port 13300: %s (%s) is off (not in mod_order.txt)\n", m->name, m->folder);
        else if (s_mods13300.count < PS2X_MODS_MAX_13300)
        {
            const int k = s_mods13300.count;
            if (!join13300(s_mods13300.dir[k], sizeof s_mods13300.dir[k], mods, m->folder))
                continue;
            {
                const size_t l = strlen(s_mods13300.dir[k]);
                if (l + 1 < sizeof s_mods13300.dir[k])
                {
                    s_mods13300.dir[k][l] = SEP13300;
                    s_mods13300.dir[k][l + 1] = '\0';
                }
            }
            copy13300(s_mods13300.id[k], sizeof s_mods13300.id[k], m->id);
            ++s_mods13300.count;
            fprintf(stderr, "[mods] port 13300: loaded %d: %s %s by %s (%s)%s%s\n", k + 1, m->name, m->version[0] ? m->version : "",
                    m->author[0] ? m->author : "?", m->folder, m->problem[0] ? "; warning: " : "", m->problem);
        }
    }
    fprintf(stderr, "[mods] port 13300: %d mod(s) loaded%s (top wins; PS2X_13300_OFF=1 or \"mods = off\" in mod_order.txt: none)\n",
            s_mods13300.count, haveOrder ? " from mod_order.txt" : ", every one found (no mod_order.txt)");
}

int ps2xMods13300Count(void) { return s_mods13300.count; }
const char *ps2xMods13300Dir(int i) { return i >= 0 && i < s_mods13300.count ? s_mods13300.dir[i] : ""; }
const char *ps2xMods13300Id(int i) { return i >= 0 && i < s_mods13300.count ? s_mods13300.id[i] : ""; }

int ps2xMods13300Find(const char *sub, const char *rel, char *out, size_t outSize)
{
    int i;
    if (!rel || !*rel)
        return -1;
    for (i = 0; i < s_mods13300.count; ++i)
    {
        char root[1024];
        if (!join13300(root, sizeof root, s_mods13300.dir[i], sub ? sub : ""))
            continue;
        if (ps2xMods13300IsDir(root) && resolve13300(root, rel, 0, out, outSize))
            return i;
    }
    return -1;
}

int ps2xMods13300FindDir(int fromMod, const char *sub, const char *rel, char *out, size_t outSize)
{
    int i;
    for (i = fromMod < 0 ? 0 : fromMod; i < s_mods13300.count; ++i)
    {
        char root[1024];
        if (!join13300(root, sizeof root, s_mods13300.dir[i], sub ? sub : ""))
            continue;
        if (!ps2xMods13300IsDir(root))
            continue;
        if (!rel || !*rel)
        {
            copy13300(out, outSize, root);
            return i;
        }
        if (resolve13300(root, rel, 1, out, outSize))
            return i;
    }
    return -1;
}
