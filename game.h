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
    bool pilkaNaPaletce = true;
    int punkty = 0;
    bool trybHardcore = false;
    bool porazka = false;
    int zycia = 3; 
public:
    explicit Game(bool hardcore = false);
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool zapiszGre(const std::string& filename);
    const Paletka& getPaletka() const {return m_paletka;}
    const Pilka& getPilka() const {return m_pilka;}
    const std::vector<Stone>& getBloki() const {return m_bloki; }
    Paletka& getPaletka() {return m_paletka;}
    Pilka& getPilka() {return m_pilka;}
    std::vector<Stone>& getBloki() {return m_bloki;}
    int getPunkty() const {return punkty;}
    bool czyWszystkieZbite() const {return m_bloki.empty();}
    bool czyPorazka() const {return porazka;}
    int getZycia() const {return zycia;}
};

