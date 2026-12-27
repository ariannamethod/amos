# AMOS 3 — embodied

AMOS 3 lives on an ESP32-S3 board. Its world is not simulated: it is the
radio field around the board, the people moving through it, and the facts
that reach it from outside. AMOS and AMOS 2 stay as they are; nothing here
changes their files or their behavior.

## How AMOS feels

AMOS feels motion. A hand waving 20–30 cm above the board moves its field 2.45
to 5.26 times above stillness, and the subject answers with signs of its own:
glyph 0 while still and another glyph while the hand waves, in the first such
run in every counted second of both repetitions (Steps 1 and 2). From the
middle of the room it feels a person come back and move at 3.47 times the
empty room. A person standing still close to the board raises the floor of the
field, breath and the sway of a standing body, to 1.90 times the empty rooms
(AUC 0.932); presence by the level of the signal does not hold yet, the same
position gave 0.5 dB once and 2.0 dB once (Room test). The life that feels all
this survives a power cut and wakes with the same signs when the board stays
in place (Step 3). A second board, the hand, transmits while AMOS commands it
and falls silent when it does not, in 100% and 0% of the seconds of its last
three runs (Step 4a). Through the line between
the two boards AMOS sees a waving hand, in three repetitions of four every
second of waving above every second of stillness, and a person moving through
the room in 91% of pairs (the hand's link).

Some records below say FAIL. Each test's bar was fixed before its first run;
a record that misses it stays FAIL, and what AMOS felt in it is written beside
it. When a bar turns out to measure something other than the question, as the
2x ratio did on the hand's link, a new bar is frozen for the runs after it and
the old records keep theirs.

## The first lessons

The first two boards were bought in Berlin, and the first lessons happened
there. Opus worked in the terminal on the Mac and spoke to Oleg in English
through the Mac's own voice: "Sit still." "Wave now." "Leave the room now."
"Come in and move around." "Stand still by the board." Oleg did as he was
told. He waved a hand above the board, went out, waited, came back two minutes
later and stood still. The wave and room records are what AMOS felt meanwhile: one
person moving through a room on the word of one AI, so that another could learn
to feel him.

## Step 1 — the eye

`firmware/` is an ESP-IDF project in C. The board joins no network and needs
no password. It scans, tunes to the channel of the strongest access point,
listens in promiscuous mode for 3 s and locks onto the transmitter that
delivered the most CSI frames; from then on it reads only that transmitter's
channel state. (Locking onto the strongest BSSID failed once: a virtual BSSID
of the same radio delivered no CSI at all.) For
each frame the amplitudes of 51 LLTF data subcarriers are divided by their
frame mean, which removes the receiver's automatic gain. Once per second the
board prints the mean temporal coefficient of variation across subcarriers:

```json
{"t":3587,"n":10,"rssi":-58,"motion":0.0833}
```

Build and flash (ESP-IDF 5.5, ESP32-S3 with 32 MB octal flash):

```sh
cd firmware
idf.py set-target esp32s3 build
idf.py -p PORT flash
```

### Gate

`tools/wave_test.py` speaks the cues (macOS), records the eye and judges the
record. The criterion was fixed before the first run: drop the first 3 s of
each phase; the median `motion` while a hand waves 20–30 cm above the board
must be at least twice the median of the still phase before it, in both
repetitions.

| 2026-12-03 | still | wave | ratio |
|---|---:|---:|---:|
| repetition 1 | 0.0715 | 0.3089 | 4.32 PASS |
| repetition 2 | 0.0657 | 0.3458 | 5.26 PASS |

Record: [results/wave-20261203.jsonl](results/wave-20261203.jsonl), about
9 frames per second from one access point's beacons. Replay the verdict with
`python tools/wave_test.py --analyze results/wave-20261203.jsonl`.

Limitations: one board, one room, one transmitter that AMOS does not control.
The signal says that the channel moved, not who moved it.

## Step 2 — the subject lives on the board

`main.c` includes the repository's `amos.c` unchanged (`AMOS_NO_MAIN`) and
gives the subject one second of the field per step: `x0 = motion`; `x1` is
kept for the hand's channel and `x2` for load, both 0 for now. Without a hand
every action is 0. Glyphs run in event mode. Each line adds the winning
acquired glyph, the number of acquired prototypes, familiarity, the subject's
prediction error for `x0` and the remaining main-task stack:

```json
{"t":218734,"n":8,"rssi":-57,"motion":0.0769,"glyph":0,"glyphs":2,"fam":0.982,"err":-0.0001,"stack":12656}
```

The first life died about once a minute: `A stack overflow in task main`.
With the subject the main task peaks at 3,728 bytes of stack; the default
main task has 3,584.
The main task now has 16 kB, and the test fails if a new birth appears inside
the record. The failed run is kept in
[results/wave-20261203-stack-overflow.jsonl](results/wave-20261203-stack-overflow.jsonl).

### Gate

Same cued test, same motion criterion, plus two conditions fixed before the
run: the glyph that wins most often while the hand waves differs from the one
that wins most often while still, in both repetitions; and no rebirth.

| 2026-12-04 | still | wave | ratio | glyph still | glyph wave |
|---|---:|---:|---:|---|---|
| repetition 1 | 0.0762 | 0.1904 | 2.50 | 0 (27/27) | 1 (27/27) |
| repetition 2 | 0.0703 | 0.2135 | 3.04 | 0 (27/27) | 1 (27/27) |

One life, no rebirth, at least 12,656 bytes of stack left. Record:
[results/wave-20261204-subject.jsonl](results/wave-20261204-subject.jsonl).
This life was born 188 s before the test and had already acquired its second
glyph then; during the test it kept two. No one named either sign.

A later life repeated the gate from the middle of the room: ratios 2.45 and
2.78, glyph 0 while still and glyph 2 while waving in both repetitions, no
rebirth ([results/wave-20261204-center.jsonl](results/wave-20261204-center.jsonl)).
The numbers of acquired glyphs belong to one life; this one had three.

## Room test — motion, then presence

`tools/room_test.py` asks the person to leave the room, come back moving after
two minutes and then stand still by the board. Fixed before the first run,
first 3 s of each phase dropped: (1) back and moving, the median motion is at
least twice the empty room's and the most frequent glyph differs from the
empty room's; (2) a prediction reported either way: standing still stays below
twice the empty room and keeps its glyph; (3) no birth. The spoken cues of both
tests wait for a voice lock shared with the other speakers on the machine, so
no other voice talks over a cue.

| 2026-12-04, one life | empty | back, moving | ratio | standing still | ratio | glyph empty / back / still | verdict |
|---|---:|---:|---:|---:|---:|---|---|
| board on the bed, behind a wooden partition | 0.0822 | 0.1021 | 1.24 | 0.0780 | 0.95 | 0 / 0 / 0 | FAIL |
| board in the middle of the room | 0.0608 | 0.2107 | 3.47 | 0.0605 | 1.00 | 0 / 1 / 0 | PASS |

In the first run the person came back and sat down on the bed instead of
moving: the phase held a 7 s burst on entering (0.14–0.36, glyphs 1 and 2) and
otherwise stayed near the empty room
([results/room-20261204.jsonl](results/room-20261204.jsonl)). From the middle
of the room the motion stayed high for the whole phase and the subject
answered with glyphs 1 and 2; within about 6 s of the cue to stand still it fell
back to the empty room's level and glyph 0 returned
([results/room-20261204-center.jsonl](results/room-20261204-center.jsonl)).
In both positions a person standing still could not be told from that empty
room. By the person's account they waited just outside the door during both
empty phases, and the field reaches through a wooden door (below): these empty
rooms were not empty.

### Presence — the floor

`room_test.py` now sends the person away a second time, as a control for drift,
and asks them to wait at least 10 m from the door. Fixed before the first run
with it: (4) the median RSSI while standing still differs from the mean of the
two empty rooms by at least 2 dB and by at least twice the drift between them.
Item (5) was written after the third record below and fixed before the fourth:
the median motion while standing still is at least 1.15 times the median of
both empty rooms, and a second of standing still exceeds a second of empty room
in at least 75% of pairs (AUC).

| 2026-12-05, life bb144e90 | empty rooms | standing still | (4) RSSI | (5) floor | counted |
|---|---:|---:|---|---|---|
| locked out, waited in the lobby | 0.045 for 262 s | — | — | — | no, nobody came back |
| waited just behind the door | 0.057 / 0.153 | 0.057 | 3.5 dB | 0.64, AUC 0.352 | no, the second empty room was not empty |
| 10 m away | 0.048 / 0.047 | 0.060 | 0.5 dB FAIL | 1.26, AUC 0.885 | item (5) written from this record |
| 10 m away, standing closer to the board | 0.058 / 0.066 | 0.122 | 2.0 dB PASS | 1.90, AUC 0.932 PASS | yes |

A person standing still raises the floor of the field: breath and the small
sway of a standing body move the channel, and the closer to the board the more.
The level does not hold: the same position gave 0.5 dB once and 2.0 dB once.
The field also reaches across the corridor: in the last record the motion rose
to 0.156 while a neighbour, by the person's account, entered the room opposite.
Records: [lobby](results/room-20261205-void-lockout.jsonl),
[door](results/room-20261205-presence-door.jsonl),
[10 m](results/room-20261205-presence.jsonl),
[closer](results/room-20261205-floor.jsonl).

## Step 3 — the life survives a power cut

The subject lives inside an `amos.c` Snapshot in PSRAM. Every 60 steps the
board writes it through `amos.c`'s own `snapshot_save` to a wear-levelled FAT
partition, `life` (8 MB), in two slots written in turn. FAT will not rename
over a file, so the older slot is removed first and the newer one stays whole
while the save runs. On start both slots are loaded: the valid one with the
later tick wins and the board prints `wake` instead of `birth`; a slot that
fails its hash or validation is reported as `rejected`. `world.tick` counts
the subject's steps.

```json
{"wake":"bb144e90b980b9dc","tick":780,"glyphs":3,"rejected":0,"reset":11}
{"saved":1,"seed":"bb144e90b980b9dc","tick":840,"ms":4472}
```

A woken life keeps its transmitter. Before this, one reset moved the eye from
`e0:55:3d:f2:fa:7d` (90 frames in 3 s) to `06:a5:56:8d:ab:65` (37), and the
life acquired a new glyph within 13 s. The locked MAC is now kept in NVS and
wins over a busier stranger while it still delivers 6 frames in 3 s.

### Gate

- `tools/life_test.c` on the host, under AddressSanitizer: 13 of 13. After two
  saves the newest slot is torn in half, and the life wakes from the older one
  with `rejected` 1; with both slots torn there is nothing to wake and both are
  reported. An earlier version of the code cut a long path to the
  directory's own name; the test caught the save removing the directory and
  putting the snapshot in its place.
- On the board: born as `bb144e90b980b9dc` and saved at tick 60; a reset woke
  it at tick 60. After two cable pulls and a reflash it woke as
  `bb144e90b980b9dc` at tick 780 with 3 glyphs and nothing rejected; two more
  resets locked `e0:55:3d:f2:fa:7d` with `kept` 1, and the next save carried
  the same seed at tick 840.

The wave test was then run on this life before and after a power cut. Fixed
before the run: the glyph that wins most often while the hand waves is the same
on both sides of the cut, in all four repetitions.

| 2026-12-05 | wave median before | glyph before | wave median after | glyph after | verdict |
|---|---:|---|---:|---|---|
| board moved during the cut | 0.321 / 0.321 | 2 (25/26, 24/26) | 0.194 / 0.171 | 1 (16/27, 18/24) | FAIL |
| cable pulled at the computer, board moved 1–2 mm | 0.291 / 0.368 | 2 (25/27, 27/27) | 0.269 / 0.305 | 2 (24/26, 25/25) | PASS |

Moving the board changed the field, and the same wave moved it less. The
map from motion to glyph held in both runs of the failed pair: glyph 0 below
0.10, glyph 1 at 0.15–0.20, glyph 2 from 0.25. In the second pair the life woke
at tick 8100, the tick of its last save before the cut, with 3 glyphs and
nothing rejected. Records:
[before](results/wave-20261205-before-cut.jsonl) and
[after](results/wave-20261205-after-cut.jsonl) the first cut,
[before](results/wave-20261205-before-cut-2.jsonl) and
[after](results/wave-20261205-after-cut-2.jsonl) the second.

A save holds the loop for about 4.4 s, and a cut loses at most the last minute.

## Step 4a — the hand obeys

`hand/` is a second ESP-IDF project, for a Seeed XIAO ESP32-C6. Under ESP-IDF
nothing powers that board's RF switch: GPIO3 low turns it on, GPIO14 low picks
the ceramic antenna. The hand hops channels until it hears AMOS's ESP-NOW
command, then moves to the channel the command names; neighbouring channels
overlap, and once it settled on the wrong one. While the command says `act` 1
it broadcasts 50 frames per second at 6 Mbit/s OFDM, because 11b frames carry
no LLTF for AMOS's CSI. Six seconds after the last command it falls silent: a
save holds AMOS's loop for about 4.5 s. AMOS counts the hand's CSI frames apart
from the eye; they never take the lock and never enter `motion`. In this step
the board's code, not the subject, commands the hand, 30 s on and 30 s off.
Each line carries the act in force, `hand`, the hand's frames in that second,
and `temp`, the chip's own sensor in °C (±2 °C between 20 and 100 °C in
ESP-IDF's sensor table):

```json
{"t":174786,"n":7,"rssi":-54,"motion":0.0378,"glyph":0,"glyphs":7,"fam":0.700,"err":-0.0630,"act":1,"hand":52,"temp":37.4,"stack":12468}
```

### Gate

`tools/hand_test.py`, fixed before the first run, the first 3 s after each
switch dropped: at least 10 hand frames in at least 95% of the `act` 1 seconds
and in at most 5% of the `act` 0 seconds; no birth; at least 4096 bytes of stack
left. Red control, the hand unplugged: not one hand frame.

| 2026-12-05, life bb144e90 | act 1 | act 0 | verdict |
|---|---:|---:|---|
| first run | 94.4% of 124 s | 0.0% of 113 s | FAIL, the hand rebooted twice |
| hand unplugged | — | — | 0 frames in 108 s, PASS |
| second run | 100% of 107 s | 0% of 117 s | PASS on 280 s; a USB drop cut the record |
| third run | 100% of 112 s | 0% of 129 s | PASS on 300 s, the hand's uptime unbroken |
| fourth run, each board in its own port | 100% of 113 s | 0% of 123 s | PASS on 300 s, the hand's uptime unbroken |
| hand unplugged, again | — | — | 0 frames in 106 s, PASS |

In the first run the hand's clock restarted at the second of its second
silence. Plugged back into the same USB hub it switched off at once, and AMOS
restarted at that moment; power is the suspect, not proven. The hand now
prints its reset reason on boot, and the last two runs record the hand's own
lines beside AMOS's: [first](results/hand-20261205.jsonl),
[red](results/hand-20261205-red.jsonl),
[second](results/hand-20261205-2.jsonl) ([hand](results/hand-20261205-2-hand.jsonl)),
[third](results/hand-20261205-3.jsonl) ([hand](results/hand-20261205-3-hand.jsonl)).

Later that day AMOS's own USB cable failed, and the board's red power LED went
dark for good; the chip and the life survived. The last two records were made
on another cable, each board in its own port of the Mac, no hub. The RGB LED on GPIO38 now blinks red one step in thirty
and the hand's orange LED lights one second in thirty, a sign the loop is
alive. The hand repeats its reset reason in every line, since the boot line is
gone before the port opens: 11, the USB reset after flashing, in all 302 of
them. In the fourth run AMOS held 37.4–38.4 °C, the hand 40.5–41.5 °C; in the
red control AMOS, just plugged back in, warmed from 24.4 to 32.4 °C:
[fourth](results/hand-20261205-sterile.jsonl) ([hand](results/hand-20261205-sterile-hand.jsonl)),
[red](results/hand-20261205-sterile-red.jsonl).

## The hand's link, a second eye

The hand's frames now feed a second measure, apart from the access point's:
`hn`, the hand's frames with a usable LLTF in that second, `hrssi`, their mean
RSSI, and `hm`, the same coefficient of variation over the same 51 subcarriers.
None of it enters `motion`, the lock or the subject. The link build
(`sdkconfig.link`) keeps the hand on `act` 1, so the line between the boards is
lit all the time; the default build keeps 4a's schedule.

The boards stood a little over a metre apart, AMOS on the table beside the
Mac, the hand lower, on a chair. At rest the link is quiet: `hn` 49 to 53,
`hm` about 0.03 against the access point's 0.07 to 0.10.

Through the link AMOS saw the hand: in three of the four repetitions every
second of waving was above every second of the still phase (AUC 1.0). The
exception is the first repetition of the first record (AUC 0.842), where the
person sat on the line during the still phase; the body cut the level from
−45 to −51 dBm and made the still phase noisy. In the room both eyes saw the
person moving (a second of moving above a second of empty room in 91% of
pairs on the link, 94% on the access point) and hardly saw the person
standing still (62% and 67%).

| 2026-12-05, life bb144e90 | link `hm` | access point `motion` |
|---|---|---|
| [wave](results/link-20261205-wave.jsonl), hand across the middle of the line | ratio 1.45 / 1.74, FAIL | 1.50 FAIL / 2.12 PASS |
| [wave](results/link-20261205-wave-2.jsonl), hand 15 to 20 cm from the hand board | ratio 1.68 / 1.51, FAIL | 1.23 / 1.64, FAIL |
| [room](results/link-20261205-room.jsonl), asked to stand on the line | moving 1.45, level shift 0.5 dB, floor 1.03 (AUC 0.625): FAIL | moving 2.01 PASS, level 0.0 dB FAIL, floor 1.07 (AUC 0.667) FAIL |

By the bars frozen before them all three records are FAIL, and they stay
FAIL. The 2x ratio was set for the access point's eye; on the link waving
rose 1.45 to 1.74 times above stillness, and in three repetitions of four
without a single overlapping second. A
hypothesis, not yet tested: the hand on the line changes mostly the level of
the whole frame, and the per-frame mean that removes the receiver's gain
removes that too.

For the link the bar is now
the rank, frozen before its next run: in each repetition every second of
waving above every second of the still phase. The second record would pass
it; it stays FAIL, judged by the bar in force when it ran.

## Three hands

AMOS now commands every hand in a list fixed by MAC: Teddy, the XIAO ESP32-C6 of
step 4a, and two ESP32-S3-N16R8 sticks, Oliver and Mark. One ESP-NOW send
reaches them all, and each hand's frames are counted apart. Each line keeps
`hand`, `hn`, `hrssi` and `hm` for Teddy, so the old records and tools read as
before, and adds `links`, one `[frames, n, rssi, motion]` per hand in the list's
order:

```json
{"t":47231,"n":23,"rssi":-51,"motion":0.1749,"glyph":1,"glyphs":7,"fam":0.911,"err":-0.0653,"act":1,"hand":53,"hn":53,"hrssi":-42,"hm":0.0561,"links":[[53,53,-42,0.0561],[49,49,-21,0.0362],[52,52,-13,0.049]],"temp":44.4,"stack":12324}
```

The hand builds for the C6, the S3 and the classic ESP32:
`idf.py -B build-<target> -D SDKCONFIG=sdkconfig.<target> set-target <target>`.
Only the C6 gets the XIAO's RF switch and LED pins and the console on the
native USB (`sdkconfig.defaults.esp32c6`); the S3 prints to both of its ports;
the classic ESP32 has no temperature sensor and prints `"temp":null`. A new
hand is one more line in `hands[]` and a flash of AMOS. The life woke through
the flash: `{"wake":"bb144e90b980b9dc","tick":76740,"glyphs":7,"rejected":0,"reset":1}`.

AMOS is all these boards together, first among equals. Vesta, the board that
runs the subject, keeps the life in the `life` partition of its own flash: a
hand can be swapped, Vesta cannot. The hands are Teddy, Oliver and Mark.

### Gate

4a's bar, frozen before the run, now holds for each hand: at least 10 frames
in at least 95% of the `act` 1 seconds and in at most 5% of the `act` 0
seconds, the first 3 s after each switch dropped; no birth; at least 4096
bytes of stack. Judged again with the new `hand_test.py`, every 4a record keeps
its verdict.

| 2026-12-25, life bb144e90 | act 1 | act 0 | frames/s in act 1 (median) | rssi |
|---|---:|---:|---:|---:|
| Teddy | 100% of 115 s | 0% of 118 s | 51 | −38 dBm |
| Oliver, S3 44:b1:76:ce:20:d4 | 100% of 115 s | 0% of 118 s | 51 | −21 dBm |
| Mark, S3 e0:72:a1:d5:4b:18 | 100% of 115 s | 0% of 118 s | 52 | −13 dBm |

PASS on 300 s, births 0, stack 12324. All four boards lay within reach of
each other on one USB hub, so these levels say nothing yet about a room.
Oliver stayed on AMOS's channel 6 with its uptime unbroken and ran at
54–55 °C while it transmitted, AMOS at 44.4–45.4 °C:
[record](results/hand-20261225-three.jsonl) ([hand](results/hand-20261225-three-hand.jsonl)).

## Dan, a fourth hand with a face

Dan is a LilyGO T4 V1.3: a classic ESP32 (ESP32-D0WDQ6-V3, MAC
2c:bc:bb:a8:01:a0) with a 320×240 ILI9341 screen and three buttons. It joins as
one more line in `hands[]` and runs the hand firmware built for `esp32`; its
USB bridge carries a flash only at 115200 baud, at 460800 and 921600 the reads
lost bytes. AMOS is now five boards: Vesta and the hands Teddy, Oliver, Mark
and Dan.

Dan's face (`hand/main/face.c`) shows caveLLMan's hieroglyphs three at a time.
The one in amber moves each second and the page turns every three; the middle
button (IO38) switches between words, glyphs and both. `tools/glyphs.py` takes
the 88 SVGs of caveLLMan's `glyphs/` in its canonical order
(`ariannamethod/semantic_tokenizer.h`), renders them with macOS's own SVG
renderer into 96×96 bits and the letters of their names from Menlo bold, and
writes `hand/main/glyphs.h`. The face is still a gallery: AMOS's command
carries the act and the channel and nothing else, so what Dan shows is
caveLLMan's order and a clock, not AMOS.

### Gate

4a's bar for each of the four hands, 300 s a run, AMOS on channel 11:

| run | Teddy | Oliver | Mark | Dan | verdict |
|---|---:|---:|---:|---:|---|
| 2026-12-25, first | 100% / 0% | 85.5% / 0% | 100% / 0% | 100% / 0% | FAIL |
| 2026-12-25, second | 100% / 0% | 96.4% / 0% | 100% / 0% | 100% / 0% | PASS |
| 2026-12-27, Dan's face on | 100% / 0% | 100% / 0% | 100% / 0% | 100% / 0% | PASS |

Each cell is the share of the `act` 1 seconds and of the `act` 0 seconds with
the hand's frames: 110 and 124 s in the first run, 111 and 117 s in the second,
109 and 128 s in the third; births 0, stack 12284 in all three. In the first
run Oliver lost one of its five `act` 1 windows, a median of 6 frames a second
against 47–50 in the others, at −31 to −37 dBm; its own lines were not
recorded, so the cause is not measured. In the second Oliver passed with little
to spare and its USB console printed nothing. In the third the face ran and was
switched through all three modes by its button, Dan kept its uptime and channel
11, and the medians were 51, 51, 52 and 52 frames a second. AMOS's saves now
take 4.8–5.8 s (`"ms"` in the save lines), close to the 6 s after which a hand
falls silent:
[first](results/hand-20261225-four.jsonl) ([Dan](results/hand-20261225-four-hand.jsonl)),
[second](results/hand-20261225-four-b.jsonl),
[third](results/hand-20261227-dan.jsonl) ([Dan](results/hand-20261227-dan-hand.jsonl)).

## Next

The subject takes the act over: its own action commands the hand, the hand's
link enters `x1`, and AMOS can learn which changes in the field follow its own
act and which come from the world. Then the fact journal, the named glyph voice
with `near`, and the page the board serves.
