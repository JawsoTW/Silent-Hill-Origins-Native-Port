/* ports 12601 / 12602 (12-24: "Do them all", the bug-finding tools): three more jobs for sho_autotest. Plain C.
   Included by sho_autotest.c (it shares its list reader, paths and picture loader).

   sho_autotest fixcheck <list> <dir> <fix checks file> <out dir>                                         (port 12601)
       A check for every confirmed fix, so an old bug that comes back is caught by the next automatic run. Each line
       of the checks file (autotest\fix_checks.txt) is

           <port> <spots> <rule> <text or pictures> | <what the tester saw when it was broken>

       <spots>: * (every spot of the run), a spot id, ids joined by commas, or an id start ending in * (room_ho_*).
       <rule>:
           ANY <text>        at least one of the spots logged a line with <text> (any case): the fix's code ran
           ALL <text>        every one of the spots did
           NONE <text>       none of them did (a line the bug itself leaves, e.g. "loading screen not seen")
           MAX <n> <text>    no spot logged it more than n times
           SAME <a> <b> <p>  in each spot, the pictures <id>_<a>.png and <id>_<b>.png (a name "-" = <id>.png) differ
                             in at most p percent of their cells (the compare's cells)
           DIFFER <a> <b> <p> ... in more than p percent of them
       A text rule looks in the spot's log (<id>.log). Port 12605: a text that starts with in:<ending> looks in the
       spot's file <id><ending> instead, e.g. "NONE in:_drawdiff.txt b left less" (the split check's draw lists).
       sho_autotest fixcheck ... [out name]: the report's name (default fixcheck, port 12605).
       Writes <out dir>\fixcheck.txt: PASS, FAIL (the spots and the first line or the picture numbers) or NOT RUN (none
       of its spots were in this run), worst first, and the count on the console.

   sho_autotest drawdiff <a draws.txt> <b draws.txt> <out.txt>                                          (port 12602)
       Two renderers' draw checks of the same spot (the "drawcheck" script step: every draw of one frame with the
       pixels it changed). The two lists are lined up draw by draw (by mode, vertex count and first texture, which are
       the same on every renderer), then the report lists: draws only one renderer made, and draws both made where one
       renderer changed pixels and the other none (or far fewer): the draw that went missing, went see-through or drew
       somewhere else. Program, blend, depth and cull differences of lined-up draws are listed too.

   sho_autotest split <a.png> <b.png> <out.png>                                                          (port 12602)
       One picture: the left half from a, the right half from b (b scaled to a's size), with a line between: the old
       2136-style split view, for two renderers' pictures of the same spot. */

/* ---- fixcheck ---- */

#define MAX_FIXES 512

typedef struct
{
    char port[16], spots[256], rule[12], text[400], what[400];
    char a[64], b[64];
    char file[64]; /* port 12605: the spot's file ending to look in (empty: ".log") */
    int n;
    double p;
    int state; /* 0 not run, 1 pass, 2 fail */
    int ran;   /* spots of this run it looked at */
    char why[600];
} Fix;

static int spotMatches(const char *want, const char *id)
{
    const char *p = want;
    while (*p)
    {
        const char *e = strchr(p, ',');
        const size_t len = e ? (size_t)(e - p) : strlen(p);
        if (len == 1 && p[0] == '*')
            return 1;
        if (len > 1 && p[len - 1] == '*' && strncmp(p, id, len - 1) == 0)
            return 1;
        if (len > 0 && strlen(id) == len && strncmp(p, id, len) == 0)
            return 1;
        if (!e)
            break;
        p = e + 1;
    }
    return 0;
}

static char *nextWord(char **p)
{
    char *s = *p, *e;
    while (*s && isspace((unsigned char)*s))
        ++s;
    if (!*s)
        return NULL;
    e = s;
    while (*e && !isspace((unsigned char)*e))
        ++e;
    if (*e)
        *e++ = 0;
    *p = e;
    return s;
}

static void trimEnd(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1]))
        s[--n] = 0;
}

static int readFixes(const char *path, Fix *fx, int max)
{
    FILE *f = fopen(path, "r");
    char line[1024];
    int n = 0;
    if (!f)
    {
        fprintf(stderr, "sho_autotest: can't read the fix checks %s\n", path);
        return -1;
    }
    while (n < max && fgets(line, sizeof line, f))
    {
        char *p = line, *w, *bar;
        Fix *x = &fx[n];
        memset(x, 0, sizeof *x);
        trimEnd(line);
        while (*p && isspace((unsigned char)*p))
            ++p;
        if (!*p || *p == '#')
            continue;
        bar = strchr(p, '|');
        if (bar)
        {
            *bar = 0;
            snprintf(x->what, sizeof x->what, "%s", bar + 1 + (bar[1] == ' '));
        }
        trimEnd(p);
        if (!(w = nextWord(&p)))
            continue;
        snprintf(x->port, sizeof x->port, "%s", w);
        if (!(w = nextWord(&p)))
            continue;
        snprintf(x->spots, sizeof x->spots, "%s", w);
        if (!(w = nextWord(&p)))
            continue;
        snprintf(x->rule, sizeof x->rule, "%s", w);
        for (char *c = x->rule; *c; ++c)
            *c = (char)toupper((unsigned char)*c);
        if (strcmp(x->rule, "MAX") == 0)
        {
            if (!(w = nextWord(&p)))
                continue;
            x->n = atoi(w);
        }
        if (strcmp(x->rule, "SAME") == 0 || strcmp(x->rule, "DIFFER") == 0)
        {
            char *a = nextWord(&p), *b = a ? nextWord(&p) : NULL, *c = b ? nextWord(&p) : NULL;
            if (!c)
            {
                fprintf(stderr, "sho_autotest: fix check %s: %s needs <a> <b> <percent>\n", x->port, x->rule);
                continue;
            }
            snprintf(x->a, sizeof x->a, "%s", a);
            snprintf(x->b, sizeof x->b, "%s", b);
            x->p = atof(c);
        }
        else
        {
            while (*p && isspace((unsigned char)*p))
                ++p;
            if (strncmp(p, "in:", 3) == 0) /* port 12605: another file of the spot */
            {
                char *q = p + 3;
                char *e = q;
                while (*e && !isspace((unsigned char)*e))
                    ++e;
                snprintf(x->file, sizeof x->file, "%.*s", (int)(e - q), q);
                p = e;
                while (*p && isspace((unsigned char)*p))
                    ++p;
            }
            snprintf(x->text, sizeof x->text, "%s", p);
            lower(x->text);
            if (!x->text[0] || !(strcmp(x->rule, "ANY") == 0 || strcmp(x->rule, "ALL") == 0 || strcmp(x->rule, "NONE") == 0 ||
                                 strcmp(x->rule, "MAX") == 0))
            {
                fprintf(stderr, "sho_autotest: fix check %s: unknown rule %s (ANY, ALL, NONE, MAX, SAME, DIFFER)\n", x->port, x->rule);
                continue;
            }
        }
        ++n;
    }
    fclose(f);
    return n;
}

/* how many lines of the log have text (lower case); the first one into first (-1: no log) */
static int countInLog(const char *log, const char *text, char *first, size_t firstN)
{
    static char line[LINE_MAX_11002], low[LINE_MAX_11002];
    FILE *f = fopen(log, "r");
    int count = 0;
    if (first && firstN)
        first[0] = 0;
    if (!f)
        return -1;
    while (fgets(line, sizeof line, f))
    {
        snprintf(low, sizeof low, "%s", line);
        lower(low);
        if (strstr(low, text))
        {
            if (count++ == 0 && first && firstN)
            {
                snprintf(first, firstN, "%s", line);
                trimEnd(first);
            }
        }
    }
    fclose(f);
    return count;
}

/* the percent of compare cells that differ between two pictures (-1: one is missing) */
static double pictureDiff(const char *pa, const char *pb)
{
    double want = aspectOf(pb);
    int okA = 0, okB = 0, cx, cy, differ = 0;
    unsigned char *a, *b;
    if (aspectOf(pa) > 0.0 && (want <= 0.0 || aspectOf(pa) < want))
        want = aspectOf(pa);
    a = loadWork(pa, want, &okA);
    b = loadWork(pb, want, &okB);
    if (!okA || !okB)
    {
        free(a);
        free(b);
        return -1.0;
    }
    soften(a);
    soften(b);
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
            if (d / (double)(cw * ch) > CELL_LIMIT)
                ++differ;
        }
    free(a);
    free(b);
    return 100.0 * differ / (CELLS_X * CELLS_Y);
}

static void shotPath(char *out, size_t n, const char *dir, const char *id, const char *name)
{
    char suffix[96];
    if (strcmp(name, "-") == 0)
        snprintf(suffix, sizeof suffix, ".png");
    else
        snprintf(suffix, sizeof suffix, "_%s.png", name);
    joinPath(out, n, dir, id, suffix);
}

static void addWhy(Fix *x, const char *fmt, const char *a, const char *b)
{
    const size_t len = strlen(x->why);
    if (len + 8 >= sizeof x->why)
        return;
    snprintf(x->why + len, sizeof x->why - len, fmt, a, b);
}

static int byFixState(const void *a, const void *b)
{
    const Fix *x = (const Fix *)a, *y = (const Fix *)b;
    const int rx = x->state == 2 ? 0 : x->state == 0 ? 1 : 2, ry = y->state == 2 ? 0 : y->state == 0 ? 1 : 2;
    return rx - ry;
}

static int fixcheck(int argc, char **argv)
{
    static Spot spots[MAX_SPOTS];
    static Fix fx[MAX_FIXES];
    const char *dir, *outDir;
    int n, nf, i, k, fails = 0, passes = 0, notRun = 0;
    char path[1024];
    FILE *out;
    if (argc < 6)
        return 2;
    dir = argv[3];
    outDir = argv[5];
    n = readList(argv[2], spots, MAX_SPOTS, 0);
    nf = readFixes(argv[4], fx, MAX_FIXES);
    if (n < 0 || nf < 0)
        return 2;
    for (k = 0; k < nf; ++k)
    {
        Fix *x = &fx[k];
        int any = 0, all = 1;
        char firstAny[300] = "";
        for (i = 0; i < n; ++i)
        {
            char log[1024], first[300];
            int c;
            if (!spotMatches(x->spots, spots[i].id))
                continue;
            if (x->a[0]) /* SAME / DIFFER: two pictures of the spot */
            {
                char pa[1024], pb[1024], num[64];
                double d;
                shotPath(pa, sizeof pa, dir, spots[i].id, x->a);
                shotPath(pb, sizeof pb, dir, spots[i].id, x->b);
                d = pictureDiff(pa, pb);
                if (d < 0.0)
                    continue; /* (not taken this run) */
                ++x->ran;
                snprintf(num, sizeof num, "%.1f%%", d);
                if ((x->rule[0] == 'S' && d > x->p) || (x->rule[0] == 'D' && d <= x->p))
                {
                    x->state = 2;
                    addWhy(x, "%s: %s of the cells differ; ", spots[i].id, num);
                }
                continue;
            }
            joinPath(log, sizeof log, dir, spots[i].id, x->file[0] ? x->file : ".log");
            c = countInLog(log, x->text, first, sizeof first);
            if (c < 0)
                continue; /* (no log: the spot didn't run) */
            ++x->ran;
            if (c > 0 && !firstAny[0])
                snprintf(firstAny, sizeof firstAny, "%s", first);
            any |= c > 0;
            all &= c > 0;
            if (strcmp(x->rule, "NONE") == 0 && c > 0)
            {
                x->state = 2;
                addWhy(x, "%s: \"%s\"; ", spots[i].id, first);
            }
            else if (strcmp(x->rule, "MAX") == 0 && c > x->n)
            {
                char num[32];
                snprintf(num, sizeof num, "%d", c);
                x->state = 2;
                addWhy(x, "%s: %s times; ", spots[i].id, num);
            }
            else if (strcmp(x->rule, "ALL") == 0 && c == 0)
            {
                x->state = 2;
                addWhy(x, "%s: not logged%s; ", spots[i].id, "");
            }
        }
        if (x->ran == 0)
            x->state = 0;
        else if (strcmp(x->rule, "ANY") == 0)
        {
            x->state = any ? 1 : 2;
            if (!any)
                addWhy(x, "none of the %s spot(s) logged it%s", "matching", "");
            else
                addWhy(x, "e.g. \"%s\"%s", firstAny, "");
        }
        else if (x->state != 2)
            x->state = 1;
        (void)all;
        fails += x->state == 2;
        passes += x->state == 1;
        notRun += x->state == 0;
    }
    qsort(fx, (size_t)nf, sizeof fx[0], byFixState);
    joinPath(path, sizeof path, outDir, argc >= 7 && argv[6][0] ? argv[6] : "fixcheck", ".txt");
    out = fopen(path, "w");
    if (!out)
    {
        fprintf(stderr, "sho_autotest: can't write %s\n", path);
        return 2;
    }
    fprintf(out, "fix checks (port 12601): %d FAIL, %d PASS, %d NOT RUN (its spots weren't in this run), from %s\n"
                 "A FAIL means a fix that was confirmed working looks broken again: what it guards is after the |.\n\n",
            fails, passes, notRun, argv[4]);
    for (k = 0; k < nf; ++k)
    {
        const Fix *x = &fx[k];
        if (x->a[0])
            fprintf(out, "%-8s port %-6s %-6s pictures %s and %s (%.0f%%)  [spots %s]\n", x->state == 2 ? "FAIL" : x->state == 1 ? "PASS" : "NOT RUN",
                    x->port, x->rule, x->a, x->b, x->p, x->spots);
        else
            fprintf(out, "%-8s port %-6s %-6s \"%s\"%s%s  [spots %s]\n", x->state == 2 ? "FAIL" : x->state == 1 ? "PASS" : "NOT RUN", x->port, x->rule,
                    x->text, x->file[0] ? " in " : "", x->file, x->spots);
        if (x->what[0])
            fprintf(out, "         | %s\n", x->what);
        if (x->why[0] && x->state != 0)
            fprintf(out, "         %s\n", x->why);
    }
    fclose(out);
    printf("fix checks: %d FAIL, %d PASS, %d NOT RUN (%s)\n", fails, passes, notRun, path);
    return 0;
}

/* ---- fixseed (port 12601) ----
   sho_autotest fixseed <list> <dir> <confirmed fixes file> <out file>
       From a real run (its spot logs), the fix checks to start from: for each confirmed fix (a line "<port> <what it
       fixed>") the log line its code writes ("port NNNN" in it) in the most spots, cut before its first number so it
       matches every run, as "<port> * ANY <text> | <what it fixed>"; a fix that wrote nothing in this run is listed as
       a comment (it needs a spot or a check of its own). Read the result, then copy the lines worth keeping into
       fix_checks.txt. */

#define SEED_TEXTS 8

typedef struct
{
    char port[16], what[300];
    char text[SEED_TEXTS][120];
    int spots[SEED_TEXTS], lastSpot[SEED_TEXTS];
    int nText;
} Seed;

/* the line's words from "port NNNN" on, cut before the first digit after it (or 110 characters), lower case */
static void seedText(const char *at, char *out, size_t n)
{
    size_t i = 0, k = 0;
    while (at[k] && !isdigit((unsigned char)at[k])) /* "port " */
        ++k;
    while (isdigit((unsigned char)at[k]) || isalpha((unsigned char)at[k])) /* the number (and a letter: 9999d) */
        ++k;
    for (i = 0; i < k && i + 1 < n; ++i)
        out[i] = at[i];
    for (; at[k] && i + 1 < n && i < 110; ++k)
    {
        const unsigned char c = (unsigned char)at[k];
        if (isdigit(c) || c == '\n' || c == '\r' || c == '(' || c == '"' || c == '\'')
            break;
        out[i++] = (char)c;
    }
    while (i > 0 && (isspace((unsigned char)out[i - 1]) || out[i - 1] == ':' || out[i - 1] == ',' || out[i - 1] == '='))
        --i;
    out[i] = 0;
    lower(out);
}

static int fixseed(int argc, char **argv)
{
    static Spot spots[MAX_SPOTS];
    static Seed seeds[MAX_FIXES];
    static char line[LINE_MAX_11002];
    int n, ns = 0, i, k, found = 0;
    FILE *f, *out;
    if (argc < 6)
        return 2;
    n = readList(argv[2], spots, MAX_SPOTS, 0);
    if (n < 0)
        return 2;
    f = fopen(argv[4], "r");
    if (!f)
    {
        fprintf(stderr, "sho_autotest: can't read %s\n", argv[4]);
        return 2;
    }
    while (ns < MAX_FIXES && fgets(line, sizeof line, f))
    {
        char *p = line, *w;
        trimEnd(line);
        if (line[0] == '#' || !(w = nextWord(&p)))
            continue;
        memset(&seeds[ns], 0, sizeof seeds[ns]);
        snprintf(seeds[ns].port, sizeof seeds[ns].port, "%s", w);
        while (*p && isspace((unsigned char)*p))
            ++p;
        snprintf(seeds[ns].what, sizeof seeds[ns].what, "%s", p);
        for (k = 0; k < SEED_TEXTS; ++k)
            seeds[ns].lastSpot[k] = -1;
        ++ns;
    }
    fclose(f);
    for (i = 0; i < n; ++i)
    {
        char log[1024];
        joinPath(log, sizeof log, argv[3], spots[i].id, ".log");
        f = fopen(log, "r");
        if (!f)
            continue;
        while (fgets(line, sizeof line, f))
        {
            const char *at = line;
            while ((at = strstr(at, "port ")) != NULL)
            {
                const char *num = at + 5;
                size_t len = 0;
                while (isalnum((unsigned char)num[len]))
                    ++len;
                for (k = 0; k < ns; ++k)
                {
                    Seed *x = &seeds[k];
                    if (strlen(x->port) == len && strncmp(num, x->port, len) == 0)
                    {
                        char t[120];
                        int j;
                        seedText(at, t, sizeof t);
                        for (j = 0; j < x->nText && strcmp(x->text[j], t) != 0; ++j)
                            ;
                        if (j == x->nText && x->nText < SEED_TEXTS)
                            snprintf(x->text[x->nText++], sizeof x->text[0], "%s", t);
                        if (j < x->nText && x->lastSpot[j] != i)
                        {
                            x->lastSpot[j] = i;
                            ++x->spots[j];
                        }
                        break;
                    }
                }
                at += 5;
            }
        }
        fclose(f);
    }
    out = fopen(argv[5], "w");
    if (!out)
        return 2;
    fprintf(out, "# port 12601: fix checks seeded from %s (%d spots): <port> <spots> ANY <log text> | <what it fixed>\n"
                 "# each fix's line that the most spots logged; check them, then copy the good ones into fix_checks.txt\n\n",
            argv[3], n);
    for (k = 0; k < ns; ++k)
    {
        const Seed *x = &seeds[k];
        int best = -1, j;
        for (j = 0; j < x->nText; ++j)
            if (best < 0 || x->spots[j] > x->spots[best])
                best = j;
        if (best >= 0 && strlen(x->text[best]) > 12)
        {
            ++found;
            fprintf(out, "%s %s ANY %s | %s   (%d of %d spots)\n", x->port, "*", x->text[best], x->what, x->spots[best], n);
        }
        else
            fprintf(out, "# %s: no log line in this run | %s\n", x->port, x->what);
    }
    fclose(out);
    printf("fix seed: %d of %d fixes logged a line (%s)\n", found, ns, argv[5]);
    return 0;
}

/* ---- drawdiff ---- */

#define MAX_DRAWS 4096

typedef struct
{
    int index;
    char prog[16], mode[20], tex[16], state[160];
    unsigned count;
    long changed; /* -1 not checked */
} DrawLine;

static int readDraws(const char *path, DrawLine *d, int max, char *head, size_t headN)
{
    FILE *f = fopen(path, "r");
    char line[1024];
    int n = 0;
    if (head && headN)
        head[0] = 0;
    if (!f)
    {
        fprintf(stderr, "sho_autotest: can't read the draw check %s\n", path);
        return -1;
    }
    while (n < max && fgets(line, sizeof line, f))
    {
        DrawLine *x = &d[n];
        char *p, *c;
        unsigned target;
        trimEnd(line);
        if (strncmp(line, "port 12602", 10) == 0 && head)
        {
            snprintf(head, headN, "%s", line);
            continue;
        }
        p = line;
        while (*p == ' ')
            ++p;
        if (*p != '#')
            continue;
        memset(x, 0, sizeof *x);
        if (sscanf(p, "#%d target %u program %15s %19s %u tex %15s", &x->index, &target, x->prog, x->mode, &x->count, x->tex) != 6)
            continue;
        x->changed = -1;
        if ((c = strstr(p, "changed ")) != NULL)
            x->changed = atol(c + 8);
        if ((c = strstr(p, "blend ")) != NULL)
        {
            char *e = strstr(c, "  changed");
            const size_t len = e ? (size_t)(e - c) : strlen(c);
            snprintf(x->state, sizeof x->state, "%.*s", (int)(len < sizeof x->state ? len : sizeof x->state - 1), c);
        }
        ++n;
    }
    fclose(f);
    return n;
}

static int sameDraw(const DrawLine *a, const DrawLine *b)
{
    return a->count == b->count && strcmp(a->mode, b->mode) == 0 && strcmp(a->tex, b->tex) == 0;
}

/* port 12610: a renderer that has no program key for a draw writes "program 0" (DX9's fixed path, draws made before
   the key is known); "0" against any key isn't counted as another state. PS2X_12610_OFF=1: counted as before */
static int sameProg(const char *a, const char *b)
{
    static int off = -1;
    if (off < 0)
    {
        const char *e = getenv("PS2X_12610_OFF");
        off = e && *e == '1';
    }
    if (!off && (strcmp(a, "0") == 0 || strcmp(b, "0") == 0))
        return 1;
    return strcmp(a, b) == 0;
}

static int drawdiff(int argc, char **argv)
{
    static DrawLine a[MAX_DRAWS], b[MAX_DRAWS];
    static char headA[400], headB[400];
    int na, nb, i, j, onlyA = 0, onlyB = 0, lost = 0, other = 0;
    unsigned short *lcs;
    FILE *out;
    if (argc < 5)
        return 2;
    na = readDraws(argv[2], a, MAX_DRAWS, headA, sizeof headA);
    nb = readDraws(argv[3], b, MAX_DRAWS, headB, sizeof headB);
    if (na < 0 || nb < 0)
        return 2;
    out = fopen(argv[4], "w");
    if (!out)
    {
        fprintf(stderr, "sho_autotest: can't write %s\n", argv[4]);
        return 2;
    }
    /* line the two lists up: the longest run of the same draws in the same order */
    lcs = (unsigned short *)calloc((size_t)(na + 1) * (size_t)(nb + 1), sizeof *lcs);
    if (!lcs)
    {
        fclose(out);
        return 2;
    }
#define L(i, j) lcs[(size_t)(i) * (size_t)(nb + 1) + (size_t)(j)]
    for (i = na - 1; i >= 0; --i)
        for (j = nb - 1; j >= 0; --j)
            L(i, j) = sameDraw(&a[i], &b[j]) ? (unsigned short)(L(i + 1, j + 1) + 1)
                                              : (L(i + 1, j) > L(i, j + 1) ? L(i + 1, j) : L(i, j + 1));
    fprintf(out, "draw diff (port 12602): the same frame's draws on two renderers, lined up by mode, vertex count and first texture\n"
                 "A: %s\n   %s\nB: %s\n   %s\n%d and %d draws, %d lined up\n\n",
            argv[2], headA, argv[3], headB, na, nb, (int)L(0, 0));
    fprintf(out, "Lined-up draws where one renderer left (almost) nothing on the picture and the other didn't, or the state differs:\n");
    i = j = 0;
    while (i < na || j < nb)
    {
        if (i < na && j < nb && sameDraw(&a[i], &b[j]))
        {
            const long ca = a[i].changed, cb = b[j].changed;
            int flag = 0;
            if (ca >= 0 && cb >= 0)
            {
                const long hi = ca > cb ? ca : cb, lo = ca > cb ? cb : ca;
                if (hi >= 64 && lo * 4 < hi)
                    flag = 1; /* one changed pixels, the other none or under a quarter of them */
            }
            if (flag)
            {
                ++lost;
                fprintf(out, "  A #%-4d / B #%-4d %-14s %6u  tex %s  changed A %ld px, B %ld px  <== %s\n", a[i].index, b[j].index, a[i].mode, a[i].count,
                        a[i].tex, ca, cb, ca < cb ? "A LEFT LESS" : "B LEFT LESS");
                fprintf(out, "      A program %s %s\n      B program %s %s\n", a[i].prog, a[i].state, b[j].prog, b[j].state);
            }
            else if (strcmp(a[i].state, b[j].state) != 0 || !sameProg(a[i].prog, b[j].prog))
            {
                ++other;
                fprintf(out, "  A #%-4d / B #%-4d %-14s %6u  tex %s  state differs (changed A %ld, B %ld px)\n      A program %s %s\n      B program %s %s\n",
                        a[i].index, b[j].index, a[i].mode, a[i].count, a[i].tex, ca, cb, a[i].prog, a[i].state, b[j].prog, b[j].state);
            }
            ++i;
            ++j;
        }
        else if (j >= nb || (i < na && L(i + 1, j) >= L(i, j + 1)))
        {
            ++onlyA;
            fprintf(out, "  A #%-4d only on A: %-14s %6u  tex %s  program %s  changed %ld px\n", a[i].index, a[i].mode, a[i].count, a[i].tex, a[i].prog,
                    a[i].changed);
            ++i;
        }
        else
        {
            ++onlyB;
            fprintf(out, "  B #%-4d only on B: %-14s %6u  tex %s  program %s  changed %ld px\n", b[j].index, b[j].mode, b[j].count, b[j].tex, b[j].prog,
                    b[j].changed);
            ++j;
        }
    }
#undef L
    fprintf(out, "\n%d draws left less on one renderer, %d with another state, %d only on A, %d only on B\n", lost, other, onlyA, onlyB);
    fclose(out);
    free(lcs);
    printf("draw diff: %d left less on one renderer, %d other state, %d only on A, %d only on B (%s)\n", lost, other, onlyA, onlyB, argv[4]);
    return 0;
}

/* ---- split ---- */

static int split(int argc, char **argv)
{
    int wa, ha, ca, wb, hb, cb, x, y;
    unsigned char *a, *b, *o;
    if (argc < 5)
        return 2;
    a = stbi_load(argv[2], &wa, &ha, &ca, 3);
    b = stbi_load(argv[3], &wb, &hb, &cb, 3);
    if (!a || !b)
    {
        fprintf(stderr, "sho_autotest: can't read %s\n", !a ? argv[2] : argv[3]);
        stbi_image_free(a);
        stbi_image_free(b);
        return 2;
    }
    o = (unsigned char *)malloc((size_t)wa * (size_t)ha * 3u);
    if (!o)
        return 2;
    for (y = 0; y < ha; ++y)
        for (x = 0; x < wa; ++x)
        {
            unsigned char *d = o + ((size_t)y * wa + x) * 3;
            if (x == wa / 2 || x == wa / 2 - 1)
                d[0] = 255, d[1] = 255, d[2] = 0; /* the line between */
            else if (x < wa / 2)
                memcpy(d, a + ((size_t)y * wa + x) * 3, 3);
            else
            {
                const int sx = (int)((long long)x * wb / wa), sy = (int)((long long)y * hb / ha);
                memcpy(d, b + ((size_t)sy * wb + sx) * 3, 3);
            }
        }
    stbi_write_png(argv[4], wa, ha, 3, o, wa * 3);
    free(o);
    stbi_image_free(a);
    stbi_image_free(b);
    printf("split: %s (left %s, right %s)\n", argv[4], argv[2], argv[3]);
    return 0;
}

/* ---- flat (port 12608) ----
   sho_autotest flat <picture.png>: how flat a picture is, for "the whole screen is one colour with fine grain" (the PSP
   elevator, 12-25). One line: the mean colour, the average distance of a pixel from it (0-441), the part of the
   pixels within 24 of it, and FLAT when 90 % or more are (a real room has far fewer). */
static int flat(int argc, char **argv)
{
    int w = 0, h = 0, c = 0;
    unsigned char *px;
    double sum[3] = {0.0, 0.0, 0.0}, mean[3], dist = 0.0;
    long near = 0, n, i;
    if (argc < 3)
        return 2;
    px = stbi_load(argv[2], &w, &h, &c, 3);
    if (!px)
    {
        printf("flat: %s: can't read it\n", argv[2]);
        return 1;
    }
    n = (long)w * (long)h;
    for (i = 0; i < n; ++i)
        for (c = 0; c < 3; ++c)
            sum[c] += px[i * 3 + c];
    for (c = 0; c < 3; ++c)
        mean[c] = sum[c] / (double)(n > 0 ? n : 1);
    for (i = 0; i < n; ++i)
    {
        double d = 0.0;
        for (c = 0; c < 3; ++c)
        {
            const double e = px[i * 3 + c] - mean[c];
            d += e * e;
        }
        d = sqrt(d);
        dist += d;
        near += d <= 24.0;
    }
    stbi_image_free(px);
    {
        const double part = 100.0 * (double)near / (double)(n > 0 ? n : 1);
        printf("flat: %s: %dx%d, mean colour %.0f %.0f %.0f, average distance %.1f, %.1f%% within 24 of it%s\n", argv[2], w, h,
               mean[0], mean[1], mean[2], dist / (double)(n > 0 ? n : 1), part, part >= 90.0 ? "  FLAT" : "");
    }
    return 0;
}
