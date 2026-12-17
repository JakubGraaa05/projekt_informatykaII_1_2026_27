#include "pilka.h"
#include <cmath>
#include <algorithm>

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
    } else if (getx() + r >= width) {
        odbijX();
        shape.setPosition({x, y});
    }
    if (gety() - r <= 0.f) {
        odbijY();
        shape.setPosition({x, y});
    }
}

bool Pilka::kolizjaPaletka(Paletka& p) {
    float palLewa = p.getx() - p.getSzerokosc() / 2.f;
    float palPrawa = p.getx() + p.getSzerokosc() / 2.f;
    float palGora = p.gety() - p.getWysokosc() / 2.f;

    bool nadPaletkaX = (getx() + r >= palLewa) && (getx() - r <= palPrawa);
    bool dotykaGory = (gety() + r >= palGora) && (gety() - r < palGora) && (vy > 0.f);

    if (nadPaletkaX && dotykaGory) {
        vy = -std::abs(vy);
        shape.setPosition({x, y});
        return true;
    }
    return false;
}

bool Pilka::kolizjaBlok(Stone& blok) {
    if (blok.isDestroyed()) {
        return false;
    }

    sf::Vector2f pos = blok.getPosition();
    sf::Vector2f size = blok.getSize();

    float najblizszyX = std::clamp(x, pos.x, pos.x + size.x);
    float najblizszyY = std::clamp(y, pos.y, pos.y + size.y);

    float dx = x - najblizszyX;
    float dy = y - najblizszyY;

    if ((dx * dx + dy * dy) <= (r * r)) {
        if (std::abs(dx) > std::abs(dy)) {
            odbijX();
        } else {
            odbijY();
        }
        przesun();
        blok.trafienie();
        return true;
    }
    return false;
}

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}