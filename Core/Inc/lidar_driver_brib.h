/*
 * lidar_driver.h
 *
 *  Created on: Dec 6, 2026
 *      Author: Brian
 */

#ifndef SRC_LIDAR_DRIVER_H_
#define SRC_LIDAR_DRIVER_H_

#include "main.h"
#include <stdint.h>

typedef struct
{
    uint8_t quality;
    uint8_t new_scan;
    uint16_t angle_q6;			// degrees * 64 (q6), divide by 64 to get real degree measurement
    uint16_t distance_q2;		// millimeters * 4 (q2), divide by 4 to get real mm measurement
} LidarPoint;

HAL_StatusTypeDef lidar_init(UART_HandleTypeDef *uart);

HAL_StatusTypeDef lidar_start(void);
// sends the command A5 20 to start the LiDAR
// receives 7 byte descriptor for standard operation
// motor runs based on A5 20 command

HAL_StatusTypeDef lidar_stop(void);

HAL_StatusTypeDef lidar_readPoint(LidarPoint *point);








#endif /* SRC_LIDAR_DRIVER_H_ */
