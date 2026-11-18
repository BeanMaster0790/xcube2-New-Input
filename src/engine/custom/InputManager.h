#ifndef __MY_ENGINE_H__
#define __MY_ENGINE_H__

#include "../EngineCommon.h"
#include <SDL3/SDL.h>

/// @brief Abstracts all game input logic to input categories to remove hardcoding keybinds.
/// Uses ScanCodes to make inputs region indepennt
class InputManager 
{
	friend class XCube2Engine;
	private:
		bool currentKeys[SDL_SCANCODE_COUNT] = {0};
    	bool lastKeys[SDL_SCANCODE_COUNT] = {0}; 
	public:
	    bool isKeyHeld(SDL_Scancode key);
        bool wasKeyPressed(SDL_Scancode key);
        bool wasKeyRelased(SDL_Scancode key);

        void updateKeys();
};

#endif