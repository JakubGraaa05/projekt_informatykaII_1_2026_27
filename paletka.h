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
    float getx() {return x;}
    float gety() {return y;}
    float getSzerokosc() {return szerokosc;}
    float getWysokosc() {return wysokosc;}
};