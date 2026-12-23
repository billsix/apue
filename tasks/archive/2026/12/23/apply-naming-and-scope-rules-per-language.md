# Apply the naming and scope rules, per language (Python, C, bash)

**Completed:** 2026-12-23 (William Emerison Six <billsix@gmail.com>), by the agent in an
overnight batch. Created 2026-11-25 (William Emerison Six <billsix@gmail.com>: "make a
task in all of my repos for my projects in /mnt/sda1 to apply them, per language").

**Source:** github.com/billsix/towersofhanoi
`tasks/apply-naming-and-scope-rules-per-language-across-repositories.md` (the fleet task
that wrote this one).

The five rules are in github.com/billsix/runClaudeInContainer `tasks/reference/`
(`c-coding-standard.md`, "Locals and helpers"; `shell-and-gate-scripts.md`, "Names and
scope in bash"): inline a binding used once; two uses do not automatically earn a name;
declare at the point of use; keep a one-caller helper directly above its caller; do not
shadow. Leads came from that directory's `survey_names_and_scope.py`.

## Whose code

- `musl/` is a vendored library: out.
- `apue.3e/` C is the book's code as the maintainer modernized it (C23, declare at first
  use, flattened conditions), so `git blame` shows his commits on most lines and cannot
  draw the line. Each file's identifiers were compared with the tarball in commit
  `ebdbca0` instead. Across all 228 files, one variable name is not the book's: `zero`
  in `apue.3e/proc/wait1.c`.
- `apue.3e/scripts/*.sh` and `apue.3e/tools/lint.sh` are the maintainer's: in.
- `tasks/adhoc/` (one Python and two shell files) holds one-shot codemods of finished
  work and another task's discovery command: out.
- `entrypoint/*.sh` were done on 2026-11-26 in the fleet-wide pass
  (github.com/billsix/runClaudeInContainer
  `tasks/archive/2026/11/26/survey-entrypoint-template-scripts-naming-and-scope.md`).

## Changed

`apue.3e/tools/lint.sh`: `here` and `tree_root`, each used once to reach the next line,
became `cd "$(dirname "${BASH_SOURCE[0]}")/.."` with a comment naming the directory.

## Left alone

- **C, 26 one-caller functions and 73 single-use locals:** the names are the book's.
  This repository's teaching rule (`tasks/reference/teaching-flatten-expressions.md`)
  also asks for named intermediates in the example tree, which overrides rule 1 there.
  Declaring at first use was finished on 2026-10-20
  (`tasks/archive/2026/10/20/finish-declare-at-use-top-of-function-blocks.md`).
- **`zero` in `apue.3e/proc/wait1.c`:** it is `volatile` so that the division by zero
  happens at run time, which is what the program shows.
- **bash, `gen_rot13c2.sh` and `gen_standards_c.sh` (8 leads):** the variables name
  positional parameters, a case the rule keeps, and `absify` has to run before the `cd`.
- **Python:** the one file is out of scope, above.

## Checks

In the existing `apue` image through `make shell-exec`, `lint.sh intro` run from `/` and
`../tools/lint.sh` run from `apue.3e/intro` with a missing build directory gave the same
output and exit status (0 and 2) before and after. `bash -n` passed. shellcheck reports
the same single warning before and after (SC2164, a `cd` whose failure is not tested).
The Meson build and tests were not run: no C changed, and the build does not use
`lint.sh`.
