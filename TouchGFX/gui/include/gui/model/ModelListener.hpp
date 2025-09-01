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

    // Méthode appelée quand les données des capteurs sont mises à jour
    virtual void sensorDataUpdated() {}

protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
