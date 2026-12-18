/*
 * task_demo.h
 *
 *  Created on: Dec 15, 2026
 *      Author: Brian
 */

#ifndef SRC_TASK_DEMO_H_
#define SRC_TASK_DEMO_H_

#include "motor_driver_brib.h"
#include "encoder.h"
#include "shares_and_queues.h"
#include "task_motor.h"
#include "task_lidar.h"

void straight(
	Motor_HandleTypeDef *right_motor,
    Encoder_HandleTypeDef *right_encoder,
	Motor_HandleTypeDef *left_motor,
    Encoder_HandleTypeDef *left_encoder,
    MotorMemory *MotorMemory,
    Flags *Flags,
    Shares *Shares,
	float v_ref);

void follow_hand_turn(
    Motor_HandleTypeDef *right_motor,
    Encoder_HandleTypeDef *right_encoder,
    Motor_HandleTypeDef *left_motor,
    Encoder_HandleTypeDef *left_encoder,
    MotorMemory *motor_memory,
    Flags *flags,
    Shares *shares,
	LidarTarget *target);

#endif /* SRC_TASK_DEMO_H_ */
