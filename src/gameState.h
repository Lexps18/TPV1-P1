#pragma once

#include <list>
#include <SDL3/SDL_events.h>

class Game;
class GameObject;
class EventHandler;

class GameState
{

private:
	Game* game;
	std::list<GameObject*> objects;
	std::list<EventHandler*> eventHandler;

protected:
	void deleteObject(GameObject* object);
	void deleteAllObjects();

public:
	GameState(Game* game);
	virtual ~GameState();

	virtual void update(float delta);
	virtual void render() const;
	virtual void handleEvent(const SDL_Event& event);

	void addEventListener(EventHandler* handler);
	void addObject(GameObject* object);

	Game* getGame() const;
};

