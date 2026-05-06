#pragma once
#include "../Core/Zwierze.hpp"
#include "../Core/Swiat.hpp"
#include <iostream>
#include <cstdlib>

class Zolw : public Zwierze {
public:
    Zolw(Swiat* swiat, int x, int y) : Zwierze(swiat, 2, 1, x, y, 0, true) { setTyp(); }
    void setTyp() override { typ = 'Z'; }
    void const rysowanie() override { std::cout << 'Z'; }
    std::string getNazwa() const override { return "Zolw"; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        return new Zolw(getSwiat(), noweX, noweY); 
    }
    
    void akcja() override {
        if (rand() % 100 < 75) return; 
        Zwierze::akcja(); 
    }
    
    bool czyOdbilAtak(Organizm* atakujacy) override {
        if (atakujacy->getSila() < 5) {
            getSwiat()->dodajLog(getNazwa() + " odpiera atak. " + atakujacy->getNazwa() + " wraca na miejsce!");
            return true; 
        }
        return false;
    }
};