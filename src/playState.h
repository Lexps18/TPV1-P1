#pragma once

#include <SDL3/SDL.h>
#include <istream>
#include <list>
#include <random>
#include <string>

#include "gameState.h"

class SceneObject;
class Bow;
class Rectangle;
class InfoBar;

class PlayState : public GameState
{
private:
	// Valores por defecto si el nivel no trae esas opciones
	static constexpr float DEFAULT_BALLOON_SPEED = 200;
	static constexpr SDL_Color DEFAULT_BG_COLOR = { 0, 170, 85, SDL_ALPHA_OPAQUE };

	std::list<SceneObject*> objects;		// todos los objetos de la escena
	Bow* bow = nullptr;
	InfoBar* infoBar = nullptr;	// barra con flechas y puntuación

	int arrowsInFlight = 0;		// flechas disparadas que aún no han salido de la ventana
	int butterfliesAlive = 0;	// mariposas vivas 
	std::mt19937_64 randomGenerator{ std::random_device()() };;
	float balloonTimer = 0;		// milisegundos de juego desde el último globo

	// Parámetros del nivel
	int level = 1;
	int goal = 0;
	int initialArrows = 0;
	int initialButterflies = 0;
	Uint64 balloonDelay = 0;
	int balloonPoints = 0;
	float balloonSpeed = DEFAULT_BALLOON_SPEED;;
	SDL_Color backgroundColor = DEFAULT_BG_COLOR;

	int score = 0;			// Puntuación jugador

	void generateRandomBallon(float delta);
	void generateRandomButterfly(int numButterfly);

	// Lee las opciones del archivo de configuración del nivel
	void loadConfig(const std::string& filename);
	void readConfigOption(const std::string& key, std::istream& line, const std::string& filename, int lineNumber);

	// Pasa al siguiente nivel. Devuelve false si no hay más niveles
	bool nextLevel();
	// Borra todos los objetos de la escena menos el arco
	void clearScene();
	// Acaba la partida (más adelante pasará al menú fin)
	void endGame();

	// Carga una partida guardada (la usa el segundo constructor)
	void loadState(const std::string& filename);
	void readSavedObjects(std::istream& file, const std::string& filename);
	SceneObject* loadObject(char type, std::istream& line, const std::string& filename, int lineNumber);

public:
	// Partida nueva desde el nivel 1
	PlayState(Game* game);
	// Partida guardada de un archivo guardado
	PlayState(Game* game, const std::string& savedFile);
	~PlayState() override;

	void update(float delta) override;
	void render() const override;

	// Esc abre el menú de pausa; el resto de eventos van a los oyentes
	void handleEvent(const SDL_Event& event) override;

	// Añade un objeto de la escena: a la lista de GameState y a la de colisiones.
	// Con el using se puede seguir usando la versión de GameState para otros objetos
	using GameState::addObject;
	void addObject(SceneObject* object);

	// La llama cada objeto de la escena al destruirse
	void removeSceneObject(std::list<SceneObject*>::iterator anchor);

	// Guarda la partida en un archivo
	void saveState(const std::string& filename) const;

	// Comprueba si hay algún objeto colocado en ese rectángulo
	bool checkCollision(const Rectangle& rect, int combo);

	// Las flechas avisan al crearse y al destruirse
	void arrowCreated();
	void arrowDestroyed();

	// Las mariposas avisan al nacer y al morir, para saber cuántas quedan vivas
	void butterflyBorn();
	void butterflyDied();

	// Datos que muestra la barra de información
	int getScore() const;
	int getArrowsLeft() const;

	// Número real aleatorio entre min y max
	float getRandom(float min, float max);
};

