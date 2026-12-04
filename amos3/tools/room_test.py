"""Room test for the AMOS 3 eye: leave, come back moving, stand still by the board.

  python room_test.py PORT OUT.jsonl      run the cued test, then judge it
  python room_test.py --analyze OUT.jsonl judge an existing record

Start a two-minute timer when you hear "Leave the room"; come back when it rings,
keep moving until "Stand still by the board". Frozen before the first run, the
first 3 s of each phase dropped:
1. entering moves the field: median motion while back and moving is at least 2x
   the empty room's, and the glyph that wins most often differs from the empty room's;
2. prediction, reported either way: standing still by the board stays below 2x the
   empty room and wins the empty room's glyph (the eye sees motion, not presence);
3. no birth inside the record.
"""
import sys
sys.dont_write_bytecode = True
import json, statistics
from wave_test import run

PLAN = [("prep", 30, "Get ready. Test starts in thirty seconds."),
        ("leave", 20, "Leave the room now. Come back in two minutes."),
        ("away", 100, None),
        ("back", 40, "Come in and move around"),
        ("stand", 60, "Stand still by the board")]


def judge(path):
    every = [json.loads(line) for line in open(path)]
    rows = [r for r in every if "motion" in r["eye"] and r["dt"] >= 3]
    births = sum("birth" in r["eye"] for r in every)
    med, mode = {}, {}
    for p in ("away", "back", "stand"):
        eye = [r["eye"] for r in rows if r["phase"] == p]
        med[p] = statistics.median([e["motion"] for e in eye])
        mode[p] = statistics.mode([e["glyph"] for e in eye])
        print(f"{p:5s} n={len(eye):3d} median={med[p]:.4f} glyph={mode[p]}")
    back, stand = med["back"] / med["away"], med["stand"] / med["away"]
    ok = back >= 2 and mode["back"] != mode["away"]
    print(f"1 back and moving: ratio {back:.2f}, glyph {mode['back']} vs {mode['away']} {'PASS' if ok else 'FAIL'}")
    seen = stand >= 2 or mode["stand"] != mode["away"]
    print(f"2 standing still: ratio {stand:.2f}, glyph {mode['stand']} vs {mode['away']}: "
          + ("the eye sees a still person" if seen else "as predicted, motion only"))
    print(f"3 births during the test: {births} {'PASS' if births == 0 else 'FAIL'}")
    return ok and births == 0


if __name__ == "__main__":
    if sys.argv[1] != "--analyze":
        run(sys.argv[1], sys.argv[2], PLAN)
    sys.exit(0 if judge(sys.argv[2]) else 1)
