#pragma once

#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float x_, float y_, float szer_, float wys_, float pred_) {
        x = x_;
        y = y_;
        szerokosc = szer_;
        wysokosc = wys_;
        predkosc = pred_;

        shape.setSize({ szerokosc, wysokosc });
        shape.setOrigin({ szerokosc / 2.f, wysokosc / 2.f });
        shape.setPosition({ x, y });
        shape.setFillColor(sf::Color::Green);
    }

    void setPosition(sf::Vector2f pos) {
        x = pos.x;
        y = pos.y;
        shape.setPosition({ x, y });
    }

    void moveBy(float dx) {
        x += dx;
        shape.setPosition({ x, y });
    }

    void moveLeft() {
        x -= predkosc;
        shape.setPosition({ x, y });
    }

    void moveRight() {
        x += predkosc;
        shape.setPosition({ x, y });
    }

    void clampToBounds(float width) {
        if (x - szerokosc / 2.f < 0.f) {
            x = szerokosc / 2.f;
        }
        if (x + szerokosc / 2.f > width) {
            x = width - szerokosc / 2.f;
        }
        shape.setPosition({ x, y });
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};