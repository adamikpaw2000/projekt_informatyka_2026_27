#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#include "Bullet.h"
#include "Enemy.h"
#include "GameState.h"
#include "Paletka.h"

class Game {
public:
    static constexpr unsigned int WIDTH = 800;
    static constexpr unsigned int HEIGHT = 600;
    static constexpr int ROWS = 5;
    static constexpr int COLS = 10;
    static constexpr float ENEMY_W = 40.f;
    static constexpr float ENEMY_H = 24.f;
    static constexpr float ENEMY_GAP = 12.f;
    static constexpr int MAX_LEVEL = 3;

    Game();

    void reset();
    void handleEvent(const sf::Event& event);
    void update(sf::Time dt);
    void render(sf::RenderTarget& target) const;

    bool saveGame(const std::string& path = "savegame.txt") const;
    bool loadGame(const std::string& path = "savegame.txt");

    const Paletka& getPlayer() const { return m_player; }
    const std::vector<Enemy>& getEnemies() const { return m_enemies; }
    const std::vector<Bullet>& getBullets() const { return m_bullets; }
    int getScore() const { return m_score; }
    int getLives() const { return m_lives; }
    int getLevel() const { return m_level; }
    bool isVictory() const { return m_victory; }

private:
    void spawnEnemies();
    void handleCollisions();

    Paletka m_player;
    std::vector<Enemy> m_enemies;
    std::vector<Bullet> m_bullets;
    float m_shootCooldown = 0.f;
    float m_enemyDir = 1.f;
    float m_enemySpeed = 45.f;
    int m_score = 0;
    int m_lives = 3;
    int m_level = 1;
    bool m_victory = false;
};