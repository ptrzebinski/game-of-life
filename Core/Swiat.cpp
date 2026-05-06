#include <fstream>
#include <sstream>
#include "../Zwierzeta/Wilk.hpp"
#include "../Zwierzeta/Owca.hpp"
#include "../Zwierzeta/Lis.hpp"
#include "../Zwierzeta/Zolw.hpp"
#include "../Zwierzeta/Antylopa.hpp"
#include "../Zwierzeta/Czlowiek.hpp"
#include "../Rosliny/Trawa.hpp"
#include "../Rosliny/Mlecz.hpp"
#include "../Rosliny/Guarana.hpp"
#include "../Rosliny/WilczeJagody.hpp"
#include "../Rosliny/BarszczSosnowskiego.hpp"

Swiat::Swiat(int rozX, int rozY) : rozX(rozX), rozY(rozY) {
    grid.resize(rozX * rozY, nullptr); 
}

void Swiat::dodajOrganizm(Organizm* org) {
    if (org != nullptr && czyWolne(org->getX(), org->getY())) {
        grid[org->getY() * rozX + org->getX()] = org;
    }
}

void Swiat::wykonajTure() {
    std::vector<Organizm*> aktywneOrganizmy;
    for (auto org : grid) {
        if (org != nullptr && org->getCzyZyje()) {
            aktywneOrganizmy.push_back(org);
            org->postarz();
        }
    }

    std::sort(aktywneOrganizmy.begin(), aktywneOrganizmy.end(), 
        [](Organizm* a, Organizm* b) {
            if (a->getInicjatywa() == b->getInicjatywa()) return a->getWiek() > b->getWiek();
            return a->getInicjatywa() > b->getInicjatywa();
        }
    );

    for (Organizm* org : aktywneOrganizmy) {
        if (org->getCzyZyje()) org->akcja();
    }

    for (Organizm* trup : trupy) {
        delete trup; 
    }
    trupy.clear();
}

void Swiat::rysujSwiat() {
    system("clear"); 
    
    std::cout << "Patryk Trzebiński\n"; 

    for (int y = 0; y < rozY; ++y) {
        for (int x = 0; x < rozX; ++x) {
            Organizm* org = get_organizm(x, y);
            if (org != nullptr && org->getCzyZyje()) org->rysowanie();
            else std::cout << '.';
        }
        std::cout << '\n';
    }

    std::cout << "\n--- Dziennik Zdarzen ---\n";
    if (dziennik.empty()) std::cout << "Nic sie nie wydarzylo.\n";
    for (const auto& log : dziennik) {
        std::cout << "- " << log << "\n";
    }
    dziennik.clear();
    std::cout << "------------------------\n";
}

Organizm* Swiat::get_organizm(const int x, const int y) {
    if (x >= 0 && x < rozX && y >= 0 && y < rozY) return grid[y * rozX + x];
    return nullptr;
}

bool Swiat::czyWolne(const int x, const int y) {
    return get_organizm(x, y) == nullptr;
}

void Swiat::ruch(Organizm* org, int x_ruch, int y_ruch) {
    grid[org->getY() * rozX + org->getX()] = nullptr;
    grid[y_ruch * rozX + x_ruch] = org;
    org->setX(x_ruch);
    org->setY(y_ruch);
}

void Swiat::zabij(Organizm* org) {
    org->zabij();
    grid[org->getY() * rozX + org->getX()] = nullptr;
    trupy.push_back(org); // Odkładamy wskaźnik na bok, by go później usunąć
}
bool Swiat::znajdzWolnePoleObok(int x, int y, int& noweX, int& noweY) {
    std::vector<std::pair<int,int>> kierunki = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    std::random_device rd; std::mt19937 g(rd());
    std::shuffle(kierunki.begin(), kierunki.end(), g);
    
    for(auto const& k : kierunki) {
        int testX = x + k.first;
        int testY = y + k.second;
        if(testX >= 0 && testX < rozX && testY >= 0 && testY < rozY) {
            if(czyWolne(testX, testY)) {
                noweX = testX;
                noweY = testY;
                return true;
            }
        }
    }
    return false; // Brak miejsca
}

void Swiat::zapiszSwiat(const std::string& nazwaPliku) {
    std::ofstream plik(nazwaPliku);
    if (plik.is_open()) {
        plik << rozX << " " << rozY << "\n"; // Najpierw zapisujemy wymiary planszy
        for (Organizm* org : grid) {
            if (org != nullptr && org->getCzyZyje()) {
                plik << org->doZapisu() << "\n";
            }
        }
        plik.close();
        dodajLog("--- Gra zostala pomyslnie zapisana! ---");
    }
}

void Swiat::wczytajSwiat(const std::string& nazwaPliku) {
    std::ifstream plik(nazwaPliku);
    if (!plik.is_open()) {
        dodajLog("--- BLAD: Nie znaleziono pliku zapisu! ---");
        return;
    }

    // 1. Czyszczenie starego świata
    for (int i = 0; i < grid.size(); i++) {
        if (grid[i] != nullptr) {
            delete grid[i];
            grid[i] = nullptr;
        }
    }
    trupy.clear();
    dziennik.clear();

    // 2. Wczytywanie wymiarów i alokacja nowej mapy
    int nx, ny;
    plik >> nx >> ny;
    rozX = nx; rozY = ny;
    grid.resize(rozX * rozY, nullptr);

    // 3. Wczytywanie organizmów
    char typ;
    int x, y, sila, wiek, czasUmi;
    
    while (plik >> typ >> x >> y >> sila >> wiek) {
        Organizm* nowy = nullptr;
        
        // Fabryka organizmów
        if (typ == 'W') nowy = new Wilk(this, x, y);
        else if (typ == 'O') nowy = new Owca(this, x, y);
        else if (typ == 'L') nowy = new Lis(this, x, y);
        else if (typ == 'A') nowy = new Antylopa(this, x, y);
        else if (typ == 'Z') nowy = new Zolw(this, x, y);
        else if (typ == 'T') nowy = new Trawa(this, x, y);
        else if (typ == 'M') nowy = new Mlecz(this, x, y);
        else if (typ == 'G') nowy = new Guarana(this, x, y);
        else if (typ == 'J') nowy = new WilczeJagody(this, x, y);
        else if (typ == 'B') nowy = new BarszczSosnowskiego(this, x, y);
        else if (typ == 'C') {
            plik >> czasUmi; 
            Czlowiek* c = new Czlowiek(this, x, y);
            c->setCzasUmiejetnosci(czasUmi);
            nowy = c;
        }

        if (nowy != nullptr) {
            nowy->setSila(sila);
            nowy->setWiek(wiek);
            dodajOrganizm(nowy);
        }
    }
    plik.close();
    dodajLog("--- Gra zostala wczytana pomyslnie! ---");
}

Czlowiek* Swiat::getCzlowiek() {
    for (Organizm* org : grid) {
        if (org != nullptr && org->getTyp() == 'C') {
            return dynamic_cast<Czlowiek*>(org);
        }
    }
    return nullptr; // Zwraca nullptr, jeśli człowiek nie żyje
}