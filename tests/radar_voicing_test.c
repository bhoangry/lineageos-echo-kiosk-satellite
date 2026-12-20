/* Host check of audio/radar_voicing.c against the codec coefficients of
 * radar-audio.sh (24-bit, N1 and D1 halved as the codec stores them). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "radar_voicing.h"

static const char* const COEF[RADAR_VOICING_SECTIONS][5] = {
    {"3095b2", "cffc07", "2f7323", "7fc190", "807a87"},
    {"7f0bf7", "826909", "7c3cf5", "7d96f7", "84b714"},
    {"7a8e5f", "906394", "6f9dd7", "6f9c6c", "95d3ca"},
    {"6e6fae", "a253a8", "5dd9a3", "6f54b1", "8d3487"},
    {"7582fd", "ec16c8", "569bfc", "13e938", "b3e106"},
    {"7f86e7", "807919", "7f86e7", "7f86ae", "80f1bf"},
};

static double decode(const char* hex) {
    long v = strtol(hex, NULL, 16);
    return (v & 0x800000 ? v - 0x1000000 : v) / 8388608.0;
}

int main(void) {
    float s[RADAR_VOICING_SECTIONS][5];
    int i, failed = 0;

    radar_voicing_design(s, 48000.0f);
    for (i = 0; i < RADAR_VOICING_SECTIONS; i++) {
        /* b0 b1/2 b2, then -a1/2 -a2 */
        double got[5] = {s[i][0], s[i][1] / 2, s[i][2], -s[i][3] / 2, -s[i][4]};
        int j;

        for (j = 0; j < 5; j++) {
            if (fabs(got[j] - decode(COEF[i][j])) > 1e-4) {
                printf("FAIL section %d coefficient %d: %f, codec has %f\n", i, j, got[j],
                       decode(COEF[i][j]));
                failed = 1;
            }
        }
    }
    if (!failed) puts("PASS radar voicing matches the codec coefficients");
    return failed;
}
