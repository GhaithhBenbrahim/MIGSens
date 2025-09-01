#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

// Déclarations externes pour accéder aux fonctions HAL
extern "C"
{
#include "main.h"
extern UART_HandleTypeDef huart1;

#include <cstdio>

}



Model::Model()
{

}

void Model::tick()
{
	static uint32_t lastSendTime = 0;

    SensorsData_t data = Sensors_ReadAll();

    // Send the data to the presenter via the listener
    if (modelListener != nullptr)
    {
        modelListener->updateSensors(data.mq135, data.mq3, data.flame);
    }

    // Check if 1 second has passed
    uint32_t currentTime = HAL_GetTick(); // returns time in ms since startup
    if ((currentTime - lastSendTime) >= 1000) // 1000 ms = 1 second
    {
        lastSendTime = currentTime;

        // Prepare UART buffer
        char txBuffer[64];
        int len = snprintf(txBuffer, sizeof(txBuffer),
                           "MQ135=%u, MQ3=%u, Flame=%d\r\n",
                           data.mq135, data.mq3, data.flame);

        // Send data over USART1
        HAL_UART_Transmit(&huart1, (uint8_t*)txBuffer, len, HAL_MAX_DELAY);

    }

}



