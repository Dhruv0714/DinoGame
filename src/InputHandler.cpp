#include "InputHandler.h"
InputHandler::InputHandler() 
    : spacePressed(false), rPressed(false), spacePressedLastFrame(false) {
}

void InputHandler::handleEvent(const sf::Event& event) {
    if (const auto* keyPress = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPress->code == sf::Keyboard::Key::Space) {
            spacePressed = true;
        }
        if (keyPress->code == sf::Keyboard::Key::R) {
            rPressed = true;
        }
    } else if (const auto* keyRelease = event.getIf<sf::Event::KeyReleased>()) {
        if (keyRelease->code == sf::Keyboard::Key::Space) {
            spacePressed = false;
        }
        if (keyRelease->code == sf::Keyboard::Key::R) {
            rPressed = false;
        }
    }
}

bool InputHandler::isJumpPressed() const {
    return spacePressed && !spacePressedLastFrame;
}

bool InputHandler::isRestartPressed() const {
    return rPressed;
}

void InputHandler::update() {
    spacePressedLastFrame = spacePressed;
}