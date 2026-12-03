"""Wave gate for the AMOS 3 eye (macOS: spoken and on-screen cues).

  python wave_test.py PORT OUT.jsonl      run the cued test, then judge it
  python wave_test.py --analyze OUT.jsonl judge an existing record

Frozen criterion: drop the first 3 s of each phase; the median motion while
waving must be at least 2x the median of the preceding still phase, in both
repetitions. Needs pyserial for a live run.
"""
import json, statistics, subprocess, sys, time

PLAN = [("prep", 30, "Get ready. Test starts in thirty seconds."), ("still1", 30, "Sit still"),
        ("wave1", 30, "Wave now"), ("still2", 30, "Sit still"), ("wave2", 30, "Wave now")]


def cue(text):
    subprocess.Popen(["say", text])
    subprocess.Popen(["osascript", "-e", f'display notification "{text}" with title "AMOS eye"'])


def run(port, out):
    import serial
    eye = serial.Serial(port, 115200, timeout=0.2)
    with open(out, "w") as f:
        for phase, seconds, text in PLAN:
            cue(text)
            t0, buf = time.time(), b""
            while time.time() - t0 < seconds:
                buf += eye.read(4096)
                while b"\n" in buf:
                    line, buf = buf.split(b"\n", 1)
                    s = line.decode("utf-8", "replace").strip()
                    if s.startswith("{"):
                        f.write(json.dumps({"phase": phase, "dt": round(time.time() - t0, 2), "eye": json.loads(s)}) + "\n")
    cue("Done")


def judge(path):
    rows = [json.loads(line) for line in open(path)]
    med = {}
    for phase, _, _ in PLAN:
        m = [r["eye"]["motion"] for r in rows if r["phase"] == phase and r["dt"] >= 3]
        med[phase] = statistics.median(m)
        print(f"{phase:7s} n={len(m):2d} median={med[phase]:.4f}")
    ok = True
    for i in "12":
        ratio = med["wave" + i] / med["still" + i]
        ok &= ratio >= 2
        print(f"rep {i}: ratio {ratio:.2f} {'PASS' if ratio >= 2 else 'FAIL'}")
    return ok


if __name__ == "__main__":
    if sys.argv[1] != "--analyze":
        run(sys.argv[1], sys.argv[2])
    sys.exit(0 if judge(sys.argv[2]) else 1)
