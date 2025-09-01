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

    // Méthode pour mettre à jour les données des capteurs
    void updateSensorData();

    // Méthode pour aller à Screen2
    void gotoScreen2();

protected:
    // Variables pour stocker les valeurs précédentes
    uint16_t lastAirQuality;
    uint16_t lastAlcohol;
};

#endif // SCREEN1VIEW_HPP
