#ifndef SCREEN2VIEW_HPP
#define SCREEN2VIEW_HPP

#include <gui_generated/screen2_screen/Screen2ViewBase.hpp>
#include <gui/screen2_screen/Screen2Presenter.hpp>

class Screen2View : public Screen2ViewBase
{
public:
    Screen2View();
    virtual ~Screen2View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    // Méthode pour mettre à jour les données des capteurs
    void updateSensorData();

    // Méthode pour retourner à Screen1
    void gotoScreen1();

protected:
    // Variables pour stocker les valeurs précédentes
    uint16_t lastAirQuality;
    uint16_t lastAlcohol;
};

#endif // SCREEN2VIEW_HPP
