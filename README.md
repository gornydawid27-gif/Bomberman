# Bomberman (C++ / SFML 3)

Prosta gra zręcznościowa inspirowana klasycznym **Bombermanem**, napisana w języku C++ (standard C++17) z wykorzystaniem biblioteki graficznej **SFML 3.1.0** oraz systemu budowania **CMake**.

## Zasady gry i sterowanie

Celem gry jest wyeliminowanie wszystkich przeciwników na planszy za pomocą bomb, unikając kontaktu z wrogami oraz wybuchu własnej bomby.

| Klawisz | Akcja |
| --- | --- |
| `Strzałki` (`↑`, `↓`, `←`, `→`) | Poruszanie postacią / nawigacja w menu |
| `Spacja` | Postawienie bomby |
| `Enter` | Zatwierdzenie opcji w menu / powrót do menu z ekranu końcowego |

## Struktura projektu i klasy

Kod źródłowy znajduje się w katalogu `src/`:

- **`Game`** (`Game.h`, `Game.cpp`) – główna pętla gry (`handleEvents`, `update`, `draw`), zarządzanie stanami (`Menu`, `Playing`, `Won`, `Lost`), resetowanie rozgrywki oraz obsługa interakcji między obiektami.
- **`Board`** (`Board.h`, `Board.cpp`) – siatka kafelków planszy, wczytywanie i resetowanie układu, rysowanie planszy oraz sprawdzanie kolizji (`isWalkable`, `canOccupy`, `destroyTile`).
- **`Tile`** (`Tile.h`, `Tile.cpp`) – pojedyncze pole planszy (ściana niezniszczalna, blok zniszczalny lub trawa).
- **`Character`** (`Character.h`, `Character.cpp`) – abstrakcyjna klasa bazowa dla postaci na planszy (wspólna obsługa pozycji, hitboxów, rysowania i ruchu z kolizjami).
- **`Player`** (`Player.h`, `Player.cpp`) – klasa gracza dziedzicząca po `Character`, sterowana klawiaturą.
- **`Enemy`** (`Enemy.h`, `Enemy.cpp`) – klasa przeciwnika dziedzicząca po `Character`, poruszająca się autonomicznie po planszy.
- **`Bomb`** (`Bomb.h`, `Bomb.cpp`) – obsługa cyklu życia bomby (lont, wybuch, niszczenie bloków, wyznaczanie pól objętych falą uderzeniową, znikanie).
- **`MainMenu`** (`MainMenu.h`, `MainMenu.cpp`) – menu główne gry
- **`Endscreen`** (`Endscreen.h`, `Endscreen.cpp`) – ekran końca gry 
- **`tests.cpp`** – zestaw prostych testów jednostkowych sprawdzających w izolacji klasy `Tile`, `Board`, `Player`, `Enemy` oraz `Bomb`.

## Wymagania

- Kompilator C++ ze wsparciem C++17 (np. GCC / MinGW, Clang lub MSVC)
- **CMake 3.28+**
- Połączenie z internetem przy pierwszym budowaniu

## Budowanie i uruchamianie

### Z linii poleceń

```bash
cmake -B build
cmake --build build
```

Uruchomienie gry (z katalogu `build/bin`, aby gra miała dostęp do folderu `assets/`):

```bash
# Windows
.\build\bin\main.exe

# Linux / macOS
./build/bin/main
```

### Uruchamianie testów

```bash
ctest --test-dir build --output-on-failure
```

lub bezpośrednio plik wykonywalny `tests`
