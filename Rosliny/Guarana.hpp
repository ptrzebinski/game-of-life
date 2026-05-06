#pragma once
#include "../Core/Roslina.hpp"
#include <iostream>

class Guarana : public Roslina {
public:
    Guarana(Swiat* swiat, int x, int y) : Roslina(swiat, 0, 0, x, y, 0, true) {
        setTyp();
    }
    void setTyp() override {typ = 'G';}
    std::string getNazwa() const override { return "Guarana"; }
    void const rysowanie() override { std::cout << 'G'; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        Guarana* nowaGuarana = new Guarana(getSwiat(), noweX, noweY);
        nowaGuarana->setTyp();
        return nowaGuarana; 
    }
    
    void kolizja(Organizm* atakujacy) override {
        getSwiat()->dodajLog(atakujacy->getNazwa() + " zjada Guarane i zyskuje +3 sily!");
        atakujacy->zwiekszSila(3);
        int celX = this->getX(), celY = this->getY();
        getSwiat()->zabij(this);
        getSwiat()->ruch(atakujacy, celX, celY);
    }
};