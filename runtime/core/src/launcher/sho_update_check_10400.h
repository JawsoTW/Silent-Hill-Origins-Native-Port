/* port 10400: the launcher's update check run in a second, windowless copy of launcher.exe (plain C).
   sho_launcher_update.cpp calls these; see sho_update_check_10400.c for why. */
#ifndef SHO_UPDATE_CHECK_10400_H
#define SHO_UPDATE_CHECK_10400_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the switch on the command line that makes launcher.exe a check-only copy */
#define SHO10400_SWITCH "--sho-update-check-10400"
#define SHO10400_SWITCH_W L"--sho-update-check-10400"

/* 1 with PS2X_10400_OFF=1 (the check runs inside the launcher again, as 8801-8806 did) */
int sho10400Off(void);

/* Parent side. Starts the check-only copy of this program with repo, asset name and test folder (UTF-8; testSrc may
   be "" for GitHub), waits for it (at most timeoutMs, or until sho10400Abort) and puts what it printed in out.
   Returns 1 when the copy ran (out holds its answer, maybe empty if it stopped early), 0 when it couldn't be started
   (why says why; the caller then checks inside the launcher as before). Windows only; elsewhere always 0. */
int sho10400Run(const char *repo, const char *asset, const char *testSrc, unsigned timeoutMs, char *out, size_t outCap,
                char *why, size_t whyCap);

/* stops a running check copy at once (the launcher is closing); called from atexit too */
void sho10400Abort(void);

/* Child side. 1 when this program was started as the check-only copy; repo / asset / testSrc get its arguments. */
int sho10400IsChild(char *repo, size_t repoCap, char *asset, size_t assetCap, char *testSrc, size_t testCap);
/* writes the answer to the parent (stdout pipe) */
void sho10400Write(const char *text, size_t n);

/* one "key=value" line of an answer: 1 and the value when key is there */
int sho10400Get(const char *answer, const char *key, char *val, size_t cap);

#ifdef __cplusplus
}
#endif

#endif
