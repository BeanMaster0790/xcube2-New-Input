# Xcode Enchanced Input
A modular file based input system to remove hard-coded inputs

## Introduction
When looking at the default input handling of the Xcube engine there are a few things that makes its input system not ideal for every game the engine is equipped for in its other systems. Whether that be the input system being hidden in a class that doesn’t say its for input for example “EventEngine”, the options for keys being hard coded with a comment explicitly stating “We don’t care about the others”, Or that keys can only be held and not pressed or released. The enhanced input system aims to solve these issues by implementing the following:


A modular “Key-binding” struct system that allows for a more human readable approach to checking for whether a key is pressed/held/released. By putting keybinds into their own struct this allows for multiple keys to be assosiated with the same action. This removes having to check the "W" key state and the "Up Arrow" key state separetly and instead merges them into the one line of code. 

For example instead of calling the input manager like (code may not represent final result):

```c++
1 if(input->isKeyHeld(SDL_SCANCODE_W) || input->isKeyHeld(SDL_SCANCODE_UP)) 
2 { 
3 	velocity.y = -speed; 
4 }
```

You can instead do:

```c++
1 if(input->KeyBindings["MoveUp"].IsHeld) 
2 { 
3 	velocity.y = -speed; 
4 }
```

By putting keybinds into their own struct this allows for multiple keys to be assosiated with the same action. This removes having to check the "W" key state and the "Up Arrow" key state separetly and instead merges them into the one line of code seen above. 

The nature of this system also allows for much easier user altering of preferred keys in the game without having to rebuild the game from source. These key bindings can be stored in a simple text file which also allows for inputs to be changed without the game being open.

## Implementation

Before the keybinding system can be implemented the base of the input system should be tidied up first. The old input system manually created the key array by listsening to the SDL event system. This new system uses an already present feature in SDL that tells you what keys are pressed and what keys aren't. We can then keep track of what keys were pressed last frame and what keys are pressed this frame in two diffrent arrays:

```c++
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
```

These two arrays allow for some functions to be created that can return sates on keys that are useful for games. These states are if a key is Pressed, Held, or released.

```c++
bool InputManager::isKeyHeld(SDL_Scancode key)
{
    //We can just return the keys bool value in the current key array as this is its held value anyway.
    return currentKeys[key];
}

bool InputManager::wasKeyPressed(SDL_Scancode key)
{
   //To make sure we only return true once, we make sure the key wasnt held last frame but is held this frame.
    return !lastKeys[key] && currentKeys[key];
}

bool InputManager::wasKeyRelased(SDL_Scancode key)
{
   //To make sure we only return true once, we make sure the key was held last frame but isn't held this frame.
    return lastKeys[key] && !currentKeys[key];
}
```