/*
 * task_motor.h
 *
 *  Created on: Dec 12, 2026
 *      Author: Brian
 */

#ifndef SRC_TASK_MOTOR_H_
#define SRC_TASK_MOTOR_H_

#include "shares_and_queues.h"

/* One step-response sample */
typedef struct
{
    uint32_t time_ms;
    float speed_ref_mm_s;
    float speed_mm_s;
    int8_t duty;

} MotorSample;

void motor_paramaterize(
    Motor_HandleTypeDef *motor,
    Encoder_HandleTypeDef *encoder,
    Flags *Flag,
    float step_speed_mm_s,
    float kp,
    float ki);

extern MotorSample motor_samples[];
extern uint16_t sample_count;

typedef struct
{
    uint32_t left_prev_time;
    float left_prev_integral;
    uint32_t right_prev_time;
	float right_prev_integral;

}MotorMemory;

void motor_run(
	Motor_HandleTypeDef *motor,
	Encoder_HandleTypeDef *encoder,
	MotorMemory *MotorMemory,
    Flags *Flags,
	Shares *Shares);

#endif /* SRC_TASK_MOTOR_H_ */
