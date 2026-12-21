#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Enemy : public sf::RectangleShape {
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

    void aktualizujKolor();

public:
    Enemy(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);
    void trafienie();
    bool isDestroyed() const { return m_jestZniszczony; }
    void draw(sf::RenderTarget& target) const;
};
