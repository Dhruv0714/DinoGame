#include "Ground.h"

Ground::Ground()
    : offset(0.0f), speed(250.0f), width(800.0f), height(4.0f), groundY(300.0f) {
    // SFML 3: Use braced initialization to easily pass sf::Vector2f
    segment1.setSize({width, height});
    segment2.setSize({width, height});
    segment1.setFillColor(sf::Color(70, 70, 70));
    segment2.setFillColor(sf::Color(70, 70, 70));
    updateSegmentPositions();
}

void Ground::update(float gameSpeed) {
    offset -= speed * gameSpeed / 250.0f / 60.0f;
    if (offset <= -width) {
        offset += width;
    }
    updateSegmentPositions();
}

void Ground::draw(sf::RenderWindow& window) {
    window.draw(segment1);
    window.draw(segment2);
}

void Ground::reset() {
    offset = 0.0f;
    updateSegmentPositions();
}

void Ground::updateSegmentPositions() {
    // SFML 3: setPosition no longer has the (x, y) overload.
    // It requires an sf::Vector2f, so we wrap the coordinates in { }.
    segment1.setPosition({offset, groundY});
    segment2.setPosition({offset + width, groundY});
}