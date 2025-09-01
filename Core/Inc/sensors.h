#ifndef SENSORS_H
#define SENSORS_H

#include "main.h"
#include "stm32f7xx_hal.h"

// MQ135 and MQ3 ADC channels
#define MQ135_ADC_CHANNEL    ADC_CHANNEL_0   // PA0 = ADC1_IN0
#define MQ3_ADC_CHANNEL      ADC_CHANNEL_8   // PA1 = ADC1_IN1

// Flame sensor pin on PG6
#define FLAME_SENSOR_PORT    GPIOG
#define FLAME_SENSOR_PIN     GPIO_PIN_6

// Structure to hold all sensor values
typedef struct
{
    uint16_t mq135;   // Air quality / CO2
    uint16_t mq3;     // Alcohol
    uint8_t  flame;   // Flame detection (digital)
} SensorsData_t;

// Function prototypes


uint16_t Sensors_ReadMQ135(void);
uint16_t Sensors_ReadMQ3(void);
uint8_t  Sensors_ReadFlame(void);

SensorsData_t Sensors_ReadAll(void);

#endif
