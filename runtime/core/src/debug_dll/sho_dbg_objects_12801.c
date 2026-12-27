/* port 12801: THE DEBUGGER'S OBJECTS AND TRAVIS TABS (the in-game debugger, port 12800, debug\sho_debug.dll).
 *
 * Objects: every game object alive now. All of them are made by the game objects' base constructor Construct_13C168
 * (obj) and end in their base destructor Destroy_13C210(obj, flags) (the game map: 152 constructors call the first,
 * 148 destructors the second), so the debugger watches those two calls from the start of the game: each object is
 * listed from its construction to its destruction. Its class comes from the class vtable its constructor sets at
 * +0x3C (CLASSES.md), else from the source file of the constructor that called the base one (the call's return
 * address, class_functions.json); neither: "?" with that constructor's name. The base constructor's fields: +0x34
 * and +0x3C the vtables, +0x40 its RenderWare frame (RwFrameDestroy'd by the base destructor), whose world matrix
 * (LTM) rows are at +0x50 right, +0x60 up, +0x70 at, +0x80 position (as RenderWare's camera frame, port 0260).
 * A picked object shows its first 0x100 bytes as words and floats (names for pointers into the game's code / data).
 *
 * Travis: the player object is the first argument of OnPlayerMessage_12E2A0, which the game calls every frame (ports
 * 5542 / 6403 / 12603); health +0xBDC, its maximum +0xBD8 (6403's god mode), his frame +0x40. Spots (port 12603):
 * save where he stands, go back to a saved spot, or move him to a picked object (a spot file with that place; 12603
 * puts him there the game's own way: his frame and SetPosition_129880 for his collision). "Keep health full" sets
 * +0xBDC to +0xBD8 in that per-frame call, as 6403's god mode does. Plain C. */
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sho_dbg_12800.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "sho_dbg_classes_12801.inc"

enum
{
    kMaxObjects = 6144,
    kCtor = 0x13C168u,
    kDtor = 0x13C210u,
    kPlayerMsg = 0x12E2A0u
};

typedef struct
{
    uint32_t obj, site;
    uint64_t born; /* window frame */
} Obj12801;

static struct
{
    Obj12801 list[kMaxObjects];
    int count;
    uint32_t made, ended, lost;
    uint32_t player;
    int keepHealth;
    /* the window's side */
    char filter[48];
    uint32_t picked;
    int markAll, markPicked;
    int spotCount;
    char lastSpot[1024];
    char status[160];
} O;

static const char *classOfSite(uint32_t site)
{
    int lo = 0, hi = (int)(sizeof kClassFiles12801 / sizeof kClassFiles12801[0]) - 1;
    while (lo <= hi)
    {
        const int mid = (lo + hi) / 2;
        if (site < kClassFiles12801[mid].lo)
            hi = mid - 1;
        else if (site >= kClassFiles12801[mid].hi)
            lo = mid + 1;
        else
            return kClassFiles12801[mid].name;
    }
    return NULL;
}

static const char *classOfVtable(uint32_t vt)
{
    int lo = 0, hi = (int)(sizeof kClassVtables12801 / sizeof kClassVtables12801[0]) - 1;
    while (lo <= hi)
    {
        const int mid = (lo + hi) / 2;
        if (vt < kClassVtables12801[mid].vtable)
            hi = mid - 1;
        else if (vt > kClassVtables12801[mid].vtable)
            lo = mid + 1;
        else
            return kClassVtables12801[mid].name;
    }
    return NULL;
}

static uint32_t siteOf(uint32_t obj)
{
    uint32_t site = 0;
    dbgLock12800();
    for (int i = 0; i < O.count; ++i)
        if (O.list[i].obj == obj)
        {
            site = O.list[i].site;
            break;
        }
    dbgUnlock12800();
    return site;
}

static const char *className(uint32_t obj, uint32_t site, char *buf, uint32_t max)
{
    const char *n = classOfVtable(dbgU32(obj + 0x3Cu));
    if (!n)
        n = classOfSite(site);
    if (n)
        return n;
    char fn[96];
    snprintf(buf, max, "?%s", dbgName12800(site, fn, sizeof fn));
    return buf;
}

const char *dbgClassOf12801(uint32_t obj)
{
    static char s_buf[128];
    if (obj && obj == O.player)
        return "CPlayerBehaviour (Travis)";
    return className(obj, siteOf(obj), s_buf, sizeof s_buf);
}

uint32_t dbgPlayer12801(void) { return O.player; }

static int objPos(uint32_t obj, float p[3])
{
    const uint32_t frame = dbgU32(obj + 0x40u);
    if (!dbgPtrOk12800(frame))
        return 0;
    for (int k = 0; k < 3; ++k)
        p[k] = dbgF32(frame + 0x80u + 4u * (uint32_t)k);
    return 1;
}

static void onCall(uint32_t target, uint32_t source, const uint32_t args[8], float f12)
{
    (void)f12;
    const uint32_t obj = args[0];
    if (target == kCtor)
    {
        dbgLock12800();
        int at = -1;
        for (int i = O.count - 1; i >= 0 && i >= O.count - 64; --i)
            if (O.list[i].obj == obj)
                at = i;
        if (at < 0 && O.count < kMaxObjects)
            at = O.count++;
        if (at >= 0)
        {
            O.list[at].obj = obj;
            O.list[at].site = source;
            O.list[at].born = dbgWindowFrame12800();
            ++O.made;
        }
        else
            ++O.lost;
        dbgUnlock12800();
    }
    else if (target == kDtor)
    {
        dbgLock12800();
        for (int i = O.count - 1; i >= 0; --i)
            if (O.list[i].obj == obj)
            {
                O.list[i] = O.list[--O.count];
                ++O.ended;
                break;
            }
        dbgUnlock12800();
        if (obj == O.player)
            O.player = 0;
    }
    else if (target == kPlayerMsg && obj != 0u)
    {
        O.player = obj;
        if (O.keepHealth)
        {
            const float mx = dbgF32(obj + 0xBD8u);
            if (mx > 0.0f && dbgF32(obj + 0xBDCu) < mx)
                dbgWrite12800(obj + 0xBDCu, &mx, 4);
        }
    }
}

static void onStart(void)
{
    dbgWantCall12800(kCtor, 1);
    dbgWantCall12800(kDtor, 1);
    dbgWantCall12800(kPlayerMsg, 1);
    dbgLog12800("port 12801: objects listed from their base constructor 0x13C168 to their base destructor 0x13C210; Travis from 0x12E2A0");
}

static int containsNoCase(const char *s, const char *w)
{
    if (!w[0])
        return 1;
    for (; *s; ++s)
    {
        const char *a = s, *b = w;
        while (*a && *b && ((*a | 32) == (*b | 32)))
            ++a, ++b;
        if (!*b)
            return 1;
    }
    return 0;
}

static void drawDump(struct nk_context *c, uint32_t obj, float row)
{
    char nm[96];
    nk_layout_row_dynamic(c, row, 1);
    for (uint32_t off = 0; off < 0x100u; off += 4u)
    {
        const uint32_t v = dbgU32(obj + off);
        float f;
        memcpy(&f, &v, 4);
        const char *note = "";
        if (off == 0x34u || off == 0x3Cu)
            note = off == 0x3Cu ? "  class vtable" : "  vtable";
        else if (off == 0x40u)
            note = "  RenderWare frame";
        char fl[32] = "";
        if (isfinite(f) && fabsf(f) > 1e-6f && fabsf(f) < 1e7f)
            snprintf(fl, sizeof fl, "%.4g", f);
        dbgName12800(v, nm, sizeof nm);
        nk_labelf(c, NK_TEXT_LEFT, "+0x%03X  %08X  %-10s%s%s", off, v, fl, note, nm);
    }
}

static void drawObjects(struct nk_context *c)
{
    const float row = c->style.font->height + 6;
    nk_layout_row_dynamic(c, row, 1);
    nk_labelf(c, NK_TEXT_LEFT, "%d alive (%u made, %u ended%s)", O.count, O.made, O.ended, O.lost ? ", list full: some missed" : "");
    nk_layout_row_template_begin(c, row + 4);
    nk_layout_row_template_push_static(c, row * 3);
    nk_layout_row_template_push_dynamic(c);
    nk_layout_row_template_push_static(c, row * 6);
    nk_layout_row_template_push_static(c, row * 6);
    nk_layout_row_template_end(c);
    nk_label(c, "Class", NK_TEXT_LEFT);
    nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, O.filter, sizeof O.filter, nk_filter_default);
    nk_checkbox_label(c, "Mark all", &O.markAll);
    nk_checkbox_label(c, "Mark picked", &O.markPicked);
    /* the list (copied under the lock, read without it) */
    static Obj12801 s_copy[kMaxObjects];
    dbgLock12800();
    const int n = O.count;
    memcpy(s_copy, O.list, (size_t)n * sizeof s_copy[0]);
    dbgUnlock12800();
    float tp[3] = {0, 0, 0};
    const int haveT = O.player && objPos(O.player, tp);
    struct nk_rect area = nk_window_get_content_region(c);
    nk_layout_row_dynamic(c, O.picked ? area.h * 0.30f : area.h * 0.62f, 1);
    if (nk_group_begin(c, "objs12801", NK_WINDOW_BORDER))
    {
        nk_layout_row_dynamic(c, row, 1);
        char buf[128];
        int shown = 0;
        for (int i = 0; i < n && shown < 1500; ++i)
        {
            const char *cls = s_copy[i].obj == O.player ? "CPlayerBehaviour (Travis)" : className(s_copy[i].obj, s_copy[i].site, buf, sizeof buf);
            if (!containsNoCase(cls, O.filter))
                continue;
            float p[3];
            char line[256];
            if (objPos(s_copy[i].obj, p))
            {
                const float d = haveT ? sqrtf((p[0] - tp[0]) * (p[0] - tp[0]) + (p[1] - tp[1]) * (p[1] - tp[1]) + (p[2] - tp[2]) * (p[2] - tp[2])) : -1.0f;
                if (d >= 0.0f)
                    snprintf(line, sizeof line, "%-30s %08X  (%.2f %.2f %.2f)  %.1f m", cls, s_copy[i].obj, p[0], p[1], p[2], d);
                else
                    snprintf(line, sizeof line, "%-30s %08X  (%.2f %.2f %.2f)", cls, s_copy[i].obj, p[0], p[1], p[2]);
            }
            else
                snprintf(line, sizeof line, "%-30s %08X  (no frame)", cls, s_copy[i].obj);
            nk_bool sel = O.picked == s_copy[i].obj;
            if (nk_selectable_label(c, line, NK_TEXT_LEFT, &sel))
                O.picked = sel ? s_copy[i].obj : 0u;
            ++shown;
        }
        nk_group_end(c);
    }
    if (O.picked)
    {
        nk_layout_row_dynamic(c, row + 6, 4);
        nk_labelf(c, NK_TEXT_LEFT, "%08X", O.picked);
        if (nk_button_label(c, "Watch position"))
        {
            const uint32_t frame = dbgU32(O.picked + 0x40u);
            if (dbgPtrOk12800(frame))
            {
                char label[96];
                snprintf(label, sizeof label, "%s %08X position", dbgClassOf12801(O.picked), O.picked);
                dbgWatchAdd12803(frame + 0x80u, 3, label);
            }
        }
        if (nk_button_label(c, "Move Travis here"))
        {
            float p[3];
            if (O.player && objPos(O.picked, p) && g_dbgHost12800->spotLoad)
            {
                /* a spot file (port 12603's line) with Travis's own facing and the object's place */
                const uint32_t tf = dbgU32(O.player + 0x40u);
                float m[4][3];
                for (int r = 0; r < 3; ++r)
                    for (int k = 0; k < 3; ++k)
                        m[r][k] = dbgF32(tf + 0x10u + 0x10u * (uint32_t)r + 4u * (uint32_t)k);
                char path[1024];
                snprintf(path, sizeof path, "%smove_travis.txt", dbgFolder12800());
                FILE *f = fopen(path, "wb");
                if (f)
                {
                    const char *room = g_dbgHost12800->currentRoom ? g_dbgHost12800->currentRoom() : "";
                    fprintf(f, "spot room=%s pos %.4f %.4f %.4f right %.5f %.5f %.5f up %.5f %.5f %.5f at %.5f %.5f %.5f health 0\n", room,
                            p[0], p[1], p[2], m[0][0], m[0][1], m[0][2], m[1][0], m[1][1], m[1][2], m[2][0], m[2][1], m[2][2]);
                    fclose(f);
                    g_dbgHost12800->spotLoad(path);
                    if (dbgIsPaused12800())
                        dbgStep12800(4); /* (12603 puts him there in the game's next frame) */
                    dbgLog12800("port 12801: Travis moved to object %08X (%.2f %.2f %.2f)", O.picked, p[0], p[1], p[2]);
                }
            }
        }
        if (nk_button_label(c, "Close"))
            O.picked = 0u;
        nk_layout_row_dynamic(c, area.h * 0.36f, 1);
        if (nk_group_begin(c, "dump12801", NK_WINDOW_BORDER))
        {
            drawDump(c, O.picked, row);
            nk_group_end(c);
        }
    }
}

static void drawTravis(struct nk_context *c)
{
    const float row = c->style.font->height + 6;
    const uint32_t p = O.player;
    nk_layout_row_dynamic(c, row, 1);
    if (!p)
    {
        nk_label(c, "Travis isn't in a room yet (the game hasn't called 0x12E2A0).", NK_TEXT_LEFT);
        return;
    }
    const uint32_t frame = dbgU32(p + 0x40u);
    float m[4][3] = {{0}};
    for (int r = 0; r < 4; ++r)
        for (int k = 0; k < 3; ++k)
            m[r][k] = dbgF32(frame + 0x10u + 0x10u * (uint32_t)r + 4u * (uint32_t)k);
    const float hp = dbgF32(p + 0xBDCu), mx = dbgF32(p + 0xBD8u);
    const char *room = g_dbgHost12800->currentRoom ? g_dbgHost12800->currentRoom() : "";
    nk_labelf(c, NK_TEXT_LEFT, "Player object %08X, frame %08X, room %s", p, frame, room && room[0] ? room : "?");
    nk_labelf(c, NK_TEXT_LEFT, "Position  %.3f  %.3f  %.3f", m[3][0], m[3][1], m[3][2]);
    nk_labelf(c, NK_TEXT_LEFT, "Facing    %.3f  %.3f  %.3f  (%.0f degrees)", m[2][0], m[2][1], m[2][2], atan2f(m[2][0], m[2][2]) * 57.29578f);
    nk_labelf(c, NK_TEXT_LEFT, "Health    %.1f of %.1f", hp, mx);
    nk_layout_row_dynamic(c, row + 6, 3);
    if (nk_button_label(c, "Full health") && mx > 0.0f)
        dbgWrite12800(p + 0xBDCu, &mx, 4);
    nk_checkbox_label(c, "Keep health full", &O.keepHealth);
    if (nk_button_label(c, "Watch health"))
        dbgWatchAdd12803(p + 0xBDCu, 1, "Travis health");
    nk_layout_row_dynamic(c, row, 1);
    nk_label(c, "Spots (port 12603: put back once the camera is in the spot's room)", NK_TEXT_LEFT);
    nk_layout_row_dynamic(c, row + 6, 2);
    if (nk_button_label(c, "Save this spot") && g_dbgHost12800->spotSave)
    {
        snprintf(O.lastSpot, sizeof O.lastSpot, "%sspot_%02d.txt", dbgFolder12800(), O.spotCount++ % 100);
        g_dbgHost12800->spotSave(O.lastSpot);
        if (dbgIsPaused12800())
            dbgStep12800(2);
        snprintf(O.status, sizeof O.status, "saved: %.140s", O.lastSpot);
    }
    if (nk_button_label(c, "Go back to the last spot") && O.lastSpot[0] && g_dbgHost12800->spotLoad)
    {
        g_dbgHost12800->spotLoad(O.lastSpot);
        if (dbgIsPaused12800())
            dbgStep12800(4);
        snprintf(O.status, sizeof O.status, "going back to %.130s", O.lastSpot);
    }
    nk_layout_row_dynamic(c, row, 1);
    if (O.status[0])
        nk_label(c, O.status, NK_TEXT_LEFT);
    nk_label(c, "Player object, first 0x100 bytes:", NK_TEXT_LEFT);
    struct nk_rect area = nk_window_get_content_region(c);
    nk_layout_row_dynamic(c, area.h * 0.45f, 1);
    if (nk_group_begin(c, "travisdump12801", NK_WINDOW_BORDER))
    {
        drawDump(c, p, row);
        nk_group_end(c);
    }
}

static void worldMarks(struct nk_command_buffer *canvas, struct nk_rect screen)
{
    (void)screen;
    if (!O.markAll && !(O.markPicked && O.picked))
        return;
    static Obj12801 s_copy[kMaxObjects];
    dbgLock12800();
    const int n = O.count;
    memcpy(s_copy, O.list, (size_t)n * sizeof s_copy[0]);
    dbgUnlock12800();
    const struct nk_user_font *f = dbgFont12800();
    for (int i = 0; i < n; ++i)
    {
        const uint32_t obj = s_copy[i].obj;
        const int picked = obj == O.picked;
        if (!O.markAll && !picked)
            continue;
        float p[3], sx, sy;
        if (!objPos(obj, p) || !dbgProject12800(p, &sx, &sy))
            continue;
        char buf[128];
        const char *cls = obj == O.player ? "Travis" : className(obj, s_copy[i].site, buf, sizeof buf);
        if (O.markAll && !picked && !containsNoCase(cls, O.filter))
            continue;
        const struct nk_color col = picked ? nk_rgba(255, 220, 60, 255) : nk_rgba(120, 220, 255, 220);
        nk_fill_circle(canvas, nk_rect(sx - 4, sy - 4, 8, 8), col);
        if (f)
            nk_draw_text(canvas, nk_rect(sx + 6, sy - f->height * 0.5f, 400, f->height + 2), cls, (int)strlen(cls), f, nk_rgba(0, 0, 0, 0), col);
    }
}

static const DbgPanel12800 kObjects = {"Objects", drawObjects, NULL, worldMarks, onCall, onStart};
static const DbgPanel12800 kTravis = {"Travis", drawTravis, NULL, NULL, NULL, NULL};

void dbgInstallObjects12801(void)
{
    dbgRegister12800(&kObjects);
    dbgRegister12800(&kTravis);
}
