/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef BISCUIT_RADAR_VOICING_H
#define BISCUIT_RADAR_VOICING_H

#define RADAR_VOICING_SECTIONS 6

/*
 * The Echo (2nd gen)'s speaker voicing: six biquads, b0 b1 b2 a1 a2 each with
 * a0 = 1, for a stream of the given rate. Section 0 and 3 carry the -10 dB of
 * headroom the radar's analog gains give back (audio_hw.c).
 */
void radar_voicing_design(float sections[RADAR_VOICING_SECTIONS][5], float rate);

#endif
