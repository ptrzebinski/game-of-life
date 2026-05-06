#pragma once
#include <vector>
#include <string>

class Organizm;

class Swiat {
    
public:
    Swiat(int rozX, int rozY);
    
    void wykonajTure();
    void rysujSwiat();
    
    Organizm* get_organizm(const int x, const int y);
    void ruch(Organizm* org, int x_ruch, int y_ruch);
    void zabij(Organizm* org);
    bool czyWolne(const int x, const int y);
    bool znajdzWolnePoleObok(int x, int y, int& noweX, int& noweY);
    void dodajOrganizm(Organizm* org);
    
    void dodajLog(const std::string& komunikat) { dziennik.push_back(komunikat); }
    
    int getSizeX() const {return rozX;}
    int getSizeY() const {return rozY;}
    
    void zapiszSwiat(const std::string& nazwaPliku);
    void wczytajSwiat(const std::string& nazwaPliku);
    class Czlowiek* getCzlowiek();
    
private:
    int rozX;
    int rozY;
    std::vector<Organizm*> grid;
    std::vector<std::string> dziennik;
    std::vector<Organizm*> trupy;
};