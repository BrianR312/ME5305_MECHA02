/*
 * observer.h
 *
 *  Created on: Dec 10, 2026
 *      Author: benba
 */

#ifndef INC_OBSERVER_H_
#define INC_OBSERVER_H_

#include <stdint.h>

typedef struct
{
	float x_hat[4];
	float y_hat[4];
	float new_x_hat[4];
	float new_y_hat[4];
} Observer_HandleTypeDef;

void observer_init(Observer_HandleTypeDef *observer);

float dot_product(const float a[], const float b[], int length);

void observer_update(Observer_HandleTypeDef *observer, float VL, float VR, float sL, float sR, float psi, float psi_dot);

#endif /* INC_OBSERVER_H_ */
