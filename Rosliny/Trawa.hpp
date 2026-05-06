// Trawa.hpp
#pragma once
#include "../Core/Roslina.hpp"
#include <iostream>
class Trawa : public Roslina {
public:
    Trawa(Swiat* swiat, int x, int y) : Roslina(swiat, 0, 0, x, y, 0, true) {
        setTyp();
    }
    void setTyp() override {typ = 'T';}
    std::string getNazwa() const override { return "Trawa"; }
    void const rysowanie() override { std::cout << 'T'; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        Trawa* nowaTrawa = new Trawa(getSwiat(), noweX, noweY);
        nowaTrawa->setTyp();
        return nowaTrawa; 
    }
};