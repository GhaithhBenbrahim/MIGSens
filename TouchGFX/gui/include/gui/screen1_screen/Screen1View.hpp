#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    // New function to update sensor readings
    void updateSensors(uint16_t mq135value, uint16_t mq3value, uint8_t flamevalue);

protected:

};

#endif // SCREEN1VIEW_HPP
