#include "KeyBinding.h"
#include "InputManager.h"

KeyBinding::KeyBinding(InputManager* inputManager)
{
    input = inputManager;
}

bool KeyBinding::isHeld()
{
    // Loop through all the different keyCombos that are assigned to this keybind.
    for (const std::vector<SDL_Scancode>& keyList : Keys)
    {
        bool isComboHeld = true;

        // Loop through each key in this combo.
        for (SDL_Scancode key : keyList)
        {
            if (!input->isKeyHeld(key))
            {
                isComboHeld = false;
                break;
            }
        }

        if (isComboHeld)
            return true;
    }

    return false;
}

bool KeyBinding::wasPressed()
{
    for (const std::vector<SDL_Scancode>& keyList : Keys)
    {
        bool hasComboMatched = true;

        int index = 0;
        for (SDL_Scancode key : keyList)
        {
            bool isLastKey = (index == keyList.size() - 1);

            bool isKeyActive = (isLastKey)
                ? input->wasKeyPressed(key)
                : input->isKeyHeld(key);

            if (!isKeyActive)
            {
                hasComboMatched = false;
                break;
            }

            index++;
        }

        if (hasComboMatched)
            return true;
    }

    return false;
}

bool KeyBinding::wasReleased()
{
    for (const std::vector<SDL_Scancode>& keyList : Keys)
    {
        bool hasComboMatched = true;

        int index = 0;
        for (SDL_Scancode key : keyList)
        {
            bool isKeyActive = input->wasKeyReleased(key);

            if (!isKeyActive)
            {
                hasComboMatched = false;
                break;
            }

            index++;
        }

        if (hasComboMatched)
            return true;
    }

    return false;
}

std::string KeyBinding::GetReadableBinding(int index)
{
    std::string returnString = "";

    if(index < 0 || index > Keys.size())
    {
        throw "Index out of bounds of keybindings";
    }

    for(auto& key : Keys[index])
    {
        SDL_Keycode code = SDL_GetKeyFromScancode(key, SDL_KMOD_NONE, false);

        returnString += std::string(SDL_GetKeyName(code)) + '+';
    }

    if(returnString.back() == '+')
    {
        returnString.pop_back();
    }


    return returnString;
}