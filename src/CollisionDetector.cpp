#include "CollisionDetector.h"
#include "Dinosaur.h"
#include "Obstacle.h"

#include <stdexcept>

CollisionDetector::CollisionDetector(){
    // if (!dino_collide.openFromFile("assets/dino_hit.wav")) {
    //     throw std::runtime_error(
    //         "Failed to load assets/dino_hit.wav"
    //     );
    // }
    // dino_collide.setVolume(50);
}

bool CollisionDetector::checkCollision(
    const sf::FloatRect& rect1,
    const sf::FloatRect& rect2
) {
    return rect1.findIntersection(rect2).has_value();
}

bool CollisionDetector::isGameOver(
    const Dinosaur& dino,
    const std::vector<Obstacle>& obstacles
) {
    const sf::FloatRect dinoBounds = dino.getBounds();

    for (const Obstacle& obstacle : obstacles) {
        if (checkCollision(dinoBounds, obstacle.getBounds())) {
            return true;
        }
    }

    return false;
}