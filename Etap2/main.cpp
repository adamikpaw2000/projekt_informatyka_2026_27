#include <SFML/Graphics.hpp>

#include <fstream>
#include <iostream>
#include <string>

#include "Game.h"
#include "Menu.h"

enum class AppState {
    Menu,
    Playing,
    Scores,
    Exiting
};

namespace {
    int loadLastScore(const std::string& path) {
        std::ifstream in(path);
        int score = 0;
        if (in >> score) {
            return score;
        }
        return 0;
    }

    void saveLastScore(const std::string& path, int score) {
        std::ofstream out(path);
        if (out.is_open()) {
            out << score << '\n';
        }
    }
}

int main() {
    sf::Font font;
    if (!font.openFromFile("arial.ttf") &&
        !font.openFromFile("C:/Windows/Fonts/arial.ttf") &&
        !font.openFromFile("C:/Windows/Fonts/segoeui.ttf")) {
        std::cerr << "Nie udalo sie zaladowac czcionki\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({ Game::WIDTH, Game::HEIGHT }), "Space Invaders");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(Game::WIDTH), static_cast<float>(Game::HEIGHT), font);
    Game game;
    AppState state = AppState::Menu;

    const std::string lastScorePath = "last_score.txt";
    int lastScore = loadLastScore(lastScorePath);
    bool victoryScoreSaved = false;

    sf::Text scoresText(font, "", 32);
    scoresText.setPosition({ 140.f, 160.f });
    scoresText.setFillColor(sf::Color::White);

    sf::Text hudStatusText(font, "", 18);
    hudStatusText.setPosition({ 16.f, 10.f });
    hudStatusText.setFillColor(sf::Color::White);

    sf::Text hudHintText(font, "F5 - zapisz stan gry   |   F9 - wczytaj stan gry   |   ESC - menu", 18);
    hudHintText.setPosition({ 16.f, static_cast<float>(Game::HEIGHT) - 28.f });
    hudHintText.setFillColor(sf::Color(180, 190, 210));

    sf::Text victoryText(font, "", 34);
    victoryText.setPosition({ 110.f, 170.f });
    victoryText.setFillColor(sf::Color::Yellow);

    sf::Clock clock;

    while (window.isOpen() && state != AppState::Exiting) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                if (state == AppState::Playing) {
                    lastScore = game.getScore();
                    saveLastScore(lastScorePath, lastScore);
                }
                window.close();
                continue;
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (state == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up ||
                        keyPressed->scancode == sf::Keyboard::Scancode::W) {
                        menu.moveUp();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down ||
                        keyPressed->scancode == sf::Keyboard::Scancode::S) {
                        menu.moveDown();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        const int selected = menu.getSelectedIndex();
                        if (selected == 0) {
                            game.reset();
                            victoryScoreSaved = false;
                            state = AppState::Playing;
                        }
                        else if (selected == 1) {
                            scoresText.setString(
                                "WYNIKI\n\n"
                                "Ostatni wynik: " + std::to_string(lastScore) + "\n\n"
                                "ESC - powrot do menu"
                            );
                            state = AppState::Scores;
                        }
                        else if (selected == 2) {
                            state = AppState::Exiting;
                            window.close();
                        }
                    }
                }
                else if (state == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        lastScore = game.getScore();
                        saveLastScore(lastScorePath, lastScore);
                        state = AppState::Menu;
                    }
                    else if (game.isVictory() && keyPressed->scancode == sf::Keyboard::Scancode::R) {
                        game.reset();
                        victoryScoreSaved = false;
                    }
                    else if (!game.isVictory() &&
                        (keyPressed->scancode == sf::Keyboard::Scancode::F5 ||
                            keyPressed->scancode == sf::Keyboard::Scancode::S)) {
                        const bool ok = game.saveGame("savegame.txt");
                        std::cout << (ok ? "Zapisano savegame.txt\n" : "Blad zapisu savegame.txt\n");
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F9 ||
                        keyPressed->scancode == sf::Keyboard::Scancode::L) {
                        const bool ok = game.loadGame("savegame.txt");
                        victoryScoreSaved = game.isVictory();
                        std::cout << (ok ? "Wczytano savegame.txt\n" : "Blad odczytu savegame.txt\n");
                    }
                    else {
                        game.handleEvent(*event);
                    }
                }
                else if (state == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        state = AppState::Menu;
                    }
                }
            }
        }

        const sf::Time dt = clock.restart();
        if (state == AppState::Playing) {
            game.update(dt);
            if (game.isVictory() && !victoryScoreSaved) {
                lastScore = game.getScore();
                saveLastScore(lastScorePath, lastScore);
                victoryScoreSaved = true;
            }
        }

        window.clear(sf::Color(15, 18, 28));
        if (state == AppState::Menu) {
            menu.render(window);
        }
        else if (state == AppState::Playing) {
            game.render(window);
            hudStatusText.setString(
                "Poziom: " + std::to_string(game.getLevel()) + "/" + std::to_string(Game::MAX_LEVEL) +
                "   |   Wynik: " + std::to_string(game.getScore())
            );
            window.draw(hudStatusText);
            window.draw(hudHintText);

            if (game.isVictory()) {
                victoryText.setString(
                    "WYGRALES GRE!\n\n"
                    "Ukonczono wszystkie 3 poziomy\n"
                    "Wynik: " + std::to_string(game.getScore()) + "\n\n"
                    "R - zagraj ponownie   |   ESC - menu"
                );
                window.draw(victoryText);
            }
        }
        else if (state == AppState::Scores) {
            window.draw(scoresText);
        }
        window.display();
    }

    return 0;
}