#ifndef GROUND_H
#define GROUND_H

#include <SFML/Graphics.hpp>

class Ground {
public:
    Ground();
    
    void update(float gameSpeed);
    void draw(sf::RenderWindow& window);
    void reset();
    
    float getOffset() const { return offset; }
    float getHeight() const { return height; }
    float getGroundY() const { return groundY; }
    
private:
    float offset;
    float speed;
    float width;
    float height;
    float groundY;
    
    sf::RectangleShape segment1, segment2;
    
    void updateSegmentPositions();
};

#endif // GROUND_H