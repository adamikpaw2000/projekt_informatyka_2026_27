#include "Game.h"
#include <algorithm>

Game::Game()
    : m_player(static_cast<float>(WIDTH) * 0.5f, static_cast<float>(HEIGHT) - 45.f, 90.f, 18.f, 8.f) {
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
    spawnEnemies();
}

void Game::spawnEnemies() {
    m_enemies.clear();
    m_enemies.reserve(static_cast<std::size_t>(ROWS * COLS));

    const float totalGridWidth = COLS * ENEMY_W + (COLS - 1) * ENEMY_GAP;
    const float startX = (static_cast<float>(WIDTH) - totalGridWidth) * 0.5f;

    for (int y = 0; y < ROWS; ++y) {
        const int hp = (y < 1) ? 3 : ((y < 3) ? 2 : 1);
        const float posY = 50.f + static_cast<float>(y) * (ENEMY_H + ENEMY_GAP);

        for (int x = 0; x < COLS; ++x) {
            const float posX = startX + static_cast<float>(x) * (ENEMY_W + ENEMY_GAP);
            m_enemies.emplace_back(sf::Vector2f{ posX, posY }, sf::Vector2f{ ENEMY_W, ENEMY_H }, hp);
        }
    }
}

void Game::handleEvent(const sf::Event& event) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Space && m_shootCooldown <= 0.f) {
            const float bx = m_player.getX();
            const float by = m_player.getY() - m_player.getWysokosc() * 0.5f - 6.f;
            m_bullets.emplace_back(bx, by, -9.f, 5.f, true);
            m_shootCooldown = 0.25f;
        }
    }
}

void Game::update(sf::Time dt) {
    const float seconds = dt.asSeconds();

    if (m_shootCooldown > 0.f) {
        m_shootCooldown -= seconds;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        m_player.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        m_player.moveRight();
    }
    m_player.clampToBounds(static_cast<float>(WIDTH));

    bool hitEdge = false;
    for (auto& enemy : m_enemies) {
        enemy.move({ m_enemyDir * m_enemySpeed * seconds, 0.f });
        const sf::Vector2f pos = enemy.getPosition();
        const sf::Vector2f size = enemy.getSize();
        if (pos.x <= 10.f || pos.x + size.x >= static_cast<float>(WIDTH) - 10.f) {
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

    handleCollisions();

    m_bullets.erase(
        std::remove_if(m_bullets.begin(), m_bullets.end(),
            [](const Bullet& b) {
                return b.getY() < -20.f || b.getY() > static_cast<float>(HEIGHT) + 20.f;
            }),
        m_bullets.end()
    );

    if (m_enemies.empty()) {
        m_enemySpeed += 15.f;
        spawnEnemies();
    }
}

void Game::handleCollisions() {
    for (auto bIt = m_bullets.begin(); bIt != m_bullets.end();) {
        if (!bIt->isFromPlayer()) {
            ++bIt;
            continue;
        }

        const float r = bIt->getRadius();
        const sf::FloatRect bulletBounds(
            { bIt->getX() - r, bIt->getY() - r },
            { r * 2.f, r * 2.f }
        );

        bool hit = false;
        for (auto eIt = m_enemies.begin(); eIt != m_enemies.end();) {
            if (bulletBounds.findIntersection(eIt->getGlobalBounds()).has_value()) {
                eIt->trafienie();
                hit = true;
                if (eIt->isDestroyed()) {
                    m_score += 100;
                    eIt = m_enemies.erase(eIt);
                }
                else {
                    ++eIt;
                }
                break;
            }
            ++eIt;
        }

        if (hit) {
            bIt = m_bullets.erase(bIt);
        }
        else {
            ++bIt;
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