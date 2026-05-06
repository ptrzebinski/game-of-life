#include "Zwierze.hpp"
#include "Swiat.hpp"
#include <algorithm>
#include <vector>
#include <random>

void Zwierze::akcja() {
    int currentX = getX(), currentY = getY();
    std::vector<std::pair<int,int>> kierunki = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    
    std::random_device rd; std::mt19937 g(rd());
    std::shuffle(kierunki.begin(), kierunki.end(), g);
    
    int newX = currentX, newY = currentY;

    for(auto const& k : kierunki) {
        int testX = currentX + k.first;
        int testY = currentY + k.second;
        if(testX >= 0 && testX < getSwiat()->getSizeX() && testY >= 0 && testY < getSwiat()->getSizeY()) {
            newX = testX; newY = testY;
            break; 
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

void Zwierze::kolizja(Organizm* atakujacy) {
    if (atakujacy == nullptr) return;
    if (this->getTyp() == atakujacy->getTyp()) {
        int noweX, noweY;
        // Szukamy miejsca obok obrońcy
        if (getSwiat()->znajdzWolnePoleObok(this->getX(), this->getY(), noweX, noweY)) {
            Organizm* potomek = this->stworzPotomka(noweX, noweY);
            getSwiat()->dodajOrganizm(potomek);
            getSwiat()->dodajLog("Urodzilo sie nowe zwierze: " + this->getNazwa());
        }
        return; 
    } 
    
    if (this->czyOdbilAtak(atakujacy)) return; 
    if (this->czyUciekl(atakujacy)) return; 

    // Walka
    if(atakujacy->getSila() >= this->getSila()) {
        getSwiat()->dodajLog(atakujacy->getNazwa() + " zabija " + this->getNazwa());
        int targetX = this->getX(), targetY = this->getY();
        getSwiat()->zabij(this); 
        getSwiat()->ruch(atakujacy, targetX, targetY); 
    } else {
        getSwiat()->dodajLog(this->getNazwa() + " odpiera atak i zabija " + atakujacy->getNazwa());
        getSwiat()->zabij(atakujacy); 
    }
}