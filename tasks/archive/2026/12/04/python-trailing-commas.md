# Python: wrapped calls stack one argument per line (trailing commas)

**Created:** 2026-12-04 (William Emerison Six <billsix@gmail.com>). **Done:**
2026-12-04, overnight batch, branch `overnight-2026-12-04`.

## What was done

The shared Python coding standard says a wrapped call, signature or display stacks its
items one per line, by a trailing comma after the last item (the
`python-coding-standard.md` reference doc of github.com/billsix/runClaudeInContainer, "A
wrapped call stacks its arguments one per line").

- **Scope:** the repository's only Python,
  `tasks/adhoc/modernize-to-modern-c/maybe_unused.py`, at ruff's defaults with the
  sandbox's ruff 0.17.6 (no ruff configuration, no Python format gate).
- It had not been ruff-formatted; commit `ab88149` formatted it (listed in
  `.git-blame-ignore-revs`). The shared tool `add_trailing_commas.py` then found no
  wrapped call that packs its arguments, so no commas were added.
- **Check:** the file's AST is identical before and after.
