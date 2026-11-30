#include "pauseState.h"

#include <iostream>

#include "button.h"
#include "fileDialog.h"
#include "playState.h"
#include "gameError.h"

using namespace std;

PauseState::PauseState(Game* game, PlayState* playState)
	: MenuState(game)
	, playState(playState)
{
	fileDialog = addFileDialog();

	Button* resume = addButton(Game::CONTINUE_TEXT);
	resume->connect([this]() {
		// Se quita la pausa y vuelve a estar arriba la partida
		getGame()->popState();
		});

	Button* save = addButton(Game::SAVE_GAME_TEXT);
	save->connect([this]() {
		fileDialog->saveFile([this](string filename) { saveGame(filename); });
		});

	Button* load = addButton(Game::LOAD_GAME_TEXT);
	load->connect([this]() {
		fileDialog->openFile([this](string filename) { loadGame(filename); });
		});

	Button* mainMenu = addButton(Game::MAIN_MENU_TEXT);
	mainMenu->connect([this]() {
		// Pila: menú principal, partida, pausa. Se quitan la pausa y la partida
		getGame()->popState();
		getGame()->popState();
		});
}

void
PauseState::saveGame(string filename)
{
	// Si el usuario no ha escrito la extensión, se añade
	if (!filename.ends_with(".txt"))
		filename += ".txt";

	try {
		playState->saveState(filename);
	}
	catch (const GameError& error) {
		cerr << "No se ha podido guardar la partida: " << error.what() << endl;
	}
}

void
PauseState::loadGame(const string& filename)
{
	try {
		// Primero se carga: si falla, no se toca la pila y se sigue en la pausa
		PlayState* loaded = new PlayState(getGame(), filename);

		getGame()->popState();			// quita la pausa
		getGame()->replaceState(loaded);	// y sustituye la partida antigua por la cargada
	}
	catch (const GameError& error) {
		cerr << "No se ha podido cargar la partida: " << error.what() << endl;
	}
}
