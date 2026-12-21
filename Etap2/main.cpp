#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game.h"
#include "Menu.h"

enum class GameState {
    Menu,
    Playing,
    Scores,
    Exiting
};

int main() {
    sf::RenderWindow window(sf::VideoMode({ Game::WIDTH, Game::HEIGHT }), "Space Invaders");
    window.setFramerateLimit(60);

    sf::Font font;
    const bool hasFont = font.openFromFile("arial.ttf");

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y), font);
    Game game;
    GameState state = GameState::Menu;

    sf::Clock clock;

    while (window.isOpen() && state != GameState::Exiting) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                continue;
            }

            if (state == GameState::Menu) {
                if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Up) {
                        menu.moveUp();
                    }
                    else if (key->code == sf::Keyboard::Key::Down) {
                        menu.moveDown();
                    }
                    else if (key->code == sf::Keyboard::Key::Enter) {
                        const int idx = menu.getSelectedIndex();
                        if (idx == 0) {
                            game.reset();
                            state = GameState::Playing;
                        }
                        else if (idx == 1) {
                            state = GameState::Scores;
                        }
                        else if (idx == 2) {
                            state = GameState::Exiting;
                        }
                    }
                }
            }
            else if (state == GameState::Playing) {
                if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Escape) {
                        state = GameState::Menu;
                        continue;
                    }
                }
                game.handleEvent(*event);
            }
            else if (state == GameState::Scores) {
                if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::Enter) {
                        state = GameState::Menu;
                    }
                }
            }
        }

        const sf::Time dt = clock.restart();
        if (state == GameState::Playing) {
            game.update(dt);
        }

        window.clear(sf::Color::Black);
        if (state == GameState::Menu) {
            if (hasFont) {
                menu.render(window);
            }
            else {
                state = GameState::Playing;
            }
        }
        else if (state == GameState::Playing) {
            game.render(window);
        }
        else if (state == GameState::Scores && hasFont) {
            sf::Text scoreText(font, "Wynik: " + std::to_string(game.getScore()), 36);
            scoreText.setPosition({ 260.f, 250.f });
            window.draw(scoreText);
        }
        window.display();
    }

    return 0;
}