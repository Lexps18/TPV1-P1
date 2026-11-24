#include "InfoBar.h"
#include "game.h"
#include "texture.h"
#include "gameState.h"
#include "playState.h"

#include <string>

using namespace std;

// Constantes
constexpr float MARGIN = 10;		// separación con los bordes de la ventana
constexpr float ICON_WIDTH = 30;	// ancho de cada flechita
constexpr float ICON_SPACING = 5;	// hueco entre dos flechitas

constexpr float DIGIT_WIDTH = 30;	// ancho de cada cifra en pantalla

InfoBar::InfoBar(GameState* state, Texture* arrowTexture, Texture* numberTexture)
	: GameObject(state)
	, arrowTexture(arrowTexture)
	, numberTexture(numberTexture)
{
}

void
InfoBar::render() const {
	// Una flechita por cada flecha que le queda al arco, en fila arriba a la izquierda
	float iconHeight = ICON_WIDTH / arrowTexture->getAspectRatio();
	for (int i = 0; i < getState()->getArrowsLeft(); i++) {
		SDL_FRect dest{ MARGIN + i * (ICON_WIDTH + ICON_SPACING), MARGIN, ICON_WIDTH, iconHeight };
		arrowTexture->render(dest);
	}

	// Puntuación arriba a la derecha
	float digitHeight = DIGIT_WIDTH / numberTexture->getAspectRatio();
	int remaining = getState()->getScore();
	int i = 0;
	while (remaining > 0 || i == 0) {
		int digit = remaining % 10;	// la última cifra
		float x = Game::WINDOW_WIDTH - MARGIN - float(i + 1) * DIGIT_WIDTH;
		SDL_FRect dest{ x, MARGIN, DIGIT_WIDTH, digitHeight };
		numberTexture->renderFrame(dest, 0, digit);
		remaining /= 10;		// quita la última cifra
		i++;
	}
}

bool
InfoBar::update(float)
{
	return true;	// no cambia por sí sola
}

const PlayState*
InfoBar::getState() const
{
	return static_cast<const PlayState*>(game);	// seguro: el constructor solo acepta un PlayState
}
	
