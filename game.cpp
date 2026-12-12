#include "Game.h"
#include <iostream>
#include <optional>
#include <algorithm>

const float WIDTH = 640.f;
const float HEIGHT = 480.f;

Game::Game()
    : m_window(sf::VideoMode({static_cast<unsigned int>(WIDTH), static_cast<unsigned int>(HEIGHT)}), "Arkanoid test"),
      m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 300.f, 4.f, 3.f, 8.f)
{
    m_window.setFramerateLimit(60);

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = 105.f;

    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            sf::Vector2f pos(x * (ROZMIAR_BLOKU_X + 2.f), 50.f + y * (ROZMIAR_BLOKU_Y + 2.f));
            sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(pos, size, L);
        }
    }
}

void Game::run() {
    while (m_window.isOpen()) {
        sf::Time dt = m_deltaClock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
    }
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            m_paletka.przesunLewo();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            m_paletka.przesunPrawo();
        }
        m_paletka.ograniczRuch(WIDTH);
        
        m_pilka.przesun();
        m_pilka.kolizjaSciana(WIDTH, HEIGHT);

        if (m_pilka.kolizjaPaletka(m_paletka)) {
            std::cout << "HIT PADDLE!\n";
        }

        bool uderzonoBlok = false;
        for (auto& blok : m_bloki) {
            if (m_pilka.kolizjaBlok(blok)) {
                uderzonoBlok = true;
                break;
            }
        }

        if (uderzonoBlok) {
            m_bloki.erase(
                std::remove_if(m_bloki.begin(), m_bloki.end(),
                    [](const Stone& s) { return s.isDestroyed(); }),
                m_bloki.end()
            );
        }

        if (m_pilka.gety() - m_pilka.getPromien() > HEIGHT) { 
            std::cout << "MISS! KONIEC GRY\n"; 
            m_window.close();
        }
    }
void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));

    for (const auto& blok : m_bloki) {
        blok.draw(m_window);
    }
    m_paletka.draw(m_window);
    m_pilka.draw(m_window);
    m_window.display();
}