#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/common/FrontendApplication.hpp>
#include <touchgfx/Color.hpp>

Screen1View::Screen1View() : lastAirQuality(0), lastAlcohol(0)
{

}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();

    // Initialiser les valeurs
    updateSensorData();
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::updateSensorData()
{/*
    uint16_t airQuality = presenter->getAirQualityValue();
    uint16_t alcohol = presenter->getAlcoholValue();

    // Mettre à jour seulement si les valeurs ont changé
    if (airQuality != lastAirQuality)
    {
        // Mettre à jour le cercle de progression de la qualité de l'air
        circleProgress1.setValue(airQuality);

        // Mettre à jour le texte de la valeur de qualité d'air (utiliser le vrai nom)
        Unicode::snprintf(textArea4Buffer, TEXTAREA4_SIZE, "%d", airQuality);
        textArea4.invalidate();

        lastAirQuality = airQuality;
    }

    if (alcohol != lastAlcohol)
    {
        // Mettre à jour le cercle de progression de l'alcool
        circleProgress2.setValue(alcohol);

        // Mettre à jour le texte de la valeur d'alcool (utiliser le vrai nom)
        Unicode::snprintf(textArea5Buffer, TEXTAREA5_SIZE, "%d", alcohol);
        textArea5.invalidate();

        lastAlcohol = alcohol;
    }

    // Mettre à jour le texte de flamme (utiliser le vrai nom)
    Unicode::snprintf(textArea6Buffer, TEXTAREA6_SIZE, "No Flame Detected");
    textArea6.invalidate();

    // Mettre la box en vert
    box2.setColor(Color::getColorFromRGB(0, 255, 0));  // Vert
    box2.invalidate();
*/}

void Screen1View::gotoScreen2()
{/*
    // Changer vers Screen2 quand flamme détectée
    static_cast<FrontendApplication*>(Application::getInstance())->gotoScreen2ScreenNoTransition();
*/}
