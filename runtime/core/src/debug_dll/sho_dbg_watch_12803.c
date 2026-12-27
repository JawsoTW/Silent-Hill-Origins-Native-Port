/* port 12803: THE DEBUGGER'S WATCH LIST AND STORY SWITCHES TABS (the in-game debugger, port 12800).
 *
 * Watch: game memory places shown every frame: a word, float, byte or vector (3 floats), by address ("6F89DC"), by
 * a pointer and offset ("*6F89DC+4" = the word at 0x6F89DC, plus 4), or added from another tab ("Watch ..."). Each
 * can be changed (type a value, Set) or frozen (written back every window frame, so the game can't change it). The
 * list is kept in logs\debugger\watch.txt.
 *
 * Story switches: the game's DataTriggers switches (the section of GameData named by the string at 0x6944C0, as
 * CDataTrigger and Level Select (port 0171) use it). The game sets each one with func_001F4BB8(section, name, value);
 * the debugger watches that call, so it learns the section (the first call whose a0 has the section's id at +0x10)
 * and logs every change ("switch doorEyeDoorLocked 1 -> 0" in the tab and sho_run.log). The section's switches are
 * its child nodes (list at +4: link {node +0, next +4}); a node: +0x10 its id = IdHash(name) (func_00197100), +0x14
 * its type (1 = a 4-byte number), +0x18 its value's buffer. Names come from the asset map's flag list (ids that
 * aren't in it show as their id). A type-1 switch can be changed here (best while paused). Plain C. */
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sho_dbg_12800.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sho_dbg_switches_12803.inc"

enum
{
    kMaxWatch = 64,
    kSetSwitch = 0x1F4BB8u,
    kSectionName = 0x6944C0u,
    kMaxChanges = 128
};

typedef struct
{
    char expr[48];
    char label[48];
    int type; /* 0 word, 1 float, 2 byte, 3 vector */
    int freeze;
    uint8_t frozen[12];
    char edit[48];
} Watch12803;

static struct
{
    Watch12803 w[kMaxWatch];
    int count, loaded;
    char addExpr[48];
    int addType;
    /* switches (section and changes come from the game thread: under the lock) */
    uint32_t section, sectionId;
    char change[kMaxChanges][96];
    int changeHead, changeCount;
    char filter[48];
    int onlyKnown;
    char edit[48];
    uint32_t pickedNode;
} S;

static const char *kTypes[] = {"word", "float", "byte", "vector"};
static const int kTypeSize[] = {4, 4, 1, 12};

static uint32_t idHash(const char *s) /* func_00197100 */
{
    uint32_t h = 0;
    for (; *s; ++s)
    {
        const uint32_t c = (uint32_t)(int32_t)(int8_t)((uint8_t)*s & 0xDFu);
        h = ((h * 7u) ^ c) ^ (h >> 29);
    }
    return h;
}

static const char *switchName(uint32_t id, char *buf, size_t max)
{
    int lo = 0, hi = (int)(sizeof kSwitchNames12803 / sizeof kSwitchNames12803[0]) - 1;
    while (lo <= hi)
    {
        const int mid = (lo + hi) / 2;
        if (kSwitchNames12803[mid].id == id)
            return kSwitchNames12803[mid].name;
        if (kSwitchNames12803[mid].id < id)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    snprintf(buf, max, "(id %08X)", id);
    return buf;
}

/* "6F89DC", "0x6F89DC", "*6F89DC+4", "**6F89DC+4+8" is not taken: one pointer step */
static int evalExpr(const char *e, uint32_t *out)
{
    while (*e == ' ')
        ++e;
    const int deref = *e == '*';
    if (deref)
        ++e;
    char *end = NULL;
    uint32_t a = (uint32_t)strtoul(e, &end, 16);
    if (end == e)
        return 0;
    if (deref)
    {
        if (!dbgPtrOk12800(a))
            return 0;
        a = dbgU32(a);
    }
    while (end && *end == ' ')
        ++end;
    if (end && (*end == '+' || *end == '-'))
    {
        const int neg = *end == '-';
        const uint32_t off = (uint32_t)strtoul(end + 1, NULL, 16);
        a = neg ? a - off : a + off;
    }
    *out = a;
    return dbgPtrOk12800(a);
}

static void watchPath(char *out, size_t max) { snprintf(out, max, "%swatch.txt", dbgFolder12800()); }

static void watchSave(void)
{
    char path[1024];
    watchPath(path, sizeof path);
    FILE *f = fopen(path, "wb");
    if (!f)
        return;
    for (int i = 0; i < S.count; ++i)
        fprintf(f, "watch %s %s %s\n", kTypes[S.w[i].type], S.w[i].expr, S.w[i].label);
    fclose(f);
}

static void addWatch(const char *expr, int type, const char *label)
{
    for (int i = 0; i < S.count; ++i)
        if (strcmp(S.w[i].expr, expr) == 0 && S.w[i].type == type)
            return;
    if (S.count >= kMaxWatch)
        return;
    Watch12803 *w = &S.w[S.count++];
    memset(w, 0, sizeof *w);
    snprintf(w->expr, sizeof w->expr, "%s", expr);
    snprintf(w->label, sizeof w->label, "%s", label && label[0] ? label : expr);
    w->type = type >= 0 && type <= 3 ? type : 0;
}

static void watchLoad(void)
{
    S.loaded = 1;
    char path[1024];
    watchPath(path, sizeof path);
    FILE *f = fopen(path, "rb");
    if (!f)
        return;
    char line[256];
    while (fgets(line, sizeof line, f))
    {
        char type[16], expr[48], label[48] = "";
        if (sscanf(line, "watch %15s %47s %47[^\r\n]", type, expr, label) >= 2)
            for (int t = 0; t < 4; ++t)
                if (strcmp(type, kTypes[t]) == 0)
                    addWatch(expr, t, label);
    }
    fclose(f);
}

static void addFromTab(uint32_t addr, int type, const char *label) /* other tabs' "Watch ..." buttons */
{
    if (!S.loaded)
        watchLoad();
    char expr[24];
    snprintf(expr, sizeof expr, "%X", addr);
    addWatch(expr, type, label);
    watchSave();
}

static void valueText(const Watch12803 *w, uint32_t a, char *out, size_t max)
{
    switch (w->type)
    {
    case 1:
        snprintf(out, max, "%.5g", dbgF32(a));
        break;
    case 2:
    {
        uint8_t b = 0;
        dbgRead12800(a, &b, 1);
        snprintf(out, max, "%u (0x%02X)", b, b);
        break;
    }
    case 3:
        snprintf(out, max, "%.4f %.4f %.4f", dbgF32(a), dbgF32(a + 4u), dbgF32(a + 8u));
        break;
    default:
    {
        const uint32_t v = dbgU32(a);
        char name[96];
        dbgName12800(v, name, sizeof name);
        snprintf(out, max, "%08X (%d)%s%s", v, (int32_t)v, name[0] ? " " : "", name);
    }
    }
}

static void setFromText(const Watch12803 *w, uint32_t a, const char *t)
{
    uint8_t buf[12];
    memset(buf, 0, sizeof buf);
    switch (w->type)
    {
    case 1:
    {
        const float f = (float)atof(t);
        memcpy(buf, &f, 4);
        break;
    }
    case 2:
        buf[0] = (uint8_t)strtoul(t, NULL, 0);
        break;
    case 3:
    {
        float v[3] = {0, 0, 0};
        if (sscanf(t, "%f %f %f", &v[0], &v[1], &v[2]) != 3)
            return;
        memcpy(buf, v, 12);
        break;
    }
    default:
    {
        const uint32_t v = (uint32_t)strtoul(t, NULL, 0);
        memcpy(buf, &v, 4);
    }
    }
    dbgWrite12800(a, buf, (uint32_t)kTypeSize[w->type]);
    dbgLog12800("port 12803: set %s (%08X) to %s", w->label, a, t);
}

static void watchFrame(void)
{
    for (int i = 0; i < S.count; ++i)
    {
        uint32_t a;
        if (S.w[i].freeze && evalExpr(S.w[i].expr, &a))
            dbgWrite12800(a, S.w[i].frozen, (uint32_t)kTypeSize[S.w[i].type]);
    }
}

static void drawWatch(struct nk_context *c)
{
    if (!S.loaded)
        watchLoad();
    const float row = c->style.font->height + 6;
    nk_layout_row_template_begin(c, row + 4);
    nk_layout_row_template_push_static(c, row * 4);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_push_static(c, row * 5);
    nk_layout_row_template_push_static(c, row * 4);
    nk_layout_row_template_end(c);
    nk_label(c, "Address", NK_TEXT_LEFT);
    nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, S.addExpr, sizeof S.addExpr, nk_filter_default);
    S.addType = nk_combo(c, kTypes, 4, S.addType, (int)row, nk_vec2(row * 6, row * 6));
    if (nk_button_label(c, "Add") && S.addExpr[0])
    {
        uint32_t a;
        if (evalExpr(S.addExpr, &a))
        {
            addWatch(S.addExpr, S.addType, S.addExpr);
            watchSave();
            S.addExpr[0] = 0;
        }
    }
    nk_layout_row_dynamic(c, row, 1);
    nk_label(c, "Hex address, or *pointer+offset (the word at the pointer, plus the offset).", NK_TEXT_LEFT);
    int removeAt = -1;
    for (int i = 0; i < S.count; ++i)
    {
        Watch12803 *w = &S.w[i];
        uint32_t a = 0;
        const int ok = evalExpr(w->expr, &a);
        char val[160] = "(can't be read)";
        if (ok)
            valueText(w, a, val, sizeof val);
        nk_layout_row_dynamic(c, row, 1);
        nk_labelf(c, NK_TEXT_LEFT, "%s  [%s %s = %08X]  %s", w->label, kTypes[w->type], w->expr, a, val);
        nk_layout_row_template_begin(c, row + 4);
        nk_layout_row_template_push_dynamic(c);
        nk_layout_row_template_push_static(c, row * 3);
        nk_layout_row_template_push_static(c, row * 4);
        nk_layout_row_template_push_static(c, row * 4);
        nk_layout_row_template_end(c);
        nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, w->edit, sizeof w->edit, nk_filter_default);
        if (nk_button_label(c, "Set") && ok && w->edit[0])
            setFromText(w, a, w->edit);
        const int was = w->freeze;
        nk_checkbox_label(c, "Freeze", &w->freeze);
        if (w->freeze && !was)
        {
            if (ok)
                dbgRead12800(a, w->frozen, (uint32_t)kTypeSize[w->type]);
            else
                w->freeze = 0;
        }
        if (nk_button_label(c, "Remove"))
            removeAt = i;
    }
    if (removeAt >= 0)
    {
        memmove(&S.w[removeAt], &S.w[removeAt + 1], sizeof S.w[0] * (size_t)(S.count - removeAt - 1));
        --S.count;
        watchSave();
    }
}

/* ---- story switches ---- */

static void onCall(uint32_t target, uint32_t source, const uint32_t args[8], float f12)
{
    (void)source;
    (void)f12;
    if (target != kSetSwitch)
        return;
    const uint32_t sec = args[0], namePtr = args[1], value = args[2];
    if (!S.sectionId)
    {
        char name[64];
        if (dbgRead12800(kSectionName, name, sizeof name - 1))
        {
            name[sizeof name - 1] = 0;
            S.sectionId = idHash(name);
        }
    }
    if (!dbgPtrOk12800(sec) || dbgU32(sec + 0x10u) != S.sectionId)
        return;
    char key[64] = "";
    if (dbgPtrOk12800(namePtr))
    {
        dbgRead12800(namePtr, key, sizeof key - 1);
        key[sizeof key - 1] = 0;
    }
    /* the value before: the node with that id */
    const uint32_t id = idHash(key);
    int before = -1;
    for (uint32_t link = dbgU32(sec + 4u), n = 0; link && dbgPtrOk12800(link) && n < 4096; link = dbgU32(link + 4u), ++n)
    {
        const uint32_t node = dbgU32(link);
        if (dbgPtrOk12800(node) && dbgU32(node + 0x10u) == id && dbgU32(node + 0x14u) == 1u)
        {
            before = (int)dbgU32(dbgU32(node + 0x18u));
            break;
        }
    }
    dbgLock12800();
    S.section = sec;
    if (before != (int)value)
    {
        char *line = S.change[S.changeHead];
        if (before < 0)
            snprintf(line, sizeof S.change[0], "%s = %d (new)", key, (int)value);
        else
            snprintf(line, sizeof S.change[0], "%s %d -> %d", key, before, (int)value);
        S.changeHead = (S.changeHead + 1) % kMaxChanges;
        if (S.changeCount < kMaxChanges)
            ++S.changeCount;
        dbgUnlock12800();
        dbgLog12800("port 12803: switch %s", line);
        return;
    }
    dbgUnlock12800();
}

static void onStart(void)
{
    dbgSetWatchAdd12800(addFromTab);
    dbgWantCall12800(kSetSwitch, 1);
}

static int containsCaseBlind(const char *hay, const char *needle)
{
    if (!needle[0])
        return 1;
    for (; *hay; ++hay)
    {
        const char *h = hay, *n = needle;
        while (*h && *n && ((*h | 0x20) == (*n | 0x20)))
            ++h, ++n;
        if (!*n)
            return 1;
    }
    return 0;
}

static void drawSwitches(struct nk_context *c)
{
    const float row = c->style.font->height + 6;
    dbgLock12800();
    const uint32_t sec = S.section;
    dbgUnlock12800();
    nk_layout_row_dynamic(c, row, 1);
    if (!sec)
    {
        nk_label(c, "No story switch set yet this run (the list shows once the game sets one: a door, a pickup, a", NK_TEXT_LEFT);
        nk_label(c, "cutscene; or Level Select's start).", NK_TEXT_LEFT);
    }
    nk_layout_row_template_begin(c, row + 4);
    nk_layout_row_template_push_static(c, row * 3);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_push_static(c, row * 7);
    nk_layout_row_template_end(c);
    nk_label(c, "Find", NK_TEXT_LEFT);
    nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, S.filter, sizeof S.filter, nk_filter_default);
    nk_checkbox_label(c, "Named only", &S.onlyKnown);
    /* recent changes */
    nk_layout_row_dynamic(c, row, 1);
    dbgLock12800();
    const int nChanges = S.changeCount;
    nk_labelf(c, NK_TEXT_LEFT, "Changes this run: %d (newest first, last 6 here, all in sho_run.log)", nChanges);
    for (int i = 0; i < nChanges && i < 6; ++i)
        nk_labelf(c, NK_TEXT_LEFT, "  %s", S.change[(S.changeHead - 1 - i + kMaxChanges) % kMaxChanges]);
    dbgUnlock12800();
    if (!sec)
        return;
    /* the picked switch */
    if (S.pickedNode && dbgPtrOk12800(S.pickedNode))
    {
        char buf[32];
        nk_layout_row_template_begin(c, row + 4);
        nk_layout_row_template_push_dynamic(c);
        nk_layout_row_template_push_static(c, row * 6);
        nk_layout_row_template_push_static(c, row * 3);
        nk_layout_row_template_end(c);
        const uint32_t vbuf = dbgU32(S.pickedNode + 0x18u);
        nk_labelf(c, NK_TEXT_LEFT, "%s = %d", switchName(dbgU32(S.pickedNode + 0x10u), buf, sizeof buf), (int)dbgU32(vbuf));
        nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, S.edit, sizeof S.edit, nk_filter_decimal);
        if (nk_button_label(c, "Set") && S.edit[0] && dbgPtrOk12800(vbuf))
        {
            const int32_t v = (int32_t)atoi(S.edit);
            dbgWrite12800(vbuf, &v, 4);
            dbgLog12800("port 12803: switch %s set to %d by hand", switchName(dbgU32(S.pickedNode + 0x10u), buf, sizeof buf), (int)v);
        }
    }
    /* every switch */
    int shown = 0, total = 0;
    nk_layout_row_dynamic(c, row, 2);
    for (uint32_t link = dbgU32(sec + 4u), n = 0; link && dbgPtrOk12800(link) && n < 4096; link = dbgU32(link + 4u), ++n)
    {
        const uint32_t node = dbgU32(link);
        if (!dbgPtrOk12800(node))
            continue;
        ++total;
        char buf[32];
        const uint32_t id = dbgU32(node + 0x10u), type = dbgU32(node + 0x14u);
        const char *name = switchName(id, buf, sizeof buf);
        if (S.onlyKnown && name == buf)
            continue;
        if (!containsCaseBlind(name, S.filter))
            continue;
        char text[160];
        if (type == 1u)
            snprintf(text, sizeof text, "%s = %d", name, (int)dbgU32(dbgU32(node + 0x18u)));
        else
            snprintf(text, sizeof text, "%s (type %u)", name, type);
        if (nk_select_label(c, text, NK_TEXT_LEFT, S.pickedNode == node) && type == 1u)
            S.pickedNode = node;
        ++shown;
    }
    nk_layout_row_dynamic(c, row, 1);
    nk_labelf(c, NK_TEXT_LEFT, "%d of %d switches", shown, total);
}

static const DbgPanel12800 kWatch = {"Watch", drawWatch, watchFrame, NULL, NULL, NULL};
static const DbgPanel12800 kSwitches = {"Story switches", drawSwitches, NULL, NULL, onCall, onStart};

void dbgInstallWatch12803(void)
{
    dbgRegister12800(&kWatch);
    dbgRegister12800(&kSwitches);
}
