#include <stdexcept>

#include "Pong.hpp"

#include "Font.hpp"
#include "config.hpp"

#include "SFML/Graphics.hpp"

Pong::Pong()
    : window(sf::VideoMode(conf::game::window::SIZE),
	     conf::game::window::TITLE),
      left_paddle(window, conf::position::paddle::LEFT,
		  conf::game::paddle::color::LEFT),
      right_paddle(window, conf::position::paddle::RIGHT,
		   conf::game::paddle::color::RIGHT),
      ball(window) {
	if (conf::game::window::USE_VSYNC) {
		window.setVerticalSyncEnabled(true);
	} else {
		window.setFramerateLimit(conf::game::window::FRAMERATE);
	}

	if (!font.openFromMemory(JETBRAINS_MONO_DATA, JETBRAINS_MONO_LEN)) {
		throw std::runtime_error("Could not open font");
	}

	left_score = 0u;
	right_score = 0u;

	window.clear();
	drawStartScreen();
	window.display();
}

void Pong::reset() {
	ball.reset();
	left_paddle.reset();
	right_paddle.reset();
}

const Status &Pong::getStatus() { return this->status; }

void Pong::step() {
	handleEvents();

	if (status.is(Status::RUNNING)) {

		ball.move();

		if (ball.bounds().findIntersection(left_paddle.bounds())) {

			auto hitPos{(ball.center().y - left_paddle.center().y) /
				    (conf::paddle::Y_SIZE / 2)};

			float theta = conf::game::ball::MAX_ANGLE * hitPos;

			ball.rewind();
			ball.move(sf::degrees(theta));

		} else if (ball.bounds().findIntersection(
			       right_paddle.bounds())) {

			auto hitPos{
			    (ball.center().y - right_paddle.center().y) /
			    (conf::paddle::Y_SIZE / 2)};

			float theta = conf::game::ball::MAX_ANGLE * hitPos;

			ball.rewind();
			ball.move(sf::degrees(180.f - theta));
		} else if (ball.center().y <= conf::ball::RADIUS_PX ||
			   ball.center().y >= conf::game::window::Y_SIZE -
						  conf::ball::RADIUS_PX) {

			ball.rewind();
			ball.move(sf::degrees(-ball.getHeading().asDegrees()));

		} else if (ball.center().x <= conf::ball::RADIUS_PX ||
			   ball.center().x >= conf::game::window::X_SIZE -
						  conf::ball::RADIUS_PX) {

			if (ball.center().x <= conf::ball::RADIUS_PX) {
				++right_score;
			} else {
				++left_score;
			}

			status.set(Status::WAITING_FOR_RESET);

			window.clear();
			drawResetScreen();
			window.display();
		}

		if (status.is(Status::RUNNING)) {
			window.clear();
			drawAll();
			window.display();
		}
	}
}

void Pong::handleEvents() {
	while (const auto &event = window.pollEvent()) {
		if (event->is<sf::Event::Closed>()) {
			status.set(Status::STOPPED);
			window.close();
			return;
		}
	}

	if (sf::Keyboard::isKeyPressed(conf::bind::quit::KEY)) {
		status.set(Status::STOPPED);
		window.close();
		return;
	}

	if (status.is(Status::RUNNING)) {
		if (sf::Keyboard::isKeyPressed(conf::bind::movement::LEFT_UP)) {
			left_paddle.move(Paddle::Direction::UP);
		}
		if (sf::Keyboard::isKeyPressed(
			conf::bind::movement::LEFT_DOWN)) {
			left_paddle.move(Paddle::Direction::DOWN);
		}
		if (sf::Keyboard::isKeyPressed(
			conf::bind::movement::RIGHT_UP)) {
			right_paddle.move(Paddle::Direction::UP);
		}
		if (sf::Keyboard::isKeyPressed(
			conf::bind::movement::RIGHT_DOWN)) {
			right_paddle.move(Paddle::Direction::DOWN);
		}
	} else if (status.is(Status::START)) {
		if (sf::Keyboard::isKeyPressed(conf::bind::start::KEY)) {
			status.set(Status::RUNNING);
		}
	} else if (status.is(Status::WAITING_FOR_RESET)) {
		if (sf::Keyboard::isKeyPressed(conf::bind::reset::KEY)) {
			reset();
			status.set(Status::RUNNING);
		}
	}
}

void Pong::drawAll() {
	left_paddle.draw();
	right_paddle.draw();
	ball.draw();
}

void Pong::drawStartScreen() {
	sf::Text start_text(font, conf::game::window::start::TEXT);

	{
		auto bounds = start_text.getLocalBounds();
		start_text.setOrigin((bounds.size / 2.f) + bounds.position);
		start_text.setPosition(conf::game::window::CENTER);
	}

	window.draw(start_text);

	sf::Text quit_text(font, conf::game::window::quit::TEXT);

	{
		auto bounds = quit_text.getLocalBounds();
		quit_text.setOrigin(sf::Vector2f({0.f, bounds.size.y}) +
				    bounds.position);
		quit_text.setPosition(conf::game::window::BOTTOM_LEFT);
	}

	window.draw(quit_text);
}

void Pong::drawResetScreen() {
	drawAll();

	sf::Text left_text(font, std::to_string(left_score),
			   conf::game::window::score::FONT_SIZE);
	sf::Text dash_text(font, " - ", conf::game::window::score::FONT_SIZE);
	sf::Text right_text(font, std::to_string(right_score),
			    conf::game::window::score::FONT_SIZE);

	left_text.setFillColor(conf::game::paddle::color::LEFT);
	dash_text.setFillColor(sf::Color::White);
	right_text.setFillColor(conf::game::paddle::color::RIGHT);

	left_text.setStyle(sf::Text::Bold);
	dash_text.setStyle(sf::Text::Bold);
	right_text.setStyle(sf::Text::Bold);

	auto left_bounds = left_text.getLocalBounds();
	auto y_center{(left_bounds.size.y / 2.f) + left_bounds.position.y};

	left_text.setOrigin(
	    {left_bounds.size.x + left_bounds.position.x, y_center});
	left_text.setPosition({conf::game::window::CENTER.x - 60.f,
			       conf::game::window::CENTER.y});

	auto dash_bounds = dash_text.getLocalBounds();
	dash_text.setOrigin(
	    {(dash_bounds.size.x / 2.f) + dash_bounds.position.x, y_center});
	dash_text.setPosition(conf::game::window::CENTER);

	auto right_bounds = right_text.getLocalBounds();
	right_text.setOrigin({right_bounds.position.x, y_center});
	right_text.setPosition({conf::game::window::CENTER.x + 60.f,
				conf::game::window::CENTER.y});

	window.draw(left_text);
	window.draw(dash_text);
	window.draw(right_text);

	sf::Text reset_text(font, conf::game::window::reset::TEXT);
	auto reset_bounds = reset_text.getLocalBounds();
	reset_text.setOrigin(reset_bounds.size + reset_bounds.position);
	reset_text.setPosition(conf::game::window::BOTTOM_RIGHT);

	window.draw(reset_text);

	sf::Text quit_text(font, conf::game::window::quit::TEXT);
	{
		auto bounds = quit_text.getLocalBounds();
		quit_text.setOrigin(sf::Vector2f({bounds.size.x, 0.f}) +
				    bounds.position);
		quit_text.setPosition(conf::game::window::BOTTOM_LEFT);
	}

	window.draw(quit_text);
}
