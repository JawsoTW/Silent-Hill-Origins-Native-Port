#pragma once

// sho patch 0072: the game's disc read straight from its .iso image (PS2X_ISO), nothing extracted.
//
// The image's ISO 9660 directory tree is indexed once; "cdrom0:" files are then served from the image at their
// real sectors: file opens (the EE's file I/O and the IOP's module loader), sceCdSearchFile (which now hands
// out the files' real LBNs) and every sector read (the EE's sceCdRead and the IOP's CDVD both read the image),
// so file names and sectors agree, as on the PS2.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>

struct Ps2IsoEntry
{
    uint32_t lbn = 0;    // first sector
    uint64_t size = 0;   // bytes
    bool directory = false;
};

// true when PS2X_ISO names a readable ISO 9660 image (checked once)
bool ps2IsoEnabled();
// port 13200: the disc is a PS2 disc in the PC's DVD drive (PS2X_ISO = "D:", "/dev/sr0" or "drive"). ps2IsoImage() is
// then a made-up "<gamedata>/disc drive D.drive" (so files kept next to the disc are found in gamedata): read the disc
// with ps2IsoRead, never by opening that name.
bool ps2IsoIsDrive();
// port 13200: the disc is a PS2 disc in the PC's DVD drive (PS2X_ISO = "D:", "/dev/sr0" or "drive"). ps2IsoImage() is
// then a made-up "<gamedata>/disc drive D.drive" (so files kept next to the disc are found in gamedata): read the disc
// with ps2IsoRead, never by opening that name.
bool ps2IsoIsDrive();
const std::filesystem::path &ps2IsoImage();
// a disc path ("\\MODULES\\SIO2MAN.IRX;1", "sh.arc", "cdrom0:\\X"...): case and ";1" don't matter. With
// leafFallback, a file not found at that path is looked up by its name alone (as the folder mode does)
bool ps2IsoFind(std::string_view discPath, Ps2IsoEntry &out, bool leafFallback = false);
// bytes from the image (thread-safe); false past its end
bool ps2IsoRead(uint64_t offset, void *destination, size_t size, size_t *bytesRead = nullptr);
uint64_t ps2IsoSize();
// sho patch 0153: the SH.ARC the game reads: 0 the disc's sound, 1 with the sound fixes, 2 with the PSP's sound (PSP
// SOUNDS), 3 PS2X_SOUND_ARC's; and whether the PSP's sound is there (PSP SOUNDS can be switched on). Port 3304: all of
// it from sound/SH_psp_v2.pak (port 3302).
int ps2IsoSoundPak();
// port 12700: the PSP settings in sho_pc.ini put in while the game runs (ram = the game's memory, ramBytes long):
// 0 nothing changed, 1+ done (from the next file loaded), -1 not now (waits for the next start)
int ps2IsoPspApplyNow12700(uint8_t *ram, uint32_t ramBytes);
uint64_t ps2IsoPspAppliedLoads12700(); // room-load count when that was last done (~0 = never)
bool ps2IsoPspSoundsAvailable();
// sho patch 0155: whether the PSP's props / rooms / models (in sound/SH_psp_v2.pak since port 3304) for this disc are
// there (PSP GEOMETRY can be switched on), and whether the SH.ARC read now has the props
bool ps2IsoPspGeometryAvailable();
bool ps2IsoPspGeometry();
bool ps2IsoPspRooms(); // sho patch 0158: the geometry pak in use holds the PSP's whole rooms
uint32_t ps2IsoPspContent(); // sho patch 0161: what the geometry pak in use holds: 1 props, 2 rooms, 4 models, 8 skeletons + animations (0167) (0 none)
// sho patch 0163: PSP CUTSCENES -- the PSP's longer ending pictures, made into PS2 movies by movie_port.py in
// movies\ next to the disc image (STATGN/W, STATBN/W, STATUN/W.PSS). Whether all six are there, and the file to
// read for a disc path ("\\MOVIES\\S\\STATGW.PSS;1") while PSP CUTSCENES is on (empty: the disc's own)
bool ps2IsoPspMoviesAvailable();
std::filesystem::path ps2IsoPspMovie(std::string_view discPath);
bool ps2xPcPspMovies(); // ps2_runtime.cpp: the PSP CUTSCENES switch
// sho patch 0156: whether the sound fixes for this disc are there (PS2 BUG FIXES can be switched; sound/SH_psp_v2.pak)
bool ps2IsoFixesAvailable();
// sho-decomp-clean port 3103: the disc's own SH.ARC entry (real sectors and size) when a sound / PSP pak replaced
// it; false when SH.ARC is the disc's as it is. ps2x_disc_files.cpp serves it to the game with files_pak=0 (port 3301; 3103: unless files_pak=1).
bool ps2IsoDiscArc(Ps2IsoEntry &out);
// sho-decomp-clean port 3301: how many of the sound / PSP pak's own members are stored plain while their table entry
// gives a full size (the game inflates those and reads nothing: the hospital loading loop); the first one's name.
// Paks from sound_port.py / geo_port.py before port 3301 have them; 0 when there is no pak or all are fine.
uint32_t ps2IsoPakPlainMembers(std::string &first);
