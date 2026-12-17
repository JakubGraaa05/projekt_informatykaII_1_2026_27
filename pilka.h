#pragma once
#include <SFML/Graphics.hpp>
#include "paletka.h"
#include "stone.h"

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
    bool kolizjaBlok(Stone& blok);
    void draw(sf::RenderTarget& target);
    float getx() const {return x;}
    float gety() const {return y;}
    float getvx() const {return vx;}
    float getvy() const {return vy;}
    float getPromien() {return r;}
    void reset(sf::Vector2f pos, sf::Vector2f vel);
};
