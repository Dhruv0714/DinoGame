#include "Obstacle.h"

Obstacle::Obstacle(float startX, float startY, ObstacleType obstacleType, float obstacleSpeed, const sf::Texture& tx)
    : x(startX), y(startY), width(obstacleType == CACTUS ? 24.0f : 42.0f),
      height(obstacleType == CACTUS ? 50.0f : 24.0f), speed(obstacleSpeed), type(obstacleType), obs(tx){
    
    // SFML 3: Use braced initialization for sf::Vector2f
    shape.setSize({width, height});
    shape.setFillColor(type == CACTUS ? sf::Color(40, 150, 70) : sf::Color(100, 70, 150));
    
    // SFML 3: setPosition no longer has the (x, y) overload. Pass a vector instead.
    shape.setPosition({x, y});

    float scaleX = width / static_cast<float>(tx.getSize().x);   //scalling the image according to the hitbox
    float scaleY = height / static_cast<float>(tx.getSize().y);
    obs.setScale({scaleX, scaleY+0.002f}); 
    obs.setPosition({x,y});
}

void Obstacle::update(float gameSpeed) {
    x -= speed * gameSpeed / 250.0f / 60.0f;
    shape.setPosition({x, y});
    obs.setPosition({x,y});
}

void Obstacle::draw(sf::RenderWindow& window) {
    window.draw(shape);
    window.draw(obs);

}

sf::FloatRect Obstacle::getBounds() const {
    return shape.getGlobalBounds();
}

bool Obstacle::isOffScreen() const {
    return x + width < 0.0f;
}