#!/bin/bash
# Records one route's sound on the port and on ares, then compares it scene by scene:
#   tools/audio_diff/record.sh <route> <out dir> [--port-only | --ares-only] [run.py flags...]
# Same environment as tools/screen_diff/run.py (ROM, PORT_BIN, ARES_REF_BUILD, ARES_REF_SRC, DISPLAY). The port runs
# with its sound engine on (PORT_AUDIO=1, the default) and dumps what the AI accepts (PORT_AUDIO_DUMP); ares writes its AI output
# (ARES_REF_WAV). Then tools/audio_diff/audio_diff.py <out dir> writes <out dir>/audio/report.md and the pictures.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
ROUTE="${1:?usage: record.sh <route> <out dir> [flags]}"
OUT="${2:?usage: record.sh <route> <out dir> [flags]}"
shift 2
mkdir -p "$OUT"
OUT="$(cd "$OUT" && pwd)"
ARES_REF_WAV="$OUT/ares.pcm" python3 "$HERE/../screen_diff/run.py" "$ROUTE" "$OUT" \
    --port-env PORT_AUDIO=1 --port-env "PORT_AUDIO_DUMP=$OUT/port.pcm" "$@"
if [ -f "$OUT/ares.pcm" ]; then
    python3 "$HERE/audio_diff.py" "$OUT"
fi
