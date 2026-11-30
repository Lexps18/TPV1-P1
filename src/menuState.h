#pragma once

#include "gameState.h"
#include "game.h"

class Button;
class FileDialog;

class MenuState : public GameState
{
private:
	// Colocación de los botones: centrados y uno debajo de otro
	static constexpr float BUTTON_X = Game::WINDOW_WIDTH / 2.0f;	// centro horizontal
	static constexpr float FIRST_BUTTON_Y = 230;	// altura del primer botón
	static constexpr float BUTTON_SPACING = 70;		// distancia entre un botón y el siguiente

	float nextButtonY = FIRST_BUTTON_Y;	// altura a la que irá el próximo botón

protected:
	MenuState(Game* game);

	// Crea un botón centrado debajo del anterior y lo añade a la lista de objetos y a la de oyentes
	Button* addButton(Game::TextureName textureName);

	// Crea un cuadro de diálogo para elegir partidas guardadas y lo añade a la lista de objetos
	FileDialog* addFileDialog();

public:
	void render() const override;
};

