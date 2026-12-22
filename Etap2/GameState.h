#pragma once

#include <string>
#include <vector>

struct EnemySnapshot {
    float x = 0.f;
    float y = 0.f;
    int hp = 1;
};

struct BulletSnapshot {
    float x = 0.f;
    float y = 0.f;
    float vy = 0.f;
};

class GameState {
public:
    float playerX = 0.f;
    float playerY = 0.f;
    int lives = 3;
    int score = 0;
    int level = 1;
    bool victory = false;
    float enemyDir = 1.f;
    float enemySpeed = 45.f;
    std::vector<EnemySnapshot> enemies;
    std::vector<BulletSnapshot> bullets;

    bool saveToFile(const std::string& path) const;
    bool loadFromFile(const std::string& path);
};