#pragma once
#include "../Core/Zwierze.hpp"
#include "../Core/Swiat.hpp"
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

class Antylopa : public Zwierze {
public:
    Antylopa(Swiat* swiat, int x, int y) : Zwierze(swiat, 4, 4, x, y, 0, true) { setTyp(); }
    void setTyp() override { typ = 'A'; }
    void const rysowanie() override { std::cout << 'A'; }
    std::string getNazwa() const override { return "Antylopa"; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        return new Antylopa(getSwiat(), noweX, noweY); 
    }
    
    void akcja() override {
        std::vector<std::pair<int,int>> kierunki = {{0, -2}, {0, 2}, {-2, 0}, {2, 0}};
        std::random_device rd; std::mt19937 g(rd());
        std::shuffle(kierunki.begin(), kierunki.end(), g);
        
        int currentX = getX(), currentY = getY();
        int newX = currentX, newY = currentY;

        for(auto const& k : kierunki) {
            int testX = currentX + k.first;
            int testY = currentY + k.second;
            if(testX >= 0 && testX < getSwiat()->getSizeX() && testY >= 0 && testY < getSwiat()->getSizeY()) {
                newX = testX; newY = testY; break;
            }
        }

        if (newX != currentX || newY != currentY) {
            if(getSwiat()->czyWolne(newX, newY)) {
                getSwiat()->ruch(this, newX, newY);
            } else {
                Organizm* obronca = getSwiat()->get_organizm(newX, newY);
                obronca->kolizja(this);
            }
        }
    }

    bool czyUciekl(Organizm* atakujacy) override {
        if (rand() % 100 < 50) {
            std::vector<std::pair<int,int>> kierunki = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
            std::random_device rd; std::mt19937 g(rd());
            std::shuffle(kierunki.begin(), kierunki.end(), g);
            
            for(auto const& k : kierunki) {
                int testX = getX() + k.first;
                int testY = getY() + k.second;
                if(testX >= 0 && testX < getSwiat()->getSizeX() && testY >= 0 && testY < getSwiat()->getSizeY()) {
                    if (getSwiat()->czyWolne(testX, testY)) {
                        getSwiat()->dodajLog("Antylopa ucieka przed walka z " + atakujacy->getNazwa() + "!");
                        int stareX = this->getX(), stareY = this->getY();
                        getSwiat()->ruch(this, testX, testY);
                        getSwiat()->ruch(atakujacy, stareX, stareY); 
                        return true;
                    }
                }
            }
        }
        return false;
    }
};