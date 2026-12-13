#include "ScoreManager.h"

ScoreManager::ScoreManager() 
    : score(0), highScore(0), pointsCounter(0.0f),
      scoreText(font), highScoreText(font), gameOverText(font) {
          
    loadFont();
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::Black);
    scoreText.setPosition({650.0f, 20.0f});
    
    highScoreText.setCharacterSize(18);
    highScoreText.setFillColor(sf::Color(60, 60, 60));
    highScoreText.setPosition({650.0f, 50.0f});
    
    gameOverText.setCharacterSize(32);
    gameOverText.setFillColor(sf::Color(160, 40, 40));
    gameOverText.setString("GAME OVER - Press R to restart");
    gameOverText.setPosition({210.0f, 150.0f});
    refreshScoreText();
}

void ScoreManager::addPoints(int points) {
    score += points;
    if (score > highScore) {
        highScore = score;
    }
    refreshScoreText();
}

void ScoreManager::update(float deltaTime) {
    pointsCounter += deltaTime;
    if (pointsCounter >= 0.1f) {
        addPoints(static_cast<int>(pointsCounter * 10.0f));
        pointsCounter = 0.0f;
    }
}

void ScoreManager::draw(sf::RenderWindow& window) {
    window.draw(scoreText);
    window.draw(highScoreText);
}

void ScoreManager::drawGameOver(sf::RenderWindow& window) {
    window.draw(gameOverText);
}

void ScoreManager::reset() {
    score = 0;
    pointsCounter = 0.0f;
    refreshScoreText();
}

void ScoreManager::refreshScoreText() {
    scoreText.setString("Score: " + std::to_string(score));
    highScoreText.setString("Best: " + std::to_string(highScore));
}

bool ScoreManager::loadFont() {
    const char* fontPaths[] = {
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/Library/Fonts/Arial.ttf"
    };
    for (const char* path : fontPaths) {
        // SFML 3 uses openFromFile() for fonts
        if (font.openFromFile(path)) {
            scoreText.setFont(font);
            highScoreText.setFont(font);
            gameOverText.setFont(font);
            return true;
        }
    }
    return false;
}