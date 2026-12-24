/*
 * test.c
 *
 *  Created on: Dec 23, 2026
 *      Author: EL10_gazy
 */

#include "test.h"
#include <math.h>

#define ENC_TEST_TWO_PI_F 6.2831853f

static int enc_float_close(float a, float b, float tol)
{
    return (fabsf(a - b) <= tol) ? 1 : 0;
}

Encoder_TestReport Encoder_RunLogicTests(float ticks_per_wheel_rev,
                                            float wheel_radius_m,
                                            uint32_t arr_max)
{
    Encoder_TestReport report = { 0U, 0U, 0U };
    Encoder_Handle enc;

    Encoder_Init(&enc, NULL, arr_max, ticks_per_wheel_rev, wheel_radius_m);

    float rpm_fwd1 = (10.0f / ticks_per_wheel_rev / 0.01f) * 60.0f;
    float mps_fwd1 = (10.0f / ticks_per_wheel_rev / 0.01f) * (ENC_TEST_TWO_PI_F * wheel_radius_m);

    float rpm_rev2 = (-6.0f / ticks_per_wheel_rev / 0.01f) * 60.0f;
    float mps_rev2 = (-6.0f / ticks_per_wheel_rev / 0.01f) * (ENC_TEST_TWO_PI_F * wheel_radius_m);

    float rpm_fwd3 = (11.0f / ticks_per_wheel_rev / 0.01f) * 60.0f;
    float mps_fwd3 = (11.0f / ticks_per_wheel_rev / 0.01f) * (ENC_TEST_TWO_PI_F * wheel_radius_m);

    float rpm_rev4 = (-11.0f / ticks_per_wheel_rev / 0.01f) * 60.0f;
    float mps_rev4 = (-11.0f / ticks_per_wheel_rev / 0.01f) * (ENC_TEST_TWO_PI_F * wheel_radius_m);

    Encoder_TestCase cases[5] = {
        { "S1_Forward_Normal", 0U,     10U,    0.01f,  10,  10,  ENC_DIR_FORWARD, rpm_fwd1, mps_fwd1 },
        { "S2_Reverse_Normal", 10U,    4U,     0.01f,  -6,  4,   ENC_DIR_REVERSE, rpm_rev2, mps_rev2 },
        { "S3_Forward_Wrap",   65530U, 5U,     0.01f,  11,  15,  ENC_DIR_FORWARD, rpm_fwd3, mps_fwd3 },
        { "S4_Reverse_Wrap",   5U,     65530U, 0.01f,  -11, 4,   ENC_DIR_REVERSE, rpm_rev4, mps_rev4 },
        { "S5_Stop_Hold",      65530U, 65530U, 0.01f,  0,   4,   ENC_DIR_STOP,    0.0f,     0.0f }
    };

    report.total_tests = 5U;

    for (uint32_t i = 0U; i < 5U; i++) {
        enc.last_cnt = cases[i].start_cnt;
        Encoder_ProcessSample(&enc, cases[i].next_cnt, cases[i].dt_sec);

        int ok = (enc.delta_ticks == cases[i].expected_delta) &&
                 (enc.total_ticks == cases[i].expected_total) &&
                 (enc.dir == cases[i].expected_dir) &&
                 enc_float_close(enc.speed_rpm, cases[i].expected_rpm, 0.01f) &&
                 enc_float_close(enc.speed_mps, cases[i].expected_mps, 0.001f);

        if (ok) {
            report.passed++;
        } else {
            report.failed++;
        }
    }

    return report;
}
