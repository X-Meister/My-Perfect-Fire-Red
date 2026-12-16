# Level-up moveset review (Dec 14, 2026)

One op file per review Doc. Each line: `Species: MOVE LEVEL, ...` where the species name matches `s<Name>LevelUpLearnset` in `src/data/pokemon/level_up_learnsets/gen_9.h`.

- `MOVE 32` removes every entry of the move and adds it at Lv32 (`0` = on evolving).
- `MOVE +32` adds a second entry without removing the others.
- `MOVE R` (or `X`) takes the move off level-up and keeps it as a Lv1 entry, so only the Move Reminder teaches it.
- `MOVE D` deletes the move entirely.

Run once from the repo root on the pre-review learnsets: `python3 tools/mpfr_learnset_review/apply_ops.py src/data/pokemon/level_up_learnsets/gen_9.h`. It is not idempotent for `+` ops.

After the ops, the Ledyba/Ledian punch rework (Dec 14 base stats pass) was edited by hand in `gen_9.h`; re-running the ops from scratch would not include it.

`30_trainer_moves.txt` (Dec 16) adds Lv1 Move Reminder entries so trainers that use these moves below their new learn level stay legal (Jesus chose "add them back to learnsets"). It was applied by hand on top of the reviewed `gen_9.h`, after the Ledian edit.
