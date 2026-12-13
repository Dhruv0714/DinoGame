#include "Dinosaur.h"

#include <string>
#include <stdexcept>

namespace {
unsigned int getTransparentBottomPadding(const sf::Texture& texture) {
    const sf::Image image = texture.copyToImage();
    const sf::Vector2u size = image.getSize();
    for (unsigned int y = size.y; y > 0; --y) {
        for (unsigned int x = 0; x < size.x; ++x) {
            if (image.getPixel({x, y - 1}).a > 0) {
                return size.y - y;
            }
        }
    }
    return 0;
}
}

Dinosaur::Dinosaur(float startX, float startY)
    : x(startX), y(startY), width(40.0f), height(50.0f), velocityY(0.0f),
      gravity(1800.0f), jumpForce(-650.0f), groundLevel(startY),
      sprite(textures[0]), jump_sound(), animationTimer(0.0f), currentFrame(0) {
          
    shape.setSize({width, height}); 
    shape.setFillColor(sf::Color::Transparent); 
    shape.setPosition({x, y});

    const std::array<const char*, 6> framePaths = {
        "assets/dino/dino_01.png",
        "assets/dino/dino_02.png",
        "assets/dino/dino_03.png",
        "assets/dino/dino_04.png",
        "assets/dino/dino_05.png",
        "assets/dino/dino_06.png"
    };
    for (std::size_t i = 0; i < textures.size(); ++i) {
        if (!textures[i].loadFromFile(framePaths[i])) {
            throw std::runtime_error(std::string("Failed to load ") + framePaths[i]);
        }
        frameBottomPaddingPixels[i] = getTransparentBottomPadding(textures[i]);
    }
    setFrame(currentFrame);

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
    animationTimer += deltaTime;
    const unsigned int previousFrame = currentFrame;
    while (animationTimer >= 0.1f) {
        animationTimer -= 0.1f;
        currentFrame = (currentFrame + 1) % static_cast<unsigned int>(textures.size());
    }
    if (currentFrame != previousFrame) {
        setFrame(currentFrame);
    }
    shape.setPosition({x, y});
    positionSprite();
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
    animationTimer = 0.0f;
    currentFrame = 0;
    
    shape.setPosition({x, y});
    setFrame(currentFrame);
}

void Dinosaur::setFrame(unsigned int frameIndex) {
    const sf::Texture& frame = textures[frameIndex];
    sprite.setTexture(frame, true);
    const sf::Vector2u frameSize = frame.getSize();
    sprite.setScale({
        width / static_cast<float>(frameSize.x),
        height / static_cast<float>(frameSize.y)
    });
    positionSprite();
}

void Dinosaur::positionSprite() {
    const float frameHeight = static_cast<float>(textures[currentFrame].getSize().y);
    const float bottomPadding = static_cast<float>(frameBottomPaddingPixels[currentFrame]);
    constexpr float groundOverlap = 1.0f;
    sprite.setPosition({
        x,
        y + height * bottomPadding / frameHeight + groundOverlap
    });
}