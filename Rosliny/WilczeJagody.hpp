#pragma once
#include "../Core/Roslina.hpp"
#include <iostream>

class WilczeJagody : public Roslina {
public:
    WilczeJagody(Swiat* swiat, int x, int y) : Roslina(swiat, 99, 0, x, y, 0, true) {
        setTyp();
    }
    void setTyp() override {typ = 'J';}
    std::string getNazwa() const override { return "Wilcze Jagody"; }
    void const rysowanie() override { std::cout << 'J'; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        WilczeJagody* noweJagody = new WilczeJagody(getSwiat(), noweX, noweY);
        noweJagody->setTyp();
        return noweJagody; 
    }
    
    void kolizja(Organizm* atakujacy) override {
        getSwiat()->dodajLog(atakujacy->getNazwa() + " zjada Wilcze Jagody i ginie!");
        getSwiat()->zabij(atakujacy);
        getSwiat()->zabij(this);
    }
};