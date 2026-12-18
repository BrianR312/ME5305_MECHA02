/*
 * task_demo.c
 *
 *  Created on: Dec 15, 2026
 *      Author: Brian
 */


#include "main.h"
#include "task_demo.h"

#include "motor_driver_brib.h"
#include "encoder.h"
#include "shares_and_queues.h"
#include "task_motor.h"

void straight(
	Motor_HandleTypeDef *right_motor,
    Encoder_HandleTypeDef *right_encoder,
	Motor_HandleTypeDef *left_motor,
    Encoder_HandleTypeDef *left_encoder,
    MotorMemory *MotorMemory,
    Flags *Flags,
    Shares *Shares,
	float v_ref)
{
	Shares->v_ref_right = v_ref;
	Shares->v_ref_left = v_ref;
    motor_run(
	  right_motor,
	  right_encoder,
	  MotorMemory,
	  Flags,
	  Shares);
    motor_run(
	  left_motor,
	  left_encoder,
	  MotorMemory,
	  Flags,
	  Shares);

}

void follow_hand_turn(
    Motor_HandleTypeDef *right_motor,
    Encoder_HandleTypeDef *right_encoder,
    Motor_HandleTypeDef *left_motor,
    Encoder_HandleTypeDef *left_encoder,
    MotorMemory *motor_memory,
    Flags *flags,
    Shares *shares,
    LidarTarget *target)
{
    static uint32_t previous_follow_time = 0U;
    static float straight_error = 0U;
    static float total_straight_error = 0U;

    float dt;

    uint32_t current_time = HAL_GetTick();

    const float angle_deadband = 45.0f;    // degrees
    const float turn_speed = 200.0f;      // mm/s
    const float forward_speed = 400.0f;   // mm/s

    const uint16_t stop_distance = 200U;    // mm
    const uint16_t follow_distance = 300U;  // mm


    if (!lidar_get_target(target) ||
        target->distance_mm <= stop_distance)
    {
        shares->v_ref_left = 0.0f;
        shares->v_ref_right = 0.0f;

        motor_set_duty(left_motor, 0);
        motor_set_duty(right_motor, 0);

        motor_memory->left_prev_integral = 0.0f;
        motor_memory->right_prev_integral = 0.0f;

        motor_memory->left_prev_time = current_time;
        motor_memory->right_prev_time = current_time;

        total_straight_error = 0.0f;

        return;
    }

    if ((current_time - previous_follow_time) >= 20U && target->distance_mm >= follow_distance)
    {
        dt = (current_time - previous_follow_time) / 1000.0f;
        previous_follow_time = current_time;

        int32_t follow_error = target->distance_mm - follow_distance - 200;
        float ctrl_speed = forward_speed + 1.0f * follow_error;

        if (dt > 0.1f)
        {
            dt = 0.0f;
        }

        if (target->angle_deg > angle_deadband)
        {
            /* Turn right */
            shares->v_ref_left = turn_speed;
            shares->v_ref_right = -turn_speed;
            total_straight_error = 0.0f;
        }
        else if (target->angle_deg < -angle_deadband)
        {
            /* Turn left */
            shares->v_ref_left = -turn_speed;
            shares->v_ref_right = turn_speed;
            total_straight_error = 0.0f;
        }
        else if (target->distance_mm > follow_distance)
        {
            float steering;

            straight_error = target->angle_deg;

            if (straight_error >= -1.0f && straight_error <= 1.0f)
            {
                straight_error = 0.0f;
            }

            /* Accumulate error in degree-seconds */
            total_straight_error += straight_error * dt;

            /* Limit integral windup */
            if (total_straight_error > 20.0)
            {
                total_straight_error = 20.0;
            }
            else if (total_straight_error < -20.0)
            {
                total_straight_error = -20.0;
            }

            /* Positive steering turns right */
            steering =
                shares->KP_straight * straight_error +
                shares->KI_straight * total_straight_error;

            shares->v_ref_left = ctrl_speed + steering;
            shares->v_ref_right = ctrl_speed - steering;
        }
    }

    motor_run(right_motor, right_encoder, motor_memory, flags, shares);
    motor_run(left_motor, left_encoder, motor_memory, flags, shares);
}
