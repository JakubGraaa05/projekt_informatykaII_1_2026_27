#include "paletka.h"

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
    shape.setOutlineThickness(1.5f);
    shape.setOutlineColor(sf::Color::White);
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

void Paletka::setPosition(sf::Vector2f pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition(pos);
}

