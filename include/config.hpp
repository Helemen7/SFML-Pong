#pragma once

#include <cstdint>

#include <format>
#include <string>

#include "SFML/Graphics/Color.hpp"

#include "SFML/System/String.hpp"
#include "SFML/System/Vector2.hpp"

#include "SFML/Window/Keyboard.hpp"

namespace conf {

namespace paddle {
constexpr float X_SIZE{20.f};
constexpr float Y_SIZE{150.f};
} // namespace paddle

namespace ball {
constexpr float RADIUS_PX{10.f};
} // namespace ball

namespace bind {

namespace start {
constexpr auto KEY{sf::Keyboard::Scan::Enter};
inline const auto KEY_NAME{sf::Keyboard::getDescription(KEY).toAnsiString()};
} // namespace start

namespace reset {
constexpr auto KEY{sf::Keyboard::Scan::R};
inline const auto KEY_NAME{sf::Keyboard::getDescription(KEY).toAnsiString()};
} // namespace reset

namespace quit {
constexpr auto KEY{sf::Keyboard::Scan::Q};
inline const auto KEY_NAME{sf::Keyboard::getDescription(KEY).toAnsiString()};
} // namespace quit

namespace movement {
constexpr auto LEFT_UP{sf::Keyboard::Key::W};
constexpr auto LEFT_DOWN{sf::Keyboard::Key::S};

constexpr auto RIGHT_UP{sf::Keyboard::Scan::Up};
constexpr auto RIGHT_DOWN{sf::Keyboard::Scan::Down};
} // namespace movement

} // namespace bind

namespace game {

namespace paddle {
constexpr float STEP_PX{10.f};

namespace color {
constexpr sf::Color LEFT{sf::Color::Red};
constexpr sf::Color RIGHT{sf::Color::Blue};
} // namespace color

} // namespace paddle

namespace ball {
constexpr sf::Color COLOR{sf::Color::White};
constexpr float MAX_ANGLE{75.f};

constexpr float BALL_PADDLE_SPEED_RATIO{2.f};

constexpr float STEP_PX{paddle::STEP_PX * BALL_PADDLE_SPEED_RATIO};
} // namespace ball

namespace window {
constexpr std::uint32_t X_SIZE{1280u};
constexpr std::uint32_t Y_SIZE{720u};

constexpr sf::Vector2u SIZE{X_SIZE, Y_SIZE};

constexpr sf::Vector2f CENTER{X_SIZE / 2.f, Y_SIZE / 2.f};
constexpr sf::Vector2f TOP_LEFT{0.f, 0.f};
constexpr sf::Vector2f TOP_RIGHT{X_SIZE, 0.f};
constexpr sf::Vector2f BOTTOM_LEFT{0.f, Y_SIZE};
constexpr sf::Vector2f BOTTOM_RIGHT{X_SIZE, Y_SIZE};

constexpr std::string TITLE{"Pong"};

constexpr bool USE_VSYNC{true};
constexpr unsigned FRAMERATE{60u}; // NOTE: Only used if USE_VSYNC is 'false'

namespace start {
inline const auto TEXT{
    std::format("Press {} to start", conf::bind::start::KEY_NAME)};
} // namespace start

namespace score {
constexpr unsigned FONT_SIZE{100u};
} // namespace score

namespace reset {
inline const auto TEXT{
    std::format("Press {} to reset", conf::bind::reset::KEY_NAME)};
} // namespace reset

namespace quit {
inline const auto TEXT{
    std::format("Press {} to quit", conf::bind::quit::KEY_NAME)};
}

} // namespace window

} // namespace game

namespace position {
namespace paddle {
constexpr sf::Vector2f LEFT{
    0, (conf::game::window::Y_SIZE - conf::paddle::Y_SIZE) / 2.f};
constexpr sf::Vector2f RIGHT{
    conf::game::window::X_SIZE - conf::paddle::X_SIZE,
    (conf::game::window::Y_SIZE - conf::paddle::Y_SIZE) / 2.f};

} // namespace paddle
} // namespace position

} // namespace conf
