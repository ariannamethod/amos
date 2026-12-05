"""Wave gate for the AMOS 3 eye (macOS: spoken and on-screen cues).

  python wave_test.py PORT OUT.jsonl [--link]      run the cued test, then judge it
  python wave_test.py --analyze OUT.jsonl [--link] judge an existing record

Frozen criterion: drop the first 3 s of each phase; the median motion while
waving must be at least 2x the median of the preceding still phase, in both
repetitions. Needs pyserial for a live run.

--link, for a record made with the link build: judged twice, the access point's
`motion` is reported and the hand's `hm` gives the verdict. Without it `hm` is
ignored; the default firmware prints it as 0 when no hand transmits. The link's
first two records ran under the 2x bar and are judged by it. From then on,
frozen 2026-12-05 before the next run, `hm` is judged by rank: in each
repetition every second of waving is above every second of the still phase
(AUC 1.0); the ratio is still printed.
"""
import json, os, shutil, statistics, subprocess, sys, time

RATIO_BAR = {"link-20261205-wave.jsonl", "link-20261205-wave-2.jsonl"}  # ran before the rank bar
PLAN = [("prep", 30, "Get ready. Test starts in thirty seconds."), ("still1", 30, "Sit still"),
        ("wave1", 30, "Wave now"), ("still2", 30, "Sit still"), ("wave2", 30, "Wave now")]
LOCK = "/tmp/claude-say-lock"  # shared with the other speakers on this Mac: one voice at a time


def cue(text):
    if not text:
        return
    got = False
    for _ in range(120):  # same 60 s cap as the hooks; a dead holder's lock is taken over
        try:
            os.mkdir(LOCK)
            got = True
            break
        except FileExistsError:
            pass
        try:
            os.kill(int(open(LOCK + "/pid").read()), 0)
        except ProcessLookupError:
            shutil.rmtree(LOCK, ignore_errors=True)
            continue
        except (OSError, ValueError):
            pass
        time.sleep(0.5)
    if got:
        open(LOCK + "/pid", "w").write(str(os.getpid()))
    subprocess.Popen(["osascript", "-e", f'display notification "{text}" with title "AMOS eye"'])
    subprocess.run(["say", text])  # the phase starts once the cue has been spoken
    if got:
        shutil.rmtree(LOCK, ignore_errors=True)


def run(port, out, plan=PLAN):
    import serial
    eye = serial.Serial(port, 115200, timeout=0.2)
    with open(out, "w") as f:
        for phase, seconds, text in plan:
            cue(text)
            t0, buf = time.time(), b""
            while time.time() - t0 < seconds:
                buf += eye.read(4096)
                while b"\n" in buf:
                    line, buf = buf.split(b"\n", 1)
                    s = line.decode("utf-8", "replace").strip()
                    if not s.startswith("{"):
                        continue
                    try:
                        f.write(json.dumps({"phase": phase, "dt": round(time.time() - t0, 2), "eye": json.loads(s)}) + "\n")
                    except ValueError:
                        pass  # a line cut while waiting for the voice lock
    cue("Done")


def judge(path, key="motion"):
    every = [json.loads(line) for line in open(path)]
    rows = [r for r in every if key in r["eye"]]
    births = sum("birth" in r["eye"] for r in every)
    med, val = {}, {}
    for phase, _, _ in PLAN:
        m = val[phase] = [r["eye"][key] for r in rows if r["phase"] == phase and r["dt"] >= 3]
        med[phase] = statistics.median(m)
        print(f"{phase:7s} n={len(m):2d} median={med[phase]:.4f}")
    ok = True
    for i in "12":
        ratio = med["wave" + i] / med["still" + i]
        ok &= ratio >= 2
        print(f"rep {i}: ratio {ratio:.2f} {'PASS' if ratio >= 2 else 'FAIL'}")
    if key == "hm":  # the link's bar by rank replaces the ratio, except for the records that ran before it
        rank = os.path.basename(path) not in RATIO_BAR
        if rank:
            ok = True
        for i in "12":
            w, s = val["wave" + i], val["still" + i]
            auc = sum((x > y) + 0.5 * (x == y) for x in w for y in s) / len(w) / len(s)
            if rank:
                ok &= auc == 1
            print(f"rep {i}: every waving second above every still one, AUC {auc:.3f} "
                  + (("PASS" if auc == 1 else "FAIL") if rank else "(reported; this record ran under the 2x bar)"))
    if key == "motion" and any("glyph" in r["eye"] for r in rows):  # glyphs come from the access point's motion
        # The subject's own sign: the glyph that wins most often while waving must
        # differ from the one that wins most often while still, in both repetitions.
        mode = lambda p: statistics.mode([r["eye"]["glyph"] for r in rows if r["phase"] == p and r["dt"] >= 3])
        for i in "12":
            still, wave = mode("still" + i), mode("wave" + i)
            ok &= still != wave
            print(f"rep {i}: glyph still {still} wave {wave} {'PASS' if still != wave else 'FAIL'}")
    # One life per test: a rebirth during the record means the subject died.
    print(f"births during the test: {births} {'PASS' if births == 0 else 'FAIL'}")
    return ok and births == 0


if __name__ == "__main__":
    link = "--link" in sys.argv
    args = [a for a in sys.argv[1:] if a != "--link"]
    if args[0] != "--analyze":
        run(args[0], args[1])
    ok = judge(args[1])
    if link:
        print("the hand's link:")
        ok = judge(args[1], "hm")
    sys.exit(0 if ok else 1)
