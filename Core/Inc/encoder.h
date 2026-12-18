/*
 * encoder.h
 *
 *  Created on: Dec 6, 2026
 *      Author: benba
 */

#ifndef SRC_ENCODER_H_
#define SRC_ENCODER_H_

typedef struct
{
	TIM_HandleTypeDef *Timer;

	uint32_t ChanA;
	uint32_t ChanB;
    int32_t position;			// encoder counts
    uint32_t prev_count;		// encoder counts
    uint32_t cur_count;			// encoder counts
    uint32_t prev_time;			// ms
    uint32_t dt; 				// ms
    int32_t delta;				// encoder counts

} Encoder_HandleTypeDef;

void encoder_init(Encoder_HandleTypeDef *encoder);

void update(Encoder_HandleTypeDef *encoder);

int32_t get_position(Encoder_HandleTypeDef *encoder);

float get_velocity(Encoder_HandleTypeDef *encoder);

void zero(Encoder_HandleTypeDef *encoder);

#endif /* SRC_ENCODER_H_ */
