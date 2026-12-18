/*
 * lidar_driver.c
 *
 * RPLIDAR standard scan using circular UART RX DMA.
 */

#include "main.h"
#include "lidar_driver_brib.h"

#define LIDAR_TIMEOUT_MS   1000U
#define LIDAR_DMA_BUF_SIZE 4096U

static UART_HandleTypeDef *lidar_uart = NULL;

/* DMA continuously writes incoming bytes into this buffer. */
static volatile uint8_t lidar_dma_buffer[LIDAR_DMA_BUF_SIZE];

/* Next byte for the driver to read. */
static uint16_t lidar_read_index = 0U;

/* Rolling buffer used to find a valid five-byte point. */
static uint8_t point_data[5];
static uint8_t point_count = 0U;

static uint8_t lidar_scanning = 0U;


/*
 * Returns 1 if a byte was read from the DMA buffer.
 * Returns 0 if there is currently no new byte.
 */
static uint8_t lidar_getByte(uint8_t *byte)
{
    uint16_t write_index;

    write_index = (uint16_t)(
        LIDAR_DMA_BUF_SIZE -
        __HAL_DMA_GET_COUNTER(lidar_uart->hdmarx)
    );

    /* The DMA counter can briefly report zero at wraparound. */
    if (write_index >= LIDAR_DMA_BUF_SIZE)
    {
        write_index = 0U;
    }

    if (lidar_read_index == write_index)
    {
        return 0U;
    }

    *byte = lidar_dma_buffer[lidar_read_index];

    lidar_read_index++;

    if (lidar_read_index >= LIDAR_DMA_BUF_SIZE)
    {
        lidar_read_index = 0U;
    }

    return 1U;
}


/* Slide the point buffer left by one byte. */
static void lidar_shiftPointBuffer(void)
{
    for (uint8_t i = 0U; i < 4U; i++)
    {
        point_data[i] = point_data[i + 1U];
    }

    point_count = 4U;
}


HAL_StatusTypeDef lidar_init(UART_HandleTypeDef *uart)
{
    if (uart == NULL || uart->hdmarx == NULL)
    {
        return HAL_ERROR;
    }

    lidar_uart = uart;
    lidar_read_index = 0U;
    point_count = 0U;
    lidar_scanning = 0U;

    return HAL_OK;
}


HAL_StatusTypeDef lidar_start(void)
{
    static const uint8_t expected_descriptor[7] =
    {
        0xA5U, 0x5AU, 0x05U, 0x00U,
        0x00U, 0x40U, 0x81U
    };

    uint8_t command[2] = {0xA5U, 0x20U};
    uint8_t byte;
    uint8_t descriptor_index = 0U;
    uint32_t start_time;
    HAL_StatusTypeDef status;

    if (lidar_uart == NULL || lidar_uart->hdmarx == NULL)
    {
        return HAL_ERROR;
    }

    if (lidar_scanning != 0U)
    {
        return HAL_BUSY;
    }

    lidar_read_index = 0U;
    point_count = 0U;

    /* Start receiving before sending the scan command. */
    status = HAL_UART_Receive_DMA(
        lidar_uart,
        (uint8_t *)lidar_dma_buffer,
        LIDAR_DMA_BUF_SIZE
    );

    if (status != HAL_OK)
    {
        return status;
    }

    status = HAL_UART_Transmit(
        lidar_uart,
        command,
        sizeof(command),
        LIDAR_TIMEOUT_MS
    );

    if (status != HAL_OK)
    {
        HAL_UART_AbortReceive(lidar_uart);
        return status;
    }

    /*
     * Find the seven-byte scan response descriptor in the DMA stream.
     * Point data can continue arriving while this is being checked.
     */
    start_time = HAL_GetTick();

    while ((HAL_GetTick() - start_time) < LIDAR_TIMEOUT_MS)
    {
        if (lidar_getByte(&byte) == 0U)
        {
            continue;
        }

        if (byte == expected_descriptor[descriptor_index])
        {
            descriptor_index++;

            if (descriptor_index == sizeof(expected_descriptor))
            {
                lidar_scanning = 1U;
                return HAL_OK;
            }
        }
        else
        {
            /*
             * This byte could itself be the first byte of a new
             * descriptor.
             */
            descriptor_index = (byte == expected_descriptor[0]) ? 1U : 0U;
        }
    }

    HAL_UART_AbortReceive(lidar_uart);
    return HAL_TIMEOUT;
}


HAL_StatusTypeDef lidar_stop(void)
{
    uint8_t command[2] = {0xA5U, 0x25U};
    HAL_StatusTypeDef status;

    if (lidar_uart == NULL)
    {
        return HAL_ERROR;
    }

    status = HAL_UART_Transmit(
        lidar_uart,
        command,
        sizeof(command),
        LIDAR_TIMEOUT_MS
    );

    HAL_UART_AbortReceive(lidar_uart);

    lidar_scanning = 0U;
    point_count = 0U;
    lidar_read_index = 0U;

    return status;
}


/*
 * Reads at most one complete point.
 *
 * HAL_OK:   A point was written to *point.
 * HAL_BUSY: No complete point is available yet.
 * HAL_ERROR: The driver is not ready or point is NULL.
 */
HAL_StatusTypeDef lidar_readPoint(LidarPoint *point)
{
    uint8_t byte;
    uint8_t start_bit;
    uint8_t inverse_start_bit;
    uint16_t angle_q6;

    if (lidar_uart == NULL || point == NULL || lidar_scanning == 0U)
    {
        return HAL_ERROR;
    }

    while (lidar_getByte(&byte) != 0U)
    {
        point_data[point_count] = byte;
        point_count++;

        if (point_count < 5U)
        {
            continue;
        }

        start_bit = point_data[0] & 0x01U;
        inverse_start_bit = (point_data[0] >> 1U) & 0x01U;

        angle_q6 = (uint16_t)(
            (point_data[1] >> 1U) |
            ((uint16_t)point_data[2] << 7U)
        );

        /*
         * A standard point must have opposite start bits,
         * a set check bit, and an angle below 360 degrees.
         */
        if ((start_bit == inverse_start_bit) ||
            ((point_data[1] & 0x01U) == 0U) ||
            (angle_q6 >= (360U * 64U)))
        {
            /* Try again starting one byte later. */
            lidar_shiftPointBuffer();
            continue;
        }

        point->quality = point_data[0] >> 2U;
        point->new_scan = start_bit;
        point->angle_q6 = angle_q6;
        point->distance_q2 = (uint16_t)(
            point_data[3] | ((uint16_t)point_data[4] << 8U)
        );

        point_count = 0U;
        return HAL_OK;
    }

    return HAL_BUSY;
}
