# A make target that moves the vendored musl to a new version

**Status:** proposed — needs go-ahead

**Priority:** 4

**Difficulty:** 3

**Created:** 2026-12-23 (William Emerison Six <billsix@gmail.com>)

## BLUF

Add `make update-musl MUSL_REF=<version>`, which replaces `musl/` with that upstream
release, then use it to go from 1.2.5 to the current release. Done means: running it
with the present version leaves `git status musl` clean, the bump is a commit of its
own, and `make image` passes on it.

## Context

- **The request (William Emerison Six <billsix@gmail.com>, 2026-12-23):** "apue, look at
  how we vendor source in other projects or in our configuration, and update apue to be
  able to update musl dependency to a new version."
- **What is here:** `musl/` is musl 1.2.5, added by commit `4dcffa3` (2026-01-09) from
  `https://github.com/kraj/musl`, a mirror. The one local file in it is
  `musl/.clang-format`, which turns formatting off. The Dockerfile copies `musl/` in and
  builds it with `clang -g -O0`, so a debugger can step into libc; nothing records how
  to replace it.
- **How the other projects do it** (github.com/billsix/runClaudeInContainer
  `tasks/reference/vendoring-third-party-source-deps.md`): a host-run
  `tools/update-<dep>.sh`, a documented `make update-<dep> <DEP>_REF=<ref>`, a check
  that updating to the present version changes nothing, and one commit per bump titled
  `<dep> <version>`. The nearest example is github.com/billsix/spimulator
  `tools/update-libedit.sh`, which also unpacks a release tarball.
- github.com/billsix/spimulator `tasks/vendored-musl-for-debugging.md` needs the same
  recipe for its own copy. Whichever is done first, write the script so the other can
  use it.
- **Read first:** `tasks/reference/build-toolchain-musl-clang.md`.

## Plan

1. `tools/update-musl.sh <version>`: download the release tarball from musl's own site
   (`https://musl.libc.org/releases/musl-<version>.tar.gz`), over anonymous HTTPS, and
   replace `musl/` with it. apue vendors one dependency, so one script without the
   shared helper is enough.
   - It must put `musl/.clang-format` back, with the new version in its comment.
   - Check the tarball: the site publishes a `.asc` signature beside each release. Say
     in the script what is checked and what is not.
2. `make update-musl MUSL_REF=<version>`, with a usage line when the variable is empty.
3. Run it with 1.2.5 and read the difference. The mirror's tree may not equal the
   release tarball (the tarball has no `.gitignore` or `.mailmap`, for instance); commit
   that change by itself, so the bump's diff is upstream's alone.
4. Bump to the current release (Fedora 45 packages 1.2.6), commit it as `musl <version>`
   and read upstream's `WHATSNEW` for behaviour changes.
5. `make image`: it builds musl and runs `meson test`. Then step from an example into a
   libc function with lldb in `make shell`.
6. Update `CLAUDE.md`, `README.md` and `tasks/reference/build-toolchain-musl-clang.md`.

## Open questions

1. Should the source be musl's own release tarballs instead of the `kraj/musl` mirror?
   Recommended: yes.
2. Should this task include the bump itself, and not only the target? Recommended: yes,
   since the bump is what tests the target.
