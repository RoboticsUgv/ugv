/*
 * test.h
 *
 *  Created on: Dec 23, 2026
 *      Author: EL10_gazy
 */

#ifndef INC_TEST_H_
#define INC_TEST_H_


#include <stdint.h>
#include "encoder.h"

typedef struct {
    const char *name;
    uint32_t start_cnt;
    uint32_t next_cnt;
    float dt_sec;
    int32_t expected_delta;
    int64_t expected_total;
    Encoder_Dir expected_dir;
    float expected_rpm;
    float expected_mps;
} Encoder_TestCase;

typedef struct {
    uint32_t total_tests;
    uint32_t passed;
    uint32_t failed;
} Encoder_TestReport;

Encoder_TestReport Encoder_RunLogicTests(float ticks_per_wheel_rev,
                                            float wheel_radius_m,
                                            uint32_t arr_max);


#endif
