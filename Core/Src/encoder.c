/*
 * encoder.c
 *
 *  Created on: Dec 6, 2026
 *      Author: benba
 */


#include "main.h"
#include "encoder.h"


void encoder_init(Encoder_HandleTypeDef *encoder)
{

	HAL_TIM_Encoder_Start(encoder->Timer, TIM_CHANNEL_ALL);

	encoder->position = 0;
	encoder->prev_count = 0;
	encoder->delta = 0;
	encoder->dt = 0;
	encoder->prev_time = 0;
	encoder->cur_count = 0;

};

void update(Encoder_HandleTypeDef *encoder)
{
	encoder->cur_count = __HAL_TIM_GET_COUNTER(encoder->Timer);
	encoder->delta = encoder->cur_count - encoder->prev_count;
	encoder->prev_count = encoder->cur_count;
	if(encoder->delta < -32768)
	{
		encoder->delta += 65536;
	}
	if(encoder->delta >32768)
	{
		encoder->delta -= 65536;
	}
	encoder->position += encoder->delta;

	uint32_t current_time = HAL_GetTick();
	encoder->dt = current_time - encoder->prev_time;
	encoder->prev_time = current_time;
}

int32_t get_position(Encoder_HandleTypeDef *encoder)
{
	return encoder->position;		// counts
}

float get_velocity(Encoder_HandleTypeDef *encoder)
{
	if(encoder->dt == 0U)
		{
			return 0.0f;
		}
    return ((float)encoder->delta * 1000.0f) / (float)encoder->dt; // counts/s
}


void zero(Encoder_HandleTypeDef *encoder)
{
	encoder->position = 0;
	encoder->prev_count = 0;
	encoder->delta = 0;
	encoder->dt = 0;
	encoder->prev_time = 0;
	encoder->cur_count = 0;
}



