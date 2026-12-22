#!/usr/bin/env bash
# Discover the implicit narrowing and sign conversions in apue.3e, in the apue image.
#
# Writes two worklogs under data/ (paths relative to apue.3e/, sorted by file and line):
#   clang-tidy-narrowing.txt  - clang-tidy bugprone-narrowing-conversions (what clangd shows
#                               in Emacs: "narrowing conversion from 'ssize_t' ... to signed
#                               type 'int' is implementation-defined")
#   compiler-wconversion.txt  - clang -Wconversion -Wsign-conversion, from a throwaway build
#                               in /tmp inside the container (the baked build is untouched)
#
# Usage, from the repo root, with the apue image built (make image):
#   bash tasks/adhoc/fix-narrowing-conversions/discover.sh
set -u
cd "$(git rev-parse --show-toplevel)" || exit 1
data=tasks/adhoc/fix-narrowing-conversions/data
mkdir -p "$data"
status=0

# The clang-tidy lines that hold "warning: " (the bugprone-narrowing-conversions
# findings); sed strips the "../apue.3e/" prefix so each path is relative to apue.3e/.
make -s shell-exec CMD="cd /apue/apue.3e && run-clang-tidy -quiet -p /apue/build -j 16 -checks=-*,bugprone-narrowing-conversions 2>/dev/null | grep -E \"warning: \"" \
    | grep 'warning: ' | sed 's|^\.\./apue\.3e/||' | sort -u -t: -k1,1 -k2,2n \
    > "$data/clang-tidy-narrowing.txt" || status=1

# The compiler lines that hold "warning: " (the -Wconversion and -Wsign-conversion
# findings); sed strips a "../apue.3e/" or "../../apue/apue.3e/" prefix so each path is
# relative to apue.3e/.
make -s shell-exec CMD="cd /apue/apue.3e && meson setup /tmp/bconv --native-file native-linux.ini -Dwerror=false -Dc_args=\"-Wconversion -Wsign-conversion\" >/dev/null 2>&1; meson compile -C /tmp/bconv 2>&1 | grep -E \"warning: \"" \
    | grep 'warning: ' | sed 's|^\.\./apue\.3e/||; s|^\.\./\.\./apue/apue\.3e/||' | sort -u -t: -k1,1 -k2,2n \
    > "$data/compiler-wconversion.txt" || status=1

wc -l "$data"/*.txt
exit $status
