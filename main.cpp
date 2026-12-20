/*
Temat projektu: Gra zręcznościowa typu Arkanoid

Zakres indywidualny: Gra zręcznościowa typu Arkanoid na planszy z paletką sterowaną w poziomie przez jednego gracza, odbijającą się piłką oraz siatką zniszczalnych bloków o różnej wytrzymałości. Trafianie i rozbijanie bloków daje punkty, a spadnięcie piłki pod paletkę powoduje koniec gry.

Tryby i opcje:
- Nowa gra: standardowy tryb (3 życia gracza, bloki o wytrzymałości 1-3, piłka czeka na paletce do wciśnięcia spacji)
- Nowa Gra(HARDCORE): tryb trudny z 1 życiem, zmienionym tłem i kolorem bloków; spadnięcie piłki natychmiastowy powrót do menu
- Wczytaj gre: odtwarza zapisany stan (pozycja paletki, piłki oraz bloków z HP) z pliku savegame.txt
- Ostatnie wyniki: wyświetla listę zapisanych wyników z wyniki.txt, z powrotem do menu (ESC) oraz czyszczeniem pliku (c)
- Wyjście: zamyka okno i kończy program.

Sterowanie:
- A / D lub strzałki lewo / prawo: ruch paletki
- Spacja: wystrzelenie piłki z paletki
- F5: zapis stanu gry do savegame.txt
- Strzałki góra / dół + Enter: nawigacja i wybór w menu
- ESC: powrót do menu
- c: wyczyszczenie wyników na ekranie wyników
*/
#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "menu.h"
#include "Game.h"
#include "gamestate.h"
#include <fstream>
#include <string>

enum class AppState { Menu, Playing, Hardcore, Scores, Exiting };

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
    sf::Text Punkty(font);
    Punkty.setCharacterSize(20);
    Punkty.setStyle(sf::Text::Bold);
    Punkty.setFillColor(sf::Color(250, 250, 250));
    Punkty.setPosition({14.f, 10.f});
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
                        menu.przesunG();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.przesunD();
                    }
                    // uruchamianie procedur na skutek wyboru menu (wybor poziomu menu to ENTER)
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0) {
                        game = Game();
                        currentState = AppState::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1) {
                        game = Game(true);
                        currentState = AppState::Hardcore;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2) {
                        GameState state;
                        if (state.loadFromFile("savegame.txt")) {
                            state.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                            currentState = AppState::Playing;
                        } else {
                            std::cout << "Blad wczytywania gry!" << std::endl;
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 3) {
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
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 4) {
                        currentState = AppState::Exiting;
                    }
                } else if (currentState == AppState::Playing || currentState == AppState::Hardcore) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                } else if (currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::C) {
                        std::ofstream plikWyniki("wyniki.txt", std::ios::trunc);
                        wynikiText.setString("Ostatnie wyniki:\n\n(Brak zapisanych wynikow)\n\nESC - powrot do menu\nC - wyczysc wyniki");
                    }
                }
            }
        }

        if (currentState == AppState::Exiting) {
            window.close();
        }

        if (currentState == AppState::Playing || currentState == AppState::Hardcore) {
            game.update(sf::Time::Zero); //Aktualizacja stanu gry (ruch paletki, piłki, kolizje)
            if (game.czyPorazka() || game.czyWszystkieZbite()) {
                currentState = AppState::Menu;
            }
        }

        //wyczysc obszar rysowania
        window.clear();

        if (currentState == AppState::Menu) {
            menu.draw(window);
        } else if (currentState == AppState::Playing || currentState == AppState::Hardcore) {
            game.render(window);
            Punkty.setString("PKT: " + std::to_string(game.getPunkty()));
            window.draw(Punkty);
        } else if (currentState == AppState::Scores) {
            window.draw(wynikiText);
        }
        //ostatnia czynnosc - wyswietl okno wraz zawartoscia
        window.display();
    }
    return 0;
}