#include "GameState.h"

#include <fstream>

bool GameState::saveToFile(const std::string& path) const {
    std::ofstream out(path);
    if (!out.is_open()) {
        return false;
    }

    out << playerX << ' ' << playerY << ' '
        << lives << ' ' << score << ' '
        << level << ' ' << (victory ? 1 : 0) << ' '
        << enemyDir << ' ' << enemySpeed << '\n';

    out << enemies.size() << '\n';
    for (const auto& e : enemies) {
        out << e.x << ' ' << e.y << ' ' << e.hp << '\n';
    }

    out << bullets.size() << '\n';
    for (const auto& b : bullets) {
        out << b.x << ' ' << b.y << ' ' << b.vy << '\n';
    }

    return out.good();
}

bool GameState::loadFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        return false;
    }

    GameState loaded;
    int victoryInt = 0;
    if (!(in >> loaded.playerX >> loaded.playerY
        >> loaded.lives >> loaded.score
        >> loaded.level >> victoryInt
        >> loaded.enemyDir >> loaded.enemySpeed)) {
        return false;
    }
    loaded.victory = (victoryInt != 0);

    std::size_t enemyCount = 0;
    if (!(in >> enemyCount)) {
        return false;
    }

    loaded.enemies.resize(enemyCount);
    for (std::size_t i = 0; i < enemyCount; ++i) {
        if (!(in >> loaded.enemies[i].x >> loaded.enemies[i].y >> loaded.enemies[i].hp)) {
            return false;
        }
    }

    std::size_t bulletCount = 0;
    if (!(in >> bulletCount)) {
        return false;
    }

    loaded.bullets.resize(bulletCount);
    for (std::size_t i = 0; i < bulletCount; ++i) {
        if (!(in >> loaded.bullets[i].x >> loaded.bullets[i].y >> loaded.bullets[i].vy)) {
            return false;
        }
    }

    *this = loaded;
    return true;
}