#pragma once

#include <SDL3/SDL.h>

#include "gameObject.h"
#include "vector2D.h"

class Texture;

class Label : public GameObject
{
protected:
	Texture* texture;
	Point2D<> center;
	// Color del texto
	static constexpr SDL_Color TEXT_COLOR = { 90, 50, 20, SDL_ALPHA_OPAQUE };	// marrón oscuro

	// Rectángulo que ocupa la ventana
	SDL_FRect getRect() const;

public:
	Label(GameState* state, Texture* texture, Point2D<> center);

	void render() const override;
	bool update(float delta) override;
};

