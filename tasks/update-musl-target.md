# A make target that moves the vendored musl to a new version

**Status:** done 2026-12-24 (go-ahead: William Emerison Six <billsix@gmail.com>,
2026-12-24)

**Created:** 2026-12-23 (William Emerison Six <billsix@gmail.com>)

`make update-musl MUSL_REF=<version>` replaces `musl/` with that upstream release, and
`musl/` went from 1.2.5 to 1.2.6 with it. The steps for the next release:
`tasks/reference/build-toolchain-musl-clang.md`, "Moving to a new musl release".

## Request (William Emerison Six <billsix@gmail.com>, 2026-12-23)

"apue, look at how we vendor source in other projects or in our configuration, and
update apue to be able to update musl dependency to a new version." Decided 2026-12-24:
the source is musl's own release tarballs, not the `kraj/musl` mirror that `musl/` came
from, and the bump is part of the task.

## What was done

- `tools/update-musl.sh`, on the pattern of github.com/billsix/spimulator
  `tools/update-libedit.sh`. It writes `musl/.clang-format` again, and prints the
  tarball's SHA-512; it does not check the PGP signature. musl.libc.org timed out on
  many connections, so it retries.
- Run with 1.2.5, it changed only the comment in `musl/.clang-format`: the mirror's tree
  was the release's.
- The bump is a commit of its own, `musl 1.2.6`; both releases' SHA-512 are the ones
  Fedora's package records. Nothing in `WHATSNEW` asked for a change in the examples.

**Checked:** `make image` (musl, every example, `meson test`: 8 of 8), then lldb and gdb
each stopped in musl's `vfprintf` from `intro/hello`, stepped, and showed its source.
Inside the agent's sandbox lldb needs `settings set target.disable-aslr false`.
