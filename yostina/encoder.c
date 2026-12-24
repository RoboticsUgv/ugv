/*
 * encoder.c
 *
 *  Created on: Dec 23, 2026
 *      Author: EL10_gazy
 */

#include "encoder.h"

#define ENC_TWO_PI_F 6.2831853f

void Encoder_Init(Encoder_Handle *enc,
                  TIM_HandleTypeDef *htim,
                  uint32_t arr_max,
                  float ticks_per_wheel_rev,
                  float wheel_radius_m)
{
    if (enc == NULL) {
        return;
    }

    enc->htim = htim;
    enc->arr_max = arr_max;
    enc->ticks_per_wheel_rev = (ticks_per_wheel_rev > 0.0f) ? ticks_per_wheel_rev : 1.0f;
    enc->wheel_radius_m = (wheel_radius_m >= 0.0f) ? wheel_radius_m : 0.0f;

    enc->last_cnt = 0U;
    enc->delta_ticks = 0;
    enc->total_ticks = 0;
    enc->dir = ENC_DIR_STOP;
    enc->speed_rpm = 0.0f;
    enc->speed_mps = 0.0f;
}

void Encoder_StartTimer(Encoder_Handle *enc)
{
    if ((enc == NULL) || (enc->htim == NULL)) {
        return;
    }

    (void)HAL_TIM_Encoder_Start(enc->htim, TIM_CHANNEL_ALL);
    enc->last_cnt = (uint32_t)__HAL_TIM_GET_COUNTER(enc->htim);
}

void Encoder_StartAllTimers(Encoder_Handle wheels[ENC_WHEEL_COUNT])
{
    if (wheels == NULL) {
        return;
    }

    for (uint32_t i = 0U; i < ENC_WHEEL_COUNT; i++) {
        Encoder_StartTimer(&wheels[i]);
    }
}

uint32_t Encoder_ReadRawCounter(const Encoder_Handle *enc)
{
    if ((enc == NULL) || (enc->htim == NULL)) {
        return 0U;
    }

    return (uint32_t)__HAL_TIM_GET_COUNTER(enc->htim);
}

void Encoder_ProcessSample(Encoder_Handle *enc,
                           uint32_t curr_cnt,
                           float dt_sec)
{
    if ((enc == NULL) || (dt_sec <= 0.0f)) {
        return;
    }

    int32_t diff = (int32_t)curr_cnt - (int32_t)enc->last_cnt;
    int32_t full_range = (int32_t)(enc->arr_max + 1U);
    int32_t half_range = full_range / 2;

    if (diff > half_range) {
        diff -= full_range;
    } else if (diff < -half_range) {
        diff += full_range;
    }

    enc->delta_ticks = diff;
    enc->total_ticks += (int64_t)diff;
    enc->last_cnt = curr_cnt;

    if (diff > 0) {
        enc->dir = ENC_DIR_FORWARD;
    } else if (diff < 0) {
        enc->dir = ENC_DIR_REVERSE;
    } else {
        enc->dir = ENC_DIR_STOP;
    }

    float revs_per_sec = ((float)enc->delta_ticks / enc->ticks_per_wheel_rev) / dt_sec;
    enc->speed_rpm = revs_per_sec * 60.0f;

    if (enc->wheel_radius_m > 0.0f) {
        enc->speed_mps = revs_per_sec * (ENC_TWO_PI_F * enc->wheel_radius_m);
    } else {
        enc->speed_mps = 0.0f;
    }
}

void Encoder_UpdateWheel(Encoder_Handle *enc, float dt_sec)
{
    if ((enc == NULL) || (enc->htim == NULL) || (dt_sec <= 0.0f)) {
        return;
    }

    uint32_t curr_cnt = Encoder_ReadRawCounter(enc);
    Encoder_ProcessSample(enc, curr_cnt, dt_sec);
}

void Encoder_UpdateAllWheels(Encoder_Handle wheels[ENC_WHEEL_COUNT],
                             float dt_sec)
{
    if ((wheels == NULL) || (dt_sec <= 0.0f)) {
        return;
    }

    for (uint32_t i = 0U; i < ENC_WHEEL_COUNT; i++) {
        Encoder_UpdateWheel(&wheels[i], dt_sec);
    }
}
