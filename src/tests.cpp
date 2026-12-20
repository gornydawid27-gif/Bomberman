//
// Proste testy jednostkowe klas gry Bomberman.
//

#include <cassert>
#include <chrono>
#include <iostream>
#include <thread>

#include "Board.h"
#include "Bomb.h"
#include "Enemy.h"
#include "Player.h"
#include "Tile.h"

void testTile()
{
    // Ściana: nieprzechodnia i niezniszczalna.
    Tile wall(false, false, {50.f, 50.f});
    assert(!wall.is_walkable());
    assert(!wall.is_destructible());

    // Blok zniszczalny: na początku nieprzechodni, po zniszczeniu przechodni.
    Tile block(false, true, {50.f, 50.f});
    assert(!block.is_walkable());
    assert(block.is_destructible());

    block.destroy();
    assert(block.is_walkable());
    assert(!block.is_destructible());

    // Trawa: od początku przechodnia i niezniszczalna.
    Tile grass(true, false, {50.f, 50.f});
    assert(grass.is_walkable());
    assert(!grass.is_destructible());

    std::cout << "testTile: OK\n";
}

void testBoard()
{
    Board board(15, 9);

    // Sprawdzamy kilka pól z domyślnego układu planszy.
    assert(!board.isWalkable(0, 0));       // ściana na rogu
    assert(!board.isDestructible(0, 0));

    assert(board.isWalkable(1, 1));        // trawa
    assert(!board.isDestructible(1, 1));

    assert(!board.isWalkable(3, 1));       // blok zniszczalny ('B')
    assert(board.isDestructible(3, 1));

    // Pola poza planszą powinny być traktowane jako nieprzechodnie.
    assert(!board.isWalkable(-1, 0));
    assert(!board.isWalkable(15, 9));
    assert(!board.isDestructible(-1, -1));

    // Niszczenie bloku i reset planszy.
    board.destroyTile(3, 1);
    assert(board.isWalkable(3, 1));
    assert(!board.isDestructible(3, 1));

    board.resetBoard();
    assert(!board.isWalkable(3, 1));
    assert(board.isDestructible(3, 1));

    // Sprawdzanie kolizji prostokąta z planszą (canOccupy).
    const float tw = board.getTileWidth();
    const float th = board.getTileHeight();

    sf::FloatRect onGrass{{tw * 1.2f, th * 1.2f}, {10.f, 10.f}};
    sf::FloatRect onWall{{10.f, 10.f}, {10.f, 10.f}};
    sf::FloatRect outside{{-20.f, 10.f}, {10.f, 10.f}};

    assert(board.canOccupy(onGrass));
    assert(!board.canOccupy(onWall));
    assert(!board.canOccupy(outside));

    std::cout << "testBoard: OK\n";
}

void testPlayer()
{
    Player player(10.f);

    // Pozycja startowa i rozmiar hitboxa (2 * halfSize).
    assert(player.getPosition().x == 120.f);
    assert(player.getPosition().y == 360.f);
    assert(player.getBounds().size.x == 20.f);
    assert(player.getBounds().size.y == 20.f);

    // Zmiana pozycji i reset z powrotem na start.
    player.setPosition({300.f, 200.f});
    assert(player.getPosition().x == 300.f);
    assert(player.getPosition().y == 200.f);

    player.reset();
    assert(player.getPosition().x == 120.f);
    assert(player.getPosition().y == 360.f);

    std::cout << "testPlayer: OK\n";
}

void testEnemy()
{
    Board board(15, 9);
    sf::Vector2f startPos{1.5f * board.getTileWidth(), 1.5f * board.getTileHeight()};
    Enemy enemy(10.f, startPos, 2.f);

    // Po serii ruchów wróg nie powinien wejść w ścianę ani wyjść poza planszę.
    for (int i = 0; i < 30; ++i)
    {
        enemy.move(board);
        assert(board.canOccupy(enemy.getBounds()));
    }

    std::cout << "testEnemy: OK\n";
}

void testBomb()
{
    Board board(15, 9);

    // Stawiamy bombę na trawie (2, 1), obok zniszczalnego bloku (3, 1) i ściany (2, 0).
    sf::Vector2f bombPos{
        2.5f * board.getTileWidth(),
        1.5f * board.getTileHeight()
    };
    Bomb bomb(bombPos, {20.f, 20.f});

    // Stan początkowy tuż po postawieniu.
    assert(bomb.isArmed());
    assert(!bomb.isExploded());
    assert(!bomb.isToDisappear());

    bomb.update(board);
    assert(bomb.isArmed());
    assert(!bomb.isExploded());

    // Czekamy na wybuch (lont trwa 2.5 s).
    std::this_thread::sleep_for(std::chrono::milliseconds(2600));
    bomb.update(board);

    assert(!bomb.isArmed());
    assert(bomb.isExploded());
    assert(!bomb.isToDisappear());
    assert(!bomb.getAffectedTiles().empty());

    // Blok zniszczalny obok bomby powinien zostać zniszczony, a ściana pozostać.
    assert(board.isWalkable(3, 1));
    assert(!board.isDestructible(3, 1));
    assert(!board.isWalkable(2, 0));

    // Po 3.5 s od postawienia bomba powinna zniknąć.
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    bomb.update(board);

    assert(bomb.isToDisappear());
    assert(!bomb.isExploded());

    std::cout << "testBomb: OK\n";
}

int main()
{
    testTile();
    testBoard();
    testPlayer();
    testEnemy();
    testBomb();

    std::cout << "Wszystkie testy przeszly pomyslnie!\n";
    return 0;
}
