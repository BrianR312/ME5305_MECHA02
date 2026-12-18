/*
 * motor_driver.h
 *
 *  Created on: Sep 17, 2026
 *      Author: Brian
 */

#ifndef SRC_MOTOR_DRIVER_H_
#define SRC_MOTOR_DRIVER_H_

typedef struct
{

	TIM_HandleTypeDef *Timer;

	uint32_t Chan1;

	uint32_t Chan2;

	int8_t Duty;

} Motor_HandleTypeDef;


void motor_init(Motor_HandleTypeDef *motor);

void motor_chip_enable();

void motor_chip_disable(); // Does NOT clear timer registers

void motor_set_duty(Motor_HandleTypeDef *motor, int8_t duty_cycle);

void motor_break(Motor_HandleTypeDef *motor);



#endif /* SRC_MOTOR_DRIVER_H_ */
