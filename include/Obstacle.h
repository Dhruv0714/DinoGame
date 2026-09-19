#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <SFML/Graphics.hpp>

class Obstacle {
public:
    enum ObstacleType {
        CACTUS,
        BIRD
    };
    
    Obstacle(float x, float y, ObstacleType type, float speed, const sf::Texture& tx);
    
    void update(float gameSpeed);
    void draw(sf::RenderWindow& window);
    
    sf::FloatRect getBounds() const;
    bool isOffScreen() const;
    
    ObstacleType getType() const { return type; }
    float getX() const { return x; }
    
private:
    float x, y;
    float width, height;
    float speed;
    ObstacleType type;
    
    sf::RectangleShape shape;
    sf::Sprite obs;
};

#endif // OBSTACLE_H