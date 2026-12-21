#include "Menu.h"

Menu::Menu(float width, float height, const sf::Font& font)
    : m_items{
        sf::Text(font, "Nowa gra", 36),
        sf::Text(font, "Wyniki", 36),
        sf::Text(font, "Wyjscie", 36)
    } {
    const float startY = height * 0.35f;
    for (int i = 0; i < ITEM_COUNT; ++i) {
        m_items[i].setPosition({ width * 0.5f - 90.f, startY + static_cast<float>(i) * 65.f });
        m_items[i].setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
    }
}

void Menu::moveUp() {
    m_items[m_selected].setFillColor(sf::Color::White);
    m_selected = (m_selected - 1 + ITEM_COUNT) % ITEM_COUNT;
    m_items[m_selected].setFillColor(sf::Color::Yellow);
}

void Menu::moveDown() {
    m_items[m_selected].setFillColor(sf::Color::White);
    m_selected = (m_selected + 1) % ITEM_COUNT;
    m_items[m_selected].setFillColor(sf::Color::Yellow);
}

void Menu::render(sf::RenderTarget& target) const {
    for (const auto& item : m_items) {
        target.draw(item);
    }
}