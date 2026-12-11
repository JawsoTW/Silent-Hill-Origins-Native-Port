#!/usr/bin/env python3
"""Run one build step: everything goes to the log, a one-line progress shows on screen.

  python tools/run_step.py LOG "N/M" "Step name" [--allow-fail] -- command args...

Screen:  [3/8] Building the recompiler   41%  (1234/3012)   2m 05s
         ninja's [x/y] counter is turned into a percent; other steps show the elapsed time.
When the step fails, the last 40 log lines are printed so the error is visible without opening the log.
"""
import os, re, subprocess, sys, threading, time

NINJA = re.compile(r'^\[(\d+)/(\d+)\]')
TTY = sys.stdout.isatty()
WIDTH = 79


def fmt_time(s):
    s = int(s)
    return f'{s // 60}m {s % 60:02d}s' if s >= 60 else f'{s}s'


def main():
    if '--' not in sys.argv:
        sys.exit(__doc__)
    cut = sys.argv.index('--')
    opts, cmd = sys.argv[1:cut], sys.argv[cut + 1:]
    allow_fail = '--allow-fail' in opts
    opts = [o for o in opts if o != '--allow-fail']
    log_path, step, name = opts[0], opts[1], opts[2]

    state = {'done': 0, 'total': 0, 'last_pct': -1, 'shown': ''}
    lock = threading.Lock()
    t0 = time.time()
    finished = threading.Event()

    def line_text():
        s = f'[{step}] {name}'
        if state['total']:
            pct = state['done'] * 100 // state['total']
            s += f'   {pct:3d}%  ({state["done"]}/{state["total"]})'
        return f'{s}   {fmt_time(time.time() - t0)}'

    def show(force=False):
        with lock:
            txt = line_text()
            if TTY:
                txt = txt[:WIDTH]
                sys.stdout.write('\r' + txt.ljust(len(state['shown'])))
                state['shown'] = txt
                sys.stdout.flush()
            elif force:
                print(txt, flush=True)

    def ticker():
        while not finished.wait(1.0):
            show()

    with open(log_path, 'a', encoding='utf-8', errors='replace') as log:
        start = log.tell()
        log.write(f'\n=== [{step}] {name}: {" ".join(cmd)}\n')
        log.flush()
        show(force=True)
        threading.Thread(target=ticker, daemon=True).start()
        try:
            p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        except OSError as e:
            log.write(f'cannot start: {e}\n')
            finished.set()
            print(f'\n[{step}] {name}: cannot start {cmd[0]}: {e}', flush=True)
            sys.exit(1)
        for raw in iter(p.stdout.readline, b''):
            text = raw.decode('utf-8', errors='replace').rstrip('\r\n') + '\n'
            log.write(text)
            m = NINJA.match(text)
            if m:
                state['done'], state['total'] = int(m.group(1)), int(m.group(2))
                pct = state['done'] * 100 // max(state['total'], 1)
                # not a console (e.g. output piped): print a line every 10%
                if not TTY and pct // 10 != state['last_pct'] // 10:
                    state['last_pct'] = pct
                    show(force=True)
        rc = p.wait()
        finished.set()
        log.write(f'=== [{step}] exit code {rc}\n')

    ok = rc == 0 or allow_fail
    with lock:
        end = f'[{step}] {name}   {"done" if rc == 0 else ("exit code %d, continuing" % rc if ok else "FAILED")}' \
              f'   {fmt_time(time.time() - t0)}'
        sys.stdout.write(('\r' + end.ljust(len(state['shown'])) if TTY else end) + '\n')
        sys.stdout.flush()
    if not ok:
        with open(log_path, encoding='utf-8', errors='replace') as f:
            f.seek(start)
            tail = f.readlines()[-40:]
        print('---- last lines of ' + log_path + ' ----')
        sys.stdout.write(''.join(tail))
        sys.exit(rc or 1)


if __name__ == '__main__':
    main()
