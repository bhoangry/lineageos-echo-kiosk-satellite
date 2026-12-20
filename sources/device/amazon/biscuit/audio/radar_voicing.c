/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <math.h>

#include "radar_voicing.h"

/*
 * The voicing ulilaun's radar-audio.sh loads into the TLV320AIC32x4's DAC
 * biquads, fitted from EchoMuse's radarVoicing (device/pkg/board/voicing.go).
 * The same cascade, in the audio HAL instead of the codec:
 *   A peak   64.7 Hz +16.0 dB Q0.9, numerator -8.5 dB for headroom
 *   B peak  221.3 Hz  -4.5 dB Q1.0
 *   C peak 2345.5 Hz  -6.0 dB Q2.29
 *   D peak 3133   Hz  +3.48 dB Q3.0, numerator -1.5 dB
 *   E peak 10500  Hz  -4.5 dB Q2.5
 *   F high-pass 40 Hz, Butterworth
 * tests/test-radar-voicing.sh checks the result at 48 kHz against the
 * script's codec coefficients.
 */

static void peak(float c[5], double rate, double hz, double db, double q, double scale_db) {
    double a = pow(10.0, db / 40.0);
    double w = 2.0 * M_PI * hz / rate;
    double alpha = sin(w) / (2.0 * q);
    double a0 = 1.0 + alpha / a;
    double scale = pow(10.0, scale_db / 20.0);

    c[0] = (float)((1.0 + alpha * a) / a0 * scale);
    c[1] = (float)(-2.0 * cos(w) / a0 * scale);
    c[2] = (float)((1.0 - alpha * a) / a0 * scale);
    c[3] = (float)(-2.0 * cos(w) / a0);
    c[4] = (float)((1.0 - alpha / a) / a0);
}

static void highpass(float c[5], double rate, double hz, double q) {
    double w = 2.0 * M_PI * hz / rate;
    double cosw = cos(w);
    double alpha = sin(w) / (2.0 * q);
    double a0 = 1.0 + alpha;

    c[0] = (float)((1.0 + cosw) / 2.0 / a0);
    c[1] = (float)(-(1.0 + cosw) / a0);
    c[2] = c[0];
    c[3] = (float)(-2.0 * cosw / a0);
    c[4] = (float)((1.0 - alpha) / a0);
}

void radar_voicing_design(float s[RADAR_VOICING_SECTIONS][5], float rate) {
    peak(s[0], rate, 64.7, 16.0, 0.9, -8.5);
    peak(s[1], rate, 221.3, -4.5, 1.0, 0.0);
    peak(s[2], rate, 2345.5, -6.0, 2.29, 0.0);
    peak(s[3], rate, 3133.0, 3.48, 3.0, -1.5);
    peak(s[4], rate, 10500.0, -4.5, 2.5, 0.0);
    highpass(s[5], rate, 40.0, M_SQRT1_2);
}
