#include "Roslina.hpp"
#include "Swiat.hpp"
#include <cstdlib> 

void Roslina::akcja() {
    if (rand() % 100 < 10) { 
        int noweX, noweY;
        if (getSwiat()->znajdzWolnePoleObok(this->getX(), this->getY(), noweX, noweY)) {
            Organizm* sadzonka = this->stworzPotomka(noweX, noweY);
            getSwiat()->dodajOrganizm(sadzonka);
            getSwiat()->dodajLog("Wyrosla nowa roslina: " + this->getNazwa());
        }
    }
}

void Roslina::kolizja(Organizm* atakujacy) {
    getSwiat()->dodajLog(atakujacy->getNazwa() + " zjada " + this->getNazwa());
    int targetX = this->getX(), targetY = this->getY();
    getSwiat()->zabij(this); // Roślina umiera
    getSwiat()->ruch(atakujacy, targetX, targetY); // Zwierzę zajmuje jej pole
}