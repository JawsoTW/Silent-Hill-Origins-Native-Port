# IOP decomp (the disc's IRX modules)

Hand-written C++ for the functions of the 10 IOP modules in `disc-modules/`, one file per function:
`decomp/iop/<module>/OFFSET_Name.cpp`, OFFSET = the function's offset in the module (text starts at 0).
Helpers: `include/iop_decomp.h`; each module's import stubs, globals and struct offsets: `<module>/<module>.h`.

- Not part of the EE build (CMake only picks up `decomp/src`). The game still runs the modules in PS2Recomp's IOP
  interpreter; a later patch (16xx) will let the interpreter call the hand-written ones.
- Test kit: `/mnt/project-files/decomp-iop` (`bash run.sh WORKDIR [module...] [-- cases]`, ends ALL MATCH).
  The reference is the original R3000 code in PS2Recomp's own IOP interpreter and IRX loader.
- Progress: `python3 -I /mnt/project-files/decomp-iop/tools/progress_iop.py`.
- Look at a function: `python3 -I /mnt/project-files/decomp-iop/tools/irx_info.py disc-modules/X.irx --dis NAME_OR_OFFSET`
  (also `--funcs`, `--imports`, `--exports`).
- Batches: `IOP_BATCHES.txt` (1600-1699), notes in `notes/NNNN.md`. Same rules as the EE decomp: readable code,
  the original's behaviour exactly (quirks included), PS2Recomp-vs-PS2 differences marked `// PS2RECOMP-QUIRK:`
  and listed in `decomp/RECOMP_QUIRKS.md`.

Writing a function: `frame(c, N)` when the original opens an N-byte stack frame (locals passed to other code live
at the same offsets, `frame(c, 0x20) + 0x1C`), `call(c, mod(c, offset), args...)` for module functions and
`call(c, mod(c, stub::Name), ...)` for imports, `ret(c, v0)` only where the original really sets v0 (a function
that returns nothing leaves v0 as it was).
