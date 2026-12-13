#include "Obstacle.h"

Obstacle::Obstacle(float startX, float startY, ObstacleType obstacleType,
                   float obstacleSpeed, const sf::Texture& cactusTexture,
                   const std::array<sf::Texture, 4>& frameTextures)
    : x(startX), y(startY), width(obstacleType == CACTUS ? 24.0f : 42.0f),
      height(obstacleType == CACTUS ? 50.0f : 24.0f), speed(obstacleSpeed),
      type(obstacleType), birdFrames(&frameTextures),
      obs(obstacleType == CACTUS ? cactusTexture : frameTextures[0]),
      animationTimer(0.0f), currentFrame(0), spriteOffsetY(0.0f) {
    
    shape.setSize({width, height});
    shape.setFillColor(sf::Color::Transparent);
    shape.setPosition({x, y});

    if (type == CACTUS) {
        const sf::Vector2u textureSize = cactusTexture.getSize();
        constexpr float transparentBottomPixels = 20.0f;
        constexpr float groundOverlap = 2.0f;
        spriteOffsetY = height * transparentBottomPixels /
                        static_cast<float>(textureSize.y) + groundOverlap;
        obs.setScale({
            width / static_cast<float>(textureSize.x),
            height / static_cast<float>(textureSize.y)
        });
        obs.setPosition({x, y + spriteOffsetY});
    } else {
        setBirdFrame(currentFrame);
    }
}

void Obstacle::update(float gameSpeed, float deltaTime) {
    x -= speed * gameSpeed / 250.0f / 60.0f;
    if (type == BIRD) {
        animationTimer += deltaTime;
        const unsigned int previousFrame = currentFrame;
        while (animationTimer >= 0.1f) {
            animationTimer -= 0.1f;
            currentFrame = (currentFrame + 1) % static_cast<unsigned int>(birdFrames->size());
        }
        if (currentFrame != previousFrame) {
            setBirdFrame(currentFrame);
        }
    }
    shape.setPosition({x, y});
    obs.setPosition({x, y + spriteOffsetY});
}

void Obstacle::draw(sf::RenderWindow& window) {
    window.draw(obs);
}

sf::FloatRect Obstacle::getBounds() const {
    return shape.getGlobalBounds();
}

bool Obstacle::isOffScreen() const {
    return x + width < 0.0f;
}

void Obstacle::setBirdFrame(unsigned int frameIndex) {
    const sf::Texture& frame = (*birdFrames)[frameIndex];
    obs.setTexture(frame, true);
    const sf::Vector2u frameSize = frame.getSize();
    obs.setScale({
        width / static_cast<float>(frameSize.x),
        height / static_cast<float>(frameSize.y)
    });
    obs.setPosition({x, y});
}