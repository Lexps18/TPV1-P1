#include "mainMenuState.h"

#include "button.h"
#include "playState.h"

MainMenuState::MainMenuState(Game* game)
	: MenuState(game)
{
	Button* newGame = addButton(Game::NEW_GAME_TEXT, 250);
	newGame->connect([this]() {
		// La partida se pone encima del menú: al acabar, se vuelve aquí
		getGame()->pushState(new PlayState(getGame()));
		});

	addButton(Game::LOAD_GAME_TEXT, 330);	// cargar partida: pendiente (FileDialog)

	Button* exit = addButton(Game::EXIT_TEXT, 410);
	exit->connect([this]() {
		// Sin estados en la pila, el bucle de Game termina
		getGame()->popState();
		});
}
