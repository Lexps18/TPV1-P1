#include "sceneObject.h"
#include "playState.h"

SceneObject::SceneObject(PlayState* state, Texture* texture, Point2D<> position, float width, float height)
	:GameObject(state), texture(texture), position(position), width(width), height(height) {}

SceneObject::SceneObject(PlayState* state, Texture* texture, std::istream& line)
	:GameObject(state), texture(texture) {
	float pX, pY;
	line >> pX >> pY >> width >> height;
	position = { pX, pY };
}

SceneObject::~SceneObject() {
	getState()->removeSceneObject(sceneAnchor);
}

PlayState*
SceneObject::getState() const
{
	return static_cast<PlayState*>(game);
}

void
SceneObject::setSceneAnchor(std::list<SceneObject*>::iterator anchor) {
	sceneAnchor = anchor;
}

bool
SceneObject::hit(const Rectangle&) {
	return false;
}

int
SceneObject::getPoints(int combo) const {
	return 0;
}

void
SceneObject::saveObject(std::ostream& out) const{
	out << ' ' << position.getX() << ' ' << position.getY() << ' ' << width << ' ' << height;
}
