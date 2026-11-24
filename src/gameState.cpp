#include "gameState.h"

#include "gameObject.h"
#include "eventHandler.h"

GameState::GameState(Game* game)
	:game(game) {
}

GameState::~GameState()
{
	deleteAllObjects();
}

void
GameState::deleteObject(GameObject* object) {
	objects.remove(object);
	delete object;
}

void
GameState::deleteAllObjects() {
	for (GameObject* object : objects)
		delete object;

	objects.clear();
	eventHandler.clear();
}

void
GameState::update(float delta) {
	for (auto it = objects.begin(); it != objects.end(); ) {
		if ((*it)->update(delta)) {
			++it;
		}
		else {
			delete* it;
			it = objects.erase(it);
		}
	}
}

void
GameState::render() const {
	for (GameObject* object : objects)
		object->render();
}

void 
GameState::handleEvent(const SDL_Event& event) {
	for (EventHandler* handler : eventHandler) {
		handler->handleEvent(event);
	}
}

void
GameState::addObject(GameObject* object) {
	objects.push_back(object);
}

void
GameState::addEventListener(EventHandler* handler) {
	eventHandler.push_back(handler);
}

Game*
GameState::getGame() const {
	return game;
}
