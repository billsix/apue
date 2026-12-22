# Container template conformance: --skip-unavailable and a .dockerignore

**Completed:** 2026-12-21, on branch `template-conformance-2026-12-21` (fleet check,
William Emerison Six <billsix@gmail.com>: "go ahead with the fleet conformance check").

**Source:** github.com/billsix/runClaudeInContainer
`tasks/review/2026/12/21/fleet-template-conformance.md`, findings 3 and 5.

## What was done

- The `Dockerfile`'s `dnf install` no longer passes `--skip-unavailable`, so a renamed
  package fails the build.
- A `.dockerignore` keeps `.git`, the vendored Emacs packages (`**/elpa`), image tars,
  `apue.3e/build` and editor backup files out of the build context; the `Dockerfile`
  copies `apue.3e/`, `musl/` and named files, none of them excluded.

## Verification

`make image` built on Fedora 45 with the flag gone and the `.dockerignore` in place.
