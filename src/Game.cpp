#include "Game.h"
#include <algorithm>
#include <cstdlib>
#include <optional>
#include <stdexcept>
#include <string>

Game::Game()
    : window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Dino Runner"),
      isRunning(true), gameOver(false), gameSpeed(250.0f), maxGameSpeed(1500.0f),
      obstacleSpawnTimer(0.0f), obstacleSpawnInterval(1.5f),
      coinSpawnTimer(0.0f), coinSpawnInterval(2.0f), dino_collide(), coin_collect() {
    
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
    
    if (!dino_collide.openFromFile("assets/dino_hit.wav")) {
        throw std::runtime_error("Failed to load assets/dino__collide.wav");
    }
    dino_collide.setVolume(50.0);

    if (!coin_collect.openFromFile("assets/coin_collect_sound.wav")) {
        throw std::runtime_error("Failed to load assets/coin_collect_sound.wav");
    }
    coin_collect.setVolume(50.0);
    
    if(!cactusTexture.loadFromFile("assets/cactus/cactus_01.png")){
        throw std::runtime_error("Failed to load assets/cactus/cactus_01.png");
    }

    const std::array<const char*, 4> birdFramePaths = {
        "assets/bird/bird_01.png",
        "assets/bird/bird_02.png",
        "assets/bird/bird_03.png",
        "assets/bird/bird_04.png"
    };
    for (std::size_t i = 0; i < birdFrameTextures.size(); ++i) {
        if (!birdFrameTextures[i].loadFromFile(birdFramePaths[i])) {
            throw std::runtime_error(
                std::string("Failed to load ") + birdFramePaths[i]
            );
        }
    }

    const std::array<const char*, 8> coinFramePaths = {
        "assets/coin_animation_frames/coin_frame_01.png",
        "assets/coin_animation_frames/coin_frame_02.png",
        "assets/coin_animation_frames/coin_frame_03.png",
        "assets/coin_animation_frames/coin_frame_04.png",
        "assets/coin_animation_frames/coin_frame_05.png",
        "assets/coin_animation_frames/coin_frame_06.png",
        "assets/coin_animation_frames/coin_frame_07.png",
        "assets/coin_animation_frames/coin_frame_08.png"
    };
    for (std::size_t i = 0; i < coinFrameTextures.size(); ++i) {
        if (!coinFrameTextures[i].loadFromFile(coinFramePaths[i])) {
            throw std::runtime_error(
                std::string("Failed to load ") + coinFramePaths[i]
            );
        }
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
    coinSpawnTimer += deltaTime;
    
    if (obstacleSpawnTimer >= obstacleSpawnInterval) {
        spawnObstacle();
        obstacleSpawnTimer = 0.0f;
        obstacleSpawnInterval = 1.0f + static_cast<float>(std::rand() % 100) / 100.0f;
    }

    if (coinSpawnTimer >= coinSpawnInterval) {
        spawnCoins();
        coinSpawnTimer = 0.0f;
        coinSpawnInterval = 2.0f + static_cast<float>(std::rand() % 150) / 100.0f;
    }
    
    for (Obstacle& obstacle : obstacles) {
        obstacle.update(gameSpeed, deltaTime);
    }
    
    obstacles.erase(std::remove_if(obstacles.begin(), obstacles.end(),
        [](const Obstacle& obstacle) { return obstacle.isOffScreen(); }), obstacles.end());

    for (Coins& coin : coins) {
        coin.update(gameSpeed, deltaTime);
    }

    const sf::FloatRect dinoBounds = dino.getBounds();
    coins.erase(std::remove_if(coins.begin(), coins.end(),
        [this, &dinoBounds](const Coins& coin) {
            if (CollisionDetector::checkCollision(dinoBounds, coin.getBounds())) {
                scoreManager.addPoints(10);
                coin_collect.stop();
                coin_collect.play();
                return true;
            }
            return coin.isOffScreen();
        }), coins.end());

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
    for (Coins& coin : coins) {
        coin.draw(window);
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
                           cactusTexture, birdFrameTextures);
}

void Game::spawnCoins() {
    const float y = 140.0f + static_cast<float>(std::rand() % 120);
    coins.emplace_back(static_cast<float>(WINDOW_WIDTH), y, gameSpeed, coinFrameTextures);
}

void Game::restart() {
    dino.reset();
    ground.reset();
    scoreManager.reset();
    obstacles.clear();
    coins.clear();
    gameSpeed = 250.0f;
    obstacleSpawnTimer = 0.0f;
    coinSpawnTimer = 0.0f;
    coinSpawnInterval = 2.0f;
    gameOver = false;
    
    dino_collide.stop();
}