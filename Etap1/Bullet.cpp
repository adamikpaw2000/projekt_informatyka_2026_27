#include "Bullet.h"

Bullet::Bullet(float x_, float y_, float vy_, float radius_, bool fromPlayer_)
    : x(x_),
    y(y_),
    vy(vy_),
    radius(radius_),
    fromPlayer(fromPlayer_),
    shape(radius_)
{
    shape.setOrigin({ radius, radius });
    shape.setPosition({ x, y });
    shape.setFillColor(fromPlayer ? sf::Color::Yellow : sf::Color::Red);
}

void Bullet::update() {
    y += vy;
    shape.setPosition({ x, y });
}

void Bullet::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}