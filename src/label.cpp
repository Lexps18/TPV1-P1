#include "label.h"
#include "texture.h"

Label::Label(GameState* state, Texture* texture, Point2D<> center)
	:GameObject(state)
	, texture(texture)
	, center(center) {
}

SDL_FRect
Label::getRect() const {
	float width = float(texture->getFrameWidth());
	float height = float(texture->getFrameHeight());
	return { center.getX() - width / 2, center.getY() - height / 2, width, height };
}

void
Label::render() const {
	texture->render(getRect(), TEXT_COLOR);
}

bool
Label::update(float) {
	return true;	// una etiqueta no desaparece ni cambia sola
}
