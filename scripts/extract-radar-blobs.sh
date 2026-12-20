#!/usr/bin/env bash
# The Echo (2nd gen), radar, takes the Echo Dot (2nd gen)'s blobs: stage-tree.sh
# runs this for radar, and it is the biscuit script, which generates
# vendor/amazon/biscuit from blobs/biscuit (device/amazon/biscuit/device.mk
# inherits it).
#
# Why radar has no blobs/radar of its own, and what is not known:
# - Both are the MT8163 board with the same TLV320AIC32x4 codec, mic array FPGA,
#   LED ring and MediaTek connsys. People run the biscuit image on radar
#   with Wi-Fi, Bluetooth, microphones and wake word working (jxlarrea/
#   lineageos-echo-kiosk-satellite issues #14 and #61), and the blobs are the
#   audio HAL's libraries and the connsys firmware, not the speaker voicing,
#   which is in our own audio HAL.
# - NOT verified: that radar's own Fire OS 6 OTA carries byte-identical copies.
#   Nobody has compared the two OTAs here. If a radar needs its own firmware
#   or HAL, add blobs/radar/*.txt from that OTA and a radar loop here.
set -euo pipefail

exec "$(dirname "${BASH_SOURCE[0]}")/extract-biscuit-blobs.sh" "$@"
