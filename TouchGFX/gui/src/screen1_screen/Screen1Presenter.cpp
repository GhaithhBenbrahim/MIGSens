#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

Screen1Presenter::Screen1Presenter(Screen1View& v)
    : view(v)
{

}

void Screen1Presenter::activate()
{

}

void Screen1Presenter::deactivate()
{

}

uint16_t Screen1Presenter::getAirQualityValue()
{
    return model->getAirQualityValue();
}

uint16_t Screen1Presenter::getAlcoholValue()
{
    return model->getAlcoholValue();
}

bool Screen1Presenter::getFlameStatus()
{
    return model->getFlameStatus();
}

void Screen1Presenter::sensorDataUpdated()
{
    // Notifier la vue que les données ont été mises à jour
    view.updateSensorData();

    // Si flamme détectée, passer à Screen2
    if (model->getFlameStatus())
    {
        view.gotoScreen2();
    }
}
