#ifndef SCORE_MANAGER_H
#define SCORE_MANAGER_H

#include <SFML/Graphics.hpp>

class ScoreManager {
public:
    ScoreManager();
    
    void addPoints(int points);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    void drawGameOver(sf::RenderWindow& window);
    void reset();
    
    int getScore() const { return score; }
    int getHighScore() const { return highScore; }
    
private:
    int score;
    int highScore;
    float pointsCounter;
    
    sf::Font font;
    sf::Text scoreText;
    sf::Text highScoreText;
    sf::Text gameOverText;
    
    bool loadFont();
    void refreshScoreText();
};

#endif // SCORE_MANAGER_H