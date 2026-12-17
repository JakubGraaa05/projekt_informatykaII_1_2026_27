/*
Temat projektu: Gra zręcznościowa typu Arkanoid

Zakres indywidualny: Gra zręcznościowa typu Arkanoid na planszy z paletką sterowaną w poziomie przez jednego gracza, odbijającą się piłką oraz siatką zniszczalnych bloków o różnej wytrzymałości. Trafianie i rozbijanie bloków daje punkty, a spadnięcie piłki pod paletkę powoduje koniec gry.
*/
#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "menu.h"
#include "Game.h"
#include "gamestate.h"
#include <fstream>
#include <string>

enum class AppState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({640, 480}), "Arkanoid");
    Menu menu(window.getSize().x, window.getSize().y);
    Game game; 
    AppState currentState = AppState::Menu;
    window.setFramerateLimit(60);
    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        std::cout << "Nie udalo sie zaladowac arial.ttf!" << std::endl;
    }
    sf::Text wynikiText(font);
    wynikiText.setCharacterSize(24);
    wynikiText.setFillColor(sf::Color::White);
    wynikiText.setPosition({100.f, 80.f});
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
                if (keyPressed->scancode == sf::Keyboard::Scancode::F5) {
                    GameState state;
                    state.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                    if (state.saveToFile("savegame.txt")) {
                        std::cout << "Gra zapisana!" << std::endl;
                    }
                }
                if (currentState == AppState::Menu) {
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
                        game = Game();
                        currentState = AppState::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1) {
                        GameState state;
                        if (state.loadFromFile("savegame.txt")) {
                            state.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                            currentState = AppState::Playing;
                        } else {
                            std::cout << "Blad wczytywania gry!" << std::endl;
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2) {
                        std::ifstream plikWyniki("wyniki.txt");
                        std::string linia;
                        std::string lista = "Ostatnie wyniki:\n\n";
                        int nr = 1;
                        while (plikWyniki >> linia) {
                            lista += std::to_string(nr) + ". " + linia + " pkt\n";
                            nr++;
                        }
                    if (nr == 1) {
                        lista += "(Brak zapisanych wynikow)\n";
                    }
                    wynikiText.setString(lista);
                    currentState = AppState::Scores;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 3) {
                        currentState = AppState::Exiting;
                    }
                } else if (currentState == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                } else if (currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Exiting) {
            window.close();
        }

        if (currentState == AppState::Playing) {
            game.update(sf::Time::Zero); //Aktualizacja stanu gry (ruch paletki, piłki, kolizje)
        }

        //wyczysc obszar rysowania
        window.clear();

        if (currentState == AppState::Menu) {
            menu.draw(window);
        } else if (currentState == AppState::Playing) {
            game.render(window);
        } else if (currentState == AppState::Scores) {
            window.draw(wynikiText);
        }
        //ostatnia czynnosc - wyswietl okno wraz zawartoscia
        window.display();
    }
    return 0;
}