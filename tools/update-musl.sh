#!/usr/bin/env bash
#
# update-musl.sh -- re-vendor musl, the C library the examples are built with, into
# musl/ from its release tarball (musl.libc.org), the whole unpacked tree as released.
# The one file of ours in it, musl/.clang-format, is written again.
#
# Usage: tools/update-musl.sh <version>     e.g. 1.2.6
#        make update-musl MUSL_REF=1.2.6
#
# Runs on the host from any checkout; needs curl and tar. The download is anonymous
# HTTPS (curl never prompts for credentials), and HTTPS is the only check of it: musl
# publishes a PGP signature beside each release (musl-<version>.tar.gz.asc), which
# this script does not verify. It prints the tarball's SHA-512, which can be compared
# with the one a distribution's musl package records. Commit the result as
# 'musl <version>': the commit subject is the pin. How:
# github.com/billsix/runClaudeInContainer
# tasks/reference/vendoring-third-party-source-deps.md.
set -euo pipefail
shopt -s inherit_errexit

readonly RELEASES_URL=https://musl.libc.org/releases

main() {
    if (($# != 1)); then
        echo "usage: $0 <musl version, e.g. 1.2.6>" >&2
        exit 2
    fi
    local -r version="$1"
    local repo_root scratch
    repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
    scratch="$(mktemp -d)"
    readonly repo_root scratch
    # Expanded now: the local is gone by the time the EXIT trap runs.
    # shellcheck disable=SC2064
    trap "rm -rf -- '$scratch'" EXIT

    # The site does not always answer; give up on a connection early and retry.
    curl --fail --silent --show-error --location --proto '=https' \
        --connect-timeout 20 --retry 8 --retry-connrefused --retry-all-errors \
        --output "$scratch/musl.tar.gz" \
        "$RELEASES_URL/musl-$version.tar.gz"
    tar -xzf "$scratch/musl.tar.gz" -C "$scratch"
    cat > "$scratch/musl-$version/.clang-format" <<FORMAT
# Third-party code (musl $version, musl.libc.org): never reformat it, so it stays diffable
# against upstream. clang-format reads the nearest .clang-format, so this
# also covers an editor or a by-hand run.
DisableFormat: true
SortIncludes: Never
FORMAT
    rm -rf "${repo_root:?}/musl"
    cp -a "$scratch/musl-$version" "$repo_root/musl"

    echo "musl vendored at $(cat "$repo_root/musl/VERSION")"
    echo "SHA-512 of the tarball: $(sha512sum < "$scratch/musl.tar.gz" | cut -d' ' -f1)"
    echo "Commit as: 'musl $version'"
}

main "$@"
