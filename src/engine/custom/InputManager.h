#ifndef __INPUT_MANAGER_H__
#define __INPUT_MANAGER_H__

#include "../EngineCommon.h"
#include <SDL3/SDL.h>
#include <string>
#include <unordered_map>
#include "KeyBindingCategory.h"

/// @brief Abstracts all game input logic to input categories to remove hardcoding keybinds.
/// Uses ScanCodes to make inputs region independent
class InputManager
{
    friend class XCube2Engine;

private:
    bool currentKeys[SDL_SCANCODE_COUNT] = { 0 };
    bool lastKeys[SDL_SCANCODE_COUNT] = { 0 };

    std::unordered_map<std::string, KeyBindingCategory> categories;

public:
    InputManager();

    bool isKeyHeld(SDL_Scancode key);
    bool wasKeyPressed(SDL_Scancode key);
    bool wasKeyReleased(SDL_Scancode key);

    bool updateKeyBinding(const std::string &catName, const std::string &bindName, const std::string comboString, int index);

    void SaveChangesToFile();

    KeyBindingCategory& getKeyBindingCategories(const std::string& catName);

    void updateKeys();
};

#endif