#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "stone.h"
#include "paletka.h"
#include "pilka.h"

class Game {
private:
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
};

