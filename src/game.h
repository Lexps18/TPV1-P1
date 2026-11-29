#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <array>
#include "gameStateMachine.h"

// Declaraciones anticipadas
class Texture;

/**
 * Clase principal del juego.
 */
class Game : private GameStateMachine
{
public:
	// Número de actualizaciones por segundo
	static constexpr int FRAME_RATE = 30;
	// Periodo entre actualizaciones en milisegundos
	static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;
	// Para pasar de milisegundos a segundos
	static constexpr float MS_PER_SECOND = 1000.0f;
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;

	enum TextureName
	{
		BOW = 0,
		ARROW,
		BALLOONS,
		BUTTERFLY,
		NUMBER,
		MENU_BACKGROUND,
		NEW_GAME_TEXT,
		LOAD_GAME_TEXT,
		SAVE_GAME_TEXT,
		CONTINUE_TEXT,
		MAIN_MENU_TEXT,
		EXIT_TEXT,
		LEVEL_TEXT,
		SCORE_TEXT,
		NUM_TEXTURES
	};

private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	std::array<Texture*, NUM_TEXTURES> textures;
	bool exit;

	void render() const;
	void handleEvents();

	// Libera texturas y recursos de SDL
	void freeResources();

public:
	Game();
	~Game();

	// Ejecuta el bucle principal hasta que se cierre la ventana o no queden estados
	void run();

	// Obtiene una textura por su nombre
	Texture* getTexture(TextureName name) const;
	SDL_Window* getWindow() const;
	SDL_Renderer* getRenderer() const;

	// Métodos de la pila de estados que pueden usar los estados
	using GameStateMachine::pushState;
	using GameStateMachine::replaceState;
	using GameStateMachine::popState;
};

inline Texture*
Game::getTexture(TextureName name) const
{
	return textures[name];
}

inline SDL_Window*
Game::getWindow() const
{
	return window;
}

inline SDL_Renderer*
Game::getRenderer() const
{
	return renderer;
}


#endif // GAME_H
