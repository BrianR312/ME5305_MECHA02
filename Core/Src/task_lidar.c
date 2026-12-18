/*
 * task_lidar.c
 *
 *  Created on: December 15, 2026
 *      Author: Brian
 */

/* Find the closest valid LiDAR point in front of the robot. */
#include "task_lidar.h"
#include "lidar_driver_brib.h"

/* Adjust these for the mounting and the test environment. */
#define FRONT_ANGLE_DEG       0.0f   /* Raw LiDAR angle pointing forward */
#define FRONT_HALF_WIDTH_DEG 45.0f
#define MIN_DISTANCE_MM        10U
#define MAX_DISTANCE_MM      1500U
#define SCAN_TIMEOUT_MS       500U
#define POINTS_PER_CALL       100U

static LidarTarget latest = {0};

void task_lidar(void)
{
    LidarPoint point;
    static LidarTarget candidate = {0};
    static uint8_t collecting = 0U;
    float angle;
    uint16_t distance;

    /* Limit the work per call so the motor task can run frequently. */
    for (uint16_t i = 0U; i < POINTS_PER_CALL; i++)
    {
        if (lidar_readPoint(&point) != HAL_OK)
        {
            break;
        }

        if (point.new_scan)
        {
            /* Publish the completed scan before collecting the new one. */
            if (collecting)
            {
                latest = candidate;
                latest.scan_time_ms = HAL_GetTick();
            }

            candidate.valid = 0U;
            candidate.distance_mm = 0U;
            candidate.angle_deg = 0.0f;
            collecting = 1U;
        }

        /* Discard partial data until the first scan boundary. */
        if (!collecting)
        {
            continue;
        }

        distance = point.distance_q2 / 4U;
        if (distance < MIN_DISTANCE_MM || distance > MAX_DISTANCE_MM)
        {
            continue;
        }

        /* Convert to an angle relative to the robot's front, -180 to 180. */
        angle = ((float)point.angle_q6 / 64.0f) - FRONT_ANGLE_DEG;
        if (angle >= 180.0f) angle -= 360.0f;
        if (angle < -180.0f) angle += 360.0f;

        if (angle < -FRONT_HALF_WIDTH_DEG || angle > FRONT_HALF_WIDTH_DEG)
        {
            continue;
        }

        if (!candidate.valid || distance < candidate.distance_mm)
        {
            candidate.valid = 1U;
            candidate.distance_mm = distance;
            candidate.angle_deg = angle;
        }
    }
}

uint8_t lidar_get_target(LidarTarget *target)
{
    if (target == 0)
    {
        return 0U;
    }

    *target = latest;

    if (!target->valid || (HAL_GetTick() - target->scan_time_ms > SCAN_TIMEOUT_MS))
    {
        target->valid = 0U;
        return 0U;
    }

    return 1U;
}
