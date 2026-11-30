#include "playState.h"

#include <algorithm>
#include <string>
#include <fstream>
#include <limits>
#include <sstream>

#include "game.h"
#include "texture.h"
#include "balloon.h"
#include "bow.h"
#include "arrow.h"
#include "rectangle.h"
#include "InfoBar.h"
#include "butterfly.h"
#include "pauseState.h"

#include "fileNotFoundError.h"
#include "fileFormatError.h"

using namespace std;

// Constantes
constexpr const char* LEVEL_ROOT = "../assets/levels/";
constexpr float BOW_X = 10;			// distancia del arco al borde izquierdo
constexpr float BALLOON_MIN_X = 150;		// para que los globos no salgan encima del arco
constexpr float BALLOON_SPEED_VARIATION = 0.5f;
constexpr float BUTTERFLY_MIN_X = 150;

// Nombre del archivo del nivel n
static string
levelFile(int level)
{
	return string(LEVEL_ROOT) + to_string(level) + ".txt";
}

PlayState::PlayState(Game* game)
	: GameState(game)
{
	// Lee la configuración lo primero: si falla, aún no hay nada que liberar
	loadConfig(levelFile(level));

	//arco
	bow = new Bow(this, game->getTexture(Game::BOW), { BOW_X, ((Game::WINDOW_HEIGHT - Bow::HEIGHT) / 2) }, initialArrows);
	addObject(bow);
	addEventListener(bow);	// el arco recibe los eventos de teclado

	//mariposas
	generateRandomButterfly(initialButterflies);

	//infobar
	infoBar = new InfoBar(this, game->getTexture(Game::ARROW), game->getTexture(Game::NUMBER));
}

PlayState::PlayState(Game* game, const string& savedFile)
	: GameState(game) {
	try {
		loadState(savedFile);
	}
	catch (...) {
		// Si un constructor falla,hay que borrar ya los objetos creados, ahora que PlayState aún existe entero
		deleteAllObjects();
		throw;
	}

	//infobar
	infoBar = new InfoBar(this, game->getTexture(Game::ARROW), game->getTexture(Game::NUMBER));
}

PlayState::~PlayState()
{
	delete infoBar;
	deleteAllObjects();
}

void
PlayState::render() const
{
	SDL_Renderer* renderer = getGame()->getRenderer();
	SDL_SetRenderDrawColor(renderer, backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a);
	SDL_RenderClear(renderer);

	GameState::render();	// los objetos
	infoBar->render();		// la barra, encima de todo
}

void
PlayState::update(float delta)
{
	generateRandomBallon(delta);

	GameState::update(delta);	// mueve los objetos y borra los que acaban

	// Ya fuera del bucle de los objetos: aquí se puede cambiar de nivel o acabar
	if (goal != 0 && score >= goal && !nextLevel()) {
		cout << "Has ganado! Puntuacion final: " << score << endl;
		endGame();
	}
	else if (bow->getArrows() <= 0 && arrowsInFlight == 0) {
		cout << "Se acabo, tu puntuacion es: " << score << endl;
		endGame();
	}
	// Si el nivel tenía mariposas y ya no queda ninguna viva, se pierde
	else if (initialButterflies > 0 && butterfliesAlive == 0) {
		cout << "Has perdido: no quedan mariposas. Puntuacion: " << score << endl;
		endGame();
	}
}

void
PlayState::handleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
		getGame()->pushState(new PauseState(getGame(), this));	// la pausa se pone encima de la partida
	else
		GameState::handleEvent(event);	// el resto, a los oyentes (el arco)
}

void
PlayState::endGame()
{
	// Quita este estado de la pila. No se destruye todavía: la máquina de
	// estados lo mantiene vivo hasta que termina su update
	getGame()->popState();
}

void
PlayState::addObject(SceneObject* object)
{
	GameState::addObject(object);		// GameState es su dueño
	objects.push_back(object);		// aquí solo para las colisiones
	object->setSceneAnchor(prev(objects.end()));	// el objeto recuerda dónde está
}

void
PlayState::removeSceneObject(list<SceneObject*>::iterator anchor)
{
	objects.erase(anchor);
}

void
PlayState::arrowCreated()
{
	arrowsInFlight++;
}

void
PlayState::arrowDestroyed()
{
	arrowsInFlight--;
}

void
PlayState::butterflyBorn()
{
	butterfliesAlive++;
}

void
PlayState::butterflyDied()
{
	butterfliesAlive--;
}

void
PlayState::generateRandomBallon(float delta) {
	// Se cuenta tiempo de juego (delta), no tiempo real
	balloonTimer += delta * Game::MS_PER_SECOND;
	if (balloonTimer < balloonDelay)
		return;

	balloonTimer -= balloonDelay;
	Texture* texture = getGame()->getTexture(Game::BALLOONS);
	float pos_x = uniform_real_distribution<float>(BALLOON_MIN_X, Game::WINDOW_WIDTH - Balloon::SIZE)(randomGenerator);
	float vel_y = uniform_real_distribution<float>(balloonSpeed * (1 - BALLOON_SPEED_VARIATION), balloonSpeed * (1 + BALLOON_SPEED_VARIATION))(randomGenerator);
	int color = uniform_int_distribution<int>(0, texture->getNumRows() - 1)(randomGenerator);

	addObject(new Balloon(this, texture, Point2D<>(pos_x, Game::WINDOW_HEIGHT), Vector2D<>(0, -vel_y), color, balloonPoints));
}

void
PlayState::generateRandomButterfly(int numButterfly) {
	Texture* texture = getGame()->getTexture(Game::BUTTERFLY);
	for (int i = 0; i < numButterfly; i++) {
		float pos_x = uniform_real_distribution<float>(BUTTERFLY_MIN_X, Game::WINDOW_WIDTH - Butterfly::SIZE)(randomGenerator);
		float pos_y = uniform_real_distribution<float>(0, Game::WINDOW_HEIGHT - Butterfly::SIZE)(randomGenerator);

		addObject(new Butterfly(this, texture, Point2D<>(pos_x, pos_y), Vector2D<>(0, 0)));
	}
}

bool
PlayState::checkCollision(const Rectangle& rect, int combo) {
	for (SceneObject* object : objects) {
		if (object->hit(rect)) {
			int points = object->getPoints(combo);
			score = max(0, score + points);		// la puntuación no baja de 0
			cout << "PUNTOS: " << score << endl;
			return points > 0;	// solo cuenta para el combo lo que da puntos: los globos
		}
	}
	return false;
}

void
PlayState::loadConfig(const string& filename)
{
	ifstream file(filename);
	if (!file)
		throw FileNotFoundError(filename);

	string text;
	int lineNumber = 0;
	while (getline(file, text)) {
		lineNumber++;
		istringstream line(text);	// se lee de la línea como si fuera un archivo

		string key;
		if (!(line >> key))		// línea vacía
			continue;

		readConfigOption(key, line, filename, lineNumber);

		if (!line)	// no había un número donde tocaba
			throw FileFormatError(filename, lineNumber, "valor no valido para " + key);
	}
}

void
PlayState::readConfigOption(const string& key, istream& line, const string& filename, int lineNumber)
{
	if (key == "arrows")
		line >> initialArrows;
	else if (key == "baldelay")
		line >> balloonDelay;
	else if (key == "balpoints")
		line >> balloonPoints;
	else if (key == "goal")
		line >> goal;
	else if (key == "balspeed") {
		line >> balloonSpeed;
		balloonSpeed *= Game::MS_PER_SECOND;	// el archivo lo da en píxeles por milisegundo
		if (line && balloonSpeed <= 0)
			throw FileFormatError(filename, lineNumber, "balspeed tiene que ser mayor que 0");
	}
	else if (key == "butterflies")
		line >> initialButterflies;
	else if (key == "bgcolor") {
		int r = 0, g = 0, b = 0;	// leídos como int, un Uint8 se leería como carácter
		line >> r >> g >> b;
		if (line && (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255))
			throw FileFormatError(filename, lineNumber, "componente de color fuera de 0-255");
		backgroundColor = { Uint8(r), Uint8(g), Uint8(b), SDL_ALPHA_OPAQUE };
	}
}

int
PlayState::getScore() const
{
	return score;
}

int
PlayState::getArrowsLeft() const
{
	return bow->getArrows();
}

float
PlayState::getRandom(float min, float max)
{
	return uniform_real_distribution<float>(min, max)(randomGenerator);
}

void
PlayState::clearScene() {
	for (auto it = objects.begin(); it != objects.end(); ) {
		SceneObject* object = *it;
		++it;
		if (object != bow)
			deleteObject(object);
	}
}

void
PlayState::saveState(const string& filename) const {
	ofstream file(filename);
	if (!file)
		throw FileNotFoundError(filename);	// no se ha podido abrir para escribir

	file << level << ' ' << score << '\n';	// cabecera: nivel y puntuación
	for (SceneObject* object : objects) {
		object->saveObject(file);
		file << '\n';
	}
	cout << "Partida guardada" << '\n';
}

void
PlayState::loadState(const string& filename) {
	ifstream file(filename);
	if (!file)
		throw FileNotFoundError(filename);

	string text;
	getline(file, text);
	istringstream header(text);
	if (!(header >> level >> score))
		throw FileFormatError(filename, 1, "cabecera no valida");

	goal = 0;
	loadConfig(levelFile(level));	// parámetros del nivel, antes de crear los objetos
	readSavedObjects(file, filename);

	if (bow == nullptr)
		throw FileFormatError(filename, 1, "falta el arco");
}

void
PlayState::readSavedObjects(istream& file, const string& filename)
{
	string text;
	int lineNumber = 1;	// la línea 1 es la cabecera
	while (getline(file, text)) {
		lineNumber++;
		istringstream line(text);	// se lee de la línea como si fuera un archivo

		char type;
		if (!(line >> type))		// línea vacía
			continue;

		addObject(loadObject(type, line, filename, lineNumber));

		if (!line)	// no había un número donde tocaba
			throw FileFormatError(filename, lineNumber, "datos no validos");
	}
}

SceneObject*
PlayState::loadObject(char type, istream& line, const string& filename, int lineNumber)
{
	switch (type) {
	case 'W':
		if (bow != nullptr)
			throw FileFormatError(filename, lineNumber, "hay mas de un arco");
		bow = new Bow(this, line);
		addEventListener(bow);		// el arco recibe los eventos del teclado
		return bow;
	case 'B':
		return new Balloon(this, balloonPoints, line);
	case 'A':
		return new Arrow(this, line);
	case 'F':
		return new Butterfly(this, line);
	default:
		throw FileFormatError(filename, lineNumber, "tipo de objeto desconocido: "s + type);
	}
}

bool
PlayState::nextLevel() {
	string filename = levelFile(level + 1);

	// Si no existe el siguiente nivel, no se puede pasar (update dará la victoria)
	if (!ifstream(filename))
		return false;

	level++;
	goal = 0;	// si el nivel no trae goal, nunca se pasa de él
	loadConfig(filename);
	clearScene();
	bow->setArrows(initialArrows);
	generateRandomButterfly(initialButterflies);
	return true;
}
