# Matching and import findings

Findings and repair log for the DRACULA AGB1 project: import-time extent defects, app/infrastructure
issues, and compiler-matching levers.

Baseline for comparison: commit `c0108aa` (the original save as committed before this session).
App versions: started on 1.0.11-rr.1 (branch build), upgraded to 1.0.13-rr.1, then 1.0.14-rr.1 (release channel).

## Result

| Metric | Baseline (`c0108aa`) | Now | Delta |
|---|---:|---:|---:|
| Matched functions | 3,894 | 4,137 | **+243** |
| Set aside (`asm`) | 368 | 317 | −51 (phantom deletions, recovered functions matched) |
| Layout entries | 4,551 | 4,797 | +246 (282 functions added, 36 phantoms deleted) |

A large share of the new matches is directly attributable to the repairs below: 3 boundary cuts, 30+ extent
extensions, 1 compiler-profile correction, 7 source restorations, six re-point pairs, two jump-table/data
splits, three recovered 4-byte prologue stubs, **282 functions recovered from gaps the importer never declared**,
and numerous phantom deletions. The remainder came from autopilot/deep-permuter passes and the app's token-free
local-source reuse. Many agent notes blamed "terminal compiler walls"; the corrected bytes matched within
4–45 attempts.

**Update (2026-12-05, later session):** matched 4,222 / open 409 / asm 166. Since the table above:
`sub_080C082C` (SampleFreqSet) matched and saved, and the m4a sound region was found to have been
built with `old_agbcc` rather than the project's `agbcc` (next sections). `sub_080C1274`
(TempoControl) improved to best 210 under agbcc and is byte-identical under old_agbcc offline.

**Update (2026-12-08):** matched **4,280** / open 573 / asm 20 (4,873 functions; ~1.50M attempts in a
~13 GB DB). Changes since 2026-12-05:
- A reimport added ~76 functions (4,797 → 4,873) and other agents matched ~35 more.
- `old_agbcc` is now selectable per function (the blocker in the m4a section below is resolved). Five more
  sound functions matched under it: `sub_080C0440`, `sub_080C050C`, `sub_080C1400`, `sub_080C0C30` and
  `sub_080C1674` (the last under `old_agbcc -Os`, via a function-only profile suggestion).
- The set-aside backlog was largely unlocked: only **20 `asm`** entries remain, of which 19 are import
  thunks/padding (`_call_via_r*`, `moduloInt`, 2–4-byte stubs) and **one** is an agent set-aside
  (`sub_080C3210`, a 2-byte `bx sp` stack-pivot trampoline that C cannot express).
- `sub_08077932` boundary note: its symbol starts 2 bytes early on the upper half of the literal
  `0x08671BB0`; the 474 bytes before it (`0x08077758`–`0x08077934`) are a missing function (push prologue,
  `pop/pop/bx lr`, pool), so the real entry is `0x08077934`. Filed as a note because Thumb boundary
  actions are MIPS-only and the matched predecessor refuses `report_boundary`.
- Several long-standing "sound walls" were re-confirmed terminal with a full compiler/flag grid
  (agbcc/old_agbcc/f2003 × default/`-fprologue-bugfix`/`-O1`/`-Os`): `sub_080C02CC` (15), `sub_080C0ABC` (40),
  `sub_080C13E0` (340; best diagnostic 100 under `old_agbcc -O1`, one missing dead `movs r2,#0`),
  `sub_080BFB68` (365; diagnostic 150 under `-fprologue-bugfix`), `sub_080C02B0` (220).

## Root cause

The wrong function extents were **already present in the baseline**, not introduced by the migration. In the
original project these functions were best attempts (scores 100–1000), never matches. The defect originates in
the initial port/import of the ROM: the GBA splitter records function ends at the return instruction and
excludes the function's own trailing literal pool and alignment pad. The pool bytes are then either left
outside the declared extent (compiled object emits its own pool → permanent extra diff rows) or misclassified
as tiny separate `asm` functions (`pad_*`, `sub_080…` 2–20 byte entries). One such artifact was a zero-byte
function (`sub_0801569A`) which the newer app's manifest validator rejected outright, blocking every sync.

A second sub-type of the same import bug: the splitter sometimes placed a function start **on a literal-pool
word** rather than at the real prologue 2–4 bytes later. The "function" then began with the halfwords of another
function's constant (e.g. `sub_0805B878` began with `subs r0,r6,r6; lsrs r7,r4,#1`, which are really the two
halfwords of `0x08671BB0` loaded by `sub_0805B808`). Agents interpreted these as linker leftovers or a
non-standard calling convention and set the entry aside; correcting the address made 7 of 8 such cases match.

Two further shapes of the same import bug appeared in the larger cases: a function could be declared as a
**4-byte `pad_*` prologue stub** with its entire body unlisted (`pad_08054910`, `pad_08075E4C`, `pad_080B4F94`
— all matched once extended to 488/336/196 bytes), and a jump-table dispatcher could end at `mov pc,r0` with
its 0x81-entry table and case code split into large "functions" (`sub_08084500`, 1,188 bytes real). In both
cases a literal-reference scan against the ROM identified the true owner and end address.

The migration was the **trigger**, not the cause: the newer build validates manifests strictly and judges
saved C against these extents, so the old latent defect became visible. The dev fixed the zero-size crash in
1.0.13 ("a function without a recorded size no longer stops saving"; reader skips zero-size entries with no C).

## Repairs applied

All edits were made with a DB backup and a manifest backup under `backups/`, verified against the ROM bytes at
the target address, and validated with the app's own `_manifest` validator before resuming sync.

### Boundary cuts (declared extent too long — the trailing bytes were the *next* function's prologue)

| Function | Size |
|---|---|
| `sub_080548C8` | 76 → 72 |
| `sub_08075DA4` | 172 → 168 |
| `sub_080B4F34` | 100 → 96 |

### Extent extensions (declared extent too short — excluded the function's own pool/pad)

| Function | Size | Notes |
|---|---|---|
| `sub_080AD8D4` | 128 → 132 | phantom `sub_080AD956` removed |
| `sub_08012704` | 360 → 364 | |
| `sub_0808AFD4` | 104 → 108 | bad 135-score source replaced with correct 300-score C |
| `sub_08053DFC` | 264 → 268 | |
| `sub_0804964C` | 68 → 72 | phantom `sub_08049692` removed |
| `sub_0807FB98` | 148 → 152 | |
| `sub_08032A04` | 72 → 76 | invalid 115-score source replaced with correct 200-score C |
| `sub_080BA79C` | 60 → 64 | invalid 135-score source replaced with correct 200-score C |
| `sub_080B8084` | 78 → 84 | fence/r7 135-score source replaced with correct 300-score C |
| `sub_0807F5E0` | 148 → 152 | |
| `sub_08084348` | 148 → 152 | |
| `sub_08079DF0` | 348 → 352 | |
| `sub_0806A5C8` | 474 → 484 | stale 365 source replaced with correct 500-score C; two phantoms removed |
| `sub_08082B58` | 190 → 208 | |
| `sub_0808154C` | 218 → 236 | |
| `sub_08081AE8` | 190 → 208 | saved 1325 source was known-wrong; an agent wrote fresh C and matched |
| `sub_0801565C` | 60 → 64 | absorbed `sub_0801569A`; exact match later found by local-source reuse (`remaining` vs `t`) |
| `sub_0808039C` | 202 → 220 | |
| `sub_0804C2F8` | 240 → 248 | pool phantom `sub_0804C3E8` removed |
| `sub_08055840` | 74 → 84 | was set aside; reopened, score-500 source restored, phantom `sub_0805588A` removed |
| `sub_080A36AC` | 300 → 324 | was set aside; reopened, score-1200 source restored |
| `sub_08080920` | 200 → 220 | phantom `sub_080809E8` removed |
| `sub_08061E34` | 32 → 44 | phantom `sub_08061E54` was three literal words (`0x02027A00`, `0x02021E90`, `0x0000127C`), not code; matched after 22 attempts |
| `sub_08084500` | 78 → 1,188 | 0x81-entry jump table + case code; phantoms `sub_0808454E` (36 B) and `sub_08084572` (1,074 B) deleted — 2,461 attempts recovered; still open, best 9,860 (82.4%) |
| `sub_0804006C` | 404 → 480 | mid-body split; phantom `sub_08040200` (76 B, 1,426 attempts) deleted; matched |
| `sub_080121F8` | 154 → 256 | unlisted tail through `bx r1` + pool word; still open, best 80 |
| `sub_080BF7C8` | 890 → 904 | phantom `sub_080BFB42` was its own `bx r1` + `Smsh` string; re-set aside as m4a ARM blobs |
| `sub_080BFDBE` | 594 → 610 | phantom `sub_080C0010` was its `bx r1` tail + literal; still open, no match yet |
| `sub_08085158` | 566 → 576 | own `pop`/`bx r1` epilogue + referenced literal `0x1508` |
| `sub_080B4DD4` | 138 → 352 | five referenced literal words + tail pool; matched after 45 attempts |
| `pad_08054910` | 4 → 488 | 4-byte prologue stub; entire body unlisted; matched after 4 attempts |
| `pad_08075E4C` | 4 → 336 | same; matched after 11 attempts |
| `pad_080B4F94` | 4 → 196 | same; matched after 54 attempts |
| `sub_08012A94` | 416 → 432 | **still unmatched** (see below) |
| `sub_08012C44` | 416 → 432 | **still unmatched** (see below) |

### Compiler-profile correction

`sub_080825EC` (192 → 212 bytes) plus its exact compiler range changed from
`-mno-thumb-interwork -O2 -fno-strength-reduce` to `-mthumb-interwork -O2 -fno-strength-reduce`
(12 of its 12 nearest matched neighbours use the latter). Body became byte-exact and it matched.

### Re-point fixes (neighbour starts on a literal-pool word)

Six pairs had a set-aside neighbour whose `vram` pointed at a pool word instead of the real prologue. For each,
the preceding function was extended through its literal and the neighbour was re-pointed to the real entry with
the same end address; `rom_offset`, target and symbol were re-derived, and the manifest layout/`set_aside` vram
updated. The neighbour's set-aside status was preserved unless the judge matched it.

| Preceding function | Re-pointed neighbour | Result |
|---|---|---|
| `sub_0805B808` 110 → 116 | `sub_0805B878` 460 → 388 @ `0x0805B87C` | both matched (agent / reused) |
| `sub_08021200` 136 → 140 | `sub_0802128A` 54 → 52 @ `0x0802128C` | both matched (`restored` + autopilot) |
| `sub_080653B0` 240 → 244 | `sub_080654A0` 392 → 388 @ `0x080654A4` | preceding matched; neighbour remains set aside with corrected bytes |
| `sub_0801E0DC` 76 → 80 | `sub_0801E12A` 54 → 52 @ `0x0801E12C` | both matched (`restored` + autopilot) |
| `sub_080B9F64` 84 → 88 | `sub_080B9FB8` 4 B deleted @ `0x080B9FB8` | both matched; score-200 note said all 38 body insns were exact and only the `0x08671BB0` pool word was excluded |
| `sub_08001614` 16 → 20 | `sub_08001626` 54 → 52 @ `0x08001628` | both matched; six agents had identified the 2 phantom leading bytes |

`sub_08061E34` / `sub_08061E54` is a variant of the same pattern: the neighbour was **pure pool data**, not a
misaligned function, so it was deleted rather than re-pointed. It had burned 1,180 attempts on a "literal-pool
leaf wall"; the real function matched on the first 22 attempts with the three words inside its own extent.
The same pure-data case was `sub_0803CE96` (12 B, 1,540 attempts, no function referenced the bytes) — deleted.

### Functions the splitter never declared

A literal-pointer / `bl`-target scan over the ROM found gaps containing real code with no function entry at all.
**282 such functions were added** in seventeen batches (5 pilot, six batches of 10, six batches of 30, a final
23, and three smaller batches from an external runtime recomp cross-check — see below). One (`sub_0805A500`,
244 B) matched at score 0 after 13 attempts; all were registered as `open` with a symbol, target bytes, a Thumb
disassembly and a manifest layout entry, with no attempt or note history — the cleanest work in the project.

### Cross-check with the Circle of the Moon static recomp

`Zaxaerith/CastlevaniaCircleOfTheMoonRecomp` (gbarecomp, same AAME ROM) publishes runtime-discovered function
seeds in `game.toml` (~222 cart addresses) and a full ~4,092-entry guest symbol map in `src/game/symbol_map.cpp`.
Those are addresses the recomp's interpreter **actually executed**, so they are independent evidence of real code.
The published C is machine-translated CPU-state code, not semantic C — worthless as a donor — but the addresses
are valuable:
- 106 of the `game.toml` seeds matched our existing starts, 93 were mid-body jump targets, 23 were in gaps.
- Of the gap seeds, 10 had real Thumb prologues and passed `function_at()` + ownership checks; 8 were added
  (`sub_08002C08`, `sub_0800377C`, `sub_0805F194`, `sub_0805F31C`, `sub_0805F590`, `sub_0805F7BC`,
  `sub_0806E054`, `sub_080C23F8`). Two IWRAM `code_copy` sources (`0x080C3CA8`, `0x080C40FC`) were excluded
  as unmatchable at ROM base.
- The full symbol map then yielded only 3 more unverified gap prologues, all added: `sub_0800022C` (572 B),
  `sub_0806BCD8` (1,988 B), `sub_08085440` (3,584 B). Each contained only mid-body jump targets, not other
  functions.

After this, of 4,092 recomp addresses: 438 match our starts, 3,271 are mid-body, and every gap prologue is
covered. The recomp angle is exhausted.

The high-confidence filter ended up using the app's own machinery rather than a custom heuristic:
`decompnet.consoles.gba.split.function_at(rom, addr, limit, name)` derives a missed function's extent from its
prologue, first return and owned literal pool, and **rejected a candidate our heuristic accepted**
(`0x0801200`). Candidate starts came from pointer/`bl` evidence, then each was checked for: all own literal
references inside the extent, no literal owned by an existing function inside it, no overlap, and an end at a
prologue or existing function start. Of 293 raw candidates, 248 passed; custom heuristics without `function_at`
passed only 2–10. The app's UI "Find missed functions" is N64-only; the GBA implementation lives in the console
module but is not exposed.

Batches were inserted with the app closed (it holds DB write locks for minutes), a DB + manifest backup per batch,
`progress._manifest` validation, and a restart afterwards. Each batch was also **prepended to `config["priority"]`
and the manifest `priority` array** (newest first), so agents worked the fresh functions before anything with a
history. The operator unmarked entries as soon as each received its first compile. A batch used the forced-stop
window of a frozen app whenever one occurred: stop → verify → insert → validate → detached restart, so no extra
downtime was needed. At the point this was written, the verified backlog was exhausted (the two earlier re-scan
candidates were superseded by the recomp cross-check).

A batch is safe only with the app closed: it holds DB write locks for minutes and an in-place insert once waited
>5 minutes. Each batch used fresh DB + manifest backups and post-insert manifest validation. Watch for stale
priority names after a batch — two earlier entries (`sub_0802CC98`, `sub_08027B48`) were matched and renamed by
the app, leaving dead names that were later removed. When agents stopped picking up priority functions,
`claim_ahead` was failing: `claim_ahead.py:115 → claim_state.brief → progress.sync → _StillFailing` with a cached
"you hold another claim: `sub_080008A0`" error. Removing the stale priority names and restarting restored claim
dispatch; the app had also cleaned its own expired claim rows during shutdown.

## Unresolved

`sub_08012A94` and `sub_08012C44` (twins, both 432 bytes, open, best 200) have all 203 instructions present
and differ by exactly one row: ROM `adds r3,r7,#0` vs agbcc `movs r3,#0` for `i = status` with `status = 0`.
Every C spelling, declaration permutation, type, volatile/register hint, flag profile, repair family and
`prove_chain` has been tried without moving off 200. Both are left open with no active claim so the token-free
local-source reuse path can still solve them — a single source variant emitting the register copy should fix both.

Set-aside verdicts are not always final: `sub_08094A40` was labelled a permanent commutative-AND coloring wall
and matched at score 0 after 1,144 attempts. The single-register ties listed below are plausible reuse targets,
but each already has 100–1,400 attempts behind it.

Several other open functions are genuine compiler walls (frameless-leaf LR frames, high-register coloring
ties, linker-level interworking veneers) with 100–500 attempts across many models. A set-aside audit of 347
entries found two further extent mislabels (`sub_08055840`, `sub_080A36AC`), both repaired above; the remaining
small entries are padding, literal fragments or BIOS stubs, and the larger ones are documented toolchain ceilings.
`sub_080654A0` (388 B, re-pointed to `0x080654A4`) is still set aside: its old verdict ("non-standard calling
convention, hand-written asm") was based on the pool-word halfwords now excluded from its extent, so the reason
is obsolete, but 1,140 attempts stayed between scores 17,805 and 18,005 and there is no preserved source — a
new agent would need to reconstruct a large function from scratch.

Two set-asides are **genuine not-C cases**, not extent defects. `sub_080BF7C8` (904 B) is `m4aSoundMain`
(magic `0x68736D53`) with two inline raw ARM opcode blobs entered via `add rX,pc,#4; bx rX`; none of the 4,131
matched sources uses inline asm, while the other m4a functions in the same region match without such blobs.
`sub_080BFDBE` (610 B) has a hand-crafted split prologue and a `pop {r3}; bx r3` return that agbcc cannot emit;
agents reached `not_c` after the extent fix. Leave both set aside — unlike the cases above, their verdicts are
about code shape, not wrong bytes.

Still open but close: `sub_080121F8` (256 B, best **80**, unclaimed), `sub_08085158` (576 B, best 560) and
`sub_08084500` (1,188 B, best 9,860 / 82.4% after reconstructing the switch case bodies from the operator note).

## Final audit — systematic hunt for remaining matchable functions

After the recovery batches, seven read-only phases checked every remaining angle for functions that should match
but don't:

| Phase | Check | Result |
|---|---|---|
| 1 | `function_at()` extent comparison + twin/source detection | No new truncation. 3 exact-duplicate target pairs and 1 near-twin (`sub_08038C8C`, ~8% byte difference) |
| 2 | Compile/verify donor sources against their twins | Reuse worked, but the donors were themselves unmatched (scores 215/225/455), so no score-0 win |
| 3 | Compiler-profile misassignment vs matched neighbours | All 8 explicitly profiled functions already matched; all flag variants of the candidates had been tried |
| 4 | Invalid "best" source restoration | 39 notes flag invalid bests, but only one lower-scoring payload exists (`sub_08084500` 2,460) and it is itself wrong; the earlier classic cases were already fixed |
| 5 | Stale `report_boundary` entries | 2 open reports (`sub_0803157C`, `sub_080929BC`) both wanted to cut the function's own epilogue/pool — dismissed in the UI |
| 6 | Score ≤ 30 near-matches with all instructions present | 42 candidates; 6 with concrete matched-donor evidence got reuse notes; the rest are long-run allocator walls |
| 7 | Overlaps, unpromoted score-0 attempts, disk/DB source mismatches | 0 overlaps, 0 score-0 attempts unpromoted, 22 "mismatches" all a single trailing newline — benign |

`function_at()` itself is conservative (first return, ignores trailing pools), so it under-reports extents we
verified manually — do not re-flag those as truncations. The systematic angles are now exhausted: what remains
is genuine frameless-leaf LR frames, allocator ties and hand-written ARM code, which only change if the toolchain
or app changes.

## Tool defects observed (not project-data problems)

The following are defects or constraints in the app / repair library, not in any function's saved data. They
surfaced as "needs attention" flags, stalls or manual work; none damaged a source or a match.

### 1. Deep-proposal result key race (`KeyError: 'choices'`)

`decompnet/app/deep_proposals.py:252` reads `result['choices']`, but the worker writes `result['candidates']` and a
done-callback renames the key. Under DB-write contention the reader can win the race, get no `choices`, and fail
the whole deep-lane turn. `sub_08096F5C` was flagged because of this; its saved data is intact (it is a genuine
frameless-branchy-leaf wall with a semantically wrong score-325 best). Needs a library fix or a defensive `.get`.

### 2. `nested_guard_repairs` prefix collision (`ValueError: substring not found`)

`decomprepair/nested_guard_repairs.py:69` used `str.index(parts[1])` to locate the second `&&` operand. When that
operand is a prefix of the first (`mask != 0` inside `mask != 0xC0`, `r_arm != 0` inside `r_arm != 0x30`) `index`
returns 0, and the following `raw.rindex('&&', 0, cut)` raises. One crashing family aborts the whole proposal
batch, so deep-permuter produced **zero** candidates for `sub_0800E644` and `sub_0800D860`.

Resolved locally by changing `index` → `rindex` on that line (original backed up at
`backups/nested_guard_repairs.py.orig`); with the patched library both functions generate candidates again
(800 and 1,544). A source-side workaround — swapping the `&&` operands — also works, but the library fix covers
every function with the same shape. This needs the same fix upstream; release 1.0.14-rr.1 reports itself current.

### 3. Project-lock contention stalls the app as the project grows

Repeated hangs (API timeouts, 50–93% CPU, 3.3–7.8 GB RSS, force-kill after 75 s) left **no exception in the log** —
it simply stopped. The diagnostics show why: 51 `project-lock-diagnostics` warnings, 29 in phase
**"Comparing saved files"**, with owners holding the project lock 5–16 s inside `progress.py:_sync`
(`_merge_manifest`, `_hash`, `_reconcile_renames`, match-commit snapshots), and tool calls/autosave waiting ~5 s
behind them. DB writes waited 2.9–4.1 s behind `progress.py:2762 (_sync)`; `history_summary.py:86 (build)` did
full scans up to 3.7 s. This is a lock/verification stall, not OOM: the app's own maintenance actions, agents and
tool calls all queue behind saved-file verification, which gets slower as the layout grows.

A later freeze had a **different signature**: 97% CPU but only **211 MB RSS**, with a deep-permutation pass
(`deep-pass_6`, `deep-permutation-pass 2ad762`) active when logging stopped at 05:29 and no further output for
hours. That points to a CPU-bound loop/stall inside the deep pass rather than lock or memory pressure, so the
thread caps and lock diagnosis do not explain every hang. Each freeze required `decomp stop` force-killing after
75 s and a detached restart; the DB and manifest always validated afterwards.

Two mitigating settings were applied by the operator: `maintenance_cpu_percent = 50` (was already set) and
`worker_threads = 4` instead of the automatic 14 (16 cores − 2 reserved). Peak memory fell from ~7.8 GB to
~3.3 GB, but the app still froze, so thread caps do **not** address this lock contention. Deep-pass concurrency
(concurrent compiles / functions at a time / threads per function) is a separate set of controls and also needs
capping before an autopilot/deep-permuter sweep.

By the end of the session there were 12+ forced restarts and the project DB had grown to **6 GB** (~1.1M attempts,
2.3M `reuse_trials`). The worst stall was a **485-second project-lock hold** in `progress.py:_sync` phase
"Comparing saved files", while `/api/agents/stop` and UI requests sat 230+ seconds in `writer_gate.hold →
store.tx`; `/api/stats` still answered, so this was a severe stall rather than a full freeze. Thread stacks were
captured to `logs/request-lane-stacks.log` (copies in `/tmp/opencode/freeze_20261129_{decomp,stacks}.log`).
The unused app cleanup tools cannot fix this: `reuse_trials` is not pruned by source cleanup (0 eligible attempts at
7/14/30-day cutoffs) and compaction would reclaim only ~16 MB of free pages.

A stale cached sync error was also observed blocking claim dispatch: `claim_ahead.py:115 → claim_state.brief →
agent_tokens.candidate → core._function → progress.sync → _StillFailing("you hold another claim: sub_080008A0")`
long after that claim was gone. Removing stale priority names and restarting restored dispatch.

**Follow-up diagnosis (2026-11-30).** The 489-second freeze was traced to a **cross-process writer-lock
convoy**, not just file verification: a project-lock hold in phase "Comparing saved files" had the owner stack
`project_lock → progress.py:_sync:2845 → saves.py:_remember_revision:529 → store.py:tx → writer_gate.py:hold`.
`writer_gate` is an `flock` on `2.sqlite3.writer.lock` shared by the app, `tool_reader_worker`,
`permuter_worker` and `render_worker_child`, all of which hold the DB open; the writer waited ~490 s for that
gate while every UI and agent request queued behind the project lock. Separately, `/api/map` and `/api/stats`
repeatedly spent 8–11 s in `history_summary.py:40/86`: `summary()` falls back to a full scan of 1.29M attempts
whenever `history_rewrites` records a correction (the batched edits above create many), and `recency()` has no
incremental path at all — its cache is invalidated by `history_revisions` on nearly every attempt. With 31 GiB
RAM but 7.3 GiB swapped and the app at ~9 GB RSS, every random read of the 6.9 GiB DB was amplified.

Four leaked `judge.py` children (1h47–3h old, sleeping in futex) were removed. The live settings at that point
were `worker_threads = 0` (automatic 14) with `reuse_auto = true` at 128 attempts / 120 s; the earlier
`worker_threads = 4` and `maintenance_cpu_percent = 50` were no longer in effect. They are now
`worker_threads = 2`, `iterative_threads = 2`, `reuse_attempts = 32`, `reuse_seconds = 300`, with autopilot
still enabled. Afterwards `/api/stats` answered in 0.08 s (was 10.9 s under load), instantaneous CPU fell to
~12% and no new project-lock warning appeared. RSS and swap did not drop (that needs a restart or DB
compaction), and the writer-gate and history-summary hot paths remain: this is a mitigation, not a fix.

More fundamentally, every repair in this document was made **outside the app's supported write path**: GBA has no
extent adapter (`propose_change` trim/split is MIPS-only), no supported boundary review, no "find missed functions"
in the UI, and `suggest` refuses profile changes unless already exact. The app then has to reconcile our DB/manifest
edits on the next sync (drafts moved to `unlisted/`, saved-file reverification), adding to the very lock pressure
that stalls it. A native GBA extent adapter, missed-function finder and bulk-add/priority path would remove the
friction; until then, edits must be batched with the app closed, backed up and validated, as described below.

### 4. Exact-match promotion deadlocks when `best_score` is already 0

`sub_080C1674` had a byte-identical source under `old_agbcc -Os` recorded as a diagnostic trial, and its
`best_score` was already 0 (from an earlier trial), but its status was still `open`. Every `suggest`
(source-based or `trial_id`) then failed with "The prepared candidate no longer improves this function.
Run the pass again." even though its own message said the C matched byte for byte. Root cause is the guard
in `network.py` `_record`: for prepared bundles it raises when
`current['best_score'] is not None and score >= current['best_score']` unless `restoring_exact` is set,
so a verified exact match (score 0) can never be recorded over a stale best of 0. Deeper cause: diagnostic
trials update `best_score` without matched status. Locally patched (the installed `network.py` backup is
`network.py.bak-c1674`) to also accept `matched and score==0 and status=='open'`; after restarting the app
the suggestion applied and the function matched. An app update will overwrite the patch.

## Matching lever: `-fprologue-bugfix`

Symptom: the target function is frameless -- it has no `push`/`pop` and ends in a bare `bx lr` -- but agbcc
emits a saved-lr frame (`push {lr}` ... `pop {rN}; bx rN`) for any branching function. The body can be
otherwise byte-exact and still fail on the frame alone.

Fix: add `-fprologue-bugfix` to that function's flags:

    agbcc -mthumb-interwork -O2 -fno-strength-reduce -fprologue-bugfix

Apply it function-only (`suggest` with `compiler`, `flags` and the exact source); neighbouring settings
are unchanged. agbcc's `--help` documents it as "Prevent unnecessary saving of the lr register to the
stack".

Evidence (this project): 16 functions matched with it in one session, mostly small Thumb leaves --
`signOf` (0x08014938), `sub_08014964`, `initCrossfadeGfxState` (0x0808BB54), `sub_080932F8`,
`clearAttachedObjectAnimFlags`, `setAttachedObjectMode`, `sub_080C3B0C`, `sub_080C39A8`,
`sub_080C39CC`, `sub_080C3A6C`, `sub_080C3A48`, `sub_080C3A20`, `sub_080C3AC0`, `sub_080C3B80`,
`sub_0804CC18`, `getMotionData`.

Caveats:

- Validate per function with `try_compiler`; it is not a project-wide flag. External GBA decomps report
  at least one ROM where the opposite holds (their ROM keeps the framed leaf epilogue), so the target
  bytes decide.
- It only removes the frame. Remaining diffs (register allocation, literal placement) still have to be
  resolved in C; the flag pays off when the body is already byte-exact or nearly so.
- Frameless and `bx lr`-ending is required: a target with a real `push`/`pop` should not be judged with it.
- Companion recipe for switches: when the target lowers a small switch to a compare ladder, the case
  order in C controls the return-stub order (`sub_080932F8` matched only after `case 4` was written
  before `case 1`/`case 2`).

## Matching lever: cross-game source recovery for shared library code

When a function belongs to a shared library/SDK rather than game code, another decompilation that has
already matched that library is a direct source. Identify the library first, then take its C verbatim
before respelling anything.

Worked example (this project): the `0x080Cxxxx` cluster is the **m4a (MP2K) sound engine**. The struct
offsets give it away:

- `MusicPlayerInfo`: `status` +0x04, `tempoD` 0x1C, `tempoU` 0x1E, `tempoI` 0x20, `fadeOI` 0x24,
  `fadeOC` 0x26, `fadeOV` 0x28, `ident` 0x34.
- `MusicPlayerTrack`: `flags` 0x00, `modM` 0x16, `modT` 0x18, `lfoSpeedC` 0x1A.

Taking the bodies from pret/pokeemerald's `sound/m4a.c` matched `sub_080C0368` (= `MPlayContinue`) and
`sub_080C0384` (= `MPlayFadeOut`) byte for byte.

The load-bearing detail: upstream contains lock dances such as `ident++; ...; ident = ID_NUMBER;`.
Those stores are dead-store-eliminated, but they still steer agbcc's register allocation before
elimination. A reconstruction that omits them can stay stuck on a two-register difference forever --
which is exactly what the earlier attempts on these functions did.

Method:

1. Grep the external project for the ROM's distinctive constants (`0x68736D53` = `ID_NUMBER`) and for
   the field offsets recovered from the target assembly.
2. Map the target's offsets to the external struct's fields to name the function.
3. Test the upstream body **verbatim** (same field names, same statement order) before any rewriting.
4. Only then adapt names/types to this project.

Sources used: pret/pokeemerald (`sound/m4a.c`, `include/gba/m4a_internal.h`), testyourmine/cvaos
(`include/m4a_internal.h`), and the local agbcc toolchain sources.

Caveat: the ROM's library version may differ from the external project's (some m4a functions did not
match the current upstream spelling), so a non-match does not retire the family -- it may mean an older
or newer library revision.

## Matching lever: `old_agbcc` for the m4a sound region

The sound region (the `0x080Cxxxx` m4a cluster) was built with **`old_agbcc`**
(gcc 2.9-arm-000512), not the project's newer `agbcc`. This mirrors pokeemerald, whose Makefile
builds `m4a.o` (and `libc.o`) with `old_agbcc` specifically:

    $(C_BUILDDIR)/m4a.o: CC1 := tools/agbcc/bin/old_agbcc

Evidence (verified offline by compiling upstream pokeemerald C with local `old_agbcc` and comparing
bytes with the ROM at the function's address):

| Function | Upstream identity | New agbcc | old_agbcc |
|---|---|---:|---:|
| `sub_080C1274` | `m4aMPlayTempoControl` | best 210 | **40/40 bytes identical** |
| `sub_080C13E0` | `ClearModM` | best 150 | **30/30 identical** |
| `sub_080C0368` | `MPlayContinue` | match (with `-fprologue-bugfix`) | **28/28 identical** (no bugfix flag) |
| `sub_080C0384` | `MPlayFadeOut` | match (with `-fprologue-bugfix`) | **32/32 identical** (no bugfix flag) |
| `sub_080C1400` | `m4aMPlayModDepthSet` | best 10 | identical except local-linker veneer at the `bl` |
| `sub_080C02B0` | `ClearModM` (r1 form) | best 15 | still differs (extra `movs`, branch inversion) |

Recheck 2026-12-08 (app builds): the offline "byte-identical" rows above were measured with a local
`old_agbcc` binary; the app's `old_agbcc` build differs for some functions, so verify per function in-app.
`sub_080C1274` now floors at best 235 in-app and `sub_080C13E0` at 340 (diagnostic 100 under `old_agbcc -O1`,
the only remaining diff being one dead `movs r2,#0` the ROM build kept and available builds eliminate).
Newly matched under `old_agbcc` in-app: `sub_080C0440`, `sub_080C050C`, `sub_080C1400`,
`sub_080C0C30` (needed swapping two assignment orders) and `sub_080C1674` (`old_agbcc ... -Os`;
its saved best had already recorded score 0 under a trial, which blocked promotion until the
`_record` guard was fixed — see tool defect 4 below).

Discriminator (also documented by the EDS decomp): for nonvolatile constant RMW/bit tests,
`old_agbcc` materializes the constant **before** loading memory, while newer agbcc loads first
(e.g. `x |= 4`, `if (p->f & 0x80)`). The `-fprologue-bugfix` flag on newer agbcc emulates
old_agbcc's leaf prologue (no saved `lr`); old_agbcc itself rejects that flag.

**Blocker (resolved 2026-12):** at the time of writing, this app install exposed only `agbcc` and
`agbcc-own-82b6c64c` (the f2003 build, byte-identical output to agbcc on every test) for DRACULA, and both
`try_compiler` and `suggest` rejected `old_agbcc` ("no compiler 'old_agbcc' for this game"). The app now
exposes `old_agbcc` (with `agbcc_arm` and `agbcp`) per platform, so the m4a matches above could be saved
function-only. Use `try_compiler` first: the profile is per function, not project-wide.

Related match saved under the project compiler: `sub_080C082C` (SampleFreqSet) matched with
explicit `divInt32()` calls plus `samples`/`pcmFreq` locals and a named `tm0cntL` pointer.
Renaming `divInt32` → `__divsi3` was considered and **rejected by the app** because it breaks
the matched caller `updateTrackingEffect` (explicit calls depend on ordinary-call clobber
semantics); the explicit-call form above avoids the rename entirely.

Notes recording this finding have been left on `sub_080C1274`, `sub_080C1400`, `sub_080C13E0`,
and `sub_080C02B0`.

## EDS catalog lever audit (2026-12-05)

The EDS decomp's matching-tricks catalog (1,050 lines) was audited for techniques not already
covered by the Klonoa/FE8U/sonic-battle audits. Its `asm("")` / `register … asm("rN")` FAKEMATCH
hints are not usable here (the judge rejects inline asm), so only ordinary-C forms were tested:

1. **`break` vs `return` loop rotation** (EDS: `break` jumps to the loop-end label so the whole
   head rotates; `return` only rotates the test). Tested on `sub_080111D0`
   (`while(1){ … if(p[3]&1) break; }`, nothing after the loop): `break`→`return` scored **975,
   identical diff** — neutral. The residual there is the documented `arg0`/`mask` r6/r7 coloring
   swap, untouched by loop rotation.
2. **CSE path control** (`if` vs `if/else` path-following, guard polarity/labels, empty repeated
   test, `do{}while(0)` around in-loop reads). No fresh candidate: the matching open functions
   are documented terminal allocator/scheduling walls whose residuals these forms do not address.
3. **Variable literal loop bound** (folded `i<8` → `cmp #7; bls` vs variable bound → `cmp #8; bcc`).
   **No candidates:** a scan of all open functions' target disassembly found every backward loop
   compare already in folded form (`cmp #31; bls`, `cmp #15; ble`, `cmp #63; …`). Do not spend
   attempts on unfolded-bound spellings here.
4. **`switch ((u8)st)` on a copy** (separate pseudo stops CSE folding case constants). Pattern
   exists on `sub_0800EDAC`, but its documented residual is prologue scheduling
   (191/191 insns) — not addressed by this lever; not compiled.
5. **Ordinary-C allocation padding** (dead stores, `do{}while(0)` loop-depth ref weighting,
   lifetime staging — the C-only equivalents of the FAKEMATCH asm hints). Tested exhaustively on
   `sub_0805F194` (best 120 under `-mno-thumb-interwork -O2 -fno-strength-reduce`; residual is a
   single allocation row: target `obj=r6, gs=r4, gs+0x94=r5`, draft reuses `r5` for both `obj`
   and the `gs+0x94` derive). In-app: staged `p94` local late = neutral 120; `p94` before the
   call = 530 (obj/p94 swapped). ~25 further shapes screened locally with `-dg` (p94+1 uses,
   dead `+=0` refs, byte temps before the `obj+0x3c` load, declaration/`gs`-assignment order,
   `do{}while(0)` fences): none yields `gs=r4, derive=r5, obj=r6`. Local `-dg` shows only two
   global pseudos (`gs` refs 5/live 54; another refs 3/live 4) — `obj`/`gs94` are local-alloc
   quantities. The original pseudo structure for the `gs+0x94` access (possibly a struct field)
   remains unidentified.

Also noted from function VIEWs: several open functions sit in address ranges whose neighbouring
matched functions use plain `-mthumb-interwork -O2` (no `-fno-strength-reduce`) or `-O1`; the
app's `compiler_experiments` / alternate-profile `suggest` path is the supported way to apply
those per-function (already used for `sub_0805F194`'s 120 profile).

## Procedure used for an extent repair

1. Confirm the proposed end from **ROM bytes**, not from agent notes (some notes contain typo'd addresses).
2. Ownership check: the trailing bytes must be referenced by this function's own code (pcrel `ldr` into the pool)
   or be the next function's prologue. A return instruction (`4700` / `7047`) at the proposed end means the
   report is cutting off the function's own return — do not apply it.
3. Back up `progress/decompdecomp.json` and the project DB to `backups/` (on the real disk; `/tmp` is a 16 GB
   tmpfs and filled up once).
4. In one transaction: extend `size`/`n_insns`/`target`, delete the pool phantom row + claim + symbol, update the
   function's symbol size; mirror the layout/`set_aside` change in the manifest. For source restores, set
   `best_source` to the known-good payload digest and restore `best/<name>.c`.
5. Validate with `progress._manifest(...)`; the first validation may transiently fail while the app moves the
   phantom's draft to `unlisted/` — re-check after the move.
6. For a re-point case, instead of deleting the neighbour: set its `vram`, `rom_offset`, `size`, `n_insns` and
   `target` from the ROM at the real prologue address, update its symbol and the manifest layout/`set_aside` vram,
   and keep the same end address. Check no other function starts inside the new range.
7. For a missing function, close the app first: find the start via pointer/`bl` evidence, derive the exact extent
   with `consoles.gba.split.function_at`, reject any range containing a literal owned by an existing function,
   then insert the row/symbol/target/disassembly and manifest layout entry. Prepend the names to `priority` in both
   the DB config and the manifest (the app's own `set_priority` prepends too — newest first). Validate and restart.
8. Let the agents recompile. Do not hand-edit the manifest while the app is running without checking the DB lock;
   repeated app hangs required a forced stop/restart (API timeouts, 50–93% CPU, 3–9 GB RSS, DB write lock held for
   minutes). The DB kept every match; the manifest needed one restart cycle to flush the most recent one. Relaunch
   with `setsid nohup decomp … &` so the app survives the agent harness's background shell tasks. Routine single
   repairs can be made in place with `busy_timeout`; batch work is safer with the app closed.


## Frameless computed-goto switch leaves: -fprologue-bugfix class (2026-12, 5 matches)

Functions with `mov pc,r0` jump-table dispatch and bare `bx lr` (no LR save) were repeatedly
written off as "agbcc unconditionally frames branchy Thumb leaves". That is false under
`-fprologue-bugfix`: default agbcc emits `push {lr}` / `pop {r0}; bx r0`, but
`agbcc -mthumb-interwork -O2 -fprologue-bugfix` emits the frameless form. Matched this way
(function-only `suggest`): `sub_0803DDF0`, `sub_0808C18C`, `sub_0802B178`, `sub_08090F70`
(all verified byte-identical in `try_compiler` and by local ROM compare). Scan for this class
by ROM bytes: aligned halfword `0x4687` (`mov pc,r0`) with no `push` prologue -- do not trust
handoff notes claiming the frame is irremovable; several such notes also had wrong switch
case-to-table mappings (decode the ROM jump table entries and case stubs directly).

Reusable shape (from matched twins `sub_08019254` et al.): switch only selects a table
pointer (or computes per-case results into a `result` var), common tail after the switch;
dest reload per store comes from a `volatile` pointer field (`u8 * volatile field28`).
Case *source order* controls case-block layout in emitted code -- e.g. `sub_0802B178` only
matched with the case-0 block listed last (its block falls through to the copy tail).
Per-case duplicated bodies (no hoisting of shared loads) need a volatile reload per case
(volatile field/cast), and a `result` variable + common return reproduces the
cross-jumped `adds r3,r0,r1; adds r0,r3; bx lr` tail including the unassigned-result
default fallthrough. For DMA-sequence cases, a `static inline` helper called per branch
with `(dma, src)` arguments (in that order) reproduced duplicate per-branch DMA loads and
the dead `(void)dma[2]` reloads, where a plain variable form rotated registers.

Also matched: `sub_08007E50` (clear-game-status-flag) is the `&=` twin of matched
`setGameStatusBit`/`isGameStatusFlagSet` -- same stated-order shape
(`base=gGameStatus; idx>>5; bit&0x1F; mask=1<<bit; idx<<=2; base+=0x0C; *(u32*)(base+idx) &= ~mask;`)
is byte-identical despite older notes claiming a 615 allocator wall.

## sub_080C0270 matched with patched fork (2026-12-12)

`sub_080C0270` byte-exact (score 0) under custom compiler `agbcc-own-d09e520d`
(folder `kl-gba-prologuefix`, Dream-Atelier fork + `-ftst` + two `thumb.c` patches
dropping the `live_regs_mask ||` term from the prologue lr-push condition and from
`had_to_push_lr` in the epilogue, so leaves using callee-saved regs emit
`push {r4,r5}` / `pop {r4,r5}` / `bx lr` instead of the stock
`push {...,lr}` / `pop {...}` / `pop {r0}` / `bx r0`).
Flags: `-mthumb-interwork -O2 -fno-strength-reduce -ftst`.
Source levers that mattered: named-bound compare (`lim=0x80; v>=lim` for
`cmp #128/bcs`), reusing the `buf` variable for the flags byte, `do{}while(0)`
around the first `tst` for mask allocation order.
Registration note: the Setup dialog needs the Linux path
(`.../toolchains/kl-gba-prologuefix`), not the `\\wsl.localhost\...` UNC form.

## Erratum and prevention checklist: `sub_08077758` / `sub_08077932` (2026-12-16)

This corrects the 2026-12-08 `sub_08077932` boundary note above ("the 474 bytes before it
(`0x08077758`-`0x08077934`) are a missing function"). There is **no missing function and no 474-byte gap**
between `spawnChildActorForScriptStep` and `sub_08077932`.

- `sub_08077758` is the real predecessor at `0x08077758` and was already in the DB. Its code ends in
  `pop {r0}; bx r0` at `0x0807792c`-`0x0807792f`, followed by its own 4-byte literal-pool word
  `0x08671BB0` (`b0 1b 67 08`) at `0x08077930`-`0x08077933`, referenced by
  `ldr r0,[pc,#68]` at `0x080778ea` (and by the identical tail pool of `spawnChildActorForScriptStepAlt`).
  Its true extent is therefore **`[0x08077758, 0x08077934) = 476 bytes / 238 Thumb pseudo-insns`**, not 472
  (the earlier size omitted the literal word) and not 474 (which stops on the upper half of that literal).
- `sub_08077932`'s real entry is the 4-byte-aligned **`0x08077934`**: `f0 b5 47 46 80 b4`
  (`push {r4-r7,lr}; mov r7,r8; push {r7}`). Starting it at `0x08077932` exposed the upper halfword `0867`
  of the predecessor's literal as a bogus `lsrs r7,r4,#1` prologue. It was moved to `0x08077934` while
  keeping its end `0x08077AAA`: **`[0x08077934, 0x08077AAA) = 374 bytes / 187 Thumb pseudo-insns`**
  (previously 376 bytes / 188 pseudo-insns). The two bytes at `0x08077AAA`-`0x08077AAB` are alignment pad
  before `sub_08077AAC` at `0x08077AAC`.
- The repair was applied manually in the app-closed batch because GBA boundary actions are MIPS-only.
  Backups were written to `backups/` on real disk first:
  `2.sqlite3.pre-08077758-08077932-repair.20261216-202127.bak` and
  `decompdecomp.json.pre-08077758-08077932-repair.20261216-202127.bak`. One DB transaction updated the two
  function rows and their `symbols` rows, rebuilt targets and relocations from the corrected starts
  (`sub_08077758`: 15 relocations including a type-2 literal at offset 472 for `0x08671BB0`;
  `sub_08077932`: 9 call relocations rebased by -2 plus a type-2 literal at offset 340 for `0x02025FF0`),
  rebuilt the assembly headings/tail, added `boundary_decision` metadata, kept `status='open'`, cleared
  `best_score`/`seed`/`seed_key`, and preserved `best_source`/`best_agent_id`. The manifest layout entries
  were mirrored and validated with `progress._manifest(...)`. The app was restarted detached and the
  repaired extents/assembly/status were confirmed through `/api/function`.
- Cleanup through the app's supported channels: dismissed stale compiler suggestions **212**
  (`sub_0806BCD8` truncated-listing claim), **299** (missing `0x0806D160`/phantom `sub_0806D244`; that
  boundary was already repaired on 2026-12-08 and both entries are now correct), **300** (`sub_08032604`
  false cut-short claim; extent `[0x08032604,0x08032768)` = 356 B is correct, per correction note) and
  **301** (`0x080019EA`/`0x080019E0`; `sub_080019E0` exists, `sub_080019EA` was already removed/replaced
  and `sub_080019EC` is the real entry). Removed 11 obsolete boundary/missing-474 notes on `sub_08077932`
  and added one corrective note preserving the useful matching evidence (struct-field access on
  `D_02025FF0` with `f18C2`/`f173A`/`f14ED` forcing the two-literal pattern; two-pointer regression;
  residual EAEC-family allocator rotation). Dismissed 47 stale pending agent proposals; 10 non-stale
  proposals remain pending for explicit review (SDK set-aside proposals and two `sub_0807EC4C` proposals).
- `sub_0806BCD8` was reclassified as a **decoder/listing limitation**, not corruption and not
  hand-written assembly: its extent `[0x0806BCD8, 0x0806C49C) = 1988 bytes / 994 stored pseudo-insns`
  is preserved, it stays `open`, and is not set aside. Its stored linear/luvdis Thumb listing stops after
  258 lines at the first inline literal pool (~`0x0806BD20`), misrenders other inline pool words as
  instructions, and prints absolute branch targets (so m2c fails at `beq #0x806bd1a`). The workaround is
  to decode the raw Thumb bytes from `read_data` and split the CFG at literal-pool boundaries (at least
  six inline pools; live code/tables resume through about `+0x7b2`, epilogue near `+0x7b0`). The stale
  `not_c` vote in its meta and five obsolete blocker/corruption notes were removed, a corrective note was
  added, and its suggestion was dismissed. No PC-port duplicate-symbol work was touched.

### Prevention checklist

1. **Read all bytes at both sides of a proposed boundary from the ROM**, never from an old note or from a
   halfword-only decode. Check whether the trailing bytes are a literal-pool word referenced by the
   function's own `ldr rX,[pc,#imm]` (or the next function's prologue), and account for all 4 bytes.
2. **Do not trust a 2-byte-aligned Thumb "prologue"** until it is checked against the 4-byte literal
   ownership: `lsrs r7,r4,#1` at `0x08077932` was just the upper halfword `0867` of `0x08671BB0`.
   Thumb function entries in this ROM are 4-byte aligned real prologues (`push`/`mov`/`push`).
3. **Check for an existing predecessor before inventing a missing function.** If a real predecessor row
   exists and is only missing its trailing pool word, extend that row; do not create/report a gap function.
   Verify computed byte arithmetic (`end - start`) against the ROM, not against notes (474 vs 476 here).
4. **When repairing a GBA extent manually**, back up the DB and manifest to `backups/` on real disk first;
   in one transaction update the function row(s) and symbol row(s), rebuild `target`, `relocs`, `asm`,
   `size`, `n_insns`, update meta, and mirror layout entries in the manifest. Recompute relocations from
   the corrected start (aligned literal words now resolve) and rebase existing call offsets; reset
   `status='open'`, `best_score`/`seed`/`seed_key` while preserving `best_source`/`best_agent_id`.
5. **Validate with `progress._manifest(...)` before restarting**; restart detached and verify the live
   app's function view. Prefer supported UI/REST cleanup channels over hand-editing config/notes; if a
   stale `not_c` meta vote drives a wrong assembly verdict, remove it as part of the corrective
   reclassification and document the reason in a note.
6. **Clean reports, notes and pending proposals after the underlying repair.** Dismiss stale suggestions
   via `/api/suggestion`, remove/supersede stale notes via `/api/note`, and dismiss stale pending
   proposals via `/api/agent-proposals`; verify the resulting pending/note lists.
7. **For luvdis/linear disassembly truncating at inline literal pools, classify it as a decoder/listing
   limitation** - not corruption, not hand-written assembly, no set-aside. Preserve the extent and use raw
   Thumb byte decoding split at literal-pool boundaries. Do not let stale `not_c` votes accumulate toward
   an automatic set-aside.

## Set-aside (`status='asm'`) review, 2026-12-16

Reviewed the **51** currently set-aside rows (the old "20 asm" update was stale). One was actually
matchable and is now matched; the remaining **50** are correctly set aside (or documented compiler walls):

- **Matched: `sub_080BFB88` (46 B).** The long-standing "terminal stock-agbcc Thumb `tst` peephole wall"
  (`ROM movs r0,#0xC7; tst r0,r1` vs stock agbcc `ands+cmp`) is solved by the already-registered custom
  fork **`agbcc-own-d09e520d`** (own-gba, folder `kl-gba-prologuefix`): compile the plain list-walk C
  with `-mthumb-interwork -O2 -fno-strength-reduce -ftst`. ROM comparison is exact 46/46 bytes and the
  app saved a function-only profile/source bundle (`progress/src/sub_080BFB88.c`, 23 insns, score 0);
  neighbours keep their profiles. The matched source is only `sub_080BFB88` plus
  `extern void sub_080BFB68(void *p);` (older best sources bundled unrelated siblings).
- **Mislabeled as "hand-written asm" but actually ordinary C + allocator wall: `sub_080BFC34` (20 B).**
  It is already set aside with `-fprologue-bugfix` range and score 40; the 10-instruction sequence is
  exact, only the register coloring differs (ROM `n=r2, addr=r3`, value r2, r0 untouched; agbcc uses r0).
  Rechecked stock/old/own-gba and `-ftst`/`-fcaller-saved-preference`/`-ffixed-r0`: no exact match.
  Experimental offline `agbcc-decomp-reg-v6 -fdecomp-alloc-profile=2` reaches 18/20 B (only `adds`/`ldr`
  r2 vs target r3). It stays set aside as a compiler register-coloring wall, NOT hand-written assembly.
  A corrective note was added.
- **Remaining 23 MP2K/m4a Thumb entries** (`sub_080BFBB8`, `chk_adr_r2`, `ld_r3_tp_adr_i`, `sub_080BFBF8`,
  `sub_080BFC18`, `sub_080BFC34`, `sub_080BFC48`, `sub_080BFC78`, `sub_080BFC84`, `sub_080BFC98`,
  `sub_080BFCAC`, `sub_080BFCDC`, `sub_080BFCF0`, `sub_080BFD04`, `sub_080BFD18`, `MP2K_event_lfodl`,
  `sub_080BFD38`, `sub_080BFD50`, `MP2K_event_port`, `sub_080BFDB4`, `sub_080C02CC`, `sub_080C02D8`,
  `sub_080C02EC`): hand-written ABI/calling-convention code (`mov ip,lr`/`bx ip`, r3-returning helpers,
  r0-preserving push/pop, bare tail `b` sibling branches, shared literal pools). `sub_080BFC18` was
  re-tested with own-gba `-ftst -fprologue-bugfix` and `noreturn`: agbcc has no Thumb sibling-call path,
  so the frameless two-tail-branch form remains unattainable. `sub_080BFDB4` uses the next function's
  literal `0x68736D53` in its own PC-relative load and a conditional tail branch to `sub_080BFDBE`.
- **2 non-C ARM/veneer entries:** `sub_080BF7B8` (`add r2,pc,#0; bx r2` Thumb->ARM veneer) and
  `sub_080BF7BC` (ARM `umull` sum-high helper; agbcc is Thumb-only).
- **8 BIOS/CRT stubs:** `sub_080C0740` (`swi 0x2A; bx lr`), `sub_080C2F1C` (`swi 0x0B`), `divideInt`
  (`swi 6`), `moduloInt` (`swi 6; mov r0,r1; bx lr`), `sub_080C2F2C` (`swi 0x11`), `sub_080C2F30`
  (`swi 0x0F`), `sub_080C2F34` (reset stub: literal pool, `mov sp,r1`, `swi #1`, `swi #0`),
  `sub_080C2F4C` (`swi 8`). No compiler emits `svc`/`mov sp` from C.
- **14 interworking/stack trampolines:** `_call_via_r0`, `_call_via_r1`, `_call_via_r3`..`_call_via_r12`
  (`bx rN`), the `0x080C31E4` row currently renamed `startScriptStep` (still a `bx r2` `_call_via_r2`
  thunk; name is misleading but status asm is correct), and `sub_080C3210` (`bx sp`).
- **3 libgcc library entries:** `sub_080C36E0` (`mov pc,lr` __div0 + 2 pad bytes), `signedRemainder`
  (__modsi3) and `sub_080C389C` (__umodsi3), all hand-written Thumb runtime assembly.

No other row is matchable with registered compilers; `sub_080BFB88` was the only confirmed
misclassification that could be promoted. `progress/docs/MATCHING_FINDINGS.md` notes the stale count;
the app manifest now has 50 set-aside entries.

## Open-function non-matching audit and repair, 2026-12-16

Re-evaluated the 507 open functions for structural/data defects separate from matching. Applied in one
app-closed batch after backups to `dracula-agb1/backups/`
(`2.sqlite3.pre-open-extent-relocs-repair.20261216-225756.bak` and matching manifest backup):

- **7 open functions had omitted trailing literal-pool words (extent truncations).** Each gap word was verified
  as the target of an in-extent pc-relative `ldr`. Extended sizes and rebuilt target/relocs/asm/n_insns:
  - `sub_0802939C` 580 → 588 (+8; words `0xFFFFA000`, `0x08671BB0`)
  - `sub_0802AC18` 616 → 624 (+8; `0xFFFFE000`, `0x08671BB0`)
  - `sub_0802B2B0` 612 → 620 (+8; `0xFFFF8000`, `0x08671BB0`)
  - `sub_0802D7E8` 612 → 620 (+8; `0xFFFF8000`, `0x08671BB0`)
  - `sub_0803CE00` 148 → 164 (+16; `0xFFF80000`, `0xFFF00000`, `0x080CF3BC`, `0x08671BB0`)
  - `sub_0804725C` 744 → 752 (+8; `0xFFFFC000`, `0x08671BB0`)
  - `sub_080840A8` 372 → 392 (+20; `0x1728`, `0x02025FF0`, `0x172C`, `0xFFF60000`, `0x08671BB0`)
  Best score/seed reset while best source/agent preserved; `boundary_decision` metadata and manifest layout
  sizes updated; those manifest `functions` entries removed (score NULL).
- **212 open rows had missing or stale target relocations.** 205 rows had empty `relocs` despite non-empty
  call/literal references (mostly missed functions added without relocation extraction); 7 rows had stale
  non-empty offsets (e.g., pre-repoint `sub_0805B878` / `sub_080654A0`, partial `sub_0805F194`,
  `sub_08084500`, `computeTerrainSegment`, `sub_0801797C`, `sub_0801B120`). Recomputed with
  `consoles.gba.split._refs` for all 212 (the 7 extent repairs plus 205 reloc-only updates). Existing best
  scores/sources left intact for the 205 reloc-only rows.
- **5 open functions had stale symbol sizes** (extents were already corrected/re-scored but `symbols.size`
  not synced): `sub_0800F7CC` 510 → 520, `sub_0802BEF4` 644 → 668, `sub_0807C9E4` 688 → 684,
  `sub_080ACCA4` 412 → 424, `sub_080B0F1C` 148 → 304.
- **Removed 6 inappropriate open-function `not_c` metadata votes** and added corrective notes:
  `sub_08006680`, `sub_0800DE50`, `sub_0800F124`, `sub_080654A0` (stale pre-prologue claim after re-point
  to `0x080654A4`), `sub_0806F4C0`, and `sub_080BF570` (normal agbcc high-register save prologue, not
  hand-written asm). None were genuine no-C verdicts; remains open.
- **Dismissed 2 invalid pending set-aside proposals on `sub_0807EC4C`** whose own evidence described a C
  prologue/allocation wall, not hand-written assembly. Left the 7 pending SDK/MP2K proposals for user
  review (6 are `dp-bit`/`fp-bit`/`_divdi3` compiler-generated C library objects; `MP2K_event_nxx` is m4a
  driver code with conflicting notes).
- Remaining low-priority cosmetic items: two open functions still have pre-repoint names (`sub_0805B878`
  at `0x0805B87C`, `sub_080654A0` at `0x080654A4`); six open functions still carry `assembly_review` review
  flags; no open/live overlaps, no >2-byte unexplained gaps after the 7 fixes, and manifest validation
  (`progress._manifest`) passed. After restart: 57 asm, 4,391 matched, 507 open.
