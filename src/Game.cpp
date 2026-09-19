#include "Game.h"
#include <algorithm>
#include <cstdlib>
#include <optional>
#include <stdexcept>

Game::Game()
    : window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Dino Runner"),
      isRunning(true), gameOver(false), gameSpeed(250.0f), maxGameSpeed(1500.0f),
      obstacleSpawnTimer(0.0f), obstacleSpawnInterval(1.5f), dino_collide() {
    
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
    
    if (!dino_collide.openFromFile("assets/dino_hit.wav")) {
        throw std::runtime_error("Failed to load assets/dino__collide.wav");
    }
    dino_collide.setVolume(50.0);
    
    if(!cactusTexture.loadFromFile("assets/cactus.png")){
        throw std::runtime_error("Failed to load assets/cactus.png");
    }
    if(!birdTexture.loadFromFile("assets/bird.png")){
        throw std::runtime_error("Failed to load assets/bird.png");
    }
}

void Game::run() {
    while (isRunning && window.isOpen()) {
        const float deltaTime = std::min(gameClock.restart().asSeconds(), 0.1f);
        handleInput();
        update(deltaTime);
        render();
    }
}

void Game::handleInput() {
    while (std::optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            isRunning = false;
            window.close();
        }
        inputHandler.handleEvent(*event);
    }
    
    if (gameOver && inputHandler.isRestartPressed()) {
        restart();
    } else if (!gameOver && inputHandler.isJumpPressed()) {
        dino.jump();
    }
    inputHandler.update();
}

void Game::update(float deltaTime) {
    if (gameOver) {
        return;
    }
    
    dino.update(deltaTime);
    ground.update(gameSpeed);
    scoreManager.update(deltaTime);
    gameSpeed = std::min(maxGameSpeed, gameSpeed + 5.0f * deltaTime);
    obstacleSpawnTimer += deltaTime;
    
    if (obstacleSpawnTimer >= obstacleSpawnInterval) {
        spawnObstacle();
        obstacleSpawnTimer = 0.0f;
        obstacleSpawnInterval = 1.0f + static_cast<float>(std::rand() % 100) / 100.0f;
    }
    
    for (Obstacle& obstacle : obstacles) {
        obstacle.update(gameSpeed);
    }
    
    obstacles.erase(std::remove_if(obstacles.begin(), obstacles.end(),
        [](const Obstacle& obstacle) { return obstacle.isOffScreen(); }), obstacles.end());
        
    if (CollisionDetector::isGameOver(dino, obstacles)) {
        gameOver = true;
        dino_collide.play();
    }
}

void Game::render() {
    window.clear(sf::Color(245, 245, 235));
    ground.draw(window);
    dino.draw(window);
    for (Obstacle& obstacle : obstacles) {
        obstacle.draw(window);
    }
    scoreManager.draw(window);
    if (gameOver) {
        scoreManager.drawGameOver(window);
    }
    window.display();
}

void Game::spawnObstacle() {
    const bool bird = (std::rand() % 4 == 0);
    const float y = bird ? 220.0f : 250.0f;
    
    obstacles.emplace_back(static_cast<float>(WINDOW_WIDTH), y,
                           bird ? Obstacle::BIRD : Obstacle::CACTUS, gameSpeed, 
                           !bird ? cactusTexture : birdTexture);
}

void Game::restart() {
    dino.reset();
    ground.reset();
    scoreManager.reset();
    obstacles.clear();
    gameSpeed = 250.0f;
    obstacleSpawnTimer = 0.0f;
    gameOver = false;
    
    dino_collide.stop();
}