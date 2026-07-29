#pragma once

#include <cstdint>

#include "Ball.hpp"
#include "Paddle.hpp"
#include "State.hpp"

#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderWindow.hpp"

class Pong {
      public:
	Pong();
	const Status &getStatus();
	void step();

      private:
	Status status;
	sf::RenderWindow window;
	sf::Font font;

	Paddle left_paddle;
	Paddle right_paddle;

	std::uint_fast16_t left_score;
	std::uint_fast16_t right_score;

	Ball ball;

	void drawStartScreen();
	void drawResetScreen();

	void drawAll();
	void handleEvents();

	void reset();
};
