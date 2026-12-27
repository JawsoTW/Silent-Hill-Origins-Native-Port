/* port 11000: LEVEL SELECT can start a new game in any room of the game (plain C).
   The room list (every zone on the PS2 disc that has a player spawner) and the test switch PS2X_LEVEL_SELECT. */
#ifndef PS2X_ROOMS_11000_H
#define PS2X_ROOMS_11000_H
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Ps2xRoom11000
{
    const char *id;     /* sho_pc.ini level_select= / PS2X_LEVEL_SELECT= (room_<zone in lower case>) */
    const char *name;   /* shown on the LEVEL SELECT line */
    const char *zone;   /* the zone loaded */
    const char *filter; /* the entrance (a room next door the spawner answers to), or NULL: the zone's own start */
    int pack;           /* the story so far (ps2_runtime.cpp kLsPacks up to this one) */
    int building;       /* whose start-up switches go first: 0 none, 1 hospital, 2 sanitarium, 3 theatre, 4 motel */
} Ps2xRoom11000;

int ps2xRooms11000On(void);                       /* PS2X_11000_OFF=1: 0 (Level Select has only its old areas) */
int ps2xRooms11000Count(void);                    /* how many rooms (0 when off) */
const Ps2xRoom11000 *ps2xRooms11000At(int i);     /* NULL past the end */
int ps2xRooms11000Building(const char *id);       /* building of a room_ id, 0 if none / not a room */
const char *ps2xLevelEnv11000(void);              /* PS2X_LEVEL_SELECT for this run, or NULL (lower case, no spaces) */

#ifdef __cplusplus
}
#endif
#endif
