#include "game.h"

#include <string>

#include <SDL3_image/SDL_image.h>

#include "texture.h"
#include "playState.h"
#include "sdlError.h"
#include "mainMenuState.h"

using namespace std;

// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";

// Estructura para especificar las texturas que hay que
// cargar y el tamaño de su matriz de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

constexpr array<TextureSpec, Game::NUM_TEXTURES> textureList{
	TextureSpec{"bow.png", 1, 2},
	{"arrow.png"},
	{"balloons.png", 7, 6},
	{"butterfly.png", 4, 10},
	{"digits.png", 1, 10},
	{"menuBackground.png"},
	{"texts/nuevaPartida.png"},
	{"texts/cargarPartida.png"},
	{"texts/guardarPartida.png"},
	{"texts/continuar.png"},
	{"texts/volverAlMenu.png"},
	{"texts/salir.png"},
	{"texts/nivel.png"},
	{"texts/puntuacion.png"}
};

Game::Game()
	: window(nullptr)
	, renderer(nullptr)
	, textures{}		// todas a nullptr
	, exit(false)
{

	// Carga SDL y crea la ventana con su renderizador
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw SDLError("SDL_Init");

	try {
		if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE,
		                                 WINDOW_WIDTH, WINDOW_HEIGHT,
		                                 0, &window, &renderer))
			throw SDLError("SDL_CreateWindowAndRenderer");

		// Carga las texturas al inicio
		string imgRoot = IMAGE_ROOT;

		for (size_t i = 0; i < textures.size(); i++) {
			auto [name, nrows, ncols] = textureList[i];
			textures[i] = new Texture(renderer, (imgRoot + name).c_str(), nrows, ncols);
		}
		// El juego empieza en el menú principal
		pushState(new MainMenuState(this));
	}
	catch (...) {
		// Si falla el constructor, el destructor no se llamará
		freeResources();
		throw;
	}

}

Game::~Game()
{
	while (!empty())
		popState();

	freeResources();
}

void
Game::freeResources()
{
	for (Texture* texture : textures)
		delete texture;

	if (renderer != nullptr)
		SDL_DestroyRenderer(renderer);
	if (window != nullptr)
		SDL_DestroyWindow(window);
	SDL_Quit();
}

void
Game::render() const
{
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);

	GameStateMachine::render();

	SDL_RenderPresent(renderer);
}

void
Game::run()
{
	Uint64 lastFrame = SDL_GetTicks();

	// Se acaba al cerrar la ventana o cuando no queda ningún estado en la pila
	while (!exit && !empty()) {
		// Momento en que empieza este ciclo
		Uint64 frameStart = SDL_GetTicks();

		// Delta: tiempo transcurrido desde el ciclo anterior (incluida la espera), en segundos
		float delta = (frameStart - lastFrame) / MS_PER_SECOND;
		lastFrame = frameStart;

		handleEvents();
		GameStateMachine::update(delta);	// actualiza el estado actual
		render();

		// Si el ciclo ha tardado menos de FRAME_PERIOD, esperar el resto
		Uint64 frameTime = SDL_GetTicks() - frameStart;
		if (frameTime < FRAME_PERIOD)
			SDL_Delay(Uint32(FRAME_PERIOD - frameTime));
	}
}

void
Game::handleEvents()
{
	SDL_Event event;

	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT)
			exit = true;
		else
			GameStateMachine::handleEvent(event);	// el estado actual decide qué hacer
	}

}
