r"""sho-origins-native port 3900: list the DLLs an .exe loads that do not come with Windows.

  check_exe_dlls.py build\pc\sho.exe build\pc\launcher.exe ...
Reads each exe's import and delay-import tables (plain PE parsing, no extra modules). A DLL counts as Windows' own
when it is an api-ms-win-*/ext-ms-win-* name or is in %SystemRoot%\System32. Prints one line per exe.
Exit code is always 0: a missing exe or an outside DLL is reported, never fails the build.
"""
import os
import struct
import sys


def _imports(path):
    with open(path, "rb") as f:
        data = f.read()
    if data[:2] != b"MZ":
        raise ValueError("not an exe")
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe + 4] != b"PE\0\0":
        raise ValueError("not a PE file")
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    optsize = struct.unpack_from("<H", data, pe + 20)[0]
    opt = pe + 24
    magic = struct.unpack_from("<H", data, opt)[0]
    dirs = opt + (112 if magic == 0x20B else 96)
    secs = []
    for i in range(nsec):
        s = opt + optsize + i * 40
        vsize, va, rawsize, raw = struct.unpack_from("<IIII", data, s + 8)
        secs.append((va, max(vsize, rawsize), raw))

    def off(rva):
        for va, size, raw in secs:
            if va <= rva < va + size:
                return rva - va + raw
        return None

    def cstr(rva):
        o = off(rva)
        if o is None:
            return None
        e = data.find(b"\0", o)
        return data[o:e].decode("ascii", "replace")

    names = []
    for idx, step, name_at in ((1, 20, 12), (13, 32, 4)):  # import table, delay-import table
        rva, size = struct.unpack_from("<II", data, dirs + idx * 8)
        o = off(rva) if rva else None
        while o is not None and o + step <= len(data):
            entry = data[o:o + step]
            if entry == b"\0" * step:
                break
            n = cstr(struct.unpack_from("<I", entry, name_at)[0])
            if n:
                names.append(n)
            o += step
    return names


def _is_windows(name):
    low = name.lower()
    if low.startswith("api-ms-win-") or low.startswith("ext-ms-win-"):
        return True
    root = os.environ.get("SystemRoot", r"C:\Windows")
    return os.path.isfile(os.path.join(root, "System32", name))


def _label(path):
    # port 6400: the debug tools DLL is shown with its folder (debug\sho_debug.dll)
    parent = os.path.basename(os.path.dirname(os.path.abspath(path)))
    name = os.path.basename(path)
    return parent + "\\" + name if parent.lower() == "debug" else name


def main(argv):
    # port 6400: --folder DIR checks that DIR itself (the game's folder) has no DLLs beside the exes; the optional
    # debug tools live in DIR\debug\sho_debug.dll, which may need only Windows' own DLLs (never sho.exe or libc++)
    args = list(argv)
    while "--folder" in args:
        i = args.index("--folder")
        folder = args[i + 1] if i + 1 < len(args) else "."
        del args[i:i + 2]
        dlls = sorted(n for n in os.listdir(folder) if n.lower().endswith(".dll")) if os.path.isdir(folder) else []
        if dlls:
            print("  %s has DLLs beside the game (should be none): %s" % (folder, ", ".join(dlls)))
        else:
            print("  %s has no DLLs beside the game" % folder)
    for exe in args:
        if not os.path.isfile(exe):
            continue
        try:
            outside = sorted({n for n in _imports(exe) if not _is_windows(n)}, key=str.lower)
        except (OSError, ValueError, struct.error) as e:
            print("  %s: could not read its DLL list (%s)" % (_label(exe), e))
            continue
        if outside:
            print("  %s needs DLLs that are not part of Windows: %s" % (_label(exe), ", ".join(outside)))
        else:
            print("  %s needs no DLLs of its own" % _label(exe))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
