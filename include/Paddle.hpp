#pragma once

#include <cstdint>

#include <utility>

#include "config.hpp"

#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"

class Paddle {
      public:
	enum class Direction : std::int8_t {
		UP = -1, // Coherent with SFML coordinates
		DOWN = 1,
	};

	friend constexpr auto operator+(Paddle::Direction dir) noexcept {
		return std::to_underlying(dir);
	}

	Paddle(sf::RenderWindow &win, sf::Vector2f start_pos_, sf::Color color)
	    : window(win), start_pos(start_pos_) {
		shape.setSize({conf::paddle::X_SIZE, conf::paddle::Y_SIZE});
		shape.setPosition(start_pos);
		shape.setFillColor(color);
	}

	void reset() { shape.setPosition(start_pos); }

	void draw() { window.draw(shape); }

	void move(Direction dir) {
		auto pos = shape.getPosition();
		shape.setPosition(
		    {pos.x,
		     std::clamp(
			 pos.y + conf::game::paddle::STEP_PX * (+dir), 0.f,
			 conf::game::window::Y_SIZE - conf::paddle::Y_SIZE)});
	}

	sf::Vector2f center() const {
		return shape.getPosition() +
		       sf::Vector2f({conf::paddle::X_SIZE / 2.f,
				     conf::paddle::Y_SIZE / 2.f});
	}

	auto bounds() const { return shape.getGlobalBounds(); }

      private:
	sf::RectangleShape shape;
	sf::RenderWindow &window;

	sf::Vector2f start_pos;
};
