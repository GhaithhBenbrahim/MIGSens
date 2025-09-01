#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

// Déclarations externes pour accéder aux fonctions HAL
extern "C" {
#include "main.h"
#include "stm32f7xx_hal.h"
#include "stm32f7xx_hal_adc.h"
#include "stm32f7xx_hal_gpio.h"
}

extern ADC_HandleTypeDef hadc1;

Model::Model() : modelListener(0), airQualityValue(0), alcoholValue(0), flameDetected(false), lastUpdate(0)
{

}

void Model::tick()
{

	// Mettre à jour les données des capteurs toutes les 500ms
	SendMQ135SampleData();

    if (HAL_GetTick() - lastUpdate > 500)
    {
        updateSensorData();
        lastUpdate = HAL_GetTick();

        // Notifier les vues que les données ont changé
        if (modelListener)
        {
            modelListener->sensorDataUpdated();
        }
    }
}

uint32_t ReadADC_Channel_Model(uint32_t channel)
{
    HAL_StatusTypeDef status;
    uint32_t adc_sum = 0;
    int samples = 5; // Réduire le nombre d'échantillons pour l'interface

    // Configure ADC channel
    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel = channel;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;

    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        return 0;
    }

    // Prendre plusieurs échantillons pour une meilleure précision
    for (int i = 0; i < samples; i++)
    {
        status = HAL_ADC_Start(&hadc1);
        if (status != HAL_OK)
        {
            return 0;
        }

        status = HAL_ADC_PollForConversion(&hadc1, 100);
        if (status == HAL_OK)
        {
            uint32_t single_value = HAL_ADC_GetValue(&hadc1);
            adc_sum += single_value;
        }

        HAL_ADC_Stop(&hadc1);
    }

    return adc_sum / samples;
}

void Model::updateSensorData()
{
    // Lire MQ135 (Qualité de l'air) - PA0 = ADC_CHANNEL_0
    uint32_t mq135_raw = ReadADC_Channel_Model(ADC_CHANNEL_0);
    float mq135_voltage = ((float)mq135_raw / 4095.0) * 3.3;

    // Convertir en pourcentage (0-100%)
    if (mq135_voltage >= 2.8)
        airQualityValue = 100;
    else if (mq135_voltage >= 2.0)
        airQualityValue = 75;
    else if (mq135_voltage >= 1.5)
        airQualityValue = 50;
    else if (mq135_voltage >= 1.0)
        airQualityValue = 25;
    else
        airQualityValue = 0;

    // ⚠️ CORRECTION: MQ3 sur PA1 = ADC_CHANNEL_1 (pas CHANNEL_8)
    uint32_t mq3_raw = ReadADC_Channel_Model(ADC_CHANNEL_1);

    // Convertir en pourcentage (0-100%)
    if (mq3_raw >= 3000)
        alcoholValue = 100;
    else if (mq3_raw >= 2000)
        alcoholValue = 75;
    else if (mq3_raw >= 1000)
        alcoholValue = 50;
    else if (mq3_raw >= 500)
        alcoholValue = 25;
    else
        alcoholValue = 0;

    // Lire capteur de flamme - PG6 (Digital)
    GPIO_PinState pin_state = HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_6);
    flameDetected = (pin_state == GPIO_PIN_RESET); // Active LOW
}

uint16_t Model::getAirQualityValue()
{
    return airQualityValue;
}

uint16_t Model::getAlcoholValue()
{
    return alcoholValue;
}

bool Model::getFlameStatus()
{
    return flameDetected;
}
