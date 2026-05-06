#pragma once
#include "../Core/Roslina.hpp"
#include "../Core/Zwierze.hpp"
#include <iostream>

class BarszczSosnowskiego : public Roslina {
public:
    BarszczSosnowskiego(Swiat* swiat, int x, int y) : Roslina(swiat, 10, 0, x, y, 0, true) {
        setTyp();
    }
    void setTyp() override {typ = 'B';}
    std::string getNazwa() const override { return "Barszcz Sosnowskiego"; }
    void const rysowanie() override { std::cout << 'B'; }
    Organizm* stworzPotomka(int noweX, int noweY) override { 
        BarszczSosnowskiego* nowyBarszcz = new BarszczSosnowskiego(getSwiat(), noweX, noweY);
        nowyBarszcz->setTyp();
        return nowyBarszcz; 
    }
    
    void akcja() override {
        int dx[] = {0, 0, -1, 1}; int dy[] = {-1, 1, 0, 0};
        for(int i=0; i<4; i++) {
            Organizm* sasiad = getSwiat()->get_organizm(getX()+dx[i], getY()+dy[i]);
            // Sprawdzamy czy sasiad istnieje, CZY ŻYJE i czy jest Zwierzęciem
            if (sasiad != nullptr && sasiad->getCzyZyje() && dynamic_cast<Zwierze*>(sasiad) != nullptr) {
                getSwiat()->dodajLog("Barszcz parzy i zabija " + sasiad->getNazwa() + "!");
                getSwiat()->zabij(sasiad);
            }
        }
    }
    void kolizja(Organizm* atakujacy) override {
        getSwiat()->dodajLog(atakujacy->getNazwa() + " zjada Barszcz i ginie!");
        getSwiat()->zabij(atakujacy);
        getSwiat()->zabij(this);
    }
};