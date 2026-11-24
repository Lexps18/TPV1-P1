#include "arrow.h"
#include "game.h"
#include "texture.h"
#include "rectangle.h"
#include "playState.h"

Arrow::Arrow(PlayState* state, Texture* texture, Point2D<> start, Vector2D<> velocity)
	: MobileObject(state, texture, start, WIDTH, WIDTH / texture->getAspectRatio(), velocity)
	, combo(0)
{
	position = position - Vector2D<>(0, height / 2);
	state->arrowCreated();	// el juego lleva la cuenta de las flechas en vuelo
}

Arrow::Arrow(PlayState* state, std::istream& line)
	: MobileObject(state, state->getGame()->getTexture(Game::ARROW), line) {
	line >> combo;
	state->arrowCreated();	
}

Arrow::~Arrow()
{
	getState()->arrowDestroyed();
}

void
Arrow::render() const
{
	SDL_FRect dest{ position.getX(), position.getY(), width, height };
	texture->render(dest);   // arrow.png tiene un solo frame: render, no renderFrame
}


bool
Arrow::update(float delta)
{
	MobileObject::update(delta);

	if (getState()->checkCollision(getTip(), combo)) {
		combo++;
	}

	// Sigue viva mientras su borde izquierdo no haya pasado el borde derecho de la ventana
	return position.getX() < Game::WINDOW_WIDTH;
}

Rectangle
Arrow::getTip() const
{
	return Rectangle({ position.getX() + WIDTH - TIP_WIDTH, position.getY() }, TIP_WIDTH, height);
}

void
Arrow::saveObject(std::ostream& out) const {
	out << "A ";
	MobileObject::saveObject(out);
	out << ' ' << combo;
}
