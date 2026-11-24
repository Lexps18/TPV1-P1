#pragma once
class GameState;

class GameObject
{
protected:
	GameState* game;

public:
	GameObject(GameState* game);
	virtual ~GameObject() = default;

	virtual void render() const = 0;
	virtual bool update(float delta) = 0;
};

