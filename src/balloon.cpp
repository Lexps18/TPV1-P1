#include "balloon.h"
#include "texture.h"
#include "rectangle.h"
#include "game.h"
#include "playState.h"

Balloon::Balloon(PlayState* state, Texture* texture, Point2D<> position, Vector2D<> velocity, int color, int balloon_points)
	: MobileObject(state, texture, position, SIZE, SIZE, velocity), 
	color(color), frame(0), explosionTime(0), balloon_points(balloon_points)
{
}

Balloon::Balloon(PlayState* state, int balloonPoints, std::istream& line)
	: MobileObject(state, state->getGame()->getTexture(Game::BALLOONS), line),
	balloon_points(balloonPoints)
{
	line >> color >> frame >> explosionTime;
}

void 
Balloon::render() const {
	//rectangulo de destino, donde y de que tamaño se dibuja
	SDL_FRect dest{ position.getX(), position.getY(), SIZE, SIZE };
	texture->renderFrame(dest, color, frame);

}

bool 
Balloon::update(float delta) {
	MobileObject::update(delta);

	if (frame > 0) {
		explosionTime += delta;
		if (explosionTime >= EXPLOSION_FRAME_TIME) {
			explosionTime -= EXPLOSION_FRAME_TIME;
			frame++;
		}
		if (frame >= texture->getNumColumns())
			return false;
	}

	return position.getY() + SIZE >= 0;
}

bool
Balloon::hit(const Rectangle& obj) {

	if (frame > 0 || !obj.hasIntersection(getRect()))
		return false;

	frame = 1; // empieza la explosión
	return true;
}

Rectangle
Balloon::getRect() const
{
	return Rectangle({position.getX() + (SIZE - HITBOX_WIDTH) / 2, position.getY()}, HITBOX_WIDTH, SIZE);
}

int
Balloon::getPoints(int combo) const {
	return balloon_points + COMBO_BONUS * combo;
}

void
Balloon::saveObject(std::ostream& out) const {
	out << "B ";
	MobileObject::saveObject(out);
	out << ' ' << color << ' ' << frame << ' ' << explosionTime;
}

