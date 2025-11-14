# CE4703 Card Game — Detailed Project README

> **Status:** Blank skeleton — headers and sources exist with TODO stubs.  
> **Lead:** You (Team Lead) | **Language:** C (C17) | **IDE:** Visual Studio 2022 Community (x64) | **OS:** Windows

---

## 1) Project Overview

Build a two–player console card game using **two custom ADTs** (`Card`, `CardDeck`), **dynamic memory**, and an **in-place sorting algorithm** for hands/decks.  
Gameplay (high level): each player is dealt 8 cards; the top card is turned face up; players alternate turns playing a card that matches suit or rank; otherwise they draw one card and **must not play the drawn card immediately**; when the hidden deck runs out, recycle the played pile **except the top card**, shuffle, and continue until a player empties their hand.

### Key Deliverables
- Working C console program (no GUI) that compiles in VS 2022.
- Clean architecture: modules split by responsibility; **no global mutable state**.
- Doxygen-ready headers (you’ll add the Doxyfile).
- ZIP deliverable with `.sln` and sources.

---

## 2) Tech Stack & Policies
- **C standard:** C17
- **Compiler/Toolset:** MSVC v143 (VS 2022)
- **Target:** x64 Console
- **Style:** K&R-ish; 4-space indents; no tabs; `.editorconfig` provided.
- **Documentation:** Doxygen comments in headers (you’ll generate docs later).
- **Version control:** GitHub, PR-based workflow (see §8).

---

## 3) Repository Layout

```
CE4703CardGame.sln                # Visual Studio solution
CardGame/
  CardGame.vcxproj                # C console application project
  include/                        # Public headers (APIs) — Doxygen-friendly
    card.h                        # ADT: Card (Suit/Rank + helpers)
    deck.h                        # ADT: CardDeck (dynamic vector-like deck)
    sort.h                        # Sorting interface for CardDeck
    game.h                        # Game state & rules API
    io.h                          # Console I/O helpers
    rng.h                         # RNG abstraction
  src/                            # Source stubs with TODOs (compile, do nothing)
    main.c
    card.c
    deck.c
    sort.c
    game.c
    io.c
    rng.c
docs/
  README.md                       # Put your Doxygen 'Doxyfile' here later
.editorconfig                     # Enforces indentation & whitespace rules
.gitignore                        # Ignores build artifacts and VS cache
README.md                         # Short project README (skeleton)
README_DETAILED.md                # ← This file (full plan and checklists)
```

**Module Responsibilities**
- **`card.*`** — enums `Suit`, `Rank`; `struct Card`; `card_make`, `card_compare`, `card_equal`, `card_to_string`.
- **`deck.*`** — `struct CardDeck { Card *data; size_t size; size_t capacity; }` + dynamic ops (init/free/push/pop/insert/remove/clear/reserve), pack-fill, shuffle, transfers, render line.
- **`sort.*`** — `deck_sort` using a taught algorithm (suggest: stable mergesort). Comparator is `int (*cmp)(const Card*, const Card*)` — use `card_compare`.
- **`rng.*`** — `rng_seed`, `rng_next`, `rng_range(lo, hi)`; allows deterministic tests.
- **`io.*`** — Console-only I/O; read int with validation; pretty-print hands/moves/cards.
- **`game.*`** — Full rules/state: `hidden`, `played`, `hand[2]`, `current`, turn logic, recycling into hidden (all but top), victory detection.
- **`main.c`** — Wires everything: read packs; init; deal; sort hands; start open card; loop turns until winner; free resources.

---

## 4) Build & Run (Local)

1. Open **`CE4703CardGame.sln`** in Visual Studio 2022 Community.
2. Select **Debug | x64**.
3. Build → **Build Solution**.
4. Run (Ctrl+F5).  
   > Currently prints a placeholder message because all functions are stubs (`TODO`). Implement gradually to make the game run.

---

## 5) Coding Standards

- **Headers first:** all public APIs live in `include/*.h`; do not include `.c` files.
- **No global mutable state.** Pass pointers/contexts explicitly.
- **Error handling:** return `int` (1=success/0=failure) or use `ok` out-params.
- **Naming:** `snake_case` for functions/vars; `SUIT_*`/`RANK_*` for enum constants.
- **I/O:** console only; no platform-specific UI calls.
- **Allocations:** check all results; avoid leaks; provide `*_free` for every `*_init`.

---

## 6) Documentation Standards (Doxygen)

- Each header begins with:
  ```c
  /** @file <name>.h
   *  @brief <short description>
   */
  ```
- Each function has `@brief`, `@param`, `@return` (and `@warning` if applicable).
- For ADTs, describe invariants (e.g., `0 <= size <= capacity`).  
- You will add `docs/Doxyfile` and generate HTML into `docs/html`.

---

## 7) Roles & Responsibilities

### Team Lead (Me)
- Own **architecture**, **APIs**, and **integration**.
- Maintain **project board** (Backlog → In Progress → Review → Done).
- Define **acceptance criteria** and perform final review before merge to `main`.
- Manage release ZIP (solution + sources + docs).

### Dev A — ADT Core (`card.*`, `deck.*`)
**Goals:**
- Implement `Card` helpers and **all** dynamic operations for `CardDeck`.
- Guarantee capacity growth without data loss; big-O: push/pop O(1) amortized; insert/remove O(n).

**Tasks (Checklist):**
- [ ] `card_make`, `card_compare`, `card_equal`, `card_to_string`.
- [ ] `deck_init/free/size/is_empty/reserve/clear`.
- [ ] `deck_push_top/pop_top` (top == end-of-array).
- [ ] `deck_insert_at/remove_at` (memmove logic).
- [ ] `deck_fill_packs(packs)` (M×52 cards, suit-major or rank-major — be consistent).
- [ ] `deck_print_line` (space-separated `Rank-Suit` strings).

**Acceptance:**
- Handles 1..N packs.
- No leaks under repeated grow/shrink cycles.
- `deck_print_line` produces <= 1KB for test sizes; no overflow.

### Dev B — Algorithms (`sort.*`, `rng.*`)
**Goals:**
- Deterministic shuffle helper; stable sort implementation.

**Tasks:**
- [ ] `rng_seed`, `rng_next`, `rng_range(lo, hi)`.
- [ ] `deck_sort` using **mergesort** (preferred) or another taught algorithm.
- [ ] Unit sanity: sorting an already-sorted deck is stable; reversed deck becomes sorted; compare with `card_compare`.

**Acceptance:**
- O(n log n) time, O(n) extra for mergesort.
- Stable by design (preserves order of equals).

### Dev C — Gameplay (`game.*`)
**Goals:**
- Implement full rules exactly as specified.

**Tasks:**
- [ ] `game_init(g, packs, seed)` — build ordered deck; shuffle into `hidden`.
- [ ] `game_deal(g, 8)` — alternate P1,P2… until 8 each.
- [ ] `game_start_open_card` — move top from `hidden` → `played`.
- [ ] `game_can_play_on` — same suit **OR** same rank.
- [ ] `game_find_match_index` — find **first** playable card in hand.
- [ ] `game_play_turn` — if match, play; else draw one; **sort hand after draw**; print events via `io`.
- [ ] `game_replenish_hidden_if_needed` — if `hidden` empty, move **all except top** from `played` → temp, shuffle → `hidden`.
- [ ] `game_is_over` — winner when a hand is empty.
- [ ] `game_free` — release all decks.

**Acceptance:**
- Matches cannot use the card drawn **in the same turn**.
- After recycling, top of `played` remains; `hidden` becomes shuffled previous pile.

### Dev D — UX & Docs (`io.*`, Doxygen)
**Goals:**
- Clean, readable console output; robust input.
- Produce Doxygen docs (using your own `Doxyfile`).

**Tasks:**
- [ ] `io_read_int(prompt, min, max, out)` — validate and flush bad input.
- [ ] `io_print_player_hand(player_idx, hand)` — one compact line.
- [ ] `io_print_move(msg)`, `io_print_card(prefix, c)`.
- [ ] Create `docs/Doxyfile`, generate HTML into `docs/html`.
- [ ] Polish `README.md` if needed.

**Acceptance:**
- No crashes on invalid input; clear error messages.
- Output lines fit standard console width where possible.

---

## 8) Git Workflow (PR-Based)

**Branches**
- `main` — always stable, releasable.
- Feature branches: `feat/deck`, `feat/sort`, `feat/game`, `feat/io`, etc.

**Flow**
1. `git checkout -b feat/<topic>`
2. Implement; add tests/sanity checks.
3. `git push -u origin feat/<topic>`
4. Open PR → assign reviewers (Team Lead + module neighbor).
5. Address comments → squash & merge.

**Commit Message Style**
- `feat(deck): implement insert_at/remove_at`
- `fix(io): validate min/max bounds`
- `docs(card): add @brief and @return`

---

## 9) Definition of Done (DoD)

- Compiles Debug/Release (x64).
- Passes local sanity tests (sorting, transfers, simple scripted playthrough).
- Headers documented; public APIs stable.
- No leaks (basic run under Debug CRT leak detection).
- Console UX acceptable (no garbled lines, clear prompts).
- PR reviewed and merged; close issue(s).

---

## 10) Milestones & Timeline (suggested)

1. **M1 — ADTs & RNG (Day 1–2)**  
   `card.*`, `deck.*`, `rng.*` done; skeleton builds and runs.
2. **M2 — Sorting (Day 2–3)**  
   `deck_sort` implemented and tested.
3. **M3 — Gameplay Core (Day 3–5)**  
   Init, deal, open, single-turn logic.
4. **M4 — Recycling & Win States (Day 5–6)**
5. **M5 — Polish & Docs (Day 6–7)**  
   Doxygen, README, final ZIP.

---

## 11) Testing Guidance (Lightweight)

- **ADT tests:** push/pop/insert/remove; size/capacity invariants.
- **Shuffle smoke:** same multiset after shuffle; different order likely.
- **Sort tests:** identity, reversed, duplicates (stability).
- **Gameplay scripts:** seed RNG for reproducible sequences; assert end state winner.

*(Optional)* add a `tests/` folder later with simple C programs that include headers and validate behavior.

---

## 12) Risk & Mitigations

- **Memory leaks/dangling pointers** → strict `*_init`/`*_free` discipline; review diff for allocations.
- **Comparator misuse** → centralize in `card_compare`; keep it total and transitive.
- **Edge cases with empty decks** → guard checks before moves; test empty `hidden` and `played`.

---

## 13) How To Start (per developer)

- **Dev A:** start `deck.c` capacity growth + basic ops → then `deck_fill_packs`.
- **Dev B:** implement `rng.*` then `deck_sort` (use mergesort template).
- **Dev C:** scaffold `game_init` → `deal` → incremental turn loop functions.
- **Dev D:** implement `io_read_int` and print helpers → help others format outputs; add Doxygen config.

---

## 14) Release Packaging

When done:
1. Clean build.
2. Generate Doxygen HTML into `docs/html`.
3. Zip the whole folder containing `.sln`, `CardGame/`, and `docs/`:
   `CE4703CardGame_final.zip`

---

**Appendix A — Function Inventory (Quick List)**

- `card.h`: `card_make`, `card_compare`, `card_equal`, `card_to_string`
- `deck.h`: `deck_init`, `deck_free`, `deck_size`, `deck_is_empty`, `deck_reserve`, `deck_push_top`, `deck_pop_top`, `deck_insert_at`, `deck_remove_at`, `deck_clear`, `deck_fill_packs`, `deck_shuffle`, `deck_transfer_top`, `deck_transfer_all_except_top`, `deck_print_line`
- `sort.h`: `deck_sort`
- `rng.h`: `rng_seed`, `rng_next`, `rng_range`
- `io.h`: `io_read_int`, `io_print_player_hand`, `io_print_move`, `io_print_card`
- `game.h`: `game_init`, `game_deal`, `game_print_hands`, `game_start_open_card`, `game_can_play_on`, `game_find_match_index`, `game_play_turn`, `game_replenish_hidden_if_needed`, `game_is_over`, `game_free`

---

**Prepared on:** 2025-11-14
