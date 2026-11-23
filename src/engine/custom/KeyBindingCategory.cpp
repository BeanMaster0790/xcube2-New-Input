#include "KeyBindingCategory.h"

KeyBindingCategory::KeyBindingCategory(InputManager* inputManager)
{
    input = inputManager;
}

KeyBinding& KeyBindingCategory::operator[](const std::string& bindingName)
{
    return KeyBingings.at(bindingName);
}