#ifndef COLLISION_DETECTOR_H
#define COLLISION_DETECTOR_H
#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>

class Dinosaur;
class Obstacle;

class CollisionDetector {

public:
    CollisionDetector();
    CollisionDetector(const CollisionDetector&) = delete; 
    static bool checkCollision(const sf::FloatRect& rect1, const sf::FloatRect& rect2);
    static bool isGameOver(const Dinosaur& dino, const std::vector<Obstacle>& obstacles);
};

#endif // COLLISION_DETECTOR_H