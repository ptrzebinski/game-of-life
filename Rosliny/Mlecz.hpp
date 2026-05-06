#pragma once
#include "../Core/Roslina.hpp"
#include <iostream>
class Mlecz : public Roslina {
public:
    Mlecz(Swiat* swiat, int x, int y) : Roslina(swiat, 0, 0, x, y, 0, true) {
        setTyp();
    }
    void setTyp() override {typ = 'M';}
    std::string getNazwa() const override { return "Mlecz"; }
    void const rysowanie() override { std::cout << 'M'; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        Mlecz* nowyMlecz = new Mlecz(getSwiat(), noweX, noweY);
        nowyMlecz->setTyp();
        return nowyMlecz; 
    }
    void akcja() override {
        for(int i = 0; i < 3; i++) {
            Roslina::akcja(); 
        }
    }
};