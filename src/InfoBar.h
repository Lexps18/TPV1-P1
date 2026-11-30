#pragma once

#include <SDL3/SDL.h>
#include "gameObject.h"

class PlayState;

class Texture;

class InfoBar : public GameObject
{
private:
	Texture* arrowTexture;	// para dibujar las flechas
	Texture* numberTexture;	// para dibujar los numeros
	const PlayState* playState;	// la partida de la que muestra los datos

public:
	InfoBar(PlayState* state, Texture* arrowTexture, Texture* numberTexture);

	void render() const override;
	bool update(float delta) override;
};

