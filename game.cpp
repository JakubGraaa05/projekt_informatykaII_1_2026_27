#include "Game.h"
#include <iostream>
#include <optional>
#include <algorithm>
#include "gamestate.h"
#include <fstream>

const float WIDTH = 640.f;
const float HEIGHT = 480.f;

Game::Game(bool hardcore)
    : m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 440.f - 10.f - 8.f, 4.f, -3.f, 8.f),
      pilkaNaPaletce(true),
      trybHardcore(hardcore),
      porazka(false),
      zycia(hardcore ? 1 : 3)
{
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
            if (trybHardcore) {
                m_bloki.back().ustawKolorHardcore();
            }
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
        float startX = m_paletka.getx();
        float startY = m_paletka.gety() - m_paletka.getWysokosc() / 2.f - m_pilka.getPromien() - 1.f;
        if (pilkaNaPaletce) {
        m_pilka.reset({startX, startY}, {0.f, 0.f});
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            pilkaNaPaletce = false;
            m_pilka.reset({startX, startY}, {4.f, -3.f});
        }
        return;
    }
        m_pilka.przesun();
        m_pilka.kolizjaSciana(WIDTH, HEIGHT);
        if (m_pilka.kolizjaPaletka(m_paletka)) {
            std::cout << "HIT PADDLE!\n";
        }
        bool zniszczonoBlok = false;
        for (auto& blok : m_bloki) {
            if (m_pilka.kolizjaBlok(blok)) {
                if (blok.isDestroyed()) {
                    punkty += 10;
                    zniszczonoBlok = true;
                    std::cout << "Zniszczono blok! Punkty: " << punkty << "\n";
                }
                break;
            }
        }
        if (zniszczonoBlok) {
            m_bloki.erase(
                std::remove_if(m_bloki.begin(), m_bloki.end(),
                    [](const Stone& s) { return s.isDestroyed(); }),
                m_bloki.end()
            );
        }
        if (m_bloki.empty()) {
            std::cout << "Gratulacje, wygrales! Punkty: " << punkty << "\n";
            std::ofstream plikWyniki("wyniki.txt", std::ios::app);
            if (plikWyniki.is_open()) {
                plikWyniki << punkty << "\n";
            }
            punkty = 0;
        }
        if (m_pilka.gety() - m_pilka.getPromien() > HEIGHT) {
            zycia--;
            std::ofstream plikWyniki("wyniki.txt", std::ios::app);
            if (plikWyniki.is_open()) {
                plikWyniki << punkty << "\n";
            }
            
            if (trybHardcore || zycia <= 0) {
                std::cout << "porazka\n";
                punkty = 0;
                porazka = true;
                return;
            } 
            std::cout << "MISS! Pozostale zycia: " << zycia << "\n";
            punkty = 0;
            pilkaNaPaletce = true;
            m_pilka.reset({m_paletka.getx(), startY}, {0.f, 0.f});
        }
    }
void Game::render(sf::RenderTarget& target) {
    sf::RectangleShape tlo({640.f, 480.f});
    tlo.setFillColor(trybHardcore ? sf::Color(230, 126, 34) : sf::Color::Black);
    target.draw(tlo);
    sf::RectangleShape obramowanie({640.f, 2.f});
    obramowanie.setPosition({0.f, 40.f});
    obramowanie.setFillColor(sf::Color(51, 65, 85));
    target.draw(obramowanie);
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);

}

bool Game::zapiszGre(const std::string& filename) {
    GameState gameState;
    gameState.capture(m_paletka, m_pilka, m_bloki);
    return gameState.saveToFile(filename);
}