/*
Temat projektu: Gra zręcznościowa typu Arkanoid

Zakres indywidualny: Gra zręcznościowa typu Arkanoid na planszy z paletką sterowaną w poziomie przez jednego gracza, odbijającą się piłką oraz siatką zniszczalnych bloków o różnej wytrzymałości. Trafianie i rozbijanie bloków daje punkty, a spadnięcie piłki pod paletkę powoduje koniec gry.
*/
#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <cmath>
#include <array>
#include <vector>
#include <algorithm>
#include "stone.h"
#include "paletka.h"
#include "pilka.h"

int main(){
    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = 105.f;
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned int>(WIDTH), static_cast<unsigned int>(HEIGHT)}), "Arkanoid test");
    window.setFramerateLimit(60);

    for (int y=0;y<ILOSC_WIERSZY;y++) {
        for (int x=0;x<ILOSC_KOLUMN;x++) {
            sf::Vector2f pos(x * (ROZMIAR_BLOKU_X + 2.f), 50.f + y * (ROZMIAR_BLOKU_Y + 2.f));
            sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            bloki.emplace_back(pos, size, L);
        }
    }

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            pal.przesunLewo();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            pal.przesunPrawo();
        }
        pal.ograniczRuch(WIDTH);
        
        pilka.przesun();
        pilka.kolizjaSciana(WIDTH, HEIGHT);

        if (pilka.kolizjaPaletka(pal)) {
            std::cout << "HIT PADDLE!\n";
        }

        bool uderzonoBlok = false;
        for (auto& blok : bloki) {
            if (pilka.kolizjaBlok(blok)) {
                uderzonoBlok = true;
                break;
            }
        }

        if (uderzonoBlok) {
            bloki.erase(
                std::remove_if(bloki.begin(), bloki.end(),
                    [](const Stone& s) { return s.isDestroyed(); }),
                bloki.end()
            );
        }

        if (pilka.gety() - pilka.getPromien() > HEIGHT) { 
            std::cout << "MISS! KONIEC GRY\n"; 
            window.close();
        }

        window.clear(sf::Color(20, 20, 30));

        for (const auto& blok : bloki) {
            blok.draw(window);
        }
        pal.draw(window);
        pilka.draw(window); 
        window.display();
    }
    return 0;
}