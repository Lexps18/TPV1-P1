#include "pauseState.h"

#include "button.h"

PauseState::PauseState(Game* game)
	: MenuState(game)
{
	Button* resume = addButton(Game::CONTINUE_TEXT);
	resume->connect([this]() {
		// Se quita la pausa y vuelve a estar arriba la partida
		getGame()->popState();
		});

	addButton(Game::SAVE_GAME_TEXT);	// guardar partida: pendiente (FileDialog)
	addButton(Game::LOAD_GAME_TEXT);	// cargar partida: pendiente (FileDialog)

	Button* mainMenu = addButton(Game::MAIN_MENU_TEXT);
	mainMenu->connect([this]() {
		// Pila: menú principal, partida, pausa. Se quitan la pausa y la partida
		getGame()->popState();
		getGame()->popState();
		});
}
