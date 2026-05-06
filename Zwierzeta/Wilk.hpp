#pragma once
#include "../Core/Zwierze.hpp"
#include <iostream>

class Wilk : public Zwierze {
public:
    Wilk(Swiat* swiat, int x, int y) : Zwierze(swiat, 9, 5, x, y, 0, true) { setTyp(); }
    
    void setTyp() override { typ = 'W'; }
    void const rysowanie() override { std::cout << 'W'; }
    std::string getNazwa() const override { return "Wilk"; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        return new Wilk(getSwiat(), noweX, noweY); 
    }
};