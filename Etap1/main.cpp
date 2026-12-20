#include <SFML/Graphics.hpp>
#include <vector>
#include <optional>
#include <cmath>
#include "Paletka.h"
#include "Enemy.h"
#include "Bullet.h"

int main() {
    constexpr unsigned int SZEROKOSC = 800;
    constexpr unsigned int WYSOKOSC = 600;
    constexpr int ILOSC_KOLUMN = 6;
    constexpr int ILOSC_WIERSZY = 7;
    constexpr float ROZMIAR_WROGA_Y = 25.f;
    constexpr float PRZERWA = 2.f;
    constexpr float ROZMIAR_WROGA_X = (static_cast<float>(SZEROKOSC) - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;

    sf::RenderWindow window(sf::VideoMode({ SZEROKOSC, WYSOKOSC }), "Space Invaders - Etap 1");
    window.setFramerateLimit(60);

    Paletka player(400.f, 555.f, 90.f, 20.f, 7.f);

    std::vector<Enemy> enemies;
    enemies.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
        float posY = 50.f + static_cast<float>(y) * (ROZMIAR_WROGA_Y + PRZERWA);

        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = static_cast<float>(x) * (ROZMIAR_WROGA_X + PRZERWA);
            enemies.emplace_back(sf::Vector2f{ posX, posY }, sf::Vector2f{ ROZMIAR_WROGA_X, ROZMIAR_WROGA_Y }, L);
        }
    }

    std::vector<Bullet> bullets;
    float shootCooldown = 0.f;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->scancode == sf::Keyboard::Scancode::Space && shootCooldown <= 0.f) {
                    bullets.emplace_back(player.getX(), player.getY() - player.getWysokosc() / 2.f - 6.f, -9.f, 5.f, true);
                    shootCooldown = 0.25f;
                }
            }
        }
        if (shootCooldown > 0.f) {
            shootCooldown -= 1.f / 60.f;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            player.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            player.moveRight();
        }
        player.clampToBounds(static_cast<float>(SZEROKOSC));

        for (auto& bullet : bullets) {
            bullet.update();
        }

        for (std::size_t i = 0; i < bullets.size();) {
            bool remove = bullets[i].getY() < -20.f;
            if (!remove && bullets[i].isFromPlayer()) {
                for (auto& enemy : enemies) {
                    if (enemy.isDestroyed()) {
                        continue;
                    }
                    sf::Vector2f ePos = enemy.getPosition();
                    sf::Vector2f eSize = enemy.getSize();
                    bool hitX = bullets[i].getX() >= ePos.x && bullets[i].getX() <= ePos.x + eSize.x;
                    bool hitY = bullets[i].getY() >= ePos.y && bullets[i].getY() <= ePos.y + eSize.y;
                    if (hitX && hitY) {
                        enemy.trafienie();
                        remove = true;
                        break;
                    }
                }
            }
            if (remove) {
                bullets.erase(bullets.begin() + static_cast<std::ptrdiff_t>(i));
            }
            else {
                ++i;
            }
        }

        window.clear(sf::Color(20, 20, 30));
        for (const auto& enemy : enemies) {
            enemy.draw(window);
        }
        for (const auto& bullet : bullets) {
            bullet.draw(window);
        }
        player.draw(window);
        window.display();
    }

    return 0;
}
