#pragma once

#include <string>

#include "menuState.h"

class MainMenuState : public MenuState
{
private:
	FileDialog* fileDialog;		// para elegir la partida que cargar

	// Carga la partida del archivo y la pone encima del menú
	void loadGame(const std::string& filename);

public:
	MainMenuState(Game* game);
};

