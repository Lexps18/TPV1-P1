#pragma once

#include <string>

#include "menuState.h"
class PlayState;

class PauseState : public MenuState
{
private:
	PlayState* playState;		// la partida en pausa
	FileDialog* fileDialog;		// para elegir dónde guardar o qué cargar

	// Guarda la partida en pausa en el archivo
	void saveGame(std::string filename);
	// Sustituye la partida en pausa por la del archivo
	void loadGame(const std::string& filename);


public:
	PauseState(Game* game, PlayState* playState);
};

