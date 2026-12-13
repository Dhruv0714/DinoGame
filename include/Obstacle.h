#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <array>
#include <SFML/Graphics.hpp>

class Obstacle {
public:
    enum ObstacleType {
        CACTUS,
        BIRD
    };
    
    Obstacle(float x, float y, ObstacleType type, float speed,
             const sf::Texture& cactusTexture,
             const std::array<sf::Texture, 4>& birdFrames);
    
    void update(float gameSpeed, float deltaTime);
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
    const std::array<sf::Texture, 4>* birdFrames;
    sf::Sprite obs;
    float animationTimer;
    unsigned int currentFrame;
    float spriteOffsetY;

    void setBirdFrame(unsigned int frameIndex);
};

#endif // OBSTACLE_H