#pragma once

#include <functional>
#include <list>

#include "label.h"
#include "eventHandler.h"

class Button : public Label, public EventHandler
{
public:
	// Tipo de la función que se ejecuta al pulsar el botón
	using Callback = std::function<void()>;

private:
	static constexpr SDL_Color HIGHLIGHT_COLOR = { 200, 40, 30, SDL_ALPHA_OPAQUE };	// rojo

	Callback callback;		// lo que se ejecuta al pulsarlo
	bool mouseOver = false;	// el ratón está encima

	// El botón de la ventana está dentro del botón
	bool contains(float x, float y) const;

public:
	Button(GameState* state, Texture* texture, Point2D<> center);

	// Fija la función que se ejecutará al pulsar el botón
	void connect(Callback newCallback);

	void render() const override;
	bool update(float delta) override;
	void handleEvent(const SDL_Event& event) override;
};

