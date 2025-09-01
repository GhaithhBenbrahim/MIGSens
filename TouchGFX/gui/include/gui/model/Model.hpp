#ifndef MODEL_HPP
#define MODEL_HPP

#include <touchgfx/Utils.hpp>

class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();

    // Méthodes pour obtenir les valeurs des capteurs
    uint16_t getAirQualityValue();
    uint16_t getAlcoholValue();
    bool getFlameStatus();

    // Méthodes pour mettre à jour les données depuis les capteurs
    void updateSensorData();

protected:
    ModelListener* modelListener;

private:
    // Variables pour stocker les valeurs des capteurs
    uint16_t airQualityValue;
    uint16_t alcoholValue;
    bool flameDetected;
    uint32_t lastUpdate;
};

#endif // MODEL_HPP
