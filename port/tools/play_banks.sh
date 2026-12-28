#!/bin/sh
# Fuzz the routines the way play runs them: without ROM bank switches, a
# wrong bank mapped (wl3 --fuzz --play-banks). Memory must still match the
# asm. Finds code that reads ROM or finds a routine through the bank mapped,
# in the routines no recording reaches too.
#   tools/play_banks.sh [VARIANTS [INPUT...]]   (run from port/; a minute)
# Prints "routine failed/compared", worst first. A few fail on garbage only,
# and are expected: a pointer in RAM fuzzed into ROM (ApplyPalConfig*,
# UpdateObjSprite, the particles), a copy that runs over wROMBank itself
# (LoadFarTiles, LoadFarBGMap, *CopyFar*). One failing on most of its inputs
# that isn't of these is a mistake: give its class a code bank, or name the
# label's bank (ROM(gb, Label)). JOBS shards an input (default 8).
cd "$(dirname "$0")/.." || exit 1
WL3=${WL3:-./build/wl3}
JOBS=${JOBS:-8}
variants=${1:-40}
[ $# -gt 0 ] && shift
[ $# -gt 0 ] || set -- coin_bug
d=build/play_banks.d
rm -rf "$d" && mkdir -p "$d"
for i in "$@"; do
	s=0
	while [ $s -lt "$JOBS" ]; do
		"$WL3" --fuzz --play-banks --fuzz-variants "$variants" --fuzz-shard "$s/$JOBS" \
			--input "tests/inputs/$i.input" > "$d/$i.$s.txt" 2>&1 &
		s=$((s + 1))
	done
	wait
done
awk 'NF >= 7 && $3 ~ /^[0-9]+$/ && $5 ~ /^[0-9]+$/ { n[$1] += $4 + $5; f[$1] += $5 }
	END { for (r in n) { t++; if (!n[r]) none++; if (f[r]) print f[r] / n[r], r, f[r] "/" n[r] }
		print "0 routines:", t "; nothing comparable in", none + 0 }' "$d"/*.txt | sort -k1,1gr | cut -d' ' -f2-
