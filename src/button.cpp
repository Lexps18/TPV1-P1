#include "button.h"
#include "texture.h"

Button::Button(GameState* state, Texture* texture, Point2D<> center)
	: Label(state, texture, center) {
}

void
Button::connect(Callback newCallback) {
	callback = newCallback;
}

bool
Button::contains(float x, float y) const {
	SDL_FPoint point{ x, y };
	SDL_FRect rect = getRect();
	return SDL_PointInRectFloat(&point, &rect);
}

void
Button::render() const
{
	if (mouseOver)
		texture->render(getRect(), HIGHLIGHT_COLOR);	// resaltado
	else
		Label::render();
}

bool
Button::update(float)
{
	// Se mira dónde está el ratón en cada frame
	float x, y;
	SDL_GetMouseState(&x, &y);
	mouseOver = contains(x, y);
	return true;
}

void
Button::handleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN
		&& event.button.button == SDL_BUTTON_LEFT
		&& contains(event.button.x, event.button.y)
		&& callback)
	{
		callback();
	}
}
