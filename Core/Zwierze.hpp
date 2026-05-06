#pragma once
#include "Organizm.hpp"

class Zwierze : public Organizm {
public:
    Zwierze(Swiat* swiat, int sila, int ini, int x, int y, int wiek, bool czyZyje)
        : Organizm(swiat, sila, ini, x, y, wiek, czyZyje) {}

    virtual void akcja() override;
    virtual void kolizja(Organizm* atakujacy) override;
};