# Extract the inline `dnf install` into host-runnable install scripts, bind-mounted at build

**Status:** proposed — needs go-ahead

**Priority:** 6

**Difficulty:** 3

**Created:** 2026-11-27 (William Emerison Six <billsix@gmail.com>)

## BLUF

The `Dockerfile` installs its packages with `dnf install` written inline in two `RUN` instructions.
Move each package list into its own `entrypoint/0N-install-<group>.sh` that also runs on a bare
Fedora host, and have the `Dockerfile` bind-mount each script into the `RUN` that executes it. Done
means the built image holds exactly the same set of packages as before, `make image` passes (it runs
`meson test` as its gate), and no install script is left inside the image.

## Context

Read first:

- **The rule for the scripts:** the maintainer's personal overlay template,
  github.com/billsix/dotfiles `.ai-coding-conventions.personal.template.md`, sections "Host-agnostic
  setup belongs in a script the Dockerfile sources" (one optionless script per package group; the
  flag `if` stays in the Dockerfile; the dnf cache mounts and `keepcache` stay in the Dockerfile;
  comments about the logic move into the script) and "Dockerfile contract" (build-only scripts are
  bind-mounted, not `COPY`'d).
- **Why a bind mount and its exact shape:** github.com/billsix/runClaudeInContainer
  `tasks/reference/build-time-bind-mounts-for-install-scripts.md`. One mount per script, no `z`/`Z`
  option, never the whole `entrypoint/` directory, script committed executable.
- **Worked examples:** github.com/billsix/geometricalgebra `Dockerfile` (flag-gated groups) and
  github.com/billsix/runClaudeInContainer `Dockerfile` (a single base group).

Current state of this repo (2026-11-27):

- `Dockerfile`, first `RUN`: un-comments `tsflags=nodocs` in `dnf.conf` (so man pages install),
  appends `keepcache=True`, runs `dnf upgrade -y`, then `dnf install -y --skip-unavailable` of 21
  packages (`autoconf` … `tmux`), then writes `/root/.gdbinit`.
- `Dockerfile`, third `RUN`: `dnf install -y emacs` when `ARG USE_EMACS` is `1` (the Makefile
  default). It sits after the musl build on purpose, so toggling the flag does not rebuild musl.
- `entrypoint/` holds `shell.sh`, `format.sh` and `dotfiles/` only. The Makefile already bind-mounts
  `shell.sh` and `format.sh` at run time; they are not part of this task.
- No `.dockerignore`, no `.github/` workflows, so only podman builds this image.
- This repo was not given a `tasks/install-scripts-bind-mount-at-build.md` in the 2026-11-26 fleet
  survey because it copies no install script: there was nothing to convert. This task is the step
  before that one, and it lands directly in the bind-mounted shape.

## Goal

The same image, with package installation readable and runnable outside a container.

## Plan

- [ ] **Record the oracle first.** With the current image: `podman run --rm --entrypoint /bin/bash
      apue -c 'rpm -qa | sort' > before.txt` (under `tasks/adhoc/<this slug>/`). Build once with
      `USE_EMACS=1` and once with `USE_EMACS=0` if both are to be compared.
- [ ] **`entrypoint/01-install-base.sh`:** the 21-package list, one per line, sorted. Guard
      `command -v dnf` and fail loudly without it. **No `--skip-unavailable`** (decided, see
      Notes): fix or remove each name the build then reports as missing.
- [ ] **`entrypoint/02-install-emacs.sh`:** `dnf install -y emacs`. The `if [ "$USE_EMACS" = "1" ]`
      stays in the `Dockerfile`.
- [ ] **`Dockerfile`:** keep in the first `RUN` the `tsflags` edit, `keepcache`, `dnf upgrade -y` and
      the `.gdbinit` line (image setup, not package installation); replace each inline install with a
      call to its script, each `RUN` carrying
      `--mount=type=bind,source=entrypoint/<script>,target=/usr/local/bin/<script>` ahead of the two
      dnf cache mounts. Keep the layer order (base, musl, emacs, sources). Leave a one-line comment at
      each `RUN` naming the script, and move the comments that explain the package choices into the
      scripts.
- [ ] `git add --chmod=+x` both scripts.
- [ ] **Verify:** `make image` (its `meson test` gate must pass); `rpm -qa | sort` from the new image
      is identical to `before.txt`; `ls /usr/local/bin` in the image shows no install script; edit a
      comment in `02-install-emacs.sh` and rebuild to see that only that layer and those after it
      re-run.
- [ ] Update `CLAUDE.md` (the `Dockerfile` description) and `README.md` if it describes the install.

## Notes / decisions

- `tsflags` must be changed before the base install, or the man pages the book's exercises use are
  not installed. A bare-host user does not need that edit, which is why it stays in the `Dockerfile`.
- **`--skip-unavailable` is dropped** (William Emerison Six <billsix@gmail.com>, 2026-11-27). The flag
  hides a package name that no longer exists (the list includes `ps`, which may be one). Without it
  the build names each missing package; correct the name or remove it, and use the `rpm -qa`
  comparison to confirm nothing that was really installed went missing.
- Related open task: `tasks/minimal-nested-image.md`. If it adds a lean-image flag, the flag selects
  which group scripts run; it does not go inside them.

## Open questions
