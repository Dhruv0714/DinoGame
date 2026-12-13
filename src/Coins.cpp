#include "Coins.h"

Coins::Coins(float startX, float startY, float coinSpeed,
             const std::array<sf::Texture, 8>& coinFrames, float coinRadius)
    : x(startX), y(startY), speed(coinSpeed), radius(coinRadius),
      animationTimer(0.0f), currentFrame(0), frames(&coinFrames), sprite(coinFrames[0])
{
    setFrame(currentFrame);
}

void Coins::update(float gameSpeed, float deltaTime) {
    x -= speed * gameSpeed / 250.0f / 60.0f;
    animationTimer += deltaTime;
    const unsigned int previousFrame = currentFrame;
    while (animationTimer >= 0.1f) {
        animationTimer -= 0.1f;
        currentFrame = (currentFrame + 1) % static_cast<unsigned int>(frames->size());
    }
    if (currentFrame != previousFrame) {
        setFrame(currentFrame);
    }
    sprite.setPosition({x, y});
}

void Coins::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect Coins::getBounds() const {
    return sprite.getGlobalBounds();
}

bool Coins::isOffScreen() const {
    return x + radius * 2.0f < 0.0f;
}

void Coins::setFrame(unsigned int frameIndex) {
    const sf::Texture& texture = (*frames)[frameIndex];
    sprite.setTexture(texture, true);
    const sf::Vector2u textureSize = texture.getSize();
    sprite.setScale({
        radius * 2.0f / static_cast<float>(textureSize.x),
        radius * 2.0f / static_cast<float>(textureSize.y)
    });
    sprite.setPosition({x, y});
}