#include <array>
#include <SFML/Graphics.hpp>

class Coins {
public:
    Coins(float x, float y, float speed, const std::array<sf::Texture, 8>& frames,
          float radius = 12.0f);

    void update(float gameSpeed, float deltaTime);
    void draw(sf::RenderWindow& window);

    sf::FloatRect getBounds() const;
    bool isOffScreen() const;

    float getX() const{
        return x;
    }

private:
    float x, y;
    float speed;
    float radius;
    float animationTimer;
    unsigned int currentFrame;

    const std::array<sf::Texture, 8>* frames;
    sf::Sprite sprite;

    void setFrame(unsigned int frameIndex);
};