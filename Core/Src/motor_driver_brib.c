/*
 * motor_driver.c
 *
 *  Created on: Sep 17, 2026
 *      Author: Brian
 */

#include "main.h"
#include "motor_driver_brib.h"

void motor_init(Motor_HandleTypeDef *motor)
{

	  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, 0);		// Write to nSLEEP pin (PC0) if not currently 0
	  motor_set_duty(motor, 0);
	  HAL_TIM_PWM_Start(motor->Timer, motor->Chan1);
	  HAL_TIM_PWM_Start(motor->Timer, motor->Chan2);

}

void motor_chip_enable()
{
	if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0) == 0)
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, 1);
	}
	HAL_Delay(1);
}

void motor_chip_disable() // Does NOT clear timer registers
{
	if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0) == 1)
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, 0);
	}
}

void motor_set_duty(Motor_HandleTypeDef *motor, int8_t duty_cycle)
{
	if(duty_cycle > 100)
	{
		duty_cycle = 100;
	}
	if(duty_cycle < -100)
	{
		duty_cycle = -100;
	}

	motor->Duty = duty_cycle;

	if(motor->Duty == 0) // Coast state
	{
		__HAL_TIM_SET_COMPARE(motor->Timer, motor->Chan1, 0);
		__HAL_TIM_SET_COMPARE(motor->Timer, motor->Chan2, 0);
	}
	else if(motor->Duty > 0)
	{
		__HAL_TIM_SET_COMPARE(motor->Timer, motor->Chan1, (799*motor->Duty)/100);
		__HAL_TIM_SET_COMPARE(motor->Timer, motor->Chan2, 0);
	}
	else if(motor->Duty < 0)
	{
		__HAL_TIM_SET_COMPARE(motor->Timer, motor->Chan1, 0);
		__HAL_TIM_SET_COMPARE(motor->Timer, motor->Chan2, (-799*motor->Duty)/100);
	}
}

void motor_break(Motor_HandleTypeDef *motor)
{
	__HAL_TIM_SET_COMPARE(motor->Timer, motor->Chan1, 799);
	__HAL_TIM_SET_COMPARE(motor->Timer, motor->Chan2, 799);
}



