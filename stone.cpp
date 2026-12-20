#include "stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color(160, 230, 50),         // L = 1
    sf::Color(15, 185, 130),      // L = 2
    sf::Color(10, 150, 140)         // L = 3
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L), m_jestZniszczony(false)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);
    this->setOutlineThickness(2.f);
    aktualizujKolor();
}

void Stone::trafienie() {
    if (m_jestZniszczony) {
        return;
    }
    m_punktyZycia--;
    aktualizujKolor();
    if (m_punktyZycia <= 0) {
        m_jestZniszczony = true;
    }
}

void Stone::aktualizujKolor() {
    if (m_punktyZycia >= 0 && m_punktyZycia < static_cast<int>(m_colorLUT.size())) {
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

bool Stone::isDestroyed() const {
    return m_jestZniszczony;
}

void Stone::draw(sf::RenderTarget& target) const {
    if (!m_jestZniszczony) {
        target.draw(*this);
    }
}
int Stone::getHP() const {
    return m_punktyZycia;
}
void Stone::ustawKolorHardcore() {
    m_hardcore = true;
    this->setFillColor(sf::Color(220, 38, 38));
}