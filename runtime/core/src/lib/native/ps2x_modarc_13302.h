/* port 13302: single files inside the disc's archives (SH.ARC and the other "A2.0" archives the game opens) from mods.
   The models, rooms, textures, sounds, text and menus all live inside SH.ARC; a mod puts its own copy of one at
       mods\<mod>\disc_files\SH.ARC\<the file's name in the archive>
   (the name as the archive's name table has it, its folders as folders; a file put straight in SH.ARC\ also matches a
   name in a folder when only one file in the archive has that name). When the game opens the archive (through the
   native file reads of port 3101, the PSP data of 3301 / 3302 already in it), the archive it gets is the same one with
   that file's table entry pointing past the end of the archive, where the mod's file is served as a zlib stream of
   stored blocks (what the game's archive reader inflates, as the PSP data's files are served). Nothing is copied:
   the bytes come from the mod's file as the game reads them. The top mod wins when two have the same file.
   PS2X_13302_LIST=1: the archive's file names (and sizes) are written to mods\<archive>_names.txt when the game
   opens it, for mod makers. PS2X_13302_OFF=1: the archives as they are (whole-file mods of 13301 still apply). */
#ifndef PS2X_MODARC_13302_H
#define PS2X_MODARC_13302_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

/* reads n bytes of the archive as it is (without mods) at off; 1 = all read */
typedef int (*Ps2xModArcRead13302)(void *user, unsigned long long off, void *dst, size_t n);

/* the mods' version of the archive arcLeaf ("SH.ARC") of baseSize bytes: NULL when no mod has files for it (or it is
   not an A2.0 archive, or 13302 is off). listPath: where to write its names (NULL = not asked). newSize = its size. */
void *ps2xModArc13302Build(const char *arcLeaf, unsigned long long baseSize, Ps2xModArcRead13302 read, void *user,
                           const char *listPath, unsigned long long *newSize);
/* bytes [off, off + n) of that archive (zeros past its end); 1 = read */
int ps2xModArc13302Read(void *arc, unsigned long long off, void *dst, size_t n, Ps2xModArcRead13302 read, void *user);
void ps2xModArc13302Free(void *arc);
/* whether 13302 is on (PS2X_13302_OFF not set) */
int ps2xModArc13302On(void);

#ifdef __cplusplus
}
#endif
#endif
