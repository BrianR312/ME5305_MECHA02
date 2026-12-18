/*
 * task_lidar.h
 *
 *  Created on: Dec 15, 2026
 *      Author: Brian
 */

#ifndef TASK_LIDAR_H
#define TASK_LIDAR_H

#include <stdint.h>

/* Angles are relative to the front: negative and positive are opposite sides. */
typedef struct
{
    uint8_t valid;         /* 1 if a target was detected in the latest scan */
    uint16_t distance_mm;
    float angle_deg;
    uint32_t scan_time_ms;
} LidarTarget;

void task_lidar(void);

uint8_t lidar_get_target(LidarTarget *target);

#endif /* TASK_LIDAR_H */
