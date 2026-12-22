#include "Game.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {
    bool intersectsCircleRect(float cx, float cy, float radius, const sf::FloatRect& rect) {
        const float closestX = std::clamp(cx, rect.position.x, rect.position.x + rect.size.x);
        const float closestY = std::clamp(cy, rect.position.y, rect.position.y + rect.size.y);
        const float dx = cx - closestX;
        const float dy = cy - closestY;
        return (dx * dx + dy * dy) <= (radius * radius);
    }
} // namespace

Game::Game()
    : m_player(
        static_cast<float>(WIDTH) * 0.5f,
        static_cast<float>(HEIGHT) - 45.f,
        90.f,
        20.f,
        320.f) {
    reset();
}

void Game::reset() {
    m_player.setPosition({ static_cast<float>(WIDTH) * 0.5f, static_cast<float>(HEIGHT) - 45.f });
    m_bullets.clear();
    m_shootCooldown = 0.f;
    m_enemyDir = 1.f;
    m_enemySpeed = 45.f;
    m_score = 0;
    m_lives = 3;
    m_level = 1;
    m_victory = false;
    spawnEnemies();
}

void Game::spawnEnemies() {
    m_enemies.clear();
    m_enemyDir = 1.f;
    m_enemySpeed = 45.f + static_cast<float>(m_level - 1) * 20.f;

    const float totalW = COLS * ENEMY_W + (COLS - 1) * ENEMY_GAP;
    const float startX = (static_cast<float>(WIDTH) - totalW) * 0.5f;
    const float startY = 60.f;

    for (int r = 0; r < ROWS; ++r) {
        int hp = 1;
        if (m_level == 2) {
            hp = (r < 2) ? 2 : 1;
        }
        else if (m_level >= 3) {
            if (r == 0) {
                hp = 3;
            }
            else if (r < 3) {
                hp = 2;
            }
            else {
                hp = 1;
            }
        }

        for (int c = 0; c < COLS; ++c) {
            const float x = startX + c * (ENEMY_W + ENEMY_GAP);
            const float y = startY + r * (ENEMY_H + ENEMY_GAP);
            m_enemies.emplace_back(sf::Vector2f{ x, y }, sf::Vector2f{ ENEMY_W, ENEMY_H }, hp);
        }
    }
}

void Game::handleEvent(const sf::Event& event) {
    if (m_victory) {
        return;
    }

    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->scancode == sf::Keyboard::Scancode::Space && m_shootCooldown <= 0.f) {
            const float px = m_player.getX();
            const float py = m_player.getY() - m_player.getWysokosc() * 0.5f - 8.f;
            m_bullets.emplace_back(px, py, -7.f, 5.f, true);
            m_shootCooldown = 0.25f;
        }
    }
}

void Game::update(sf::Time dt) {
    if (m_victory) {
        return;
    }

    const float seconds = dt.asSeconds();
    if (m_shootCooldown > 0.f) {
        m_shootCooldown = std::max(0.f, m_shootCooldown - seconds);
    }

    float moveDir = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A)) {
        moveDir -= 1.f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D)) {
        moveDir += 1.f;
    }
    m_player.moveBy(moveDir * 320.f * seconds);
    m_player.clampToBounds(static_cast<float>(WIDTH));

    bool hitEdge = false;
    for (auto& enemy : m_enemies) {
        enemy.move({ m_enemyDir * m_enemySpeed * seconds, 0.f });
        const auto pos = enemy.getPosition();
        if (pos.x <= 10.f || pos.x + ENEMY_W >= static_cast<float>(WIDTH) - 10.f) {
            hitEdge = true;
        }
    }

    if (hitEdge) {
        m_enemyDir *= -1.f;
        for (auto& enemy : m_enemies) {
            enemy.move({ 0.f, 18.f });
        }
    }

    for (auto& bullet : m_bullets) {
        bullet.update();
    }

    std::vector<bool> bulletUsed(m_bullets.size(), false);
    for (std::size_t i = 0; i < m_bullets.size(); ++i) {
        if (!m_bullets[i].isFromPlayer()) {
            continue;
        }
        const float bx = m_bullets[i].getX();
        const float by = m_bullets[i].getY();
        const float br = m_bullets[i].getRadius();

        for (auto& enemy : m_enemies) {
            if (enemy.isDestroyed()) {
                continue;
            }
            if (intersectsCircleRect(bx, by, br, enemy.getGlobalBounds())) {
                bulletUsed[i] = true;
                enemy.trafienie();
                if (enemy.isDestroyed()) {
                    m_score += 100;
                }
                break;
            }
        }
    }

    std::vector<Bullet> remainingBullets;
    remainingBullets.reserve(m_bullets.size());
    for (std::size_t i = 0; i < m_bullets.size(); ++i) {
        if (!bulletUsed[i] && m_bullets[i].getY() >= -30.f &&
            m_bullets[i].getY() <= static_cast<float>(HEIGHT) + 30.f) {
            remainingBullets.push_back(m_bullets[i]);
        }
    }
    m_bullets = std::move(remainingBullets);

    m_enemies.erase(
        std::remove_if(m_enemies.begin(), m_enemies.end(),
            [](const Enemy& e) { return e.isDestroyed(); }),
        m_enemies.end());

    if (m_enemies.empty()) {
        if (m_level < MAX_LEVEL) {
            ++m_level;
            m_bullets.clear();
            spawnEnemies();
        }
        else {
            m_bullets.clear();
            m_victory = true;
        }
    }
}

void Game::render(sf::RenderTarget& target) const {
    m_player.draw(target);
    for (const auto& enemy : m_enemies) {
        enemy.draw(target);
    }
    for (const auto& bullet : m_bullets) {
        bullet.draw(target);
    }
}

bool Game::saveGame(const std::string& path) const {
    GameState state;
    state.playerX = m_player.getX();
    state.playerY = m_player.getY();
    state.lives = m_lives;
    state.score = m_score;
    state.level = m_level;
    state.victory = m_victory;
    state.enemyDir = m_enemyDir;
    state.enemySpeed = m_enemySpeed;

    state.enemies.reserve(m_enemies.size());
    for (const auto& enemy : m_enemies) {
        const auto pos = enemy.getPosition();
        state.enemies.push_back({ pos.x, pos.y, enemy.isDestroyed() ? 0 : 1 });
    }

    state.bullets.reserve(m_bullets.size());
    for (const auto& bullet : m_bullets) {
        state.bullets.push_back({ bullet.getX(), bullet.getY(), bullet.getVy() });
    }

    return state.saveToFile(path);
}

bool Game::loadGame(const std::string& path) {
    GameState state;
    if (!state.loadFromFile(path)) {
        return false;
    }

    m_player.setPosition({ state.playerX, state.playerY });
    m_lives = state.lives;
    m_score = state.score;
    m_level = std::clamp(state.level, 1, MAX_LEVEL);
    m_victory = state.victory;
    m_enemyDir = state.enemyDir;
    m_enemySpeed = state.enemySpeed;

    m_enemies.clear();
    m_enemies.reserve(state.enemies.size());
    for (const auto& e : state.enemies) {
        m_enemies.emplace_back(sf::Vector2f{ e.x, e.y }, sf::Vector2f{ ENEMY_W, ENEMY_H }, std::max(1, e.hp));
    }

    m_bullets.clear();
    m_bullets.reserve(state.bullets.size());
    for (const auto& b : state.bullets) {
        m_bullets.emplace_back(b.x, b.y, b.vy, 5.f, b.vy < 0.f);
    }

    return true;
}