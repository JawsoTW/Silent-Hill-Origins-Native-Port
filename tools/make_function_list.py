#!/usr/bin/env python3
"""Build decomp/FUNCTIONS.md: one line per hand-written (decompiled) function.

Columns: address, name, area (best guess from the name), one-line description,
Leaf/Calls, batch, worker, file.

Reads only (never writes) these files:
  decomp/BATCHES.txt   batch + kit for each src file
  decomp/src/*.cpp     the header comment "// 0xADDR Name(args): what it does"
  decomp/notes/*.md    "- 0xADDR Name: what it does" lines, used when a file has no description

Re-run any time workers add functions:
  python tools/make_function_list.py            (from sho-decomp-clean)
  python tools/make_function_list.py --root DIR (DIR = the sho-decomp-clean folder)
Writes decomp/FUNCTIONS.md, decomp/FUNCTIONS_BY_AREA.md and decomp/FUNCTIONS.csv (same rows, for a spreadsheet).
1700: files with no PS2X_DECOMP line (placeholders) and addresses in decomp/NOT_FUNCTIONS.csv are left out.
"""
import argparse
import csv
import datetime
import os
import re
import sys

# Which worker owns which block of batch numbers (see decomp/CLAIMS.txt).
WORKERS = {
    3: "early (0303-0312)", 4: "third worker", 5: "fourth worker", 6: "first worker",
    7: "second worker", 8: "fifth worker", 9: "sixth worker", 10: "seventh worker",
    11: "eighth worker", 12: "ninth worker", 13: "first worker",
    14: "first worker", 15: "second worker", 16: "IOP modules thread", 17: "decomp cleanup thread",
}

# Area guesses: first match wins, checked against the words of the function name,
# then against the first sentence of its description. Order matters.
AREAS = [
    ("Empty stubs", r"donothing|nothing|stub|empty|return(true|false|zero|one|eof|\d+)?|ret[01]"),
    ("Object setup (constructors / destructors)", r"construct(or)?|destruct(or)?|destroy|ctor|dtor|vtables?|new"),
    ("Startup / static data", r"staticconstructors?|staticdestructors?|filestatics?|static(init|ctor|dtor)"),
    ("Movies (MPEG/IPU)", r"mpeg|ipu|movie|fmv|macroblock|idct|bitstream"),
    ("Sound / music", r"sound|sfx|audio|voice|music|spu|adpcm|vag|reverb|volume|pitch|banks?|sndstream|cue"),
    ("Input / pad", r"pad|button|controller|vibrat|rumble|joystick|analog"),
    ("Memory card / save", r"memcard|mcard|savegame|save|load(game|slot)|icon(sys)?"),
    ("Files / disc / loading", r"file|cdvd|disc|sector|archive|txd|loader?|stream|read(file|sector)|iop|sif|rpc"),
    ("Strings / memory / C library", r"str[a-z]*|mem(set|cpy|move|cmp|chr)|sprintf|printf|atoi|atof|qsort|muldi3|divdi3|udivdi3|moddi3|hash|malloc|free|alloc|heap"),
    ("Math (vectors / matrices)", r"matrix|matrices|vector|vec[234]?|quat|sin|cos|tan|atan2?|sqrt|lerp|dot|cross|normali[sz]e|transform|rotat[a-z]*|angle|math|random|rand"),
    ("Animation / skeleton", r"anim[a-z]*|motion|bones?|skin|skeleton|hierarchy|keyframe|blend|pose"),
    ("Camera", r"camera|cam|view(port|matrix)?|frustum|lookat"),
    ("Collision / physics", r"collision|collide|coll|physics|ray|intersect|sweep|bound(ing|s)?|bbox|sphere|triangle(test|hit)"),
    ("Lights / effects", r"light|shadow|fog|flashlight|particle|effect|fx|glow|blur|noise|filter"),
    ("Graphics / drawing", r"draw|render|raster|texture|tex|gs|vif|vu[01]?|dma|packet|mesh|geometry|atomic|clump|sprite|im2d|im3d|triangle|strip|fan|vertex|vertices|pixel|palette|clut|framebuffer|frame(buffer)?|material|shader|pipeline|rw[a-z]*|rp[a-z]*|rt[a-z]*"),
    ("Menus / text / HUD", r"menu|text|font|glyph|hud|widget|message|subtitle|caption|label|string(table)?|ui|map(screen)?|inventory|options?"),
    ("Player / enemies / world objects", r"player|enemy|enemies|monster|actor|npc|travis|item|weapon|door|pickup|switch|trigger|object|obj|entity|ai|attack|damage|health"),
    ("Scripts / events", r"script|event|cutscene|scene|sequence|timeline|flag|task"),
    ("Threads / timing / OS", r"thread|sema|semaphore|interrupt|intc|timer|vsync|vblank|syscall|kernel|alarm|sleep|wait"),
    ("Lists / pools / containers", r"lists?|pool|queue|array|table|tree|node|link|entry|entries|record|slot|stack|buffer"),
]
# Last guess, from the name only: tiny helpers that read, write or forward a field.
HELPER_RE = re.compile(r"^(get|set|call|calls|clear|swap|forward|pass|wrapper|field|fields|copy|init|reset|is|has|then)$")
AREA_RES = [(name, re.compile(r"^(?:%s)$" % pat)) for name, pat in AREAS]

HEX = r"(?:0x)?[0-9A-Fa-f]{5,8}"


def split_words(name):
    """Name -> lower-case words: 'DrawIndexedTriangles244020' -> ['draw','indexed','triangles']."""
    name = re.sub(r"_?[0-9A-Fa-f]{6}$", "", name)  # trailing _1B8330 / 244020 address tag
    parts = re.findall(r"[A-Z]+(?=[A-Z][a-z])|[A-Z]?[a-z]+|[A-Z]+|\d+", name.replace("_", " "))
    return [p.lower() for p in parts if not p.isdigit()]


# Phrases in the description that say outright which library a function is from.
LIBRARY_HINTS = [
    ("RenderWare engine", re.compile(r"renderware|\brw[A-Z]\w*|\brp[A-Z]\w*|\brt[A-Z]\w*|\brw(core|engine)", re.I)),
    ("Sony libraries (libpad, libcdvd, SIF...)", re.compile(r"\b(sony|libpad|libcdvd|libgraph|libdma|libvu0|libmc|libsd|sifrpc|sifcmd|libkernl)\b", re.I)),
    ("JPEG images (libjpeg)", re.compile(r"\blibjpeg|\bjpeg|\bjd[a-z]+\b|\bjinit_", re.I)),
    ("C / C++ library", re.compile(r"\b(newlib|libc|libm|libgcc|fdlibm|c\+\+ library|streambuf|libstdc\+\+|iostream)\b", re.I)),
]
# Words too common in descriptions to say anything about the area (still used when they are in the name).
WEAK_WORDS = {"obj", "object", "objects", "entry", "entries", "record", "records", "table", "list", "free", "file",
              "files", "read", "load", "loader", "flag", "task", "item", "buffer", "node", "link", "slot", "array",
              "stack", "frame", "tex", "ai", "ui", "cam", "coll", "ray", "dot", "cross", "string", "str", "hash",
              "event", "trigger", "switch", "label", "options", "option", "bound", "bounds", "transform", "wait",
              "fx", "map", "message", "return", "new", "empty", "nothing", "stub", "construct", "destroy", "tree", "queue", "pool", "sequence", "scene", "save", "blend", "text"}


def guess_area(name, desc):
    for area, rx in LIBRARY_HINTS:
        if rx.search(desc):
            return area
    nw = split_words(name)
    joined = ["".join(nw[i:i + 2]) for i in range(len(nw) - 1)]
    dw = [w for w in re.findall(r"[a-z]+", desc.lower()) if w not in WEAK_WORDS]
    for words in (nw + joined, dw):
        for area, rx in AREA_RES:
            if any(rx.match(w) for w in words):
                return area
    if any(HELPER_RE.match(w) for w in nw):
        return "Small helpers (get / set / forward)"
    return "Other / not yet known"


def read_header(path):
    """Return (comment text joined into one line, 'Leaf'/'Calls'/'')."""
    lines, kind, in_top = [], "", True
    with open(path, encoding="utf-8", errors="replace") as f:
        for i, line in enumerate(f):
            s = line.strip()
            if in_top and s.startswith("//"):
                lines.append(s[2:].strip())
            elif s:
                in_top = False
            m = re.search(r"PS2X_DECOMP\([^,]+,[^,]+,\s*(?:ps2x_decomp::)?(\w+)", s)
            if m:
                kind = m.group(1)
                break
            if i > 400:
                break
    text = " ".join(lines)
    return re.sub(r"\s+", " ", text).strip(), kind


def first_sentence(text):
    """Up to the first '. ' that ends a sentence (followed by a capital letter or digit), outside brackets."""
    text = text.strip()
    if text.startswith("(") and text.endswith(")") and text.count("(") == 1:
        text = text[1:-1]  # the whole description in brackets
    depth = 0
    for i, ch in enumerate(text):
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth = max(0, depth - 1)
        elif ch == "." and depth == 0 and i + 2 < len(text) and text[i + 1] == " " and re.match(r"[A-Z0-9(-]", text[i + 2]):
            before = text[max(0, i - 4): i]
            if not re.search(r"(e\.g|i\.e|etc|vs)$", before):
                return unwrap(text[:i])
    return unwrap(text)


def unwrap(s):
    s = s.strip().rstrip(" .")
    if s.startswith("(") and s.endswith(")") and s.count("(") == 1:
        s = s[1:-1].strip()
    return s


def plain(desc, limit=170):
    desc = re.sub(r"\s*\((?:%s)\)" % HEX, "", desc)  # "Foo_13B6A8 (0x13B6A8)" -> "Foo_13B6A8"
    desc = re.sub(r"\(sho_functions\.csv size:[^)]*\)", "", desc)
    desc = re.sub(r"\s+", " ", desc).strip(" ;,")
    if re.match(r"[a-z][a-z']{2,}\b(?![-+_>(\[.*])", desc):  # an English word, not a variable like obj+0x10
        desc = desc[0].upper() + desc[1:]
    if len(desc) > limit:
        cut = desc.rfind(" ", 0, limit - 1)
        desc = desc[: cut if cut > 60 else limit - 1].rstrip(" ,;:(") + "…"
    return desc


def describe_header(text, addr, name):
    """'0x197100 IdHash(name, max): the game's hash ...' -> (args, description)."""
    m = re.match(r"0x[0-9A-Fa-f]+(?:\s+[\w:~]+)?\s*(\([^)]*\))?\s*:?\s*(.*)", text)
    if not m:
        return "", ""
    return (m.group(1) or ""), m.group(2)


def derive_from_name(name, kind):
    words = split_words(name)
    if not words:
        return ""
    s = " ".join(words)
    s = s[0].upper() + s[1:]
    tail = {"Leaf": " (calls nothing)", "Calls": ""}.get(kind, "")
    return f"{s} (from the name only; no description in the file){tail}"


def load_notes(notes_dir):
    found = {}
    rx = re.compile(r"^\s*[-*]\s*`?0x([0-9A-Fa-f]{5,8})`?\s+`?([\w:~]+)`?[^:]*:\s*(.+)")
    for fn in sorted(os.listdir(notes_dir)) if os.path.isdir(notes_dir) else []:
        if not fn.endswith(".md"):
            continue
        with open(os.path.join(notes_dir, fn), encoding="utf-8", errors="replace") as f:
            for line in f:
                m = rx.match(line)
                if m:
                    found.setdefault(int(m.group(1), 16), m.group(3).strip())
    return found


def load_batches(path):
    batches = {}
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            if line.lstrip().startswith("#") or not line.strip():
                continue
            parts = line.split()
            if len(parts) >= 3 and parts[0].isdigit():
                batches[parts[2]] = (parts[0], parts[1])  # last line wins
            elif len(parts) == 1:
                batches.setdefault(parts[0], ("?", "?"))
    return batches


def worker_for(batch):
    if not batch.isdigit():
        return "?"
    return WORKERS.get(int(batch) // 100, "?")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    here = os.path.dirname(os.path.abspath(__file__))
    ap.add_argument("--root", default=os.path.dirname(here), help="the sho-decomp-clean folder")
    ap.add_argument("--out", default=None, help="output .md (default ROOT/decomp/FUNCTIONS.md)")
    a = ap.parse_args()

    decomp = os.path.join(a.root, "decomp")
    src = os.path.join(decomp, "src")
    out_md = a.out or os.path.join(decomp, "FUNCTIONS.md")
    out_csv = os.path.splitext(out_md)[0] + ".csv"

    batches = load_batches(os.path.join(decomp, "BATCHES.txt"))
    notes = load_notes(os.path.join(decomp, "notes"))

    # 1700 (decomp cleanup): list entries that are not functions (dead delay-slot fragments, fragments only) are in
    # decomp/NOT_FUNCTIONS.csv; they and placeholder files (no PS2X_DECOMP line: a duplicate taken out, kept only
    # because BATCHES.txt is append only) are not listed or counted
    not_fns = set()
    nf_path = os.path.join(decomp, "NOT_FUNCTIONS.csv")
    if os.path.exists(nf_path):
        with open(nf_path, encoding="utf-8") as f:
            not_fns = {int(r["address"], 16) for r in csv.DictReader(f)}
    skipped = []
    rows = []
    for fn in sorted(os.listdir(src)):
        m = re.match(r"([0-9A-Fa-f]{8})_(.+)\.cpp$", fn)
        if not m:
            continue
        addr = int(m.group(1), 16)
        name = m.group(2)
        text, kind = read_header(os.path.join(src, fn))
        if not kind or addr in not_fns:
            skipped.append(fn)
            continue
        args, body = describe_header(text, addr, name)
        source = "file"
        desc = plain(first_sentence(body)) if body else ""
        if len(desc) < 8 and addr in notes:
            desc, source = plain(first_sentence(notes[addr])), "notes"
        if len(desc) < 8:
            desc, source = derive_from_name(name, kind), "name"
        batch, kit = batches.get(fn, ("?", "?"))
        rows.append(dict(addr=addr, name=name, args=args, area=guess_area(name, desc), desc=desc,
                         kind=kind or "?", batch=batch, worker=worker_for(batch), kit=kit, file=fn, source=source))
    rows.sort(key=lambda r: (r["addr"], r["file"]))

    # Summary numbers
    areas = {}
    for r in rows:
        areas[r["area"]] = areas.get(r["area"], 0) + 1
    workers = {}
    for r in rows:
        workers[r["worker"]] = workers.get(r["worker"], 0) + 1
    from_name = sum(r["source"] == "name" for r in rows)
    from_notes = sum(r["source"] == "notes" for r in rows)
    not_in_batches = [r["file"] for r in rows if r["batch"] == "?"]

    def cell(s):
        return s.replace("|", "\\|")

    now = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
    out = []
    out.append("# Decompiled functions\n")
    out.append(f"Every hand-written function in `decomp/src`, sorted by address. {len(rows):,} functions, made {now}.\n")
    out.append("List entries that are not functions (dead delay-slot fragments and fragments) are not listed or counted: "
               "they are recorded in NOT_FUNCTIONS.md. The EE kernel call stubs (0x320F00 and up, batch 1700) are listed."
               + (f" {len(skipped)} placeholder files in src are left out: " + ", ".join(f"`{f}`" for f in skipped) + "."
                  if skipped else "") + "\n")
    out.append("Made by `tools/make_function_list.py` from `decomp/src` (each file's top comment), `decomp/BATCHES.txt` "
               "and `decomp/notes`. Do not edit by hand: re-run the script after new batches.\n")
    out.append("- **Area** is a best guess from the function's name and description, not checked by hand.")
    out.append("- **Kind**: Leaf = calls no other function, Calls = calls others.")
    out.append(f"- Description is the first sentence of the file's top comment ({len(rows) - from_name - from_notes:,} functions), "
               f"else the batch notes ({from_notes:,}), else made from the name ({from_name:,}, marked).\n")
    out.append("## Count by area\n")
    out.append("The same list grouped by area is in FUNCTIONS_BY_AREA.md.\n")
    out.append("| Area | Functions |\n|---|---:|")
    for k, v in sorted(areas.items(), key=lambda kv: -kv[1]):
        out.append(f"| {k} | {v:,} |")
    out.append("\n## Count by worker\n")
    out.append("| Worker | Functions |\n|---|---:|")
    for k, v in sorted(workers.items(), key=lambda kv: -kv[1]):
        out.append(f"| {k} | {v:,} |")
    if not_in_batches:
        out.append(f"\nFiles in src with no batch line in BATCHES.txt ({len(not_in_batches)}): "
                   + ", ".join(f"`{f}`" for f in not_in_batches[:40]) + (" …" if len(not_in_batches) > 40 else ""))

    out.append("\n## All functions by address\n")
    out.append("| Address | Name | Area | What it does | Kind | Batch | Worker |\n|---|---|---|---|---|---|---|")
    for r in rows:
        out.append(f"| 0x{r['addr']:06X} | {cell(r['name'])} | {r['area']} | {cell(r['desc'])} | {r['kind']} | {r['batch']} | {r['worker']} |")

    by_area = ["# Decompiled functions by area\n",
               f"The {len(rows):,} functions of FUNCTIONS.md grouped by area (a best guess from the name), "
               f"address order inside each area. Made {now} by `tools/make_function_list.py`.\n"]
    for area in sorted(areas, key=lambda k: -areas[k]):
        by_area.append(f"## {area} ({areas[area]:,})\n")
        by_area.append("| Address | Name | What it does | Batch |\n|---|---|---|---|")
        for r in rows:
            if r["area"] == area:
                by_area.append(f"| 0x{r['addr']:06X} | {cell(r['name'])} | {cell(r['desc'])} | {r['batch']} |")
        by_area.append("")
    out_area = os.path.splitext(out_md)[0] + "_BY_AREA.md"
    tmp = out_area + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(by_area) + "\n")
    os.replace(tmp, out_area)

    tmp = out_md + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out) + "\n")
    os.replace(tmp, out_md)

    tmp = out_csv + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f)
        w.writerow(["address", "name", "args", "area", "description", "kind", "batch", "worker", "kit", "file", "description_from"])
        for r in rows:
            w.writerow([f"0x{r['addr']:06X}", r["name"], r["args"], r["area"], r["desc"], r["kind"], r["batch"],
                        r["worker"], r["kit"], r["file"], r["source"]])
    os.replace(tmp, out_csv)

    print(f"{len(rows)} functions -> {out_md}, {out_area}, {out_csv}")
    if skipped:
        print(f"  left out {len(skipped)} placeholder / not-a-function files: {', '.join(skipped)}")
    print(f"  descriptions: {len(rows) - from_name - from_notes} from files, {from_notes} from notes, {from_name} from names")
    if not_in_batches:
        print(f"  {len(not_in_batches)} files have no BATCHES.txt line")
    return 0


if __name__ == "__main__":
    sys.exit(main())
