/* port 13200 (12-19 5:43 AM CT, "test physical-disc reads"; started 12-24): the game read straight from a PS2
   disc in the PC's DVD drive, and port 13201's disc read test. See ps2x_drive_13200.c. Plain C. */
#ifndef PS2X_DRIVE_13200_H
#define PS2X_DRIVE_13200_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 1 = PS2X_13200_OFF=1: a drive is never read (the game wants a disc image as before) */
int ps2xDrive13200Off(void);

/* 1 = this names a disc drive, not an image file: "D:", "D:\", "D:/", "\\.\D:" (Windows), "/dev/sr0", "/dev/cdrom"
   (Linux), or "drive" (the first drive with Silent Hill Origins in it, see ps2xDrive13200Find). UTF-8. */
int ps2xDrive13200IsDrivePath(const char *path);

/* the drive's own name: "\\.\D:" (Windows) or "/dev/sr0" (Linux) for any of the spellings above; "drive" is looked up
   with ps2xDrive13200Find. Returns 0 when it isn't a drive name or no drive was found. */
int ps2xDrive13200Normalize(const char *path, char *out, size_t cap);

/* a short tag for file names and log lines: "D" or "sr0" */
void ps2xDrive13200Tag(const char *normalized, char *out, size_t cap);

/* the PC's optical drives, as ps2xDrive13200Normalize names them; returns how many (at most max) */
int ps2xDrive13200List(char names[][64], int max);

/* the first optical drive holding Silent Hill Origins US (SYSTEM.CNF boots SLUS_217.31). out: its name. Returns 1 if
   one was found; else 0 and why says what was seen ("no DVD drive", "D: holds another disc", ...) */
int ps2xDrive13200Find(char *out, size_t cap, char *why, size_t whyCap);

/* A disc source: a drive (sector-aligned reads through a 256 KB cache, read errors tried again) or, for the read
   test, an image file. Not thread-safe: the caller locks (ps2_iso.cpp holds its mutex). */
typedef struct Ps2xDisc13200 Ps2xDisc13200;

/* path: a drive name (any spelling above) or an image file. why: the reason when it fails (may be NULL). */
Ps2xDisc13200 *ps2xDisc13200Open(const char *path, char *why, size_t whyCap);
void ps2xDisc13200Close(Ps2xDisc13200 *d);
/* bytes [offset, offset + n) into dst. *got = how many were read (fewer only at the disc's end). 0 = a read error
   that stayed after the retries. */
int ps2xDisc13200Read(Ps2xDisc13200 *d, uint64_t offset, void *dst, size_t n, size_t *got);
/* the disc's size in bytes (the drive's own answer, else the ISO 9660 volume size) */
uint64_t ps2xDisc13200Size(const Ps2xDisc13200 *d);
int ps2xDisc13200IsDrive(const Ps2xDisc13200 *d);

typedef struct
{
    uint64_t bytes;      /* bytes handed out */
    uint64_t deviceReads; /* reads asked of the drive / file */
    uint64_t retries;    /* reads that failed once and were tried again */
    uint64_t errors;     /* reads that failed after every retry */
    double seconds;      /* time spent in the drive's reads */
} Ps2xDiscStats13200;
void ps2xDisc13200Stats(const Ps2xDisc13200 *d, Ps2xDiscStats13200 *out);

/* 1 = SYSTEM.CNF on this source boots SLUS_217.31 (Silent Hill Origins US). why: what it is otherwise. */
int ps2xDisc13200IsShoUs(Ps2xDisc13200 *d, char *why, size_t whyCap);

/* port 13201: THE DISC READ TEST. Reads every file on the disc start to end (quick = 1: SYSTEM.CNF, SLUS_217.31 and
   the first 64 MB of SH.ARC only), then 200 reads of 64 KB at random places in SH.ARC (how a room load reads), and
   writes report (a text file). compareWith: a disc image to check each file against byte for byte (NULL / "" =
   none). say: progress lines for the console (may be NULL). Returns 0 = every file read and (with compareWith) the
   same as the image; 1 = read errors or differences; 2 = the source couldn't be opened. */
int ps2xDiscTest13201(const char *source, const char *compareWith, const char *report, int quick,
                      void (*say)(const char *line));

#ifdef __cplusplus
}
#endif

#endif
