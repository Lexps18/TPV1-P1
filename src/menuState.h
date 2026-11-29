#pragma once

#include "gameState.h"
#include "game.h"

class Button;

class MenuState : public GameState
{
protected:
	MenuState(Game* game);

	// Crea un botón centrado en horizontal a la altura y, y lo añade a la lista de objetos y a la de oyentes
	Button* addButton(Game::TextureName textureName, float y);

public:
	void render() const override;
};

