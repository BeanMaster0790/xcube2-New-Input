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

        if(currentLine.empty())
        {
            printf("Ignoring empty line \n");
            continue;
        }

        if(currentLine.back() == '\r')
            currentLine.pop_back();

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
            newCat.KeyBindings.insert({name, binding});
        }
        
    }
    
    if(catName != "")
    {
        categories.insert({catName, newCat});
    }

    fileStream.close();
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

bool InputManager::wasKeyReleased(SDL_Scancode key)
{
    return lastKeys[key] && !currentKeys[key];
}

bool InputManager::updateKeyBinding(const std::string &catName, const std::string &bindName, const std::string comboString, int index)
{
    KeyBindingCategory &cat = categories.at(catName);

    KeyBinding &binding = cat.KeyBindings.at(bindName);

    if(index < 0 || index > binding.Keys.size())
    {
        throw "Index out of bounds of keybindings";
    }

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

    std::unordered_map<std::string, std::vector<std::string>> stringMap;

    for(auto& cat : categories)
    {
        std::string catString = "[" + cat.first + "]";

        std::vector<std::string> catLines;

        for(auto& binding : cat.second.KeyBindings)
        {
            std::string bindingLine = binding.first + "=";

            for(auto& keys : binding.second.Keys)
            {
                if(keys.size() == 1)
                {
                    bindingLine += std::to_string(keys[0]) + ",";
                }
                else
                {
                    int i = 0;
                    for(auto& key : keys)
                    {
                        if(i == keys.size() - 1)
                        {
                            bindingLine += std::to_string(key) + ",";
                        }
                        else
                        {
                            bindingLine += std::to_string(key) + "+";
                        }
    
    
                        i++;
                    }
                }
            }
            
            if(bindingLine.back() == ',')
            {
                bindingLine.pop_back();
            }

            catLines.push_back(bindingLine);
        }

        std::reverse(catLines.begin(), catLines.end());

        stringMap.insert({catString, catLines});
    }

    for(auto& cats : stringMap)
    {
        exportString += cats.first + "\n";

        for(auto& bindingLine : cats.second)
        {
            exportString += bindingLine + "\n";
        }
    }


    //Remove trailing newline
    exportString.pop_back();

    std::ofstream InputFile("res/Inputs.config");

    InputFile << exportString;

    InputFile.close();

    //printf(exportString.c_str());
    
}

KeyBindingCategory& InputManager::getKeyBindingCategories(const std::string& catName)
{
    return categories.at(catName);
}