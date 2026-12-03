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
#include "stone.h"

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float vx;
    sf::RectangleShape shape;

public:
    Paletka(float sx, float sy, float sszerokosc, float swysokosc, float svx);
    void przesunLewo();
    void przesunPrawo();
    void ograniczRuch(float width);
    void draw(sf::RenderTarget& target);
    float getx() {return x;}
    float gety() {return y;}
    float getSzerokosc() {return szerokosc;}
    float getWysokosc() {return wysokosc;}
};

Paletka::Paletka(float sx, float sy, float sszerokosc, float swysokosc, float svx) {
    x = sx;
    y = sy;
    szerokosc = sszerokosc;
    wysokosc = swysokosc;
    vx = svx;
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc/2.f, wysokosc/2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Red);
}

void Paletka::przesunLewo() {
    x = x - vx;
    shape.setPosition({x, y});
}

void Paletka::przesunPrawo() {
    x = x + vx;
    shape.setPosition({x, y});
}

void Paletka::ograniczRuch(float width) {
    float polowa = szerokosc/2.f;
    if (getx() - polowa < 0.f) {
        x = polowa;
    }
    if (getx() + polowa > width) {
        x = width - polowa;
    }
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float r;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float svx, float svy, float sr);
    void przesun();
    void odbijX();
    void odbijY();
    void kolizjaSciana(float width, float height);
    bool kolizjaPaletka(Paletka& p);
    void draw(sf::RenderTarget& target);
    float getx() {return x;}
    float gety() {return y;}
    float getvx() {return vx;}
    float getvy() {return vy;}
    float getPromien() {return r;}
};

Pilka::Pilka(float sx, float sy, float svx, float svy, float sr) {
    x = sx;
    y = sy;
    vx = svx;
    vy = svy;
    r = sr;
    shape.setRadius(r);
    shape.setOrigin({r, r});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::przesun() {
    x = x + vx;
    y = y + vy;
    shape.setPosition({x, y});
}

void Pilka::odbijX() {
    vx = -vx;
}

void Pilka::odbijY() {
    vy = -vy;
}

void Pilka::kolizjaSciana(float width, float height) {
    (void)height;
    if (getx() - r <= 0.f) {
        odbijX();
        shape.setPosition({x, y});
      //  std::cout << "Odbicie: LEWA SCIANA\n";
    } else if (getx() + r >= width) {
        odbijX();
        shape.setPosition({x, y});
      //  std::cout << "Odbicie: PRAWA SCIANA\n";
    }
    if (gety() - r <= 0.f) {
        odbijY();
        shape.setPosition({x, y});
     //   std::cout << "Odbicie: GORNA SCIANA\n";
    }
}

bool Pilka::kolizjaPaletka(Paletka& p) {
    float palLewa = p.getx() - p.getSzerokosc()/2.f;
    float palPrawa = p.getx() + p.getSzerokosc()/2.f;
    float palGora = p.gety() - p.getWysokosc()/2.f;

    bool nadPaletkaX = (getx() + r >= palLewa) && (getx() - r <= palPrawa);
    bool dotykaGory = (gety() + r >= palGora) && (gety() - r < palGora) && (vy > 0.f);

    if (nadPaletkaX && dotykaGory) {
        vy = -std::abs(vy);
        shape.setPosition({x, y});
        return true;
    }
    return false;
}

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

int main(){
    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = 105.f;
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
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