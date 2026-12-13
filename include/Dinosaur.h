#ifndef DINOSAUR_H
#define DINOSAUR_H

#include <array>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

class Dinosaur {
private:
    float x, y;
    float width, height;
    float velocityY;
    float gravity;
    float jumpForce;
    float groundLevel;
    
    sf::RectangleShape shape;
    std::array<sf::Texture, 6> textures;
    std::array<unsigned int, 6> frameBottomPaddingPixels{};
    sf::Sprite sprite;
    sf::Music jump_sound;
    float animationTimer;
    unsigned int currentFrame;

    void setFrame(unsigned int frameIndex);
    void positionSprite();

public:
    Dinosaur(float x = 50.0f, float y = 250.0f);
    Dinosaur(const Dinosaur&) = delete; 
    Dinosaur& operator=(const Dinosaur&) = delete;
    void jump();
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    
    sf::FloatRect getBounds() const;
    void reset();
    
    float getX() const { return x; }
    float getY() const { return y; }
    bool isJumping() const { return velocityY != 0.0f; }
};

#endif // DINOSAUR_H