#pragma once
#include "../Core/Zwierze.hpp"
#include <iostream>

class Owca : public Zwierze {
public:
    Owca(Swiat* swiat, int x, int y) : Zwierze(swiat, 4, 4, x, y, 0, true) { setTyp(); }
    
    void setTyp() override { typ = 'O'; }
    void const rysowanie() override { std::cout << 'O'; }
    std::string getNazwa() const override { return "Owca"; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        return new Owca(getSwiat(), noweX, noweY); 
    }
};