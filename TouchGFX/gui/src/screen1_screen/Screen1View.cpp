#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/common/FrontendApplication.hpp>
#include <touchgfx/Color.hpp>

Screen1View::Screen1View()
{

}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();

}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}


void Screen1View::updateSensors(uint16_t mq135Value, uint16_t mq3Value, uint8_t flameValue)
{
    // --- Update MQ135 TextArea ---
    Unicode::snprintf(mq135Buffer, MQ135_SIZE, "%u", mq135Value);
    mq135.setWildcard(mq135Buffer);
    mq135.invalidate();

    // --- Update MQ3 TextArea ---
    Unicode::snprintf(mq3Buffer, MQ3_SIZE, "%u", mq3Value);
    mq3.setWildcard(mq3Buffer);
    mq3.invalidate();

    // --- Update Flame Box Color ---
    if (flameValue == 0)
    {
        flame.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0)); // green
    }
    else
    {
        flame.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0)); // red
    }
    flame.invalidate();
}
