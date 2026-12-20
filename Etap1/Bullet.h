#pragma once
#include <SFML/Graphics.hpp>

class Bullet {
private:
    float x;
    float y;
    float vy;
    float radius;
    bool fromPlayer;
    sf::CircleShape shape;

public:
    Bullet(float x_, float y_, float vy_, float radius_, bool fromPlayer_);

    void update();
    void draw(sf::RenderTarget& target) const;

    float getX() const { return x; }
    float getY() const { return y; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
    bool isFromPlayer() const { return fromPlayer; }
};
