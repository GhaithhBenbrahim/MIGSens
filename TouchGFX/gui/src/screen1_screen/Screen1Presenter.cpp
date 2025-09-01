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

void Screen1Presenter::updateSensors(uint16_t mq135, uint16_t mq3, uint8_t flame)
{
    // Forward data to the view
    view.updateSensors(mq135, mq3, flame);
}
