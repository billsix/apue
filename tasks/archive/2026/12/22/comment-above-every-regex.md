# A comment above every regular expression

**Completed:** 2026-12-22, on branch `regex-comments-2026-12-22` (William Emerison Six
<billsix@gmail.com>, 2026-12-22: approved the fan-out,
`tasks/archive/2026/12/22/comment-above-every-regex-fan-out.md` in
github.com/billsix/runClaudeInContainer).

## What was done

Every regular expression in this repository's own code got a plain-words comment above
it, per "A regular expression gets a comment above it" in
github.com/billsix/runClaudeInContainer `tasks/reference/code-style-conventions.md`.
`tasks/adhoc/comment-above-every-regex/discover.sh` (the fan-out's discovery script,
plus `--extended-regexp` and the C, JavaScript and Emacs Lisp idioms) listed 8 sites in
`data/regex-sites.txt`; 5 comments were added. The script and its list were removed when
this task was archived; they are in the work commit.

- `Makefile`: the `help` target's `grep --extended-regexp` (which lists each target with
  a `## description` comment) got its comment above `.PHONY: help`, outside the recipe.
- `tasks/adhoc/fix-narrowing-conversions/discover.sh` (two warning-filter pipelines),
  `tasks/adhoc/modernize-to-modern-c/maybe_unused.py` (the `-Wunused-parameter` parser)
  and `nullptr.sh` (the `NULL` to `nullptr` codemod) got one comment each, above the
  whole statement where it continues over `\` lines.
- Already commented: `nullptr.sh`'s second `sed -E` (the comment above it says what its
  three patterns trim and drop).
- Not commented: two hits in `tasks/adhoc/fix-narrowing-conversions/data/*.txt`, logged
  command lines in a data file, not code.
- Excluded beyond the fan-out's standing exclusions: `musl/` (third-party, never
  edited).

## Verification

`make help` still prints the target list; `bash -n` and shellcheck pass on both changed
shell scripts; `python3 -m py_compile` passes on `maybe_unused.py`. The changed scripts
are one-shot records of finished work, so they were not re-run.
