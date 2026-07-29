#pragma once

#include "config.hpp"

#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"

class Ball {
      public:
	Ball(sf::RenderWindow &win) : window(win), shape(), heading() {
		shape.setRadius(conf::ball::RADIUS_PX);
		shape.setOrigin({conf::ball::RADIUS_PX, conf::ball::RADIUS_PX});
		shape.setPosition(conf::game::window::CENTER);
		shape.setFillColor(conf::game::ball::COLOR);
	}

	void reset() {
		shape.setPosition(conf::game::window::CENTER);
		heading = sf::degrees(0);
	}

	void move(sf::Angle theta) {
		heading = theta;

		shape.move(
		    {std::cos(theta.asRadians()) * conf::game::ball::STEP_PX,
		     std::sin(theta.asRadians()) * conf::game::ball::STEP_PX});
	}

	void move() { move(heading); }

	void draw() { window.draw(shape); }

	auto bounds() const { return shape.getGlobalBounds(); }

	sf::Vector2f center() const { return shape.getPosition(); }

	auto getHeading() const { return heading; }

	void rewind() {
		shape.move(
		    {-std::cos(heading.asRadians()) * conf::game::ball::STEP_PX,
		     -std::sin(heading.asRadians()) *
			 conf::game::ball::STEP_PX});
	}

      private:
	sf::RenderWindow &window;
	sf::CircleShape shape;
	sf::Angle heading;
};
