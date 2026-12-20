# Arkanoid (C++ / SFML)

- Gra zręcznościowa typu Arkanoid z paletką sterowaną w poziomie, odbijającą się piłką i siatką bloków o różnej wytrzymałości.
- Biblioteka: [SFML](https://www.sfml-dev.org/), kompilacja w VS Code (tasks.json).

## Tryby i opcje w menu
- Nowa gra: tryb standardowy (3 życia gracza, bloki o wytrzymałości 1-3, piłka na paletce do wciśnięcia spacji)
- Nowa Gra(HARDCORE): tryb trudny z 1 życiem, zmienionym tłem i kolorem bloków; spadnięcie piłki oznacza porażkę i powrót do menu
- Wczytaj gre: wczytuje zapisany stan gry z pliku savegame.txt
- Ostatnie wyniki: wyświetla wyniki z pliku wyniki.txt (ESC - powrót, c - czyszczenie)
- Wyjście: zamyka okno programu

## Sterowanie
- A / D lub strzałki lewo / prawo: ruch paletki.
- Spacja: wystrzelenie piłki z paletki.
- F5: zapis stanu gry do savegame.txt.
- Strzałki góra / dół + Enter: nawigacja i wybór w menu.
- ESC: powrót do menu.
- c: wyczyszczenie wyników na ekranie wyników.

## Klasy i pliki
- Game (game.h, game.cpp): główna pętla logiki gry, punkty, życia, tryb Hardcore, rysowanie planszy
- Menu (menu.h): obsługa opcji menu i nawigacji
- GameState (gamestate.h, gamestate.cpp): przechwytywanie, zapis i odczyt stanu gry (savegame.txt)
- Paletka (paletka.h, paletka.cpp): ruch i ograniczanie paletki
- Pilka (pilka.h, pilka.cpp): ruch, odbicia i kolizje
- Stone: bloki, ich wytrzymałość i rysowanie
- main.cpp: maszyna stanów (AppState), obsługa okna i klawiszy 

## Pliki danych
- savegame.txt: zapis pozycji paletki, piłki oraz bloków z HP
- wyniki.txt: dopisywane punkty po zakończeniu gry.