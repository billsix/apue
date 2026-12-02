# Fix the implicit narrowing and sign conversions in apue.3e

**Status:** proposed — needs go-ahead; open questions below

**Priority:** 5

**Difficulty:** 4

**Created:** 2026-12-02 (William Emerison Six <billsix@gmail.com>)

## BLUF

clangd in Emacs flags lines such as `int n = read(...)` with "Narrowing conversion from
'ssize_t' (aka 'long') to signed type 'int' is implementation-defined" (clang-tidy
`bugprone-narrowing-conversions`). A scan of all of `apue.3e/` found 138 such sites in
58 files, and the compiler's `-Wconversion -Wsign-conversion` finds 231 warnings, many
of them the same lines. Done means each conversion is fixed by its type-pair policy
below, the narrowing check reports zero, and the build turns on the conversion warnings
it holds back today, so they stay at zero under `werror=true`.

## Context

- Request (William Emerison Six <billsix@gmail.com>, 2026-12-02): "make a task in apue
  about fixing stuff like this, that I saw in emacs "Narrowing conversion from 'ssize_t'
  (aka 'long') to signed type 'int' is implementation-defined". Look through all of
  apue.3e, come up with a list of these types of issues, and a plan to fix them, make a
  task".
- `apue.3e/.clang-tidy` enables `bugprone-*` (so this check) but is advisory
  (`WarningsAsErrors: ''`); clangd shows its findings in Emacs.
- `apue.3e/meson.build` holds back `-Wconversion`/`-Wsign-conversion` "until a
  count-first pass". This task is that pass, and it carries out the conversion half of
  gap 2 in `tasks/modernization-parity-with-gltron.md` (gltron turned the flags on with
  boundary casts).
- Method: the shared C standard and sweep docs in
  github.com/billsix/runClaudeInContainer (`tasks/reference/c-coding-standard.md`,
  integer types and conversions; `tasks/reference/c-modernization-sweep.md`): decide a
  policy per type-pair boundary, not per site; class by class; behavior-preserving.
- apue's style rules apply: modern C23, the teaching rule of flattened expressions
  (`tasks/reference/teaching-flatten-expressions.md`), and `advio/rot13c2.c` is
  generated from `rot13c2.c.in` (fix the template or `rot13a.c`, never the generated
  file).
- Discovery: `tasks/adhoc/fix-narrowing-conversions/discover.sh` (runs in the apue image
  through `make shell-exec`). Worklogs, sorted by file and line:
  `data/clang-tidy-narrowing.txt` (138) and `data/compiler-wconversion.txt` (231). Line
  numbers rot as fixes land; match on content and re-run the script to re-count.

## Findings (2026-12-02)

**clang-tidy `bugprone-narrowing-conversions`: 138 sites in 58 files.** By chapter:
printer 44, filedir 14, ipc2 13, lib 10, ipc1 8, proc 8, termios 7, db 6, sockets 6,
exercises 5, advio 5, threadctl 4, signals 3, pty 2, fileio 1, stdio 1, intro 1. Most in
one file: `printer/printd.c` 38, `filedir/ftw8.c` 14, `db/db.c` 6, `printer/print.c` 5,
`proc/times1.c` 5, `termios/t_raw.c` 4.

| Conversion | Sites | Typical line | Proposed fix |
| -- | -- | -- | -- |
| `ssize_t` → `int` | 48 | `int n = read(fd, buf, sizeof(buf));` (`advio/nonblockw.c`) | declare the variable `ssize_t`, and print it with `%zd` |
| `size_t` → `int` | 19 | `const int len = strlen(pathname);` (`db/db.c`) | declare `size_t` (`%zu`); where an API takes `int`, cast at that call after a range check |
| `long`, `clock_t` → `double` | 19 | `nreg * 100.0 / ntot` (`filedir/ftw8.c`); `times()` ticks in `proc/times1.c` | explicit `(double)`: the conversion is the intent, for a percentage or seconds |
| `long` → `int` (and → `int32_t`) | 13 | `maxfd = open_max();` (`open_max` returns `long`; `ipc1/popen.c`, `lib/popen.c`); two `int32_t` fields in `printer/printd.c` | keep `long`, or check the range and then cast |
| `uint32_t` → `int` (and → `int32_t`) | 11 | `strerror(res.retcode)`, the printer protocol's `uint32_t` return code (`printer/printd.c`) | convert the wire value once, with an explicit cast, into an `int` error number or status, and use that |
| `int` → `char`, `0xFF` → `char` | 7 | `c &= 255;` into a `char` (`termios/t_raw.c`) | `unsigned char` for byte values; an explicit cast after the `EOF` check |
| `int` → `short` | 4 | `struct flock`'s `l_type`/`l_whence` | explicit `(short)`: the struct fixes the type |
| `ptrdiff_t` → `int` | 4 | a pointer difference stored in `int` | `ptrdiff_t`, or `size_t` when it cannot be negative |
| `size_t` → `ssize_t`/`off_t`; `DBHASH` → `off_t` | 6 | `db/db.c` offsets and hashes | keep the hash unsigned until it becomes an offset; one checked cast at that point |
| `uint16_t` → `int16_t`, `long` → `key_t`, `rlim_t` → `long`, `float` → `comp_t`, `unsigned` → `int` | 7 | one or two sites each | case by case |

**Compiler `-Wconversion -Wsign-conversion`: 231 warnings** (a throwaway build with the
flags, `-Dwerror=false`): `-Wsign-conversion` 109, `-Wshorten-64-to-32` 89 (largely the
same lines as the clang-tidy list), `-Wimplicit-int-float-conversion` 19,
`-Wimplicit-int-conversion` 10, `-Wimplicit-int-conversion-on-negation` 2,
`-Wfloat-conversion` 1. The sign-conversion pairs: `int` → `size_t` 47 (a byte count or
index passed to `read`/`write`/`memcpy`), `int` → `tcflag_t` 9 (termios flag masks),
`uint32_t` → `int` 9, `int` → `uint32_t` 5, `DBHASH` → `off_t` 4, `uint16_t` → `int16_t`
3, `ssize_t` ↔ `size_t` 6, `int` → `socklen_t` 3, `int` → `mode_t` and the rest one or
two each.

## Plan

1. Settle the open questions.
2. Fix by type pair, in the order of the table (the `ssize_t` → `int` class first: it is
   a third of the list and each fix is a declaration change plus a format string). One
   commit per class, so each policy is reviewable as a unit. Keep apue's style:
   declare-at-use, flattened expressions, `const`. **Do not fix `stdio/getcharbug.c`**:
   storing `getchar()` in a `char` is the bug it demonstrates (`CLAUDE.md`,
   Conventions). Opt it out at the site with `// NOLINT(bugprone-narrowing-conversions)`
   and a comment saying why, so a gate does not force the bug out.
3. After each class: the build (`werror=true`), `meson test`, and the discovery script,
   which must show that class gone and no new site.
4. Turn the gates on (question 2), so the count stays at zero.
5. State what is unverified: most programs need a TTY or a peer and have no `meson test`
   case (`CLAUDE.md`, Tests), so a fix in an untested program is checked by the compile
   and by reading.

## Open questions

1. **Scope: only clang-tidy's narrowing check, or the compiler's sign conversions too?**
   (a) the 138 narrowing sites plus `-Wshorten-64-to-32`, the same class
   (implementation-defined truncation); (b) (a) plus `-Wsign-conversion` (109 more,
   mostly `int` → `size_t` at `read`/`write`/`memcpy` calls), which gap 2 of
   `tasks/modernization-parity-with-gltron.md` also asks for. Recommendation: (b), in
   two phases (narrowing first, then sign), since a retyped `ssize_t` count removes many
   of the sign warnings at its call sites anyway.
2. **Lock it in with gates?** After the fix: add `bugprone-narrowing-conversions` to
   `WarningsAsErrors` in `apue.3e/.clang-tidy`, and add `-Wshorten-64-to-32` (and, with
   1(b), `-Wconversion` and `-Wsign-conversion`) to the probed warning list in
   `apue.3e/meson.build`, where `werror=true` makes them errors. Recommendation: yes.
3. **Retype or cast?** Proposed rule: retype the variable when a value from an API flows
   through it (`ssize_t n = read(...)`), and cast explicitly only where the destination
   type is fixed by an API or a struct (`struct flock`'s `short`, a `double` for
   printing, `tcflag_t` masks). The gltron sweep used boundary casts for sign
   conversions. Recommendation: this rule, with casts at real boundaries only.
