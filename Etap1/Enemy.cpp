#include "Enemy.h"

const std::array<sf::Color, 4> Enemy::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

Enemy::Enemy(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L),
    m_jestZniszczony(false)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);
    this->setOutlineThickness(2.f);
    this->setOutlineColor(sf::Color::Black);
    aktualizujKolor();
}

void Enemy::trafienie() {
    if (m_jestZniszczony) {
        return;
    }
    --m_punktyZycia;
    aktualizujKolor();
    if (m_punktyZycia <= 0) {
        m_jestZniszczony = true;
    }
}

void Enemy::aktualizujKolor() {
    if (m_punktyZycia >= 0 && m_punktyZycia < static_cast<int>(m_colorLUT.size())) {
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

void Enemy::draw(sf::RenderTarget& target) const {
    if (!m_jestZniszczony) {
        target.draw(*this);
    }
}
