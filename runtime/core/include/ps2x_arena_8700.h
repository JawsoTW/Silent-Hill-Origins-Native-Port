// sho port 8702/8703: the game's arenas (the code is in sho_arena.h / sho_pool.h; these live in ps2x_arena_8700.cpp).
#pragma once

#include <cstddef>

#include "sho_arena.hpp"

// port 8702: THE FRAME ARENA of the calling thread (1 MB, taken the first time a thread asks). For lists that live
// inside one call: put a ShoArenaScope at the top of the function, then
//   ShoArenaVector<Thing> list{ShoArenaAllocator<Thing>(ps2xFrameArena8702())};
// and everything is freed in one step when the function returns. nullptr with PS2X_8702_OFF=1 (or PS2X_8700_OFF=1):
// the same lists are then plain new/delete.
ShoArena *ps2xFrameArena8702();

// port 8703: THE ROOM ARENAS. Two of them, taking turns at each loading screen (5908's count): room N's memory
// stays valid while room N+1 loads behind it, and is freed in one step when room N+2 starts loading. For data that
// lives exactly as long as a room. Thread safe (a lock); 16-byte aligned; nullptr only when out of memory.
// PS2X_8703_OFF=1 (or PS2X_8700_OFF=1): each piece is its own malloc, freed at the same loading screen as before.
void *ps2xRoomAlloc8703(std::size_t bytes);
// Which room the arena now handed out belongs to (5908's count when it began).
unsigned long long ps2xRoomArenaRoom8703();
