#include "menuState.h"

#include "texture.h"
#include "button.h"

MenuState::MenuState(Game* game)
	:GameState(game)
{
}

Button*
MenuState::addButton(Game::TextureName textureName, float y)
{
	Button* button = new Button(this, getGame()->getTexture(textureName), { Game::WINDOW_WIDTH / 2.0f, y });
	addObject(button);
	addEventListener(button);
	return button;
}

void
MenuState::render() const
{
	getGame()->getTexture(Game::MENU_BACKGROUND)->render();	// fondo a pantalla completa
	GameState::render();	// los botones
}
