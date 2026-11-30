#ifndef __KEY_BINDING_CATEGORY_H__
#define __KEY_BINDING_CATEGORY_H__

#include <string>
#include <unordered_map>
#include "KeyBinding.h"

class InputManager;

class KeyBindingCategory
{
private:
    InputManager* input = nullptr;
    
    public:
    std::unordered_map<std::string, KeyBinding> KeyBindings;
    
    KeyBindingCategory(InputManager* inputManager);

    KeyBinding& operator[](const std::string& bindingName);
};

#endif