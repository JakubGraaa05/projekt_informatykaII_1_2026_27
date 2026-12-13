/*
Temat projektu: Gra zręcznościowa typu Arkanoid

Zakres indywidualny: Gra zręcznościowa typu Arkanoid na planszy z paletką sterowaną w poziomie przez jednego gracza, odbijającą się piłką oraz siatką zniszczalnych bloków o różnej wytrzymałości. Trafianie i rozbijanie bloków daje punkty, a spadnięcie piłki pod paletkę powoduje koniec gry.
*/
#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "menu.h"
#include "Game.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({640, 480}), "Arkanoid");
    Menu menu(window.getSize().x, window.getSize().y);
    Game game; // Załaduje bloki, paletkę itp.
    GameState currentState = GameState::Menu;
    window.setFramerateLimit(60);


    // petla wieczna - dopoki okno jest otwarte
    while (window.isOpen()) {

        // w kazdej iteracji petli sprawdzaj zdarzenia
        while (const std::optional event = window.pollEvent()) {
            //jezeli odebrano zdarzenie "Closed" zamknij okno
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            //jezeli nacisnieto jakikolwiek przycisk
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameState::Menu) {
                    //obsluga menu z poziomu klawiszy (strzalki)
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        myDelay(250);
                        menu.przesunG();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        myDelay(250);
                        menu.przesunD();
                    }
                    // uruchamianie procedur na skutek wyboru menu (wybor poziomu menu to ENTER)
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0) {
                        currentState = GameState::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1) {
                        currentState = GameState::Scores;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2) {
                        currentState = GameState::Exiting;
                    }
                } else if (currentState == GameState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = GameState::Menu;
                    }
                } else if (currentState == GameState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        currentState = GameState::Menu;
                    }
                }
            }
        }

        if (currentState == GameState::Exiting) {
            window.close();
        }

        if (currentState == GameState::Playing) {
            game.update(sf::Time::Zero); // Aktualizacja stanu gry (ruch paletki, piłki, kolizje)
        }

        // wyczysc obszar rysowania
        window.clear();

        if (currentState == GameState::Menu) {
            menu.draw(window);
        } else if (currentState == GameState::Playing) {
            game.render(window);
        }

        // ostatnia czynnosc - wyswietl okno wraz zawartoscia
        window.display();
    }
    return 0;
}