/* port 9000 (12-12: "Save delete button and a save name feature and a save copy feature"): delete, name and
 * copy a save from the save / load list. Plain C; the list (ps2x_save_list.cpp) and the save files
 * (ps2x_save_files.cpp) do the game-side work. PS2X_9000_OFF=1: none of it (the list as before). */
#ifndef PS2X_SAVE_MANAGE_9000_H
#define PS2X_SAVE_MANAGE_9000_H

#ifdef __cplusplus
extern "C" {
#endif

#define SM9000_NAME_MAX 20   /* letters in a save's name */
#define SM9000_LINE_MAX 31   /* letters in one list line (the game's line holds 32 wide letters with the end) */
#define SM9000_LINES 13      /* the list's window */

/* what the list is doing */
enum { SM9000_NONE = 0, SM9000_OPTIONS = 1, SM9000_CONFIRM = 2, SM9000_NAMING = 3 };

/* what the list has to do after a tick */
enum { SM9000_ACT_NONE = 0, SM9000_ACT_SHOW = 1, SM9000_ACT_BACK = 2, SM9000_ACT_NAME = 3, SM9000_ACT_COPY = 4, SM9000_ACT_DELETE = 5 };

/* the buttons, newly pressed (pressed) or held (held) this tick */
enum
{
    SM9000_B_UP = 1, SM9000_B_DOWN = 2, SM9000_B_LEFT = 4, SM9000_B_RIGHT = 8,
    SM9000_B_ACCEPT = 16, SM9000_B_CANCEL = 32, SM9000_B_OPTIONS = 64
};

/* keys typed (main thread -> game thread): > 0 a letter (ASCII), < 0 one of these */
enum
{
    SM9000_K_BACKSPACE = -1, SM9000_K_DELETE = -2, SM9000_K_LEFT = -3, SM9000_K_RIGHT = -4, SM9000_K_HOME = -5,
    SM9000_K_END = -6, SM9000_K_ENTER = -7, SM9000_K_ESCAPE = -8, SM9000_K_TAB = -9, SM9000_K_F2 = -10,
    SM9000_K_INSERT = -11, SM9000_K_UP = -12, SM9000_K_DOWN = -13
};

typedef struct Sm9000In
{
    unsigned pressed, held;  /* SM9000_B_* */
    int mouseLine;           /* the window line the mouse moved to / clicked (-1 none) */
    int mousePick, mouseBack;
    int onSave;              /* the cursor's line is a save (not "Create New Save" / "no data") */
    int busy;                /* the game is busy with a picked line (its question is up) */
    unsigned number;         /* the cursor's save: N of N.sav */
    const char *name;        /* its name now ("" none) */
    long long nowMs;
} Sm9000In;

typedef struct Sm9000Out
{
    int action;                          /* SM9000_ACT_* */
    char name[SM9000_NAME_MAX + 1];      /* SM9000_ACT_NAME: the new name ("" = no name) */
} Sm9000Out;

/* the button names, for the help lines: kind 1 PlayStation, 2 Xbox / other, 0 none; faces 0 cross, 1 triangle,
 * 2 square, 3 circle (the buttons the player presses); keyboardLast: the keyboard / mouse was used last */
typedef struct Sm9000Names
{
    int kind, acceptFace, cancelFace, optionsFace, keyboardLast;
} Sm9000Names;

int sm9000On(void);                    /* PS2X_9000_OFF=1: 0 */
int sm9000Mode(void);                  /* SM9000_* */
void sm9000Reset(void);                /* the list was made again / closed: back to the list */
void sm9000Tick(const Sm9000In *in, Sm9000Out *out);
/* the window's lines while a mode is up (lines[i][0] = 0: an empty line), and the highlighted one */
void sm9000Lines(const Sm9000Names *names, char lines[SM9000_LINES][SM9000_LINE_MAX + 1], int *cursor);
/* the hint under the list ("Square: Name, Copy, Delete"); "" when none */
void sm9000Hint(const Sm9000Names *names, char *out, int size);
/* port 13000: the hint's Confirm and Edit sets apart; 0 = none */
int sm9000HintParts(const Sm9000Names *names, char *confirm, char *edit, int size);

/* keys: main thread pushes, game thread takes them in sm9000Tick. sm9000Typing: a name is being typed */
void sm9000PushKey(int key);
int sm9000Typing(void);
void sm9000ListSeen(long long nowMs);  /* the list ran this tick (the keys are only taken while it is open) */
int sm9000ListOpen(long long nowMs);

/* the pad (ps2_pad.cpp, each read): controller-only and all buttons (PS2 bits, pressed = 1). Returns 1 while the
 * game must be given nothing: a mode is up, or after one until every button is let go */
int sm9000PadRead(unsigned controller, unsigned all, long long nowMs);
unsigned sm9000PadController(void);
unsigned sm9000PadAll(void);

/* names on disk: <saves>/N.name (one line); "" when none */
void sm9000NameGet(const char *savesDir, unsigned number, char *out, int size);
int sm9000NameSet(const char *savesDir, unsigned number, const char *name);
int sm9000NameCopy(const char *savesDir, unsigned from, unsigned to);
/* the name file moved into <saves>/deleted as N_<stamp>.name (nothing is erased) */
int sm9000NameBackup(const char *savesDir, unsigned number, const char *stamp);
/* "20261212_013000": now, for the backup files' names */
void sm9000Stamp(char *out, int size);

#ifdef __cplusplus
}
#endif

#endif
