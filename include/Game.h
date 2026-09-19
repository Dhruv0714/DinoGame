#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <SFML/Audio.hpp>

#include "Dinosaur.h"
#include "Obstacle.h"
#include "Ground.h"
#include "ScoreManager.h"
#include "InputHandler.h"
#include "CollisionDetector.h"
using namespace std;
class Game {
private:
    // Define dimensions FIRST and make them compile-time constants
    static constexpr unsigned int WINDOW_WIDTH = 800;
    static constexpr unsigned int WINDOW_HEIGHT = 400;

    // Window must be declared AFTER the dimensions
    sf::RenderWindow window;
    
    // Game state
    bool isRunning;
    bool gameOver;
    float gameSpeed;
    float maxGameSpeed;
    
    // Game objects
    Dinosaur dino;
    Ground ground;
    ScoreManager scoreManager;
    InputHandler inputHandler;
    CollisionDetector collisionDetector;
    vector<Obstacle> obstacles;
    sf::Texture cactusTexture;
    sf::Texture birdTexture;
    
    // Timing
    sf::Clock gameClock;
    float obstacleSpawnTimer;
    float obstacleSpawnInterval;
    sf::Music dino_collide;
    
    // Methods
    void handleInput();
    void update(float deltaTime);
    void render();
    void spawnObstacle();
    void restart();

public:
    Game();
    
    void run();
};

#endif // GAME_H