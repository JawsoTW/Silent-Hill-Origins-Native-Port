/* port 11002 (12-19: "We may have the ultimate debugger after this. Do all 4 for sure"): the checker that runs
   after an automatic test run (tools\autotest\autotest.bat). Plain C, built with the debug tools (debug\sho_autotest.exe;
   not in a release build). Two jobs:

   sho_autotest compare <list> <new dir> <ref dir> <out dir> [gs]
       For each spot in <list> (one id per line, # comments), compares the new run's picture with a reference:
         - without "gs": <new dir>\<id>.png against <ref dir>\<id>.png (the last good run, or OpenGL's run for DIRECTX 9
           and VULKAN);
         - with "gs": <new dir>\<id>_librw.png (what OpenGL drew) against <new dir>\<id>_gs.png (what the PS2's own GS
           drew from the same frame; PS2X_LIBRW_ALONE=0 runs). <ref dir> is not used then.
       Both pictures are brought to one shape (the wider one cut to the middle at the narrower one's shape: the PS2
       picture is 4:3, a wide window shows more at the sides), scaled to 160x120, softened a little (so a pixel or two
       of shift isn't a difference) and compared in 20x15 cells. A cell differs when its average colour moves more than
       CELL_LIMIT (of 255). A spot is FLAGGED when more than FLAG_PERCENT of its cells differ.
       Writes <out dir>\compare.txt (worst first) and <out dir>\compare.html (each flagged spot: reference, new, and a
       heat map, red = differs) and <out dir>\<id>_diff.png.

   sho_autotest scan <list> <dir> <patterns file> <out dir>
       Reads each spot's game log (<dir>\<id>.log) and result (<dir>\<id>_result.txt, the sweep's key=value lines) and
       lists, per room, the lines that match the patterns file's kinds (FREEZE, SLOW, SHADER, SOUND, ERROR ...).
       A pattern line is "KIND text" (the text found anywhere in a log line, any case) or "KIND@play text" (counted only
       after the spot's room was reached: "[sweep] port 11001: ... reached"). The result's worst_vsync_gap_ms over 250
       counts as a FREEZE, hangs=N over 0 too, and a run that never reached its room or never took its shot is NOT RUN.
       Writes <out dir>\scan.txt and appends a summary to the console.

   ports 12601 / 12602: fixcheck, drawdiff and split (sho_autotest_12600.c, described there).

   Exit code 0 (always, the report says what was found), 2 on bad arguments. */
#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_LINEAR
#define STBI_NO_HDR
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define WORK_W 160
#define WORK_H 120
#define CELLS_X 20
#define CELLS_Y 15
#define CELL_LIMIT 24.0
#define FLAG_PERCENT 3.0
#define MAX_SPOTS 1024
#define MAX_PATTERNS 256
#define LINE_MAX_11002 4096

typedef struct
{
    char id[96];
    int shotOnly; /* port 11005: a picture taken along the way at a spot (<id>_<suffix>), no log of its own */
} Spot;

/* a list line: <id> [script.txt] [shot suffix ...]. port 11005: with shots set, each suffix is a spot of its own too
 * (<id>_<suffix>: a picture the script took along the way, e.g. the elevator ride's), compared like the rest */
static int readList(const char *path, Spot *spots, int max, int shots)
{
    FILE *f = fopen(path, "r");
    char line[512];
    int n = 0;
    if (!f)
    {
        fprintf(stderr, "sho_autotest: can't read the spot list %s\n", path);
        return -1;
    }
    while (n < max && fgets(line, sizeof line, f))
    {
        char *p = line, *e, *id;
        int first = 1;
        char *hash = strchr(line, '#');
        if (hash)
            *hash = 0;
        id = NULL;
        for (;;)
        {
            size_t len;
            while (*p && isspace((unsigned char)*p))
                ++p;
            if (!*p)
                break;
            e = p;
            while (*e && !isspace((unsigned char)*e))
                ++e;
            if (*e)
                *e++ = 0;
            len = strlen(p);
            if (first)
            {
                id = p;
                snprintf(spots[n].id, sizeof spots[n].id, "%s", p);
                spots[n].shotOnly = 0;
                ++n;
                first = 0;
            }
            else if (shots && n < max && !(len > 4 && strcmp(p + len - 4, ".txt") == 0)) /* (port 11005: a script name is not a shot) */
            {
                snprintf(spots[n].id, sizeof spots[n].id, "%s_%s", id, p);
                spots[n].shotOnly = 1;
                ++n;
            }
            p = e;
            if (!shots || n >= max)
                break;
        }
    }
    fclose(f);
    return n;
}

static void joinPath(char *out, size_t n, const char *dir, const char *name, const char *suffix)
{
    size_t len = strlen(dir);
    const char *sep = (len > 0 && (dir[len - 1] == '\\' || dir[len - 1] == '/')) ? "" : "/";
    snprintf(out, n, "%s%s%s%s", dir, sep, name, suffix);
}

/* the picture as WORK_W x WORK_H RGB, cut to aspect `want` (width / height) around the middle, then box-scaled */
static unsigned char *loadWork(const char *path, double want, int *ok)
{
    int w = 0, h = 0, c = 0, x, y;
    unsigned char *src = stbi_load(path, &w, &h, &c, 3);
    unsigned char *dst;
    int x0 = 0, y0 = 0, cw, ch;
    *ok = 0;
    if (!src)
        return NULL;
    cw = w;
    ch = h;
    if (want > 0.0)
    {
        if ((double)w / h > want) /* wider: cut the sides */
            cw = (int)(h * want + 0.5), x0 = (w - cw) / 2;
        else /* taller: cut top and bottom */
            ch = (int)(w / want + 0.5), y0 = (h - ch) / 2;
    }
    dst = (unsigned char *)malloc(WORK_W * WORK_H * 3);
    if (!dst)
    {
        stbi_image_free(src);
        return NULL;
    }
    for (y = 0; y < WORK_H; ++y)
        for (x = 0; x < WORK_W; ++x)
        {
            /* the source box under this pixel, averaged */
            int sx0 = x0 + x * cw / WORK_W, sx1 = x0 + (x + 1) * cw / WORK_W;
            int sy0 = y0 + y * ch / WORK_H, sy1 = y0 + (y + 1) * ch / WORK_H;
            long sum[3] = {0, 0, 0};
            int count = 0, sx, sy, k;
            if (sx1 <= sx0)
                sx1 = sx0 + 1;
            if (sy1 <= sy0)
                sy1 = sy0 + 1;
            for (sy = sy0; sy < sy1 && sy < h; ++sy)
                for (sx = sx0; sx < sx1 && sx < w; ++sx)
                {
                    const unsigned char *p = src + ((size_t)sy * w + sx) * 3;
                    sum[0] += p[0];
                    sum[1] += p[1];
                    sum[2] += p[2];
                    ++count;
                }
            for (k = 0; k < 3; ++k)
                dst[(y * WORK_W + x) * 3 + k] = (unsigned char)(count ? sum[k] / count : 0);
        }
    stbi_image_free(src);
    *ok = 1;
    return dst;
}

static double aspectOf(const char *path)
{
    int w = 0, h = 0, c = 0;
    if (!stbi_info(path, &w, &h, &c) || h <= 0)
        return 0.0;
    return (double)w / h;
}

/* 3x3 box softening, so a one-pixel shift isn't a difference */
static void soften(unsigned char *img)
{
    unsigned char *tmp = (unsigned char *)malloc(WORK_W * WORK_H * 3);
    int x, y, k;
    if (!tmp)
        return;
    memcpy(tmp, img, WORK_W * WORK_H * 3);
    for (y = 0; y < WORK_H; ++y)
        for (x = 0; x < WORK_W; ++x)
            for (k = 0; k < 3; ++k)
            {
                int sum = 0, n = 0, dx, dy;
                for (dy = -1; dy <= 1; ++dy)
                    for (dx = -1; dx <= 1; ++dx)
                    {
                        int xx = x + dx, yy = y + dy;
                        if (xx < 0 || yy < 0 || xx >= WORK_W || yy >= WORK_H)
                            continue;
                        sum += tmp[(yy * WORK_W + xx) * 3 + k];
                        ++n;
                    }
                img[(y * WORK_W + x) * 3 + k] = (unsigned char)(sum / n);
            }
    free(tmp);
}

typedef struct
{
    char id[96];
    int status; /* 0 compared, 1 new picture missing, 2 reference missing */
    double percent, mean, worstCell;
} Result;

static int byWorst(const void *a, const void *b)
{
    const Result *x = (const Result *)a, *y = (const Result *)b;
    if (x->status != y->status)
        return y->status - x->status; /* missing pictures first: they need looking at */
    return x->percent < y->percent ? 1 : x->percent > y->percent ? -1 : 0;
}

static int compare(int argc, char **argv)
{
    static Spot spots[MAX_SPOTS];
    static Result results[MAX_SPOTS];
    const char *newDir, *refDir, *outDir;
    int gs, n, i, flagged = 0;
    char path[1024];
    FILE *txt, *html;
    if (argc < 6)
        return 2;
    newDir = argv[3];
    refDir = argv[4];
    outDir = argv[5];
    gs = argc > 6 && strcmp(argv[6], "gs") == 0;
    n = readList(argv[2], spots, MAX_SPOTS, !gs); /* (port 11005: the GS reference is taken at the first shot only) */
    if (n < 0)
        return 2;
    for (i = 0; i < n; ++i)
    {
        char newPng[1024], refPng[1024];
        unsigned char *a, *b;
        int okA = 0, okB = 0, cx, cy, differ = 0;
        double want, total = 0.0, worst = 0.0;
        unsigned char *heat;
        Result *r = &results[i];
        memset(r, 0, sizeof *r);
        snprintf(r->id, sizeof r->id, "%s", spots[i].id);
        if (gs)
        {
            joinPath(newPng, sizeof newPng, newDir, spots[i].id, "_librw.png");
            joinPath(refPng, sizeof refPng, newDir, spots[i].id, "_gs.png");
        }
        else
        {
            joinPath(newPng, sizeof newPng, newDir, spots[i].id, ".png");
            joinPath(refPng, sizeof refPng, refDir, spots[i].id, ".png");
        }
        want = aspectOf(refPng);
        if (aspectOf(newPng) > 0.0 && (want <= 0.0 || aspectOf(newPng) < want))
            want = aspectOf(newPng); /* the narrower of the two */
        a = loadWork(newPng, want, &okA);
        b = loadWork(refPng, want, &okB);
        if (!okA || !okB)
        {
            r->status = !okA ? 1 : 2;
            free(a);
            free(b);
            continue;
        }
        soften(a);
        soften(b);
        heat = (unsigned char *)malloc(WORK_W * WORK_H * 3);
        for (cy = 0; cy < CELLS_Y; ++cy)
            for (cx = 0; cx < CELLS_X; ++cx)
            {
                const int cw = WORK_W / CELLS_X, ch = WORK_H / CELLS_Y;
                double d = 0.0;
                int x, y;
                for (y = cy * ch; y < (cy + 1) * ch; ++y)
                    for (x = cx * cw; x < (cx + 1) * cw; ++x)
                    {
                        const unsigned char *p = a + (y * WORK_W + x) * 3, *q = b + (y * WORK_W + x) * 3;
                        d += (fabs((double)p[0] - q[0]) + fabs((double)p[1] - q[1]) + fabs((double)p[2] - q[2])) / 3.0;
                    }
                d /= (double)(cw * ch);
                total += d;
                if (d > worst)
                    worst = d;
                if (d > CELL_LIMIT)
                    ++differ;
                if (heat) /* the heat map: the new picture greyed, red over a cell that differs */
                    for (y = cy * ch; y < (cy + 1) * ch; ++y)
                        for (x = cx * cw; x < (cx + 1) * cw; ++x)
                        {
                            const unsigned char *p = a + (y * WORK_W + x) * 3;
                            const int grey = (p[0] + p[1] + p[2]) / 6;
                            unsigned char *o = heat + (y * WORK_W + x) * 3;
                            const double t = d > CELL_LIMIT ? 1.0 : d / CELL_LIMIT * 0.5;
                            o[0] = (unsigned char)(grey + (255 - grey) * t);
                            o[1] = (unsigned char)(grey * (1.0 - t));
                            o[2] = (unsigned char)(grey * (1.0 - t));
                        }
            }
        r->percent = 100.0 * differ / (CELLS_X * CELLS_Y);
        r->mean = total / (CELLS_X * CELLS_Y);
        r->worstCell = worst;
        if (heat)
        {
            joinPath(path, sizeof path, outDir, spots[i].id, "_diff.png");
            stbi_write_png(path, WORK_W, WORK_H, 3, heat, WORK_W * 3);
            free(heat);
        }
        free(a);
        free(b);
    }
    qsort(results, (size_t)n, sizeof results[0], byWorst);
    joinPath(path, sizeof path, outDir, "compare", ".txt");
    txt = fopen(path, "w");
    joinPath(path, sizeof path, outDir, "compare", ".html");
    html = fopen(path, "w");
    if (!txt || !html)
    {
        fprintf(stderr, "sho_autotest: can't write the report in %s\n", outDir);
        if (txt)
            fclose(txt);
        if (html)
            fclose(html);
        return 2;
    }
    fprintf(txt, "picture compare (port 11002): %s against %s\n", gs ? "OpenGL" : newDir, gs ? "the PS2 GS picture of the same frame" : refDir);
    fprintf(txt, "a cell differs when its colour moves more than %.0f of 255; a spot is FLAGGED over %.0f%% of cells\n\n", CELL_LIMIT, FLAG_PERCENT);
    fprintf(html, "<!DOCTYPE html><html><head><meta charset=\"utf-8\"><title>Picture compare</title><style>body{font-family:sans-serif;"
                  "background:#111;color:#ddd}img{width:320px;image-rendering:pixelated;margin-right:6px}td{padding:4px;vertical-align:top}"
                  ".bad{color:#f66}.ok{color:#8c8}</style></head><body><h2>Picture compare: %s</h2><p>Left: %s. Middle: %s. Right: where "
                  "they differ (red).</p><table>",
            gs ? "OpenGL against the PS2 GS picture" : "this run against the reference", gs ? "PS2 GS" : "reference", gs ? "OpenGL" : "this run");
    for (i = 0; i < n; ++i)
    {
        const Result *r = &results[i];
        const int flag = r->status == 0 && r->percent > FLAG_PERCENT;
        char refRel[1024], newRel[1024];
        if (r->status == 1)
            fprintf(txt, "NO PICTURE  %s (the run took no shot: see scan.txt)\n", r->id);
        else if (r->status == 2)
            fprintf(txt, "NO REFERENCE %s\n", r->id);
        else
            fprintf(txt, "%s %-40s %5.1f%% of cells differ, average change %.1f, worst cell %.1f\n", flag ? "FLAGGED" : "ok     ", r->id, r->percent,
                    r->mean, r->worstCell);
        flagged += flag || r->status == 1;
        if (!flag && r->status != 1)
            continue;
        if (gs)
        {
            joinPath(refRel, sizeof refRel, newDir, r->id, "_gs.png");
            joinPath(newRel, sizeof newRel, newDir, r->id, "_librw.png");
        }
        else
        {
            joinPath(refRel, sizeof refRel, refDir, r->id, ".png");
            joinPath(newRel, sizeof newRel, newDir, r->id, ".png");
        }
        fprintf(html, "<tr><td colspan=3 class=bad><b>%s</b> %s</td></tr><tr><td><img src=\"file:///%s\"></td><td><img src=\"file:///%s\"></td>"
                      "<td><img src=\"%s_diff.png\"></td></tr>",
                r->id, r->status == 1 ? "no picture taken" : "", refRel, newRel, r->id);
    }
    fprintf(html, "</table><p>%d of %d spots need a look. The full list is in compare.txt.</p></body></html>\n", flagged, n);
    fclose(txt);
    fclose(html);
    printf("picture compare: %d of %d spots need a look (%s\\compare.html)\n", flagged, n, outDir);
    return 0;
}

/* ---- the log scan ---- */
typedef struct
{
    char kind[32];
    char text[256]; /* lower case */
    int playOnly;
} Pattern;

static void lower(char *s)
{
    for (; *s; ++s)
        *s = (char)tolower((unsigned char)*s);
}

static int readPatterns(const char *path, Pattern *pats, int max)
{
    FILE *f = fopen(path, "r");
    char line[512];
    int n = 0;
    if (!f)
    {
        fprintf(stderr, "sho_autotest: can't read the patterns %s\n", path);
        return -1;
    }
    while (n < max && fgets(line, sizeof line, f))
    {
        char *p = line, *sp, *end;
        if (line[0] == '#')
            continue;
        end = line + strlen(line);
        while (end > line && (end[-1] == '\n' || end[-1] == '\r' || end[-1] == ' '))
            *--end = 0;
        while (*p == ' ' || *p == '\t')
            ++p;
        sp = strpbrk(p, " \t");
        if (!*p || !sp)
            continue;
        *sp++ = 0;
        while (*sp == ' ' || *sp == '\t')
            ++sp;
        pats[n].playOnly = 0;
        if (strstr(p, "@play"))
        {
            *strstr(p, "@play") = 0;
            pats[n].playOnly = 1;
        }
        snprintf(pats[n].kind, sizeof pats[n].kind, "%s", p);
        snprintf(pats[n].text, sizeof pats[n].text, "%s", sp);
        lower(pats[n].text);
        if (pats[n].text[0])
            ++n;
    }
    fclose(f);
    return n;
}

static double resultValue(const char *path, const char *key, double fallback, char *textOut, size_t textN)
{
    FILE *f = fopen(path, "r");
    char line[1024];
    size_t k = strlen(key);
    double v = fallback;
    if (textOut && textN)
        textOut[0] = 0;
    if (!f)
        return fallback;
    while (fgets(line, sizeof line, f))
        if (strncmp(line, key, k) == 0 && line[k] == '=')
        {
            v = atof(line + k + 1);
            if (textOut && textN)
            {
                char *e;
                snprintf(textOut, textN, "%s", line + k + 1);
                e = textOut + strlen(textOut);
                while (e > textOut && (e[-1] == '\n' || e[-1] == '\r'))
                    *--e = 0;
            }
        }
    fclose(f);
    return v;
}

/* port 11018: a spot list's lines (comments taken off), the first word of each = its spot id */
static int firstWord(const char *line, char *id, size_t n)
{
    const char *p = line, *e;
    while (*p && isspace((unsigned char)*p))
        ++p;
    e = p;
    while (*e && !isspace((unsigned char)*e) && *e != '#')
        ++e;
    if (e == p || *p == '#')
        return 0;
    snprintf(id, n, "%.*s", (int)(e - p), p);
    return 1;
}

/* port 11018 (12-20: a retest run of only the spots that need it, "pretty clever if it checks the previous run
   file"): sho_autotest merge <out list> <list>... writes each spot line once (the first list that has a spot wins:
   its script and pictures), comments left out. Exit 0, 3 when the merged list is empty. */
static int merge(int argc, char **argv)
{
    static char ids[MAX_SPOTS][96];
    int nIds = 0, a;
    FILE *out;
    if (argc < 4)
        return 2;
    out = fopen(argv[2], "w");
    if (!out)
    {
        fprintf(stderr, "sho_autotest: can't write %s\n", argv[2]);
        return 2;
    }
    fprintf(out, "# port 11018: the retest list, made from the last run's flagged spots and spots_retest.txt\n");
    for (a = 3; a < argc; ++a)
    {
        FILE *f = fopen(argv[a], "r");
        char line[512], id[96];
        if (!f)
            continue;
        while (fgets(line, sizeof line, f))
        {
            int k, seen = 0;
            char *hash = strchr(line, '#'), *e;
            if (hash)
                *hash = 0;
            if (!firstWord(line, id, sizeof id))
                continue;
            for (k = 0; k < nIds && !seen; ++k)
                seen = strcmp(ids[k], id) == 0;
            if (seen || nIds >= MAX_SPOTS)
                continue;
            snprintf(ids[nIds++], sizeof ids[0], "%s", id);
            e = line + strlen(line);
            while (e > line && isspace((unsigned char)e[-1]))
                *--e = 0;
            fprintf(out, "%s\n", line);
        }
        fclose(f);
    }
    fclose(out);
    printf("retest list: %d spot(s) (%s)\n", nIds, argv[2]);
    return nIds ? 0 : 3;
}

static int scan(int argc, char **argv)
{
    static Spot spots[MAX_SPOTS];
    static int retest[MAX_SPOTS]; /* port 11018: the spot has something besides hitches to look at */
    static Pattern pats[MAX_PATTERNS];
    static char line[LINE_MAX_11002], low[LINE_MAX_11002];
    const char *dir, *outDir;
    int n, np, i, problemSpots = 0;
    char path[1024];
    FILE *out;
    if (argc < 6)
        return 2;
    dir = argv[3];
    outDir = argv[5];
    n = readList(argv[2], spots, MAX_SPOTS, 0);
    np = readPatterns(argv[4], pats, MAX_PATTERNS);
    if (n < 0 || np < 0)
        return 2;
    joinPath(path, sizeof path, outDir, "scan", ".txt");
    out = fopen(path, "w");
    if (!out)
    {
        fprintf(stderr, "sho_autotest: can't write %s\n", path);
        return 2;
    }
    fprintf(out, "log scan (port 11002): what each spot's run logged, by kind. \"in play\" = after the room was reached.\n\n");
    for (i = 0; i < n; ++i)
    {
        char log[1024], res[1024], room[128], gapAt[64];
        FILE *f;
        int inPlay = 0, reached = 0, shot = 0, found = 0, p;
        double logGap = 0.0; /* port 11014: the longest frame gap the game's own log names in play */
        char logGapLine[200] = "";
        /* port 11017: hitches (window gaps of 100 ms or more in play), not counting the ones right after the test's
           own picture or a renderer's window picture check (9999d), which are the test's / a check's cost */
        long lineNo = 0, quietFrom = 0;
        int hitches = 0;
        double hitchMax = 0.0;
        char hitchLine[200] = "";
        int counts[MAX_PATTERNS];
        char firstLine[MAX_PATTERNS][160];
        double gap, hangs;
        memset(counts, 0, sizeof counts);
        joinPath(log, sizeof log, dir, spots[i].id, ".log");
        joinPath(res, sizeof res, dir, spots[i].id, "_result.txt");
        f = fopen(log, "r");
        fprintf(out, "== %s ==\n", spots[i].id);
        if (!f)
        {
            fprintf(out, "  NOT RUN: no log (%s)\n\n", log);
            ++problemSpots;
            retest[i] = 1; /* (port 11018) */
            continue;
        }
        while (fgets(line, sizeof line, f))
        {
            snprintf(low, sizeof low, "%s", line);
            lower(low);
            ++lineNo;
            if (strstr(low, "port 9999d:") || (strstr(low, "[sweep] port 11001:") && strstr(low, " saved")))
                quietFrom = lineNo + 12; /* (port 11017) */
            /* port 11013: in play once the room shows or its cutscenes are over (not at the main menu's "reached") */
            if (strstr(low, "[sweep] port 11001:") && (strstr(low, "a room reached") || strstr(low, "the end of cutscenes and movies reached")))
                inPlay = reached = 1;
            if (strstr(low, "[sweep] port 11001: shot") && strstr(low, " saved"))
                shot = 1;
            {
                /* port 11013: "IGNORE text" lines in the patterns: a log line with that text is not counted at all */
                int ignored = 0;
                for (p = 0; p < np && !ignored; ++p)
                    if (strcmp(pats[p].kind, "IGNORE") == 0 && strstr(low, pats[p].text))
                        ignored = 1;
                if (ignored)
                    continue;
            }
            /* port 11014 (run 006 theater_boss: the result said 120 ms, the log "WINDOW GAP 1017 ms"): the sweep's
               vsync gap misses a stuck window, so the log's own "window gap N ms" (7629) and "longest vsync gap N ms"
               (7627) lines count too, in play */
            if (inPlay)
            {
                static const char *const keys[] = {"window gap ", "longest vsync gap "};
                int k;
                for (k = 0; k < 2; ++k)
                {
                    const char *q = strstr(low, keys[k]);
                    if (q)
                    {
                        const double v = atof(q + strlen(keys[k]));
                        if (k == 0 && v >= 100.0 && lineNo > quietFrom) /* port 11017 */
                        {
                            ++hitches;
                            if (v > hitchMax)
                            {
                                char *e;
                                hitchMax = v;
                                snprintf(hitchLine, sizeof hitchLine, "%s", line);
                                e = hitchLine + strlen(hitchLine);
                                while (e > hitchLine && (e[-1] == '\n' || e[-1] == '\r'))
                                    *--e = 0;
                            }
                        }
                        if (v > logGap)
                        {
                            char *e;
                            logGap = v;
                            snprintf(logGapLine, sizeof logGapLine, "%s", line);
                            e = logGapLine + strlen(logGapLine);
                            while (e > logGapLine && (e[-1] == '\n' || e[-1] == '\r'))
                                *--e = 0;
                        }
                    }
                }
            }
            for (p = 0; p < np; ++p)
                if (strcmp(pats[p].kind, "IGNORE") != 0 && (!pats[p].playOnly || inPlay) && strstr(low, pats[p].text))
                {
                    if (counts[p]++ == 0)
                    {
                        char *e;
                        snprintf(firstLine[p], sizeof firstLine[p], "%s", line);
                        e = firstLine[p] + strlen(firstLine[p]);
                        while (e > firstLine[p] && (e[-1] == '\n' || e[-1] == '\r'))
                            *--e = 0;
                    }
                }
        }
        fclose(f);
        gap = resultValue(res, "worst_vsync_gap_ms", 0.0, NULL, 0);
        resultValue(res, "worst_vsync_gap_at_s", 0.0, gapAt, sizeof gapAt);
        hangs = resultValue(res, "hangs", 0.0, NULL, 0);
        resultValue(res, "camera_room", 0.0, room, sizeof room);
        fprintf(out, "  room the camera was in at the end: %s\n", room[0] ? room : "(not known)");
        if (!reached)
            fprintf(out, "  NOT RUN: the room was never reached (menu or loading stuck?)\n"), ++found;
        if (!shot)
            fprintf(out, "  NO SHOT: no picture was saved\n"), ++found;
        if (logGap > 250.0 && logGap > gap)
            fprintf(out, "  FREEZE: the longest gap between two frames in play was %.0f ms: %s\n", logGap, logGapLine), ++found;
        else if (gap > 250.0)
            fprintf(out, "  FREEZE: the longest gap between two frames was %.0f ms (at %s s)\n", gap, gapAt), ++found;
        if (found)
            retest[i] = 1; /* (port 11018: anything above this; a spot with only hitches isn't run again) */
        if (hitches)
            fprintf(out, "  HITCH: %d window gap(s) of 100 ms or more in play (not counting right after the test's picture or a window check), worst %.0f ms: %s\n",
                    hitches, hitchMax, hitchLine), ++found;
        (void)hangs; /* port 11013: [hang] lines are counted by log_patterns.txt in play only (start-up waits are no freeze) */
        for (p = 0; p < np; ++p)
            if (counts[p])
            {
                fprintf(out, "  %s%s: %d line(s), first: %s\n", pats[p].kind, pats[p].playOnly ? " (in play)" : "", counts[p], firstLine[p]);
                ++found;
                retest[i] = 1; /* (port 11018) */
            }
        if (!found)
            fprintf(out, "  nothing found\n");
        else
            ++problemSpots;
        fprintf(out, "\n");
    }
    fclose(out);
    printf("log scan: %d of %d spots have something to look at (%s\\scan.txt)\n", problemSpots, n, outDir);
    /* port 11018: <out dir>\retest.txt = the list's lines of the spots to run again (autotest_retest.bat) */
    joinPath(path, sizeof path, outDir, "retest", ".txt");
    out = fopen(path, "w");
    if (out)
    {
        FILE *f = fopen(argv[2], "r");
        char raw[512], id[96];
        fprintf(out, "# port 11018: the spots of this run with something to look at (not only hitches), for autotest_retest.bat\n");
        while (f && fgets(raw, sizeof raw, f))
        {
            char *hash = strchr(raw, '#'), *e;
            int k;
            if (hash)
                *hash = 0;
            if (!firstWord(raw, id, sizeof id))
                continue;
            for (k = 0; k < n; ++k)
                if (retest[k] && strcmp(spots[k].id, id) == 0)
                {
                    e = raw + strlen(raw);
                    while (e > raw && isspace((unsigned char)e[-1]))
                        *--e = 0;
                    fprintf(out, "%s\n", raw);
                    break;
                }
        }
        if (f)
            fclose(f);
        fclose(out);
    }
    return 0;
}

#include "sho_autotest_12600.c" /* ports 12601 / 12602: fixcheck, drawdiff, split */
#include "sho_autotest_12611.c" /* port 12611: run (the game started and closed when it stalls) */

int main(int argc, char **argv)
{
    int rc = 2;
    if (argc >= 2 && strcmp(argv[1], "compare") == 0)
        rc = compare(argc, argv);
    else if (argc >= 2 && strcmp(argv[1], "scan") == 0)
        rc = scan(argc, argv);
    else if (argc >= 2 && strcmp(argv[1], "merge") == 0) /* port 11018 */
        rc = merge(argc, argv);
    else if (argc >= 2 && strcmp(argv[1], "fixcheck") == 0) /* port 12601 */
        rc = fixcheck(argc, argv);
    else if (argc >= 2 && strcmp(argv[1], "fixseed") == 0) /* port 12601 */
        rc = fixseed(argc, argv);
    else if (argc >= 2 && strcmp(argv[1], "run") == 0) /* port 12611 */
        rc = watchRun(argc, argv);
    else if (argc >= 2 && strcmp(argv[1], "drawdiff") == 0) /* port 12602 */
        rc = drawdiff(argc, argv);
    else if (argc >= 2 && strcmp(argv[1], "split") == 0) /* port 12602 */
        rc = split(argc, argv);
    else if (argc >= 2 && strcmp(argv[1], "flat") == 0) /* port 12608 */
        rc = flat(argc, argv);
    if (rc == 2)
        fprintf(stderr, "usage:\n  sho_autotest compare <list> <new dir> <ref dir> <out dir> [gs]\n"
                        "  sho_autotest scan <list> <dir> <patterns file> <out dir>\n"
                        "  sho_autotest merge <out list> <list>...\n"
                        "  sho_autotest fixcheck <list> <dir> <fix checks file> <out dir> [out name]\n"
                        "  sho_autotest fixseed <list> <dir> <confirmed fixes file> <out file>\n"
                        "  sho_autotest run <game log> <seconds> <game exe> [args]   (closes a stalled game, exit 3)\n"
                        "  sho_autotest drawdiff <a draws.txt> <b draws.txt> <out.txt>\n"
                        "  sho_autotest split <a.png> <b.png> <out.png>\n"
                        "  sho_autotest flat <picture.png>\n");
    return rc;
}
