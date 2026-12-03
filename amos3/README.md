# AMOS 3 — embodied

AMOS 3 lives on an ESP32-S3 board. Its world is not simulated: it is the
radio field around the board, the people moving through it, and the facts
that reach it from outside. AMOS and AMOS 2 stay as they are; nothing here
changes their files or their behavior.

## Step 1 — the eye

`firmware/` is an ESP-IDF project in C. The board joins no network and needs
no password. It scans, locks onto the strongest access point, listens to that
one transmitter in promiscuous mode and reads its channel state (CSI). For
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

## Next

The `amos.c` core runs on the board with this signal as its observation. A
second board becomes its hand: AMOS commands it to transmit or stay silent,
so it can learn which changes in the field follow its own act and which come
from the world.
