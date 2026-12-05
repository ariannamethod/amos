"""Room test for the AMOS 3 eye: leave, come back moving, stand still by the board, leave again.

  python room_test.py PORT OUT.jsonl [--link]      run the cued test, then judge it
  python room_test.py --analyze OUT.jsonl [--link] judge an existing record

Wait at least 10 m from the door: the field passes through it. Start a two-minute
timer when you hear "Leave the room"; come back when it rings,
keep moving until "Stand still by the board"; the same timer again for "Leave the
room again". Frozen before the first run, the
first 3 s of each phase dropped:
1. entering moves the field: median motion while back and moving is at least 2x
   the empty room's, and the glyph that wins most often differs from the empty room's;
2. prediction, reported either way: standing still by the board stays below 2x the
   empty room and wins the empty room's glyph (the eye sees motion, not presence);
3. no birth inside the record;
4. added 2026-12-05, frozen before its first run, only for records with a second
   empty room: presence by level. The median RSSI while standing still differs from
   the mean of the two empty rooms by at least 2 dB and by at least twice the drift
   between them;
5. added 2026-12-05 after a clean record, frozen before the next run, same records:
   presence by the floor. The median motion while standing still is at least 1.15x
   the median of both empty rooms, and a second standing still exceeds a second of
   empty room in at least 75% of pairs (AUC >= 0.75).

--link, for a record made with the link build (the default firmware prints the
link's fields as 0 when no hand transmits), judges it twice: the access point's `motion` and
`rssi` are reported, and the hand's `hm` and `hrssi` give the verdict, by
criteria 1 (without the glyph), 3, 4 and 5, frozen 2026-12-05 before the link's
first run.
"""
import sys
sys.dont_write_bytecode = True
import json, statistics
from wave_test import run

PLAN = [("prep", 30, "Get ready. Test starts in thirty seconds."),
        ("leave", 20, "Leave the room now. Wait at least ten meters from the door. Come back in two minutes."),
        ("away", 100, None),
        ("back", 40, "Come in and move around"),
        ("stand", 60, "Stand still by the board"),
        ("leave2", 20, "Leave the room again. Wait at least ten meters from the door. Come back in two minutes."),
        ("away2", 100, None),
        ("return", 5, "Come back in")]


def judge(path, key="motion", level="rssi"):
    every = [json.loads(line) for line in open(path)]
    rows = [r for r in every if key in r["eye"] and r["dt"] >= 3]
    births = sum("birth" in r["eye"] for r in every)
    glyphs = key == "motion"  # glyphs come from the access point's motion
    med, mode = {}, {}
    for p in ("away", "back", "stand"):
        eye = [r["eye"] for r in rows if r["phase"] == p]
        med[p] = statistics.median([e[key] for e in eye])
        mode[p] = statistics.mode([e.get("glyph") for e in eye]) if glyphs else None
        print(f"{p:5s} n={len(eye):3d} median={med[p]:.4f} glyph={mode[p]}")
    back, stand = med["back"] / med["away"], med["stand"] / med["away"]
    ok = back >= 2 and (not glyphs or mode["back"] != mode["away"])
    print(f"1 back and moving: ratio {back:.2f}, glyph {mode['back']} vs {mode['away']} {'PASS' if ok else 'FAIL'}")
    seen = stand >= 2 or (glyphs and mode["stand"] != mode["away"])
    print(f"2 standing still: ratio {stand:.2f}, glyph {mode['stand']} vs {mode['away']}: "
          + ("the eye sees a still person" if seen else "as predicted, motion only"))
    print(f"3 births during the test: {births} {'PASS' if births == 0 else 'FAIL'}")
    if any(r["phase"] == "away2" for r in rows):
        rssi = {p: statistics.median([r["eye"][level] for r in rows if r["phase"] == p]) for p in ("away", "stand", "away2")}
        shift, drift = abs(rssi["stand"] - (rssi["away"] + rssi["away2"]) / 2), abs(rssi["away2"] - rssi["away"])
        level = shift >= 2 and shift >= 2 * drift
        print(f"4 presence by rssi: empty {rssi['away']} / {rssi['away2']}, standing still {rssi['stand']}, "
              f"shift {shift:.1f} dB, drift {drift:.1f} dB {'PASS' if level else 'FAIL'}")
        ok &= level
        empty = [r["eye"][key] for r in rows if r["phase"] in ("away", "away2")]
        still = [r["eye"][key] for r in rows if r["phase"] == "stand"]
        auc = sum((x > y) + 0.5 * (x == y) for x in still for y in empty) / len(still) / len(empty)
        floor = statistics.median(still) / statistics.median(empty)
        breath = floor >= 1.15 and auc >= 0.75
        print(f"5 presence by the floor: still/empty {floor:.2f}, AUC {auc:.3f} {'PASS' if breath else 'FAIL'}")
        ok &= breath
    return ok and births == 0


if __name__ == "__main__":
    link = "--link" in sys.argv
    args = [a for a in sys.argv[1:] if a != "--link"]
    if args[0] != "--analyze":
        run(args[0], args[1], PLAN)
    ok = judge(args[1])
    if link:
        print("the hand's link:")
        ok = judge(args[1], "hm", "hrssi")
    sys.exit(0 if ok else 1)
