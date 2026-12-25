"""Hand test, step 4a: AMOS commands the hand 30 s on, 30 s off; the hand's frames must follow.

  python hand_test.py PORT OUT.jsonl [--red] [HAND_PORT]  record 300 s (red: 120 s), then judge;
                                                  HAND_PORT: the hand's own lines go to OUT-hand.jsonl
  python hand_test.py --analyze OUT.jsonl [--red]  judge an existing record

Frozen before the first run, the first 3 s after each switch of act dropped: frames
from the hand (hand >= 10) in at least 95% of the act=1 seconds and at most 5% of
the act=0 seconds; no birth; at least 4096 bytes of stack left at the end.
Red control, the hand unplugged: hand == 0 in every second.
With several hands (`links`, one [frames, n, rssi, motion] per hand) the same bar
holds for each hand; a record without `links` is judged by `hand` alone.
"""
import sys
sys.dont_write_bytecode = True
import json, time
from wave_test import run


def judge(path, red):
    every = [json.loads(line) for line in open(path)]
    rows = [r["eye"] for r in every if "act" in r["eye"]]
    births = sum("birth" in r["eye"] for r in every)
    hands = len(rows[0].get("links", [0]))
    frames = lambda e, i: e["links"][i][0] if "links" in e else e["hand"]
    if red:
        ok = all(frames(e, i) == 0 for e in rows for i in range(hands)) and births == 0
        print(f"red: {len(rows)} s, hand frames in {sum(any(frames(e, i) > 0 for i in range(hands)) for e in rows)}, births {births} {'PASS' if ok else 'FAIL'}")
        return ok
    kept, prev, since = [], None, 0
    for e in rows:
        if e["act"] != prev:
            prev, since = e["act"], e["t"]
        if e["t"] - since >= 3000:
            kept.append(e)
    share = lambda a, i: sum(frames(e, i) >= 10 for e in kept if e["act"] == a) / max(1, sum(e["act"] == a for e in kept))
    stack = [e["stack"] for e in rows if "stack" in e][-1]
    both = all(any(e["act"] == a for e in kept) for a in (0, 1))  # a record without silence never tests it
    ok = both and births == 0 and stack >= 4096
    for i in range(hands):
        on, off = share(1, i), share(0, i)
        ok = ok and on >= 0.95 and off <= 0.05
        print(f"hand {i}: act=1: hand in {on:.1%} of {sum(e['act'] == 1 for e in kept)} s; act=0: hand in {off:.1%} of "
              f"{sum(e['act'] == 0 for e in kept)} s")
    print(f"births {births}; stack {stack} {'PASS' if ok else 'FAIL'}")
    return ok


if __name__ == "__main__":
    red = "--red" in sys.argv
    if sys.argv[1] != "--analyze":
        hand = [a for a in sys.argv[3:] if a != "--red"]
        if hand:  # the hand's reboots and reset reasons, beside AMOS's record
            import serial, threading
            def listen(port=serial.Serial(hand[0], 115200, timeout=0.2), out=open(sys.argv[2][:-6] + "-hand.jsonl", "w")):
                while True:
                    line = port.readline().decode("utf-8", "replace").strip()
                    if line.startswith("{"):
                        out.write(json.dumps({"at": round(time.time(), 2), "hand": line}) + "\n"); out.flush()
            threading.Thread(target=listen, daemon=True).start()
        run(sys.argv[1], sys.argv[2], [("hand", 120 if red else 300, None)])
    sys.exit(0 if judge(sys.argv[2], red) else 1)
