# Leads: better starting points than the park body

A park records the **best-scoring** spelling of a function plus its priced
table. Sometimes an agent finds a **different** spelling that scores WORSE but
is a better place for the next agent to start -- because it gets a structural
thing right that the park body gets wrong, so its residue is a smaller or
clearer question.

Those spellings go here. **`scratch/` is gitignored** (`.gitignore:8`), so a lead
left in an agent's working directory is one cleanup away from gone -- which is
exactly how five agents' work was lost once already. A lead is only durable if
it is in the repo.

Naming: `func_<tag>_<addr>.<agent's name for it>.c`. Each file is the agent's
own self-contained copy and compiles standalone.

**`parkcheck` globs `docs/dng-parks/func_*.c` and does not recurse**, so nothing
in this directory is measured as a park. A lead is not a park: it is not the
best figure and it is not a claim about the floor.

## Current leads

None.

## Closed leads

* **`func_b24_80174C64.sym6.c`** (removed 2026-11-26) -- parked at 530/3, the
  lead measured 530/6, and the lead was the right base: starting from it the
  function **CLOSED at 530/0** by giving the inner 0xAC gate its own load
  local. The lead's six rows were one question -- `q` and the `loop.c`-hoisted
  +0x66 invariant exchanging `$v1`/`$a0` -- and the answer was a hard-reg
  PREFERENCE travelling through the shared `h`, not the allocation margin the
  lead quoted. **This directory has now paid for itself once.** Note for the
  next lead: the thing that made it the better base was not its number but
  that it got the structure right, exactly as this file claims; the mechanism
  it offered alongside (cse1's `make_regs_eqv`, and an `allocno_compare`
  margin) was wrong on both counts. A lead's STRUCTURE is worth trusting; its
  CAUSE is worth re-deriving. See `docs/dng-parks/func_b24_80174C64.c` for the
  figures and the retractions.
