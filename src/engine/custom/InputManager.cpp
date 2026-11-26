#include "InputManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <format>
#include <string>

std::vector<std::string> Split(const std::string& s, const std::string& separator)
{
    std::vector<std::string> parts;

    if (separator.empty())
        return parts;

    std::size_t start = 0;
    std::size_t pos;

    while ((pos = s.find(separator, start)) != std::string::npos)
    {
        parts.emplace_back(s.substr(start, pos - start));
        start = pos + separator.length();
    }

    parts.emplace_back(s.substr(start));

    return parts;
}

InputManager::InputManager()
{
    std::string currentLine;
    std::ifstream fileStream("res/Inputs.config");

    KeyBindingCategory newCat(this);

    std::string catName = "";

    while (getline(fileStream, currentLine))
    {
        std::cout << currentLine << "\n";

        if(currentLine[0] == '[')
        {
            if(catName != "")
            {
                categories.insert({catName, newCat});
            }
            
            newCat = KeyBindingCategory(this);
            catName = "";

            currentLine.erase(std::remove(currentLine.begin(), currentLine.end(), '['), currentLine.end());
            currentLine.erase(std::remove(currentLine.begin(), currentLine.end(), ']'), currentLine.end());

            catName = currentLine;
        }
        else
        {
            KeyBinding binding(this);

            std::vector<std::string> lineSplit = Split(currentLine, "=");

            std::string name = lineSplit[0];

            std::vector<std::string> keyStrings = Split(lineSplit[1], ",");

            std::vector<std::vector<SDL_Scancode>> bindingKeys;

            for(std::string keyString : keyStrings)
            {
                bool hasPlus = false;

                for (char c : keyString)
                {
                    if(c == '+')
                    {
                        hasPlus = true;
                        break;
                    }
                }

                if(!hasPlus)
                {
                    bindingKeys.push_back({ static_cast<SDL_Scancode>(std::stoi(keyString)) });
                }
                else
                {
                    std::vector<std::string> comboSplit = Split(keyString, "+");

                    std::vector<SDL_Scancode> comboKeys; 

                    for(std::string key : comboSplit)
                    {
                        comboKeys.push_back(static_cast<SDL_Scancode>(std::stoi(key)));
                    }

                    bindingKeys.push_back(comboKeys);
                }
            }

            binding.Keys = bindingKeys;
            newCat.KeyBingings.insert({name, binding});
        }

    }
    
    if(catName != "")
    {
        categories.insert({catName, newCat});
    }
}

void InputManager::updateKeys()
{
    const bool* Keys = SDL_GetKeyboardState(NULL);

    for (int i = 0; i < SDL_SCANCODE_COUNT; i++)
    {
        lastKeys[i] = currentKeys[i];
        currentKeys[i] = Keys[i];
    }
}

bool InputManager::isKeyHeld(SDL_Scancode key)
{
    return currentKeys[key];
}

bool InputManager::wasKeyPressed(SDL_Scancode key)
{
    return !lastKeys[key] && currentKeys[key];
}

bool InputManager::wasKeyRelased(SDL_Scancode key)
{
    return lastKeys[key] && !currentKeys[key];
}

bool InputManager::updateKeyBinding(const std::string &catName, const std::string &bindName, const std::string comboString, int index)
{
    KeyBindingCategory &cat = categories.at(catName);

    KeyBinding &binding = cat.KeyBingings.at(bindName);

    std::vector<SDL_Scancode> &indexCombo = binding.Keys[index];
    
    indexCombo.clear();

    bool hasPlus = false;

    for (char c : comboString)
    {
        if(c == '+')
        {
            hasPlus = true;
            break;
        }
    }

    if(!hasPlus)
    {
        indexCombo.push_back({ static_cast<SDL_Scancode>(std::stoi(comboString)) });
    }
    else
    {
        std::vector<std::string> comboSplit = Split(comboString, "+");

        std::vector<SDL_Scancode> comboKeys; 

        for(std::string key : comboSplit)
        {
            comboKeys.push_back(static_cast<SDL_Scancode>(std::stoi(key)));
        }

        indexCombo = comboKeys;
    }

    return true;
}

void InputManager::SaveChangesToFile()
{
    std::string exportString = "";

    for(auto& cat : categories)
    {
        //exportString += std::format("[{}]\n", cat.first);
        exportString += "[" + cat.first + "]\n";

        for(auto& bindings : cat.second.KeyBingings)
        {
            exportString += bindings.first + "=";

            int index = 0;
            for(auto& keys : bindings.second.Keys)
            {
                for (size_t i = 0; i < keys.size(); i++)
                {
                    if(i == keys.size() -1)
                    {
                        //exportString += std::format("{}", keys[i]);
                        exportString += keys[i];
                    }
                    else
                    {
                        //exportString += std::format("{}+", keys[i]);
                        exportString += keys[i] + "+";
                    }
                }
                
                if(index != bindings.second.Keys.size() -1)
                {
                    exportString += ",";
                }

                index++;
            }
        }

        exportString += "\n";
    }

    printf(exportString.c_str());
    
}

KeyBindingCategory& InputManager::getKeyBindingCategories(const std::string& catName)
{
    return categories.at(catName);
}