#include <gui/screen2_screen/Screen2View.hpp>
#include <gui/common/FrontendApplication.hpp>
#include <touchgfx/Color.hpp>

Screen2View::Screen2View() : lastAirQuality(0), lastAlcohol(0)
{

}

void Screen2View::setupScreen()
{
    Screen2ViewBase::setupScreen();

    // Initialiser les valeurs
    updateSensorData();
}

void Screen2View::tearDownScreen()
{
    Screen2ViewBase::tearDownScreen();
}

void Screen2View::updateSensorData()
{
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
    Unicode::snprintf(textArea6Buffer, TEXTAREA6_SIZE, "Flame Detected");
    textArea6.invalidate();

    // Mettre la box en rouge
    box2.setColor(Color::getColorFromRGB(255, 0, 0));  // Rouge
    box2.invalidate();
}

void Screen2View::gotoScreen1()
{
    // Retourner à Screen1 quand plus de flamme
    static_cast<FrontendApplication*>(Application::getInstance())->gotoScreen1ScreenNoTransition();
}
