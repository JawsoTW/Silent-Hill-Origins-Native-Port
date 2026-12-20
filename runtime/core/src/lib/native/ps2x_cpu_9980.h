/* port 9980 (12-17: "what is using CPU time when the GPU only takes ~1.5 ms a frame?"): where each thread's
   time goes, measured, not guessed. Log only; changes nothing the game does. Plain C.

   - Timed parts (spans): the game thread's pacing waits, its file reads, its draw-list recording and the waits for a
     model's conversion inside it; the window's taking of each game frame (and its wait for the lock); the job
     system's lists (and the caller's wait for the last worker). Each span is also a Tracy zone in a TRACY=1 build.
   - CPU by thread: every thread of the program, by name, from the system's own counters (Windows: thread times;
     Linux: /proc/self/task), so threads started by SDL, the driver or the sound code count too.
   - One "[cpu] port 9980" line every 10 s in sho_run.log (next to 8900's "[frame]" window line, which has the GPU).
   - Tracy plots each game frame: "game busy ms", "game wait ms".
   PS2X_9980_OFF=1: no spans, no line, no plots (each span is then one test of a flag). */
#ifndef PS2X_CPU_9980_H
#define PS2X_CPU_9980_H
#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    PS2X_9980_G_PACING = 0,  /* game thread: waiting for the next vblank / event (the PS2's frame pacing) */
    PS2X_9980_G_FILES,       /* game thread: game file reads (3101: disc image -> game memory) */
    PS2X_9980_G_RECORD,      /* game thread: the draw list made from the game's draw calls (bridge Note* calls) */
    PS2X_9980_G_CONVERT,     /* game thread, inside G_RECORD: waiting for a model / level conversion (6908) */
    PS2X_9980_W_TAKE,        /* window thread: taking the game frame's model list (9621), lock wait included */
    PS2X_9980_W_LOCK,        /* window thread, inside W_TAKE: waiting for the draw-list lock the game holds */
    PS2X_9980_J_LIST,        /* job system: a list shared out, from the caller's start to its end */
    PS2X_9980_J_WAIT,        /* job system, inside J_LIST: the caller waiting for the workers' last jobs */
    PS2X_9980_PARTS
} Ps2xPart9980;

typedef struct
{
    long long t0;  /* 0: not timed (off) */
    int part;
    unsigned zid;  /* Tracy zone (TRACY=1 builds) */
    int zon;
} Ps2xSpan9980;

int ps2xCpu9980On(void);
long long ps2xCpu9980NowNs(void);
void ps2xCpu9980Begin(Ps2xSpan9980 *s, int part);
void ps2xCpu9980End(Ps2xSpan9980 *s);
/* time measured elsewhere (ns) added to a part, no Tracy zone */
void ps2xCpu9980Add(int part, long long ns);
/* names the calling thread (the system's name, Tracy's, and the line's) */
void ps2xCpu9980Name(const char *name);
/* once a game frame (vblank), on the game thread: Tracy plots; starts the logging thread the first time */
void ps2xCpu9980GameFrame(void);
/* once a window picture, on the window thread (counted for the line) */
void ps2xCpu9980WindowPicture(void);

#ifdef __cplusplus
}

/* C++: a span for one block */
struct Ps2xCpuScope9980
{
    Ps2xSpan9980 s;
    explicit Ps2xCpuScope9980(int part) { ps2xCpu9980Begin(&s, part); }
    ~Ps2xCpuScope9980() { ps2xCpu9980End(&s); }
    Ps2xCpuScope9980(const Ps2xCpuScope9980 &) = delete;
    Ps2xCpuScope9980 &operator=(const Ps2xCpuScope9980 &) = delete;
};
#endif
#endif
