/*
 * sensors.c
 *
 *  Created on: Sep 1, 2025
 *      Author: Lenovo Gaming
 */

#include "sensors.h"
#include "stm32f7xx_hal.h"

// External ADC handles from CubeMX initialization
extern ADC_HandleTypeDef hadc1;   // For MQ135 (ADC1)
extern ADC_HandleTypeDef hadc3;   // For MQ3  (ADC3)

// ------------------------------------------------------------
// Internal helper: read raw ADC value from a specific ADC instance & channel
// ------------------------------------------------------------
static uint16_t Sensors_ReadADC(ADC_HandleTypeDef* hadc, uint32_t channel)
{
    ADC_ChannelConfTypeDef sConfig = {0};

    sConfig.Channel = channel;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;

    if (HAL_ADC_ConfigChannel(hadc, &sConfig) != HAL_OK)
    {
        Error_Handler(); // Implement your error handler if needed
    }

    HAL_ADC_Start(hadc);
    HAL_ADC_PollForConversion(hadc, HAL_MAX_DELAY);

    uint16_t value = HAL_ADC_GetValue(hadc);

    HAL_ADC_Stop(hadc);

    return value;
}

// ------------------------------------------------------------
// MQ135 gas sensor -> ADC1 Channel 0
// ------------------------------------------------------------
uint16_t Sensors_ReadMQ135(void)
{
    return Sensors_ReadADC(&hadc1, MQ135_ADC_CHANNEL);
}

// ------------------------------------------------------------
// MQ3 alcohol sensor -> ADC3 Channel 8
// ------------------------------------------------------------
uint16_t Sensors_ReadMQ3(void)
{
    return Sensors_ReadADC(&hadc3, MQ3_ADC_CHANNEL);
}

// ------------------------------------------------------------
// Flame sensor -> PG6 (digital input)
// ------------------------------------------------------------
uint8_t Sensors_ReadFlame(void)
{
    return HAL_GPIO_ReadPin(FLAME_SENSOR_PORT, FLAME_SENSOR_PIN);
}

// ------------------------------------------------------------
// Read all sensor values into a structure
// ------------------------------------------------------------
SensorsData_t Sensors_ReadAll(void)
{
    SensorsData_t data;

    data.mq135 = Sensors_ReadMQ135();
    data.mq3   = Sensors_ReadMQ3();
    data.flame = Sensors_ReadFlame();

    return data;
}
