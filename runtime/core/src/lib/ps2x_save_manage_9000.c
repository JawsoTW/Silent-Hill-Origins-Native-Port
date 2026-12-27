/* port 9000 (12-12: "Save delete button and a save name feature and a save copy feature"): delete, name and
 * copy a save from the save / load list. Plain C (12-11: new code in plain C).
 *
 * On a save's line in the save / load list, the options button (Square on a PlayStation pad, X on an Xbox pad, Tab
 * on the keyboard) opens a small menu in the list: Name this save, Copy this save, Delete this save, Back. Keyboard
 * shortcuts: F2 = name, Insert = copy, Delete = delete.
 *   - Delete asks first ("No, keep it" is where the cursor starts). The save is not erased: N.sav (and its name) are
 *     moved into <saves>\deleted\ as N_<date>_<time>.sav, so a save deleted by mistake can be put back by hand.
 *   - Copy makes a new save with the next free number (the same picture, place and time), named as the original.
 *   - Name: type it with the keyboard (letters, digits, space, - . , ' ! ? & ( ); Backspace / Delete erase, Left /
 *     Right move, Enter done, Esc back), or with a controller: Up / Down change the letter under the cursor, Left /
 *     Right move, the options button erases a letter, ACCEPT is done, CANCEL is back. The mouse: click Done / Back.
 *     A named save shows its name on its line instead of the game's text; an empty name goes back to the game's.
 *     Names are kept beside the saves as N.name (one line of text), never inside N.sav.
 * While one of these is up the game gets no button presses (as port 7940's CONTROLS page does), and after it until
 * every button is let go, so the press that closed it never reaches the game's list (a held ACCEPT would load).
 * PS2X_9000_OFF=1: none of it, the list as before. */
#include "ps2x_save_manage_9000.h"

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#define SM_MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#define SM_MKDIR(p) mkdir((p), 0777)
#endif

/* ---- state (the game thread owns it; the mode is read by the pad thread) ---- */
static atomic_int g_mode = SM9000_NONE;
static int g_cursor = 0;               /* the highlighted line in the menu / question */
static char g_name[SM9000_NAME_MAX + 1];
static int g_caret = 0;                /* letter the controller changes (== length: past the end) */
static long long g_repeatAt[4];        /* up, down, left, right */
static atomic_llong g_listSeenMs = 0;
static atomic_uint g_padController = 0, g_padAll = 0;
static atomic_int g_waitRelease = 0;

/* keys typed: one writer (main thread), one reader (game thread) */
#define SM_KEYS 64
static int g_keys[SM_KEYS];
static atomic_uint g_keyHead = 0, g_keyTail = 0;

static void smLog(const char *text)
{
    fprintf(stderr, "[save list] port 9000: %s\n", text);
    fflush(stderr);
}

int sm9000On(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_9000_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
        smLog(s_on ? "name / copy / delete saves in the save list (Square / X / Tab on a save; PS2X_9000_OFF=1: off)"
                   : "off (PS2X_9000_OFF=1): the save list as before");
    }
    return s_on;
}

int sm9000Mode(void) { return atomic_load(&g_mode); }

static void setMode(int mode)
{
    if (mode == SM9000_NONE && atomic_load(&g_mode) != SM9000_NONE)
        atomic_store(&g_waitRelease, 1); /* the press that closed it stays away from the game */
    atomic_store(&g_mode, mode);
}

void sm9000Reset(void)
{
    if (atomic_load(&g_mode) != SM9000_NONE)
        setMode(SM9000_NONE);
    /* the keys typed for an old list are dropped */
    atomic_store(&g_keyTail, atomic_load(&g_keyHead));
}

void sm9000ListSeen(long long nowMs) { atomic_store(&g_listSeenMs, nowMs); }
int sm9000ListOpen(long long nowMs) { return nowMs - atomic_load(&g_listSeenMs) < 500; }
int sm9000Typing(void) { return atomic_load(&g_mode) == SM9000_NAMING; }

void sm9000PushKey(int key)
{
    const unsigned head = atomic_load(&g_keyHead);
    if (head - atomic_load(&g_keyTail) >= SM_KEYS)
        return; /* full: dropped */
    g_keys[head % SM_KEYS] = key;
    atomic_store(&g_keyHead, head + 1);
}

static int popKey(int *key)
{
    const unsigned tail = atomic_load(&g_keyTail);
    if (tail == atomic_load(&g_keyHead))
        return 0;
    *key = g_keys[tail % SM_KEYS];
    atomic_store(&g_keyTail, tail + 1);
    return 1;
}

int sm9000PadRead(unsigned controller, unsigned all, long long nowMs)
{
    atomic_store(&g_padController, controller);
    atomic_store(&g_padAll, all);
    if (!sm9000On())
        return 0;
    /* a mode left up when the list is gone (closed some other way) never keeps the pad: half a second */
    const int listOpen = sm9000ListOpen(nowMs);
    if (atomic_load(&g_mode) != SM9000_NONE)
        return listOpen;
    if (atomic_load(&g_waitRelease))
    {
        if (all == 0 || !listOpen)
            atomic_store(&g_waitRelease, 0);
        else
            return 1;
    }
    return 0;
}
unsigned sm9000PadController(void) { return atomic_load(&g_padController); }
unsigned sm9000PadAll(void) { return atomic_load(&g_padAll); }

/* ---- the name being typed ---- */
static const char kLetters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 -.,'!?&()";

static int allowed(int c)
{
    return c > 0 && c < 127 && strchr(kLetters, c) != NULL;
}

static void insertLetter(int c)
{
    const int n = (int)strlen(g_name);
    if (!allowed(c) || n >= SM9000_NAME_MAX)
        return;
    if (g_caret > n)
        g_caret = n;
    memmove(g_name + g_caret + 1, g_name + g_caret, (size_t)(n - g_caret + 1));
    g_name[g_caret++] = (char)c;
}

static void eraseAt(int at)
{
    const int n = (int)strlen(g_name);
    if (at < 0 || at >= n)
        return;
    memmove(g_name + at, g_name + at + 1, (size_t)(n - at));
}

/* Up / Down on the controller: the letter under the cursor steps through kLetters (past the end: a new letter) */
static void stepLetter(int by)
{
    const int n = (int)strlen(g_name), count = (int)sizeof kLetters - 1;
    if (g_caret >= n)
    {
        if (n >= SM9000_NAME_MAX)
            return;
        g_name[n] = by > 0 ? 'A' : kLetters[count - 1];
        g_name[n + 1] = 0;
        g_caret = n;
        return;
    }
    const char *at = strchr(kLetters, g_name[g_caret]);
    int i = at ? (int)(at - kLetters) : 0;
    i = (i + by + count) % count;
    g_name[g_caret] = kLetters[i];
}

static void trimName(char *out)
{
    /* spaces at either end are dropped */
    const char *s = g_name;
    while (*s == ' ')
        ++s;
    size_t n = strlen(s);
    while (n > 0 && s[n - 1] == ' ')
        --n;
    memcpy(out, s, n);
    out[n] = 0;
}

/* a direction button: once when pressed, then again every 70 ms after 0.4 s held */
static int repeatButton(const Sm9000In *in, unsigned bit, int slot)
{
    if (in->pressed & bit)
    {
        g_repeatAt[slot] = in->nowMs + 400;
        return 1;
    }
    if ((in->held & bit) && in->nowMs >= g_repeatAt[slot])
    {
        g_repeatAt[slot] = in->nowMs + 70;
        return 1;
    }
    return 0;
}

static void startNaming(const Sm9000In *in)
{
    snprintf(g_name, sizeof g_name, "%s", in->name ? in->name : "");
    g_caret = (int)strlen(g_name);
    g_cursor = 0;
    setMode(SM9000_NAMING);
    smLog("naming a save");
}

static void startConfirm(void)
{
    g_cursor = 1; /* "No, keep it" */
    setMode(SM9000_CONFIRM);
}

static void finish(Sm9000Out *out, int action)
{
    out->action = action;
    setMode(SM9000_NONE);
}

void sm9000Tick(const Sm9000In *in, Sm9000Out *out)
{
    out->action = SM9000_ACT_NONE;
    out->name[0] = 0;
    if (!sm9000On())
        return;
    sm9000ListSeen(in->nowMs);
    const int mode = atomic_load(&g_mode);
    int key = 0;

    if (mode == SM9000_NONE)
    {
        /* the keys: only the shortcuts mean anything here */
        int open = 0, shortcut = 0;
        while (popKey(&key))
        {
            if (key == SM9000_K_TAB)
                open = 1;
            else if (key == SM9000_K_F2 || key == SM9000_K_INSERT || key == SM9000_K_DELETE)
                shortcut = key;
        }
        if (in->pressed & SM9000_B_OPTIONS)
            open = 1;
        if (!in->onSave || in->busy)
            return;
        if (shortcut == SM9000_K_F2)
            startNaming(in);
        else if (shortcut == SM9000_K_INSERT)
            out->action = SM9000_ACT_COPY;
        else if (shortcut == SM9000_K_DELETE)
            startConfirm();
        else if (open)
        {
            g_cursor = 0;
            setMode(SM9000_OPTIONS);
        }
        else
            return;
        if (out->action == SM9000_ACT_NONE)
            out->action = SM9000_ACT_SHOW;
        /* a copy from the keyboard: the cursor's save, no menu; the pad waits for the key to be let go */
        if (out->action == SM9000_ACT_COPY)
            atomic_store(&g_waitRelease, 1);
        return;
    }

    if (mode == SM9000_OPTIONS || mode == SM9000_CONFIRM)
    {
        while (popKey(&key))
            ; /* the keys come as pad buttons here (arrows, Enter, Esc) */
        const int first = mode == SM9000_OPTIONS ? 0 : 1, last = mode == SM9000_OPTIONS ? 3 : 2;
        int moved = 0, pick = 0;
        if (in->pressed & SM9000_B_UP)
        {
            g_cursor = g_cursor > first ? g_cursor - 1 : last;
            moved = 1;
        }
        if (in->pressed & SM9000_B_DOWN)
        {
            g_cursor = g_cursor < last ? g_cursor + 1 : first;
            moved = 1;
        }
        if (in->mouseLine >= first && in->mouseLine <= last && in->mouseLine != g_cursor)
        {
            g_cursor = in->mouseLine;
            moved = 1;
        }
        if (in->pressed & SM9000_B_ACCEPT)
            pick = 1;
        if (in->mousePick && in->mouseLine >= first && in->mouseLine <= last)
        {
            g_cursor = in->mouseLine;
            pick = 1;
        }
        if ((in->pressed & SM9000_B_CANCEL) || in->mouseBack || (mode == SM9000_OPTIONS && (in->pressed & SM9000_B_OPTIONS)))
        {
            finish(out, SM9000_ACT_BACK);
            return;
        }
        if (pick && mode == SM9000_OPTIONS)
        {
            if (g_cursor == 0)
                startNaming(in);
            else if (g_cursor == 1)
            {
                finish(out, SM9000_ACT_COPY);
                return;
            }
            else if (g_cursor == 2)
                startConfirm();
            else
            {
                finish(out, SM9000_ACT_BACK);
                return;
            }
            out->action = SM9000_ACT_SHOW;
            return;
        }
        if (pick && mode == SM9000_CONFIRM)
        {
            finish(out, g_cursor == 2 ? SM9000_ACT_DELETE : SM9000_ACT_BACK);
            return;
        }
        if (moved)
            out->action = SM9000_ACT_SHOW;
        return;
    }

    /* SM9000_NAMING */
    {
        char before[SM9000_NAME_MAX + 1];
        const int caretBefore = g_caret;
        memcpy(before, g_name, sizeof g_name);
        int done = 0, back = 0;
        while (!done && !back && popKey(&key))
        {
            const int n = (int)strlen(g_name);
            switch (key)
            {
            case SM9000_K_BACKSPACE:
                if (g_caret > 0)
                    eraseAt(--g_caret);
                break;
            case SM9000_K_DELETE:
                eraseAt(g_caret);
                break;
            case SM9000_K_LEFT:
                if (g_caret > 0)
                    --g_caret;
                break;
            case SM9000_K_RIGHT:
                if (g_caret < n)
                    ++g_caret;
                break;
            case SM9000_K_HOME:
                g_caret = 0;
                break;
            case SM9000_K_END:
                g_caret = n;
                break;
            case SM9000_K_ENTER:
                done = 1;
                break;
            case SM9000_K_ESCAPE:
                back = 1;
                break;
            default:
                if (key > 0)
                    insertLetter(key);
                break;
            }
        }
        if (repeatButton(in, SM9000_B_UP, 0))
            stepLetter(1);
        if (repeatButton(in, SM9000_B_DOWN, 1))
            stepLetter(-1);
        if (repeatButton(in, SM9000_B_LEFT, 2) && g_caret > 0)
            --g_caret;
        if (repeatButton(in, SM9000_B_RIGHT, 3) && g_caret < (int)strlen(g_name))
            ++g_caret;
        if (in->pressed & SM9000_B_OPTIONS) /* erase: the letter under the cursor, or the last one */
        {
            const int n = (int)strlen(g_name);
            if (g_caret < n)
                eraseAt(g_caret);
            else if (n > 0)
                eraseAt(g_caret = n - 1);
        }
        if (in->pressed & SM9000_B_ACCEPT)
            done = 1;
        if (in->pressed & SM9000_B_CANCEL)
            back = 1;
        if (in->mousePick && in->mouseLine == 2)
            done = 1;
        if ((in->mousePick && in->mouseLine == 3) || in->mouseBack)
            back = 1;
        if (back)
        {
            finish(out, SM9000_ACT_BACK);
            return;
        }
        if (done)
        {
            trimName(out->name);
            finish(out, SM9000_ACT_NAME);
            return;
        }
        if (g_caret != caretBefore || strcmp(before, g_name) != 0)
            out->action = SM9000_ACT_SHOW;
    }
}

/* ---- the lines ---- */
/* port 9001 (12-12: "add the buttons to the menu to know what to do there"): a button is shown as the game's own
 * button picture where the font has one (the text code {3}{N}: 1 cross, 2 circle, 6 square), which BUTTON ICONS
 * (AUTO, 7910 / 7911) already draws as the controller's button or the keyboard key bound to it. Triangle has no
 * picture in the font: its name. PS2X_9001_OFF=1: the names only (as 9000) */
static int glyphsOn(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_9001_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
        smLog(s_on ? "port 9001: button pictures in the save list's prompts (PS2X_9001_OFF=1: names)"
                   : "port 9001 off: button names in the prompts");
    }
    return s_on;
}

static const char *faceName(const Sm9000Names *n, int face)
{
    static const char *const ps[4] = {"Cross", "Triangle", "Square", "Circle"};
    static const char *const xb[4] = {"A", "Y", "X", "B"};
    static const char *const glyph[4] = {"\x03\x01", NULL, "\x03\x06", "\x03\x02"};
    if (face < 0 || face > 3)
        return "?";
    if (glyphsOn() && glyph[face])
        return glyph[face];
    return n && n->kind == 2 ? xb[face] : ps[face];
}

static void line(char lines[SM9000_LINES][SM9000_LINE_MAX + 1], int i, const char *text)
{
    if (i >= 0 && i < SM9000_LINES)
        snprintf(lines[i], SM9000_LINE_MAX + 1, "%s", text);
}

/* "<accept> Select   <cancel> Back" */
static void selectBack(const Sm9000Names *names, char lines[SM9000_LINES][SM9000_LINE_MAX + 1], int i, const char *what)
{
    char buf[64];
    if (names && names->keyboardLast && !glyphsOn())
        snprintf(buf, sizeof buf, "Enter: %s   Esc: back", what);
    else
        snprintf(buf, sizeof buf, "%s %s   %s Back", faceName(names, names ? names->acceptFace : 0), what,
                 faceName(names, names ? names->cancelFace : 1));
    line(lines, i, buf);
}

void sm9000Lines(const Sm9000Names *names, char lines[SM9000_LINES][SM9000_LINE_MAX + 1], int *cursor)
{
    char buf[64];
    for (int i = 0; i < SM9000_LINES; ++i)
        lines[i][0] = 0;
    *cursor = g_cursor;
    switch (atomic_load(&g_mode))
    {
    case SM9000_OPTIONS:
        line(lines, 0, "Name this save");
        line(lines, 1, "Copy this save");
        line(lines, 2, "Delete this save");
        line(lines, 3, "Back");
        selectBack(names, lines, 5, "Select");
        break;
    case SM9000_CONFIRM:
        line(lines, 0, "Delete this save?");
        line(lines, 1, "No, keep it");
        line(lines, 2, "Yes, delete it");
        line(lines, 4, "(It is moved to the");
        line(lines, 5, " saves\\deleted folder)");
        selectBack(names, lines, 7, "Select");
        break;
    case SM9000_NAMING:
    {
        const int n = (int)strlen(g_name);
        char shown[SM9000_NAME_MAX + 4];
        if (g_caret >= n)
            snprintf(shown, sizeof shown, "%s_", g_name);
        else
            snprintf(shown, sizeof shown, "%.*s[%c]%s", g_caret, g_name, g_name[g_caret], g_name + g_caret + 1);
        snprintf(buf, sizeof buf, "Name: %s", shown);
        line(lines, 0, buf);
        line(lines, 2, "Done");
        line(lines, 3, "Back");
        if (names && names->keyboardLast)
        {
            /* the keyboard types: its keys, as words (a button picture would show a letter key that types) */
            line(lines, 5, "Type the name");
            line(lines, 6, "Enter: done   Esc: back");
            line(lines, 7, "Backspace: erase");
            line(lines, 8, "Left / Right: move");
        }
        else
        {
            line(lines, 5, "Up / Down: change letter");
            line(lines, 6, "Left / Right: move");
            snprintf(buf, sizeof buf, "%s Erase a letter", faceName(names, names ? names->optionsFace : 2));
            line(lines, 7, buf);
            snprintf(buf, sizeof buf, "%s Done   %s Back", faceName(names, names ? names->acceptFace : 0),
                     faceName(names, names ? names->cancelFace : 1));
            line(lines, 8, buf);
            line(lines, 10, "Or type it on the keyboard");
        }
        *cursor = 0;
        break;
    }
    default:
        *cursor = -1;
        break;
    }
}

void sm9000Hint(const Sm9000Names *names, char *out, int size)
{
    if (size <= 0)
        return;
    out[0] = 0;
    if (!sm9000On() || atomic_load(&g_mode) != SM9000_NONE)
        return;
    /* port 9004 (12-12: "add A/X to confirm and X/Square to pull up edit menu"): ACCEPT and the options button */
    static int s_on9004 = -1;
    if (s_on9004 < 0)
    {
        const char *e = getenv("PS2X_9004_OFF");
        s_on9004 = (e && e[0] == '1') ? 0 : 1;
    }
    if (!glyphsOn() && names && names->keyboardLast)
        snprintf(out, (size_t)size, s_on9004 ? "Enter: Confirm   Tab: Edit" : "Tab: Name, Copy, Delete");
    else if (s_on9004)
        snprintf(out, (size_t)size, "%s Confirm   %s Edit", faceName(names, names ? names->acceptFace : 0),
                 faceName(names, names ? names->optionsFace : 2));
    else
        snprintf(out, (size_t)size, "%s Name, Copy, Delete", faceName(names, names ? names->optionsFace : 2));
}

/* port 13000: the hint's two button sets apart ("<accept> Confirm" and "<options> Edit"), for placing each one
 * (ps2x_save_hint_13000.h); 0 = no two sets (9004 off, or a mode is up) */
int sm9000HintParts(const Sm9000Names *names, char *confirm, char *edit, int size)
{
    if (size <= 0)
        return 0;
    confirm[0] = 0;
    edit[0] = 0;
    char whole[64];
    sm9000Hint(names, whole, (int)sizeof whole);
    const char *e = getenv("PS2X_9004_OFF");
    if (!whole[0] || (e && e[0] == '1'))
        return 0;
    if (!glyphsOn() && names && names->keyboardLast)
    {
        snprintf(confirm, (size_t)size, "Enter: Confirm");
        snprintf(edit, (size_t)size, "Tab: Edit");
    }
    else
    {
        snprintf(confirm, (size_t)size, "%s Confirm", faceName(names, names ? names->acceptFace : 0));
        snprintf(edit, (size_t)size, "%s Edit", faceName(names, names ? names->optionsFace : 2));
    }
    return 1;
}

/* ---- names on disk ---- */
static void namePath(const char *dir, unsigned number, char *out, size_t size)
{
    snprintf(out, size, "%s/%u.name", dir, number);
}

void sm9000NameGet(const char *savesDir, unsigned number, char *out, int size)
{
    char path[1024];
    if (size <= 0)
        return;
    out[0] = 0;
    namePath(savesDir, number, path, sizeof path);
    FILE *f = fopen(path, "rb");
    if (!f)
        return;
    char buf[128] = {0};
    const size_t got = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[got] = 0;
    /* one line; only the letters a name may have */
    int o = 0;
    for (size_t i = 0; i < got && buf[i] && buf[i] != '\r' && buf[i] != '\n' && o < SM9000_NAME_MAX && o < size - 1; ++i)
        if (allowed((unsigned char)buf[i]))
            out[o++] = buf[i];
    out[o] = 0;
}

int sm9000NameSet(const char *savesDir, unsigned number, const char *name)
{
    char path[1024];
    namePath(savesDir, number, path, sizeof path);
    FILE *f = fopen(path, "wb"); /* an empty name: an empty file (the game's text again) */
    if (!f)
        return 0;
    const size_t n = strlen(name);
    const int ok = fwrite(name, 1, n, f) == n;
    fclose(f);
    return ok;
}

int sm9000NameCopy(const char *savesDir, unsigned from, unsigned to)
{
    char name[SM9000_NAME_MAX + 1];
    sm9000NameGet(savesDir, from, name, sizeof name);
    if (!name[0])
        return 1;
    return sm9000NameSet(savesDir, to, name);
}

int sm9000NameBackup(const char *savesDir, unsigned number, const char *stamp)
{
    char from[1024], dir[1024], to[1100];
    namePath(savesDir, number, from, sizeof from);
    FILE *f = fopen(from, "rb");
    if (!f)
        return 1; /* no name */
    fclose(f);
    snprintf(dir, sizeof dir, "%s/deleted", savesDir);
    SM_MKDIR(dir);
    snprintf(to, sizeof to, "%s/%u_%s.name", dir, number, stamp);
    return rename(from, to) == 0;
}

void sm9000Stamp(char *out, int size)
{
    const time_t t = time(NULL);
    const struct tm *tmv = localtime(&t); /* (the game thread only) */
    if (!tmv || strftime(out, (size_t)size, "%Y%m%d_%H%M%S", tmv) == 0)
        snprintf(out, (size_t)size, "%lld", (long long)t);
}
