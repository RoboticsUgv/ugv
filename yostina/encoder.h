/*
 * encoder.h
 *
 *  Created on: Dec 23, 2026
 *      Author: EL10_gazy
 */

#ifndef INC_ENCODER_H_
#define INC_ENCODER_H_


#include <stdint.h>
#include "stm32h7xx_hal.h"

#define ENC_WHEEL_COUNT 6U

typedef enum {
    ENC_DIR_STOP = 0,
    ENC_DIR_FORWARD = 1,
    ENC_DIR_REVERSE = -1
} Encoder_Dir;

typedef struct {
    TIM_HandleTypeDef *htim;
    uint32_t arr_max;
    uint32_t last_cnt;
    int32_t delta_ticks;
    int64_t total_ticks;
    Encoder_Dir dir;
    float ticks_per_wheel_rev;
    float wheel_radius_m;
    float speed_rpm;
    float speed_mps;
} Encoder_Handle;

void Encoder_Init(Encoder_Handle *enc,
                  TIM_HandleTypeDef *htim,
                  uint32_t arr_max,
                  float ticks_per_wheel_rev,
                  float wheel_radius_m);

void Encoder_StartTimer(Encoder_Handle *enc);

void Encoder_StartAllTimers(Encoder_Handle wheels[ENC_WHEEL_COUNT]);

uint32_t Encoder_ReadRawCounter(const Encoder_Handle *enc);

void Encoder_ProcessSample(Encoder_Handle *enc,
                           uint32_t curr_cnt,
                           float dt_sec);

void Encoder_UpdateWheel(Encoder_Handle *enc, float dt_sec);

void Encoder_UpdateAllWheels(Encoder_Handle wheels[ENC_WHEEL_COUNT],
                             float dt_sec);


#endif /* INC_ENCODER_H_ */
