#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <SFML/Graphics.hpp>

class InputHandler {
public:
    InputHandler();
    
    void handleEvent(const sf::Event& event);
    bool isJumpPressed() const;
    bool isRestartPressed() const;
    void update();
    
private:
    bool spacePressed;
    bool rPressed;
    bool spacePressedLastFrame;
};

#endif // INPUT_HANDLER_H