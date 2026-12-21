# Container template conformance: --skip-unavailable and a .dockerignore

**Status:** in progress (fleet check, William Emerison Six <billsix@gmail.com>,
2026-12-21: "go ahead with the fleet conformance check")

**Priority:** 4

**Difficulty:** 1

**Source:** github.com/billsix/runClaudeInContainer
`tasks/review/2026/12/21/fleet-template-conformance.md`, findings 3 and 5.

## BLUF

The Dockerfile's `dnf install` passes `--skip-unavailable`, which hides a renamed
package, and the Dockerfile copies `apue.3e/` and `musl/` with no `.dockerignore`, so
every build sends `.git`, the 44 MB of Emacs dotfiles and any build output to the
builder. Done means both fixed and the image builds.

## Open questions

None.
