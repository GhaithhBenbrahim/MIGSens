#include <gui/screen2_screen/Screen2View.hpp>
#include <gui/screen2_screen/Screen2Presenter.hpp>

Screen2Presenter::Screen2Presenter(Screen2View& v)
    : view(v)
{

}

void Screen2Presenter::activate()
{

}

void Screen2Presenter::deactivate()
{

}

uint16_t Screen2Presenter::getAirQualityValue()
{
    return model->getAirQualityValue();
}

uint16_t Screen2Presenter::getAlcoholValue()
{
    return model->getAlcoholValue();
}

bool Screen2Presenter::getFlameStatus()
{
    return model->getFlameStatus();
}

void Screen2Presenter::sensorDataUpdated()
{
    // Notifier la vue que les données ont été mises à jour
    view.updateSensorData();

    // Si plus de flamme, retourner à Screen1
    if (!model->getFlameStatus())
    {
        view.gotoScreen1();
    }
}
