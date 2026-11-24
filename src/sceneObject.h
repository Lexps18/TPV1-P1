#pragma once
#include <iostream>
#include <list>

#include "gameObject.h"
#include "vector2D.h"

class Texture;
class Rectangle;
class PlayState;

class SceneObject : public GameObject
{
protected:
	Texture* texture;
	Point2D<> position;
	float width;
	float height;

	PlayState* getState() const;

private:
	std::list<SceneObject*>::iterator sceneAnchor;

public:
	SceneObject(PlayState* state, Texture* texture, Point2D<> position, float width, float height);
	SceneObject(PlayState* state, Texture* texture, std::istream& line);
	~SceneObject() override;

	void setSceneAnchor(std::list<SceneObject*>::iterator anchor);

	virtual bool hit(const Rectangle& rect);
	virtual int getPoints(int combo) const;
	virtual void saveObject(std::ostream& out) const;
};

