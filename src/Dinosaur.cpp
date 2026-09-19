#include "Dinosaur.h"


Dinosaur::Dinosaur(float startX, float startY)
    : x(startX), y(startY), width(40.0f), height(50.0f), velocityY(0.0f),
      // Put texture() and sprite(texture) back here!
      gravity(1800.0f), jumpForce(-650.0f), groundLevel(startY), texture(), sprite(texture), jump_sound() {
          
    shape.setSize({width, height}); 
    shape.setFillColor(sf::Color::Transparent); 
    shape.setPosition({x, y});

    // 1. Load the texture
    if (!texture.loadFromFile("assets/dino.png")) {
        throw std::runtime_error("Failed to load assets/dino.png");
    }

    // 2. Force the sprite to update its rectangle size now that the image is loaded
    sprite.setTexture(texture, true);

    // 3. Apply your calculated scales
    float scaleX = width / static_cast<float>(texture.getSize().x);
    float scaleY = height / static_cast<float>(texture.getSize().y);
    sprite.setScale({scaleX, scaleY}); 
    
    sprite.setPosition({x, y});

    if(!jump_sound.openFromFile("assets/dino_jump.wav")){
        throw std::runtime_error("Failed to load assets/dino_jump.wav");
    }
    jump_sound.setVolume(50.0);
}

void Dinosaur::jump() {
    if (y >= groundLevel) {
        y = groundLevel;
        velocityY = jumpForce;
    }
    jump_sound.play();
}

void Dinosaur::update(float deltaTime) {
    velocityY += gravity * deltaTime;
    y += velocityY * deltaTime;
    if (y >= groundLevel) {
        y = groundLevel;
        velocityY = 0.0f;
    }
    shape.setPosition({x, y});
    sprite.setPosition({x, y});
}

// Note: It's often better to pass sf::RenderTarget& instead of sf::RenderWindow& 
// so you can draw to textures as well, but this keeps your exact signature intact.
void Dinosaur::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect Dinosaur::getBounds() const {
    return shape.getGlobalBounds();
}

void Dinosaur::reset() {
    y = groundLevel;
    velocityY = 0.0f;
    
    shape.setPosition({x, y});
    sprite.setPosition({x, y});
}