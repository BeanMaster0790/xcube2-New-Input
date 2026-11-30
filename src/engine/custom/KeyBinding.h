#ifndef __KEY_BINDING_H__
#define __KEY_BINDING_H__

#include <SDL3/SDL.h>
#include <vector>
#include <string>

class InputManager;

class KeyBinding
{
private:
    /// @brief A list of lists that stores the keys needed by this keybinding.
    /// Making it a 2D list allows for some keybinding to require a modifier. Example:
    /// [ [d], [left], [shift, P] ]
    
    InputManager* input = nullptr;
    
    public:
    KeyBinding(InputManager* inputManager);
    
    std::vector<std::vector<SDL_Scancode>> Keys;

    bool isHeld();
    bool wasPressed();
    bool wasReleased();

    std::string GetReadableBinding(int index);
};

#endif