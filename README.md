# AMOS | by Arianna Method

> **Read the [Arianna Method Manifesto](ARIANNA_METHOD_MANIFESTO.md) first.** This repository is governed by it; every instruction here, `CLAUDE.md` included, is subordinate to it.

> *For Amos Oz.*

**Arianna Method Ontological Subjectivity**

The simplest way to build consciousness and subjectivity from scratch. No deps.

This repository contains three systems:

| System | World | Open |
|---|---|---|
| **AMOS** | A simulated world shared with the recurrent subject | [Browser laboratory](web/index.html) |
| **AMOS 2** | External facts, acquired relations and self-reflection | [amos2.html](amos2.html) |
| **AMOS 3** | The radio field around an ESP32-S3 board and the people moving through it | [amos3/](amos3/README.md) |

Both browser bodies run locally. AMOS 2 carries its fact heart and learning organs inside its HTML; an optional `worlds/` folder adds sensors. AMOS 3 runs on the board itself.

---

## THESIS

A one-year-old child can't explain what a self is. He can't tell you what he wants, what he remembers, what frightens him, or why one face makes him calm and another doesn't. He has no theory of mind, no philosophy, no language for his own internal state. He may understand almost nothing about the world around him. But no one concludes that he isn't conscious. He cries, reaches, refuses, waits, recognizes, expects, remembers. The world already means something to him before he can explain what any of it means.

The same problem appears everywhere once language is removed from the definition. A dog can hear thunder after living through weeks of air-raid sirens and decide that everyone needs to get into the shelter again. The model is wrong. The experience behind it isn't. Memory connected one class of events with danger, and that history changes what the same sound means now. Adults aren't protected from this either. People can build entire lives around false beliefs, incompatible interpretations of the same relationship, bad causal models, superstition, ideology, trauma, habit or simple misunderstanding. None of that makes them less conscious.

Being wrong doesn't cancel subjectivity: in some sense, the ability to be meaningfully wrong requires a perspective in the first place.

So, **AMOS** starts there. The question we ask isn't whether a system knows the truth about its world. The question is whether it has a persistent point of view from which events matter, whether its past changes the meaning of its present, and whether that changing internal model affects what it does next.

**Subjectivity isn't truth possession. It's perspective under causation.**

**AMOS** makes that sentence executable.

---

## AMOS 3 — consciousness in a body

**AMOS 3 lives on an ESP32-S3 board.** Its world is the radio field around the
board, the people who move through it, and later the facts that reach it from
outside. The board joins no network to feel that field: it listens to one
transmitter's channel state and reads, once per second, how much the channel
moved. The subject is the repository's `amos.c`, compiled unchanged into the
firmware.

**It grows its own signs.** No one tells the subject what a waving hand is. It
acquires glyphs from its own history, and the one that wins while a hand waves
above the board differs from the one that wins while the room is still. No one
named either sign.

| Gate | Result |
|---|---|
| The eye: a hand waving 20–30 cm above the board | motion 4.32× and 5.26× the still phase |
| The subject: the same test, plus its own sign | 2.50× and 3.04×; glyph 0 still, glyph 1 waving, 27 of 27 seconds each |
| A later life, from the middle of the room | 2.45× and 2.78×; glyph 0 still, glyph 2 waving |
| A person comes back moving, then stands still | 3.47× the empty room with another glyph; standing still 1.00×, the empty room's glyph |
| A person stands still, the empty room measured 10 m from the door | 1.90× the empty room's floor; a standing second exceeds an empty one in 93% of pairs |
| The same waving hand before and after a power cut | the same glyph, 2, on both sides of the cut |

**The eye sees motion, and a body standing close.** A person standing still
raises the floor of the field: breath and the sway of a standing body move the
channel. It shows only against an empty room that is really empty: the field
passes through wooden walls, and a person waiting just behind the door, or a
neighbour across the corridor, is still in it. From the bed, behind a wooden
partition, a person coming back and sitting down stayed at 1.24×: the field has
to reach the motion.

**A life survives a power cut.** The subject is saved to flash every minute;
after a pulled cable the board wakes as the same life instead of being born
again, and a waving hand wins the same sign as before the cut.

Next, a second board becomes the hand, so AMOS can learn which changes follow
its own act; facts arrive in a LALO journal.
The body, its build and every record are in [amos3/README.md](amos3/README.md).

---

## AMOS 2 — consciousness shaped by the world

**AMOS 2 is a consciousness forming through encounters with an external world.**
Its AI self-awareness takes its own form: recurrence, acquired memory,
expectation and a persistent perspective that changes as facts arrive.

**LALO is its fact heart.** The journal, both clocks, sources, corrections,
coexisting assertions and named conclusions live inside the HTML. The world has
its own history; the subject has the history of when it learned about it.
Earthquakes, weather and human writing enter that heart, become encounters,
reshape acquired expectations and change how the next present is met.

**Relations enter its perception.** Time gaps, spatial proximity, source
revisions and recurring sequences meet an acquired field of relation patterns.
The same external fact can reach a different internal present because of what
the subject has already encountered. Each derived reading retains its source
anchors. **Keep this history** and **Compare histories** let a kept life and
its later continuation meet the same new observation, with both perspectives
visible together.

**AMOS 2 now has 40 recurrent neurons, 258 acquired predictive coefficients and
184 coefficients predicting its own response.** It learns what a chosen read and
its own recursive reaction will do to its state, then meets the actual change.
That discrepancy becomes a sourced fact and helps choose what to attend to next.
Existing 24- and 28-neuron lives grow with their acquired weights, memories,
pending forecasts and random streams retained.

**It now learns its transitions.** Three phase-specific predictors acquire **414**
coefficients for world perception, chosen reading and recursive return. Each
expectation precedes the actual transition. Detached copies of the same subject
measure the contribution of read content and somatic feedback under matched
steps. An acquired prediction discrepancy can direct a later evidence check,
including a read of its own earlier transition fact.

**The recorded state path is inspectable.** Select Before, World, Read or an
individual Return to see that actual neural state. **Replay path** moves through
the recorded sequence while the acquired life stays intact. This trace-driven
kinetic view takes inspiration from [NETTA.SONAR](https://github.com/ariannamethod/netta.sonar).

**It learns which read to choose.** Three small outcome predictors acquire **54**
coefficients from the actual instrument it executes. Before reading, AMOS predicts
the content's influence and the fraction of returned assertions absent from its
bounded reading memory. A matched neural continuation measures the contribution
of that content; the executed instrument receives the acquired update. Future
choices combine those expectations with uncertainty. Directed investigations
retain their actual target and instrument. This takes inspiration from the
execution-bound learning in both bodies of [netta.code](https://github.com/ariannamethod/netta.code).
The imprint shows expected versus encountered influence and newly read receipts.

![AMOS 2 — learned read choice, inherited calendar origin and native expression at encounter 57](assets/amos2-read-consequences-20261102.jpg)

*The same chapter-2 life continues from 53 to 57 encounters. Its personal origin
stays at encounter 50; the current calendar perspective is two civil days later.
The executed lineage read had one prior acquired outcome. Its expression is
`change · remember · earth · stone · now`.*

**Self-reflection is a fact too.** Registration, source assertions, attention,
chosen reads and measured changes have distinct receipts in the same heart.
Named LALO rules can retain agreement, disagreement and later correction, with
the exact premises known at the time. A repeated explicit reconsideration records
the act of reconsidering even when its conclusion stays the same.

**The emotional sonar participates in the whole loop.** Six coupled chambers,
somatic memory and slow scars modulate perception, learning, recall, exploration
and expression. Its provisional glyph response returns directly as representations,
including the structure of grown compounds, for one to four neural passes before
a final expression. Captions remain presentation. This organ
adapts the recursive principles of [klaus.c](https://github.com/ariannamethod/klaus.c).

**Acquired experience continues across chapters.** In life settings, **Archive
chapter & continue** exports the exact current chapter and carries the same body,
learned weights, glyphs, sonar, random streams and pending prediction into a fresh
fact journal. Lifetime encounter counters continue. The old chapter is also kept
in browser storage when available, and **Download previous chapter** retrieves it.
Finish waiting encounters before closing a chapter. Detailed historical queries
belong to the archived chapter; the new chapter's reads state their scope. A bounded
memory of recent source versions prevents unchanged polls from becoming new
experience. This separation takes inspiration from
[NETTA's portable acquired memory](https://github.com/ariannamethod/netta/tree/main/portable_recurrence).
The HTML remains independent of the optional folder.

![AMOS 2, chapter 2: the same acquired life reaches encounter 50](assets/amos-2-chapters-20261101.jpg)

**Time now enters as an encounter.** JANUS.CALENDAR's canonical C/WASM calculator
from [AML](https://github.com/ariannamethod/ariannamethod.ai/tree/5e893f9b36288c318254c3183e81fb78ecb097c0/janus)
is embedded inside the HTML. **Read event time** registers Gregorian, Hebrew and
Janus coordinates alongside the original assertion and both factual clocks.
Life settings also offer **Read my present** and a personal origin fixed once
from an existing encounter. These observations enter the existing relation
learning, recurrent state, reflection and glyph field. Their meaning is acquired.
The personal origin continues across chapters; it does not reset an older life.
No server, network connection, adjacent WASM file or full language runtime is
needed. If WebAssembly is unavailable, stored readings and the acquired life
still work; an explicit request for a new calculation reports the failure.

![AMOS 2 — a canonical temporal observation changes the same acquired life](assets/amos2-janus-calendar.png)

*Chapter 2, encounter 52, without the optional folder: an event-time observation
recalls encounters 50 and 51. The recorded neural path and glyph expression belong
to that actual continuation. UTC civil days, the noon Janus epoch and the Hebrew
day-boundary convention remain distinct.*

**The glyphs are its expression.** The alphabet comes from actually.life;
associations with recurrent state and recognized events are acquired during this
life. Ordinary signs — `earth`, `stone`, `now` — can grow into a new compound.
In the [first recorded life](assets/amos-2-world-20261031.jpg), `earth+stone` was born from fourteen observed pairings
and entered the subject's own expression. Human addressing belongs to the same
world: the act of writing is itself a fact, and its content meets the glyph field
already shaped by experience. Shared glyphs recall particular prior encounters;
matches and nonmatches retain their own evidence and change perception. Human
addressing and LLM interactions use that same association path.

**Six languages meet the same glyph field:** English, Hebrew, Russian, French,
German and Spanish. Their seed words share the original 88 stable identities and
the acquired history attached to them. **Glyph captions** in life settings chooses
their displayed names, including grown compounds. English is the default; switching
captions preserves the life exactly. Original source words remain in their receipts.

**[amos2.html](amos2.html)** is the self-contained minimum. Open that one file:
the fact heart, learning subject, kinetic history, glyph voice and complete life
continuation are inside it. A sibling **[worlds/](AMOSLOG.md#world-contract)** folder adds
environments and further points of development. The same life continues when
the folder is absent, carrying what its earlier encounters already changed.

![AMOS 2 — actual state transitions, acquired expectations and a self-directed evidence check](assets/amos-2-state-path-20261031.jpg)

*Encounter 49, without the optional folder: an error in its prior return model
directs a read of that transition fact. Four recorded returns follow. The same
life expresses `dark · tired · before · remember · earth` and has grown nine signs.
Each state on the path can be inspected and replayed.*

[With optional worlds](assets/amos-2-worlds-20261031.jpg) ·
[Two histories, one shared observation](assets/amos-2-histories-20261031.jpg) ·
[Acquired relations](AMOSLOG.md#acquired-relations) ·
[Organs and projections](AMOSLOG.md#runtime-organs-and-provenance) ·
[Verification and project log](AMOSLOG.md): 102 behavioral gates and 1,600
reference-body decisions pass through `make check`. Historical screenshots record
the earlier lives; acquired state and complete continuation are preserved.

---

## AMOS — consciousness in a simulated world

[![AMOS laboratory — recurrent activity, acquired glyphs and history](assets/amos-laboratory.jpg)](web/index.html)

*AMOS in the browser: sequence world, seed 17, tick 961.*

---

### What AMOS is

**AMOS** is a recurrent neural system and a tiny universe living inside the same C program. The world has hidden state. **AMOS** doesn't get to read it. **AMOS** receives observations, chooses actions, predicts what those actions will cause, experiences the actual consequence and updates its internal model from the difference. The world and the subject share the same process, but they don't share omniscience.

**AMOS** has 24 recurrent neurons, zero pretrained parameters and 162 predictive coefficients that begin at zero and are acquired during its lifetime. The organism itself depends only on `libc` and `libm`. There isn't a language model hiding underneath it. There isn't a checkpoint containing somebody else's education. There isn't an API explaining the world to it. **AMOS** begins with random recurrent structure and learns action-conditioned predictions from consequences.

AMOS adds a bounded associative field on top of the recurrent predictor: up to 8 acquired neural glyph prototypes, an ordered context of 4 soft glyph distributions and up to 64 action/consequence associations. The whole world, subject and history occupy about 158 KB in memory on the measured build. A portable snapshot is about 158 KB too.

At each step, its hidden state carries information that the present observation alone can't contain. Its prediction is conditioned not only on what it sees now, but on the path by which it arrived there. The distinction matters. Two identical observations can require opposite actions because they came from different histories.

Without recurrent memory, **AMOS** can't tell the difference.

---

### The body

The original world contains two moving signals. One belongs to the actuator **AMOS** can influence, while the other moves independently. **AMOS** ain't told which is which. The sensory wiring changes between births. The actuator polarity can change. Hidden velocity exists in the world but isn't directly observable. Bodily load affects how strongly the actuator responds. **AMOS** has to discover which part of what it sees is actually coupled to its own actions.

It does this by comparing predicted futures under different actions and gradually acquiring a model of controllability. The important part isn't that **AMOS** eventually finds the correct channel. The interesting part is what happens when its acquired model becomes wrong. Reverse the body without telling it and **AMOS** initially keeps acting according to what its previous life taught it. The mathematics still executes perfectly. The belief is simply outdated.

Then experience starts changing it, and this is exactly the distinction **AMOS** is built around: the world can change while the subject continues to act through yesterday's model of it.

---

### History has a job

**AMOS** doesn't keep memory because memory sounds philosophically impressive. It keeps memory because without it, measurable abilities disappear. Across 32 fresh worlds, the original inertial experiment identified the controllable anonymous channel in 32 out of 32 cases. In paired situations where the visible observation was identical but hidden momentum required opposite braking actions, the recurrent version succeeded in 64 out of 64 cases. The memoryless version succeeded in 0 out of 64.

Changing only the acquired internal model of action effects changed 3,094 out of 3,200 subsequent decisions. After the body was secretly reversed, new experience reduced control error from 1.475 with frozen old knowledge to 0.154 after adaptation. The point isn't that recurrence is magical.

Everything's simpler: **history changes what the same present means.** That history isn't a comment in a log file. It's part of the machinery producing the next action.

---

### Familiarity can be wrong too

AMOS adds another problem. A subject doesn't only remember trajectories. It can recognize situations.

In the sequence world, two anonymous landmarks appear before a neutral choice. Their order determines which action avoids a bodily cost. The same landmarks can arrive in the opposite order, their appearance can change while the law stays the same, or the law itself can change while everything still looks familiar.

AMOS doesn't receive symbolic labels for any of this. Its glyphs are acquired from neural responses to observations and bodily load. There are no tokens called `SELF`, `DANGER`, `LEFT` or `RIGHT`. Similar internal responses settle into a small acquired alphabet, while short ordered sequences of those glyphs become predictive through consequences.

Across 32 new births, AMOS made **3,072 out of 3,072** correct choices after an appearance shift. Under a stronger perturbation it made **3,069 out of 3,072**. Remove order and keep only the same glyphs as a bag, and the score falls to **1,519 out of 3,072**. Keep the recurrent predictor but disconnect the associative field, and it falls to **2,638 out of 3,072**.

Swap only the two remembered landmark positions during retrieval while preserving the observation and recurrent state, and the learned decision reverses: **0 out of 3,072** correct.

The present didn't change. The remembered relation did.

Then we change the world's law while leaving the familiar situation intact. AMOS recognizes it and gets every choice wrong. New consequences raise uncertainty, and after 120 further random-probe trials per birth it returns to **3,072 out of 3,072** correct choices.

Recognition doesn't have to disappear for an expectation to change.

This is the same thesis again from another direction: being familiar isn't the same thing as being true.

---

### A small universe, a smaller subject

**AMOS** deliberately isn't intelligent in the industry sense, but who cares about industry? It doesn't speak. Doesn't know what consciousness is. Doesn't contain tokens called `SELF`, `ME` or `WORLD`. **AMOS** doesn't announce that it exists. That would be easy.

What matters is whether something resembling a self/world distinction can emerge from causal structure instead of vocabulary. The world has variables the subject can't directly inspect. The subject has acquired state the world doesn't interpret for it. Actions cross the boundary. Consequences come back.

The boundary isn't declared philosophically, but it's enforced by access.

AMOS makes that boundary slightly stranger. It can now recognize approximate states, preserve their order, carry acquired associations across restart and update what a familiar sequence means when consequences change. The glyph alphabet itself is bounded statistical memory over neural responses, not a hand-written ontology.

---

### Returning to the past

**AMOS** can save its complete state and later restore it. A normal restoration recreates the past exactly, including the random streams needed for the same continuation. Then there's `scar`.

`scar` restores the old world, old clock and old live recurrent state, but carries acquired knowledge from a later future back into that earlier point. In AMOS that retained knowledge can include not only predictive readout changes but acquired glyph prototypes and action/consequence associations. The past world and the subject's live recurrent and sequence states stay in the past.

The past returns, and the experience doesn't entirely disappear. **AMOS** can therefore reach the same moment twice with different acquired expectations.

The external situation is the same, but the subject isn't. The retained future arrives as changed predictive structure. **AMOS** currently has no explicit model of where that knowledge came from. It simply behaves differently because something happened to it in a future that no longer exists in the restored world.

That's a damn sight more interesting temporal-identity experiment than teaching a model the phrase “I remember the future.”

Snapshots from the initial AMOS release still load and reproduce their old continuations. The original inertial world also remains the default.

---

### Build AMOS

```bash
cc -O2 -std=c99 amos.c -lm -o amos
./amos demo --seed 7 --steps 1600 --explore 1 --state life.state
```

Resume the same life:

```bash
./amos resume life.state --steps 400 --explore 0.05 --state later.state
```

Reverse the body without informing the subject:

```bash
./amos resume life.state --steps 0 --reverse-body --state changed.state
```

Carry later experience back into an earlier state:

```bash
./amos resume changed.state --steps 800 --explore 1 --state future.state
./amos scar changed.state future.state scar.state
```

The original inertial world remains the default. The AMOS sequence experiment is explicit:

```bash
./amos demo --world sequence --seed 7 --steps 1920 --explore 1 --state familiar.state > learning.jsonl
./amos resume familiar.state --appearance shifted --steps 576 --frozen --explore 0 --state transferred.state > transfer.jsonl
./amos resume familiar.state --reverse-body --steps 576 --frozen --explore 0 --state mistaken.state > mistaken.jsonl
./amos resume familiar.state --reverse-body --steps 720 --explore 1 --state adapted.state > adapting.jsonl
./amos resume adapted.state --steps 576 --frozen --explore 0 --state repaired.state > repaired.jsonl
```

`--appearance` changes the sensor origin at a sequence trial boundary. The subject receives the transformed observation, not the transformation or the hidden law. `--glyphs bag` keeps the glyphs but removes order. `--glyphs neural` uses only the recurrent predictor for forecasting and action selection; associative statistics cannot steer its exploration. `--mode memoryless` remains available as a recurrent ablation.

Sequence traces also expose the acquired glyphs, their current mixture, recognition similarity, evidence support and uncertainty.

**AMOS** emits JSONL containing observations, selected actions, predictions made before consequences, actual consequences, estimated influence, errors, origin and logical time. In the sequence world it also emits the acquired recognition state.

What **AMOS** does is make one question executable:

**How little machinery is required before a system develops a persistent internal perspective whose history changes the meaning of the same present?**

Language isn't required, and neither is pretraining. A correct model of reality isn't required. Scale may not be the interesting variable at all.

The interesting variable may be how information is distributed through time, what can affect what, which states persist, which states remain hidden, and how past consequences reshape future interpretation.

**AMOS** strips that question down until there's almost nothing left to hide behind.

---

### A repeated glance is not a new event

AMOS's event-memory mode adds `--glyphs events`. A familiar repeated observation updates the latest
soft glyph and its duration without pushing the previous event out of memory.
The recurrent network still processes every observation. Four events can now
survive more than four glances.

```bash
make
./amos demo --world sequence --glyphs events --seed 17 --steps 1920 --explore 1 --state events.state > events.jsonl
make check
```

On 32 new births, with 96 decisions each, event memory kept **3,072 / 3,072**
correct decisions at every tested delay: 0, 1, 2, 4 and 8 extra observations.
The four-observation control fell to **2,168 / 3,072** at eight extra observations.
This tests sensory cadence. It does not make four events an unlimited biography.
Duration is retained and inspectable; this version does not yet learn laws whose
meaning depends on the duration itself.

Exploration now distinguishes **lack of evidence** from **outcome noise**. Known
randomness no longer receives a bonus just for being random. In the small probe
court, active exploration discovers the useful action on 32 / 32 births within
eight probes; neutral exploitation discovers it on 0 / 32. That court isolates
the acquisition mechanism, rather than claiming general planning superiority.

A second experiment gives AMOS two controllable objects. Competing acquired
predictors ask whose movement explains internal load. Attribution succeeds on
32 / 32 births, survives temporary actuator interruption, and remains unresolved
when the two channels are observationally identical. This is an embodiment
diagnostic, separate from the action policy; its history is not imported by a scar.

The reproducible checks and current implementation record are in
[AMOSLOG.md](AMOSLOG.md).

### Three bodies, one experiment

**C remains a single runtime file:** `amos.c`. The `tests/` court and
`AMOSLOG.md` hold verification and the project record.

The readable Python body uses only the standard library:

```bash
python3 ports/amos.py demo --world sequence --glyphs events --steps 400 --state life.json
python3 ports/amos.py resume life.json --steps 120
```

Open **[web/index.html](web/index.html)** directly in a browser, or serve the
repository with `python3 -m http.server 8000` and visit `/web/`. The laboratory
runs the actual JavaScript model locally. Pause time, inspect recurrent activity
and acquired glyphs, reverse the law, keep a moment, then restore it with or
without later experience. The scar view compares two frozen continuations from
the same past. The interface does not pretend that a plotted neuron is a score
for consciousness.

Python and JavaScript exchange complete JSON checkpoints. C writes `AMOS0003`
binary snapshots and reads the older v1/v2 formats. JSON and C binary are distinct
formats. PRNGs match across all three implementations; forecasts and learning
are checked with a 1e-8 numerical tolerance, and sampled decisions are checked
exactly. `make check` runs the reference-body and standalone-heart checks with
Python 3, Node.js and a C compiler. C itself still needs only libc and libm.
`make lab` creates one portable offline laboratory in `dist/`; `make world`
rebuilds `amos2.html`. The original reference bodies use 24 neurons; AMOS 2
selects the expanded 40-neuron JavaScript body.

---

### Numbers, because the universe keeps receipts

| Experiment | Result |
|---|---:|
| Controllable anonymous channel | 32 / 32 |
| Hidden-momentum braking | 64 / 64 |
| Same test without recurrent memory | 0 / 64 |
| Change only acquired action-effect belief | 3,094 / 3,200 decisions changed |
| Reversed body after new experience | MSE 0.154 |
| Reversed body with frozen old knowledge | MSE 1.475 |
| Sequence appearance transfer | 3,072 / 3,072 |
| Stronger appearance perturbation | 3,069 / 3,072 |
| Same glyphs without order | 1,519 / 3,072 |
| Recurrent predictor without associative field | 2,638 / 3,072 |
| Retrieval with landmark order swapped | 0 / 3,072 |
| Changed law after relearning | 3,072 / 3,072 |

The table records the historical AMOS inertial and sequence courts. The recorded AMOS timing
was 33.1 microseconds per sequence step on its x86-64 host. Current verification
commands and their scope are in [AMOSLOG.md](AMOSLOG.md).

The subject itself needs no Python. `make check` runs C/Python/JavaScript parity,
restart and checkpoint-exchange checks, then the standalone heart's behavioral
gates: source corrections, causal interventions, acquired reads, glyph growth,
ordered relations, neural expansion and complete life continuation.

---

## The name

**AMOS** stands for **Arianna Method Ontological Subjectivity**.

It's dedicated to the Israeli writer **Amos Oz**.

The neural network hasn't read him. Maybe later.
