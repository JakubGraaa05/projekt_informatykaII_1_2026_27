#pragma once
#include <SFML/Graphics.hpp>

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
    float getx() const {return x;}
    float gety() const {return y;}
    float getSzerokosc() {return szerokosc;}
    float getWysokosc() {return wysokosc;}
    void setPosition(sf::Vector2f pos);
};