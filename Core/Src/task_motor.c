/*
 * task_motor.c
 *
 *  Created on: December 12, 2026
 *      Author: Brian
 */

// wheel diameter = 70 mm
// encoder = 12 counts/rev
// gear box = 3952:33
// 1437 counts/rev functional

#include "main.h"
#include "motor_driver_brib.h"
#include "encoder.h"
#include "task_motor.h"
#include "shares_and_queues.h"

/* Wheel and encoder settings */
#define WHEEL_DIAMETER_MM       70.0f
#define COUNTS_PER_WHEEL_REV    1437.0f
#define PI                      3.14159265f

#define MM_PER_COUNT            ((PI * WHEEL_DIAMETER_MM) / COUNTS_PER_WHEEL_REV)


/* Task and step response settings */
#define MOTOR_PERIOD_MS         10U
#define BASELINE_TIME_MS        500U
#define STEP_TIME_MS            4000U

#define MAX_SAMPLES             460U

/* Collected data */
MotorSample motor_samples[MAX_SAMPLES];
uint16_t sample_count = 0;


void motor_paramaterize(
    Motor_HandleTypeDef *motor,
    Encoder_HandleTypeDef *encoder,
    Flags *Flags,
    float step_speed_mm_s,
    float kp,
    float ki)
{
    uint32_t start_time;
    uint32_t previous_sample_time;
    uint32_t current_time;
    uint32_t elapsed_time;
    uint32_t sample_dt_ms;

    float dt_seconds;
    float speed_ref;
    float speed;
    float error;

    float integral = 0.0f;
    float proposed_integral;
    float output;

    int8_t duty;

    Flags->motor_param_finished = 0;
    sample_count = 0;

    /* Start with the motor stopped */
    motor_set_duty(motor, 0);

    /* Establish an initial encoder reading */
    update(encoder);

    start_time = HAL_GetTick();
    previous_sample_time = start_time;

    while (1)
    {
        current_time = HAL_GetTick();
        elapsed_time = current_time - start_time;

        /* Stop after the baseline and step are complete */
        if (elapsed_time >= BASELINE_TIME_MS + STEP_TIME_MS) // 2.5 seconds
        {
            motor_set_duty(motor, 0);

            Flags->motor_param_finished = 1;
            return;
        }

        sample_dt_ms = current_time - previous_sample_time;

        /* Wait until it is time to update the controller */
        if (sample_dt_ms < MOTOR_PERIOD_MS)
        {
            continue;
        }

        previous_sample_time = current_time;
        dt_seconds = (float)sample_dt_ms / 1000.0f;

        update(encoder);
        speed = get_velocity(encoder) * MM_PER_COUNT;	// linear speed [mm/s]

        /* Step the reference after the baseline */
        if (elapsed_time < BASELINE_TIME_MS)
        {
            speed_ref = 0.0f;
        }
        else
        {
            speed_ref = step_speed_mm_s;
        }

        error = speed_ref - speed;

        /*
         * Calculate a proposed integral contribution.
         * The integral is stored in units of duty percentage.
         */
        proposed_integral = integral + (ki * error * dt_seconds);
        output = (kp * error) + proposed_integral;

        /*
         * Anti-windup:
         * Do not accumulate integral if the output is already
         * beyond its limit and the error pushes it farther out.
         */
        if ((output > 100.0f && error > 0.0f) ||
            (output < -100.0f && error < 0.0f))
        {
            output = (kp * error) + integral;
        }
        else
        {
            integral = proposed_integral;
        }

        /* Limit the float before converting it to int8_t. For byte size reasons */
        if (output > 100.0f)
        {
            output = 100.0f;
        }
        else if (output < -100.0f)
        {
            output = -100.0f;
        }

        duty = (int8_t)output;

        /*
         * Record the measured speed and the new duty
         * calculated at this sample.
         */
        if (sample_count < MAX_SAMPLES)
        {
            motor_samples[sample_count].time_ms = elapsed_time;
            motor_samples[sample_count].speed_ref_mm_s = speed_ref;
            motor_samples[sample_count].speed_mm_s = speed;
            motor_samples[sample_count].duty = duty;

            sample_count++;
        }

        motor_set_duty(motor, duty);
    }
}

extern Motor_HandleTypeDef hmotor1;
extern Motor_HandleTypeDef hmotor2;

void motor_run(
    Motor_HandleTypeDef *motor,
    Encoder_HandleTypeDef *encoder,
    MotorMemory *MotorMemory,
    Flags *Flags,
    Shares *Shares)
{
    // Variables //
    uint32_t prev_time = 0;
    float prev_integral = 0.0f;

    float vel;
    uint32_t current_time;
    float elapsed_time;
    float v_ref;
    float error;
    float proposed_integral;
    float output;

    // Main Code //
    if (motor == &hmotor1)
    {
        prev_time = MotorMemory->right_prev_time;
        prev_integral = MotorMemory->right_prev_integral;
    }
    else
    {
        prev_time = MotorMemory->left_prev_time;
        prev_integral = MotorMemory->left_prev_integral;
    }

    // Run the controller every 10 ms
    current_time = HAL_GetTick();
    if (motor == &hmotor1 && current_time - MotorMemory->right_prev_time < 5)
    {
    	return;
    }
    if (motor == &hmotor2 && current_time - MotorMemory->left_prev_time < 5)
    {
    	return;
    }


    update(encoder);
    vel = get_velocity(encoder) * MM_PER_COUNT; // mm/s

    current_time = HAL_GetTick();
    elapsed_time = (current_time - prev_time) / 1000.0f; // seconds

    if (motor == &hmotor1)
    {
        MotorMemory->right_prev_time = current_time;
        v_ref = Shares->v_ref_right;
    }
    else
    {
        MotorMemory->left_prev_time = current_time;
        v_ref = Shares->v_ref_left;
    }

    error = v_ref - vel;

    if (motor == &hmotor1)
    {
        proposed_integral = MotorMemory->right_prev_integral +
                            (Shares->KI * error * elapsed_time);
    }
    else
    {
        proposed_integral = MotorMemory->left_prev_integral +
                            (Shares->KI * error * elapsed_time);
    }

    output = (Shares->KP * error) + proposed_integral;

    // Integral Wind Up //
    if ((output > 100.0f && error > 0.0f) ||
        (output < -100.0f && error < 0.0f))
    {
        output = (Shares->KP * error) + prev_integral;
    }
    else
    {
        if (motor == &hmotor1)
        {
            MotorMemory->right_prev_integral = proposed_integral;
        }
        else
        {
            MotorMemory->left_prev_integral = proposed_integral;
        }
    }

    // Limit the float before converting it to int8_t. For byte size reasons //
    if (output > 100.0f)
    {
        output = 100.0f;
    }
    else if (output < -100.0f)
    {
        output = -100.0f;
    }

    // Set voltages for state estimator //
    if (motor == &hmotor1)
    {
        Shares->VR = output/5.0;
        Shares->sR = get_position(encoder);
    }
    else
    {
        Shares->VL = output/5.0;
        Shares->sL = get_position(encoder);

    }

    motor_set_duty(motor, (int8_t)output);
}
