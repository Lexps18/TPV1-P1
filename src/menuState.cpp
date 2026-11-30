#include "menuState.h"

#include "texture.h"
#include "button.h"

MenuState::MenuState(Game* game)
	:GameState(game)
{
}

Button*
MenuState::addButton(Game::TextureName textureName)
{
	Button* button = new Button(this, getGame()->getTexture(textureName), { BUTTON_X, nextButtonY });
	nextButtonY += BUTTON_SPACING;	// el siguiente botón irá más abajo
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
