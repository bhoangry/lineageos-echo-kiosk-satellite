#
# SPDX-FileCopyrightText: 2026 The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

# The Echo (2nd gen) is the Echo Dot (2nd gen)'s board with another speaker:
# the same board config, kernel (biscuit_defconfig), partitions and HALs.
# Only the audio HAL's speaker path tells them apart, at run time
# (biscuit/audio/audio_hw.c).
include device/amazon/biscuit/BoardConfig.mk
