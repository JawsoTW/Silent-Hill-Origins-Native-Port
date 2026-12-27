/* port 12807: THE DEBUGGER'S BUG TAB (the in-game debugger, port 12800). One button keeps everything about a bug
 * where it is seen, in logs\debugger\ (NN counts up):
 *   bug_NN.png        the game's picture (taken before the debugger draws over it)
 *   bug_NN_spot.txt   where Travis stands (port 12603's spot: "Go back to the last spot" or PS2X_SPOT puts him back)
 *   bug_NN.txt        the note typed, the room, Travis's place and health, the watch list's values, the last 200
 *                     lines of sho_run.log, and a row ready for the bug list (/mnt/project-files/bugs/BUGS.md, port
 *                     12604)
 * and asks the frame recorder (port 12600) for its file of the last frames (logs\rec12600_NN_bug.txt). Plain C. */
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "sho_dbg_12800.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct
{
    char note[160];
    int pending, next, made;
    char status[256];
} B;

static int fileExists(const char *p)
{
    FILE *f = fopen(p, "rb");
    if (!f)
        return 0;
    fclose(f);
    return 1;
}

static void copyTail(FILE *out, const char *path, int lines)
{
    FILE *f = fopen(path, "rb");
    if (!f)
    {
        fprintf(out, "(no %s)\n", path);
        return;
    }
    fseek(f, 0, SEEK_END);
    const long size = ftell(f);
    long from = size > 64 * 1024 ? size - 64 * 1024 : 0;
    fseek(f, from, SEEK_SET);
    char *buf = (char *)malloc(64 * 1024 + 1);
    if (!buf)
    {
        fclose(f);
        return;
    }
    const size_t n = fread(buf, 1, 64 * 1024, f);
    fclose(f);
    buf[n] = 0;
    /* the start of the last `lines` lines */
    int seen = 0;
    size_t start = 0;
    for (size_t i = n; i > 0; --i)
        if (buf[i - 1] == '\n' && i != n && ++seen >= lines)
        {
            start = i;
            break;
        }
    fwrite(buf + start, 1, n - start, out);
    free(buf);
}

static void copyFile(FILE *out, const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f)
    {
        fprintf(out, "(none)\n");
        return;
    }
    char line[512];
    while (fgets(line, sizeof line, f))
        fputs(line, out);
    fclose(f);
}

static void makeReport(void)
{
    const Ps2xDebugHost *h = g_dbgHost12800;
    const char *dir = dbgFolder12800();
    char base[1024], path[1100];
    int n = B.next;
    for (; n < 1000; ++n)
    {
        snprintf(path, sizeof path, "%sbug_%02d.txt", dir, n);
        if (!fileExists(path))
            break;
    }
    B.next = n + 1;
    snprintf(base, sizeof base, "%sbug_%02d", dir, n);
    /* the picture first: nothing of the debugger is drawn yet this frame */
    snprintf(path, sizeof path, "%s.png", base);
    const int shot = h->saveScreenshot ? h->saveScreenshot(path) : 0;
    snprintf(path, sizeof path, "%s_spot.txt", base);
    if (h->spotSave)
        h->spotSave(path);
    if (h->recRequest)
        h->recRequest("bug");
    const char *room = h->currentRoom ? h->currentRoom() : "";
    if (!room || !room[0])
        room = "?";
    snprintf(path, sizeof path, "%s.txt", base);
    FILE *f = fopen(path, "wb");
    if (!f)
    {
        snprintf(B.status, sizeof B.status, "Couldn't write %.200s", path);
        return;
    }
    fprintf(f, "Bug %02d: %s\n", n, B.note[0] ? B.note : "(no note)");
    fprintf(f, "Room: %s\nWindow frame: %llu\n", room, (unsigned long long)dbgWindowFrame12800());
    const uint32_t p = dbgPlayer12801();
    if (p)
    {
        const uint32_t frame = dbgU32(p + 0x40u);
        fprintf(f, "Travis: %08X at %.3f %.3f %.3f, health %.1f of %.1f\n", p, dbgF32(frame + 0x80u), dbgF32(frame + 0x84u), dbgF32(frame + 0x88u),
                dbgF32(p + 0xBDCu), dbgF32(p + 0xBD8u));
    }
    else
        fprintf(f, "Travis: not seen yet\n");
    fprintf(f, "Picture: %s\nSpot: %s_spot.txt\nFrame recorder file: asked for (logs\\rec12600_NN_bug.txt)\n", shot ? "bug png saved" : "not saved", base);
    char wpath[1100];
    snprintf(wpath, sizeof wpath, "%swatch.txt", dir);
    fprintf(f, "\n== watch list (logs\\debugger\\watch.txt) ==\n");
    copyFile(f, wpath);
    fprintf(f, "\n== row for the bug list (bugs/BUGS.md, Open) ==\n| %s | %s, %s | Not proven | open | (owner thread) | bug_%02d spot |\n",
            B.note[0] ? B.note : "(what is wrong)", room, "debugger bug report", n);
    char log[1100];
    snprintf(log, sizeof log, "%ssho_run.log", h->logsDir ? h->logsDir() : "");
    fprintf(f, "\n== last 200 lines of sho_run.log ==\n");
    copyTail(f, log, 200);
    fclose(f);
    ++B.made;
    snprintf(B.status, sizeof B.status, "Saved bug %02d: logs\\debugger\\bug_%02d.txt, .png, _spot.txt", n, n);
    dbgLog12800("port 12807: bug report %02d saved (%s) in %s: %s", n, shot ? "with picture" : "no picture", room, B.note[0] ? B.note : "(no note)");
    B.note[0] = 0;
}

static void onFrame(void)
{
    if (!B.pending)
        return;
    B.pending = 0;
    makeReport();
}

static void drawBug(struct nk_context *c)
{
    const float row = c->style.font->height + 6;
    nk_layout_row_dynamic(c, row, 1);
    nk_label(c, "What's wrong (one line):", NK_TEXT_LEFT);
    nk_layout_row_dynamic(c, row + 6, 1);
    nk_edit_string_zero_terminated(c, NK_EDIT_FIELD, B.note, sizeof B.note, nk_filter_default);
    nk_layout_row_dynamic(c, row * 2, 1);
    if (nk_button_label(c, "Save a bug report"))
        B.pending = 1; /* next frame, before the debugger draws, so the picture is the game's */
    nk_layout_row_dynamic(c, row, 1);
    nk_label(c, B.status[0] ? B.status : "Keeps the picture, Travis's spot, the watch list, the log and the last frames.", NK_TEXT_LEFT);
    nk_labelf(c, NK_TEXT_LEFT, "%d saved this run (logs\\debugger\\)", B.made);
}

static const DbgPanel12800 kBug = {"Bug", drawBug, onFrame, NULL, NULL, NULL};

void dbgInstallBug12807(void) { dbgRegister12800(&kBug); }
