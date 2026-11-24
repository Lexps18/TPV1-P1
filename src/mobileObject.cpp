#include "mobileObject.h"

MobileObject::MobileObject(PlayState* state, Texture* texture, Point2D<> position, float width, float height, Vector2D<> velocity)
	:SceneObject(state, texture, position, width, height), velocity(velocity) {}

MobileObject::MobileObject(PlayState* state, Texture* texture, std::istream& line)
	:SceneObject(state, texture, line) {
	float vX, vY;
	line >> vX >> vY;
	velocity = { vX, vY };
}

bool
MobileObject::update(float delta) {
	position += velocity * delta;
	return true;
}

void
MobileObject::saveObject(std::ostream& out) const {
	SceneObject::saveObject(out);
	out << ' ' << velocity.getX() << ' ' << velocity.getY();
}
