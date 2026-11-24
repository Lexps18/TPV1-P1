#pragma once

#include <SDL3/SDL_events.h>

class EventHandler
{
public:
	virtual void handleEvent(const SDL_Event&) = 0;
};

