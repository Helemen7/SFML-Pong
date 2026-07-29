#pragma once

#include <cstdint>

class Status {
      public:
	enum class State : std::uint8_t {
		START,
		RUNNING,
		WAITING_FOR_RESET,
		STOPPED,
	};

	using enum State;

	Status() = default;
	Status(State val) : value(val) {}

	State get() const { return value; }
	void set(State newState) { this->value = newState; }

	bool is(const Status &other) const { return is(other.value); }

	bool is(const State &other) const { return other == this->value; }
	bool isNot(const State &other) const { return !is(other); }
	bool isNot(const Status &other) const { return !is(other); }

      private:
	State value{State::START};
};
