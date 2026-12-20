#!/usr/bin/env bash
# The radar's speaker voicing, designed in the audio HAL at the stream's
# rate, must equal the coefficients radar-audio.sh loads into the codec at
# 48 kHz.
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
AUDIO="$REPO_ROOT/sources/device/amazon/biscuit/audio"
BIN="$(mktemp)"
trap 'rm -f "$BIN"' EXIT

cc -Wall -Werror -I"$AUDIO" -o "$BIN" "$REPO_ROOT/tests/radar_voicing_test.c" "$AUDIO/radar_voicing.c" -lm
"$BIN"
