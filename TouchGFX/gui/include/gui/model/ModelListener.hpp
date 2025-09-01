#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <gui/model/Model.hpp>

class ModelListener
{
public:
    ModelListener() : model(0) {}

    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

    virtual void updateSensors(uint16_t mq135, uint16_t mq3, uint8_t flame) {}


protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
