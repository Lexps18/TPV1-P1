#include "mainMenuState.h"

#include <iostream>

#include "button.h"
#include "fileDialog.h"
#include "playState.h"
#include "gameError.h"

using namespace std;

MainMenuState::MainMenuState(Game* game)
	: MenuState(game)
{
	fileDialog = addFileDialog();

	Button* newGame = addButton(Game::NEW_GAME_TEXT);
	newGame->connect([this]() {
		// La partida se pone encima del menú: al acabar, se vuelve aquí
		getGame()->pushState(new PlayState(getGame()));
		});

	Button* load = addButton(Game::LOAD_GAME_TEXT);
	load->connect([this]() {
		// Abre el diálogo; cuando el usuario elija un archivo, se llamará a loadGame
		fileDialog->openFile([this](string filename) { loadGame(filename); });
		});

	Button* exit = addButton(Game::EXIT_TEXT);
	exit->connect([this]() {
		// Sin estados en la pila, el bucle de Game termina
		getGame()->popState();
		});
}

void
MainMenuState::loadGame(const string& filename)
{
	try {
		getGame()->pushState(new PlayState(getGame(), filename));
	}
	catch (const GameError& error) {
		// Archivo que no existe o con formato incorrecto: se sigue en el menú
		cerr << "No se ha podido cargar la partida: " << error.what() << endl;
	}
}
