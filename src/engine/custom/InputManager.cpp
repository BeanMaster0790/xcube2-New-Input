#include <SDL3/SDL.h>
#include "InputManager.h"

//Update the keyboard state at the start of each frame
void InputManager::updateKeys()
{
    //Retruns a bool array where the index represents the keycode and the bool is if it's held.
    const bool* keys = SDL_GetKeyboardState(NULL);

    for (int i = 0; i < 512; i++)
    {
        //Updates the last key array so we know what the sate of the key was last frame,
        lastKeys[i] = currentKeys[i];
        //Updates the current key array so we know what state the key currently is.
        currentKeys[i] = keys[i];
    }
}

bool InputManager::isKeyHeld(SDL_Scancode key)
{
    //We can just return the keys bool value in the current key array as this is its held value anyway.
    return currentKeys[key];
}

bool InputManager::wasKeyPressed(SDL_Scancode key)
{
   //To make sure we only return true once, we make sure they key wasnt held last frame but is held this frame.
    return !lastKeys[key] && currentKeys[key];
}

bool InputManager::wasKeyRelased(SDL_Scancode key)
{
   //To make sure we only return true once, we make sure they key was held last frame but isn't held this frame.
    return lastKeys[key] && !currentKeys[key];
}