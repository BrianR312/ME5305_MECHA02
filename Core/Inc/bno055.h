#ifndef CHDBOT_BNO055_H
#define CHDBOT_BNO055_H

#include "stm32g4xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

// CALIBRATION CONSTANTS:
// {0xDF, 0xFF, 0xEA, 0xFF, 0xD5, 0xFF, 0xA5, 0x05, 0x6E, 0xFF, 0xAC, 0xFF, 0xFF, 0xFF, 0xFD, 0xFF, 0xFF, 0xFF, 0xE8, 0x03, 0xAF, 0x02}


typedef enum {
    BNO_OK = 0,
    BNO_NOT_READY,
    BNO_NO_DEVICE,
    BNO_WRONG_ID,
    BNO_BUS_ERROR,
    BNO_CONFIG_ERROR,
    BNO_SENSOR_ERROR,
    BNO_BAD_ARGUMENT
} BNO055_Status;

typedef struct {
    I2C_HandleTypeDef *bus;
    uint8_t address7;
    uint8_t chip_id;
    uint8_t sys_status;
    uint8_t sys_error;
    uint8_t ready;
    uint32_t last_hal_error;
} BNO055;

typedef struct {
    uint32_t time_ms;
    float heading_deg;
    float roll_deg;
    float pitch_deg;
    float gyro_dps[3];      /* X, Y, Z in degrees/second */
    float accel_mps2[3];    /* X, Y, Z in m/s²; includes gravity */
    uint8_t cal_sys;
    uint8_t cal_gyro;
    uint8_t cal_accel;
    uint8_t cal_mag;
} BNO055_Sample;

/* Call after releasing the IMU reset pin. */
BNO055_Status BNO055_Init(BNO055 *imu, I2C_HandleTypeDef *bus);

/* On success, writes one fresh sample to out. */
BNO055_Status BNO055_Read(BNO055 *imu, BNO055_Sample *out);

#ifdef __cplusplus
}
#endif

#endif
