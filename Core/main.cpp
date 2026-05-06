#include <iostream>
#include "Swiat.hpp"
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

int main() {
    srand(time(NULL)); 
    int rozX, rozY; 
    std::cin>>rozX>>rozY;
    Swiat swiat(rozX, rozY);

    swiat.dodajOrganizm(new Wilk(&swiat, 1, 1));
    swiat.dodajOrganizm(new Owca(&swiat, 2, 2));
    swiat.dodajOrganizm(new Lis(&swiat, 2, 3));
    swiat.dodajOrganizm(new Zolw(&swiat, 1, 2));
    swiat.dodajOrganizm(new Antylopa(&swiat, 3, 3));
    
    swiat.dodajOrganizm(new Trawa(&swiat, 2, 1));
    swiat.dodajOrganizm(new Mlecz(&swiat, 4, 3));
    swiat.dodajOrganizm(new Guarana(&swiat, 1, 5));
    swiat.dodajOrganizm(new WilczeJagody(&swiat, 2, 4));
    swiat.dodajOrganizm(new BarszczSosnowskiego(&swiat, 5, 5));

    Czlowiek* gracz = new Czlowiek(&swiat, 3, 4);
    swiat.dodajOrganizm(gracz);

char input;
    do {
        swiat.rysujSwiat();
        std::cout << "\nSterowanie: w(gora), s(dol), a(lewo), d(prawo), r(Tarcza), z(Zapisz), l(Wczytaj), q(wyjscie)\nWybor: ";
        std::cin >> input;

        if (input == 'z') {
            swiat.zapiszSwiat("save.txt");
            continue; // Pomijamy turę, tylko zapis
        } 
        else if (input == 'l') {
            swiat.wczytajSwiat("save.txt");
            gracz = swiat.getCzlowiek(); 
            continue;
        }

        if (input == 'r' && gracz != nullptr) {
            gracz->aktywujUmiejetnosc();
            continue; 
        }

        // --- RUCH ---
        if (gracz != nullptr) {
            if (input == 'w') gracz->setKierunek(0);
            else if (input == 's') gracz->setKierunek(1);
            else if (input == 'a') gracz->setKierunek(2);
            else if (input == 'd') gracz->setKierunek(3);
        }

        if (input != 'q') {
            swiat.wykonajTure();
        }
    } while (input != 'q');

    return 0;
}
// g++ Core/*.cpp -I Core -o symulator -std=c++17