#include "bno055.h"

/* BNO055 register addresses on page 0. */
enum {
    CHIP_ID        = 0x00,
    ACC_DATA       = 0x08,
    GYR_DATA       = 0x14,
    EUL_DATA       = 0x1A,
    CALIB_STAT     = 0x35,
    SYS_STATUS     = 0x39,
    SYS_ERR        = 0x3A,
    UNIT_SEL       = 0x3B,
    OPR_MODE       = 0x3D,
    PWR_MODE       = 0x3E,
    MODE_NDOF      = 0x0C,
    FUSION_RUNNING = 5,
    IO_TIMEOUT_MS  = 25
};

static const uint8_t calibration_constants[22] = {
		0xDF, 0xFF, 0xEA,
		0xFF, 0xD5, 0xFF,
		0xA5, 0x05, 0x6E,
		0xFF, 0xAC, 0xFF,
		0xFF, 0xFF, 0xFD,
		0xFF, 0xFF, 0xFF,
		0xE8, 0x03, 0xAF, 0x02
};

// ---------------------------- Helper Functions --------------------------------- //

static HAL_StatusTypeDef rd(BNO055 *d, uint8_t reg,
                            uint8_t *dst, uint16_t count)
{
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        d->bus, (uint16_t)(d->address7 << 1),
        reg, I2C_MEMADD_SIZE_8BIT, dst, count, IO_TIMEOUT_MS
    );

    d->last_hal_error = (status == HAL_OK) ? 0 : HAL_I2C_GetError(d->bus);
    return status;
}

static HAL_StatusTypeDef wr(BNO055 *d, uint8_t reg, uint8_t value)
{
    HAL_StatusTypeDef status = HAL_I2C_Mem_Write(
        d->bus, (uint16_t)(d->address7 << 1),
        reg, I2C_MEMADD_SIZE_8BIT, &value, 1, IO_TIMEOUT_MS
    );

    d->last_hal_error = (status == HAL_OK) ? 0 : HAL_I2C_GetError(d->bus);
    return status;
}


// ---------------------------- Main Functions --------------------------------- //

BNO055_Status BNO055_Init(BNO055 *d, I2C_HandleTypeDef *bus)
{
    if (!d || !bus) return BNO_BAD_ARGUMENT;

    *d = (BNO055){ .bus = bus };
    HAL_Delay(700);  /* Allow the IMU to boot after hardware reset. */

    uint8_t value = 0;
    uint8_t wrong_id = 0;
    uint8_t wrong_addr = 0;

    /* Check both possible I2C addresses before writing any settings. */
    for (unsigned a = 0x28; a <= 0x29; a++) {
        d->address7 = (uint8_t)a;
        HAL_StatusTypeDef status = rd(d, CHIP_ID, &value, 1);

        if (status != HAL_OK) {
            if (status == HAL_ERROR && d->last_hal_error == HAL_I2C_ERROR_AF)
                continue;  /* Address did not acknowledge. */
            return BNO_BUS_ERROR;
        }

        if (value == 0xA0) {
            d->chip_id = value;
            break;
        }

        wrong_id = value;
        wrong_addr = (uint8_t)a;
    }

    if (d->chip_id != 0xA0) {
        d->chip_id = wrong_id;
        d->address7 = wrong_addr;
        return wrong_addr ? BNO_WRONG_ID : BNO_NO_DEVICE;
    }

    /* Enter configuration mode, use normal power, and select units. */
    if (wr(d, OPR_MODE, 0) != HAL_OK) return BNO_BUS_ERROR;
    HAL_Delay(25);

    if (wr(d, PWR_MODE, 0) != HAL_OK) return BNO_BUS_ERROR;
    HAL_Delay(10);

    /* write calibration constants while in config mode */
    HAL_StatusTypeDef profile_status = HAL_I2C_Mem_Write(
        d->bus,
        (uint16_t)(d->address7 << 1),
        0x55,
        I2C_MEMADD_SIZE_8BIT,
        (uint8_t *)calibration_constants,
        sizeof(calibration_constants),
        IO_TIMEOUT_MS
    );

    d->last_hal_error = (profile_status == HAL_OK)
                        ? 0
                        : HAL_I2C_GetError(d->bus);

    if (profile_status != HAL_OK)
    {
        return BNO_BUS_ERROR;
    }

    /* Change to NDOF mode */
    if (wr(d, UNIT_SEL, 0) != HAL_OK) return BNO_BUS_ERROR;
    if (wr(d, OPR_MODE, MODE_NDOF) != HAL_OK) return BNO_BUS_ERROR;
    HAL_Delay(20);

    /* Confirm the mode was accepted and the fusion engine started. */
    if (rd(d, OPR_MODE, &value, 1) != HAL_OK) return BNO_BUS_ERROR;
    if ((value & 0x0F) != MODE_NDOF) return BNO_CONFIG_ERROR;

    for (unsigned i = 0; i < 50; i++) {
        uint8_t sys[2];

        if (rd(d, SYS_STATUS, sys, 2) != HAL_OK) return BNO_BUS_ERROR;

        d->sys_status = sys[0];
        d->sys_error = sys[1];

        if (d->sys_status == 1 || d->sys_error != 0)
            return BNO_SENSOR_ERROR;

        if (d->sys_status == FUSION_RUNNING) {
            d->ready = 1;
            return BNO_OK;
        }

        HAL_Delay(10);
    }

    return BNO_NOT_READY;
}

/* Convert two little-endian bytes to a signed measurement. */
static float signed_word(const uint8_t *p)
{
    int32_t value = p[0] + 256 * (int32_t)p[1];
    return (float)(value >= 32768 ? value - 65536 : value);
}

BNO055_Status BNO055_Read(BNO055 *d, BNO055_Sample *out)
{
    if (!d || !out) return BNO_BAD_ARGUMENT;
    if (!d->ready) return BNO_NOT_READY;

    uint8_t data[EUL_DATA + 6 - ACC_DATA];
    uint8_t health[SYS_ERR + 1 - CALIB_STAT];

    if (rd(d, ACC_DATA, data, sizeof data) != HAL_OK ||
        rd(d, CALIB_STAT, health, sizeof health) != HAL_OK)
        return BNO_BUS_ERROR;

    d->sys_status = health[SYS_STATUS - CALIB_STAT];
    d->sys_error  = health[SYS_ERR - CALIB_STAT];

    if (d->sys_status == 1 || d->sys_error != 0) {
        d->ready = 0;
        return BNO_SENSOR_ERROR;
    }

    if (d->sys_status != FUSION_RUNNING) {
        d->ready = 0;
        return BNO_NOT_READY;
    }

    BNO055_Sample sample = {0};

    for (unsigned i = 0; i < 3; i++) {
        sample.accel_mps2[i] = signed_word(&data[2 * i]) / 100.0f;
        sample.gyro_dps[i] =
            signed_word(&data[(GYR_DATA - ACC_DATA) + 2 * i]) / 16.0f;
    }

    const uint8_t *euler = &data[EUL_DATA - ACC_DATA];
    sample.heading_deg = signed_word(euler)     / 16.0f;
    sample.roll_deg    = signed_word(euler + 2) / 16.0f;
    sample.pitch_deg   = signed_word(euler + 4) / 16.0f;

    sample.cal_sys   = (health[0] >> 6) & 3;
    sample.cal_gyro  = (health[0] >> 4) & 3;
    sample.cal_accel = (health[0] >> 2) & 3;
    sample.cal_mag   =  health[0]       & 3;

    sample.time_ms = HAL_GetTick();
    *out = sample;
    return BNO_OK;
}
