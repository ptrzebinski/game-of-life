#pragma once
#include "../Core/Zwierze.hpp"
#include "../Core/Swiat.hpp"
#include <iostream>
#include <string>

class Czlowiek : public Zwierze {
private:
    int kierunekRuchu; 
    int czasUmiejetnosci;

public:
    Czlowiek(Swiat* swiat, int x, int y) 
        : Zwierze(swiat, 5, 4, x, y, 0, true), kierunekRuchu(-1), czasUmiejetnosci(0) { 
        setTyp(); 
    }
    
    void setTyp() override { typ = 'C'; }
    std::string getNazwa() const override { return "Czlowiek"; }
    void const rysowanie() override { std::cout << 'C'; }
    
    Organizm* stworzPotomka(int noweX, int noweY) override { return nullptr; }
    void setKierunek(int k) { kierunekRuchu = k; }
    
    void aktywujUmiejetnosc() {
        if (czasUmiejetnosci == 0) {
            czasUmiejetnosci = 6; 
            getSwiat()->dodajLog("--- AKTYWACJA: Tarcza Alzura uruchomiona (5 tur)! ---");
        } else if (czasUmiejetnosci > 0) {
            getSwiat()->dodajLog("Tarcza Alzura jest juz aktywna! (Zostalo tur: " + std::to_string(czasUmiejetnosci - 1) + ")");
        } else {
            getSwiat()->dodajLog("Tarcza Alzura wciaz sie odnawia! (Zostalo tur: " + std::to_string(-czasUmiejetnosci) + ")");
        }
    }
    
    void akcja() override {
        if (czasUmiejetnosci > 0) {
            czasUmiejetnosci--;
            if (czasUmiejetnosci == 0) {
                czasUmiejetnosci = -5;
                getSwiat()->dodajLog("--- DEAKTYWACJA: Tarcza Alzura zgasla. Odnawianie (5 tur) ---");
            }
        } else if (czasUmiejetnosci < 0) {
            czasUmiejetnosci++;
            if (czasUmiejetnosci == 0) {
                getSwiat()->dodajLog("--- Tarcza Alzura jest znowu gotowa do uzycia! ---");
            }
        }

        if (kierunekRuchu == -1) return;
        
        int newX = getX(), newY = getY();
        if (kierunekRuchu == 0) newY--;
        else if (kierunekRuchu == 1) newY++;
        else if (kierunekRuchu == 2) newX--;
        else if (kierunekRuchu == 3) newX++;

        if (newX >= 0 && newX < getSwiat()->getSizeX() && newY >= 0 && newY < getSwiat()->getSizeY()) {
            if (getSwiat()->czyWolne(newX, newY)) {
                getSwiat()->ruch(this, newX, newY);
            } else {
                getSwiat()->get_organizm(newX, newY)->kolizja(this);
            }
        }
        kierunekRuchu = -1; 
    }

    bool czyOdbilAtak(Organizm* atakujacy) override {
        if (czasUmiejetnosci > 0) {
            int wolneX, wolneY;
            if (getSwiat()->znajdzWolnePoleObok(this->getX(), this->getY(), wolneX, wolneY)) {
                getSwiat()->dodajLog("Tarcza Alzura dziala! " + atakujacy->getNazwa() + " odrzucony na wolne pole.");
                getSwiat()->ruch(atakujacy, wolneX, wolneY);
                return true; // Walka przerwana, Owca żyje
            } else {
                getSwiat()->dodajLog("Tarcza Alzura odbija " + atakujacy->getNazwa() + ", ale nie ma miejsca na ucieczke!");
                return true; 
            }
        }
        return false; 
    }
    std::string doZapisu() const override {
        return Zwierze::doZapisu() + " " + std::to_string(czasUmiejetnosci);
    }

    void setCzasUmiejetnosci(int czas) { czasUmiejetnosci = czas; }
};
