# Building the hand-written functions (ports 6200-6202)

- **6200, header rule.** Every file in `decomp/src` includes `include/ps2x_decomp.h`, so a change there rebuilds
  all ~8,800 files. New helpers are declared in the `.cpp` file(s) that use them (as port 5534 did with
  `pollStopAnyDepth`), not in the header. Change the header only for something many files really share.
- **6201, precompiled header** (ports\6201): `decomp/src` builds in its own object library (`ps2x_decomp_fns`),
  with `ps2x_decomp.h` precompiled. `decomp/runtime` stays in the exe as before. Off: `set DECOMP_PCH=0` before
  build.bat.
- **6202, unity batches** (ports\6202): the same files compile in batches of about 24, placed by a hash of the file
  name, so a new file only rebuilds its own batch. `tools/decomp_unity_scan.py` (build.bat runs it) writes
  `UNITY_SKIP.txt`. That lists every file with anything at file scope besides `#include`, `PS2X_DECOMP` bodies and
  prototypes (static helpers, constants, macros, `using`, anonymous namespaces). Those files compile on their own
  so they can't clash with or change a neighbour. To keep another file out, name it in `UNITY_SKIP_EXTRA.txt`.
  Off: `set DECOMP_UNITY=0` before build.bat.
