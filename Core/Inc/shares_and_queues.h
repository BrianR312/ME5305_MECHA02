/*
 * shares_and_queues.h
 *
 *  Created on: Dec 12, 2026
 *      Author: Brian
 */

#ifndef SRC_SHARES_AND_QUEUES_H
#define SRC_SHARES_AND_QUEUES_H

typedef struct
{
	uint8_t motor_param_finished;
	uint8_t motor_data_sent;
	uint8_t motor_run_flag;

}Flags;

typedef struct
{
	float KP;
	float KI;
	float v_ref_left;
	float v_ref_right;
	float VL;
	float VR;
	float sL;
	float sR;
	float KP_straight;
	float KI_straight;

}Shares;

#endif /* SRC_SHARES_AND_QUEUES_H */
