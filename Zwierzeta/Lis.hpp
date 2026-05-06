#pragma once
#include "../Core/Zwierze.hpp"
#include "../Core/Swiat.hpp"
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

class Lis : public Zwierze {
public:
    Lis(Swiat* swiat, int x, int y) : Zwierze(swiat, 3, 7, x, y, 0, true) {}
    void setTyp() override {typ = 'L';}
    std::string getNazwa() const override { return "Lis"; }
    void const rysowanie() override { std::cout << 'L'; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        return new Lis(getSwiat(), noweX, noweY); 
    }
    
    void akcja() override {
        std::vector<std::pair<int,int>> kierunki = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        std::random_device rd; std::mt19937 g(rd());
        std::shuffle(kierunki.begin(), kierunki.end(), g);
        
        for(auto const& k : kierunki) {
            int testX = getX() + k.first;
            int testY = getY() + k.second;
            
            if(testX >= 0 && testX < getSwiat()->getSizeX() && testY >= 0 && testY < getSwiat()->getSizeY()) {
                Organizm* org = getSwiat()->get_organizm(testX, testY);
                // idzie tam tylko gdy pole jest puste lub przeciwnik nie jest silniejszy
                if(org == nullptr || org->getSila() <= this->getSila()) {
                    if (org == nullptr) getSwiat()->ruch(this, testX, testY);
                    else org->kolizja(this);
                    break;
                }
            }
        }
    }
};