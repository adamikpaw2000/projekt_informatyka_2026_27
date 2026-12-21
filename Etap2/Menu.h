#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <string>

class Menu {
public:
    static constexpr int ITEM_COUNT = 3;

    Menu(float width, float height, const sf::Font& font);

    void moveUp();
    void moveDown();
    int getSelectedIndex() const { return m_selected; }
    void render(sf::RenderTarget& target) const;

private:
    int m_selected = 0;
    std::array<sf::Text, ITEM_COUNT> m_items;
};