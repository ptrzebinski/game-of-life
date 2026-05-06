#pragma once
#include <string>

class Swiat;

class Organizm {
    public: // PUBLIC na samej górze (wymóg instrukcji)
    Organizm(Swiat* swiat, int sila, int ini, int x, int y, int wiek, bool czyZyje)
    : swiat(swiat), sila(sila), ini(ini), x(x), y(y), wiek(wiek), czyZyje(czyZyje) {}
    
    virtual ~Organizm() = default;
    
    virtual void akcja() = 0;
    virtual void kolizja(Organizm* atakujacy) = 0;
    virtual void const rysowanie() = 0;
    virtual void setTyp() = 0; 
    virtual std::string getNazwa() const = 0; 
    virtual Organizm* stworzPotomka(int x, int y) = 0;
    
    virtual bool czyOdbilAtak(Organizm* atakujacy) { return false; }
    virtual bool czyUciekl(Organizm* atakujacy) { return false; }
    
    virtual std::string doZapisu() const {
        // Podstawowy format zapisu: Typ X Y Sila Wiek
        return std::string(1, typ) + " " + std::to_string(x) + " " + 
        std::to_string(y) + " " + std::to_string(sila) + " " + std::to_string(wiek);
    }
    
    Swiat* getSwiat() { return swiat; }
    int getSila() const { return sila; }
    int getX() const { return x; }
    int getY() const { return y; }
    int getInicjatywa() const { return ini; }
    int getWiek() const { return wiek; }
    bool getCzyZyje() const { return czyZyje; }
    char getTyp() const { return typ; }
    
    void zwiekszSila(int bonus) { sila += bonus; }
    void setX(int newX) { x = newX; }
    void setY(int newY) { y = newY; }
    void postarz() { wiek++; }
    void zabij() { czyZyje = false; }
    void setSila(int nowaSila) { sila = nowaSila; }
    void setWiek(int nowyWiek) { wiek = nowyWiek; }
private:
    Swiat* swiat;
    int sila;
    int ini;
    int x;
    int y;
    int wiek;
    bool czyZyje;
protected:
    char typ;
    
};