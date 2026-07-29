// WARN: To edit any sizes or mechanics refer to include/config.hpp, as there
// are no hardcoded constants elsewhere.

#include "Pong.hpp"
#include "State.hpp"

int main() {
	Pong pong;
	while (pong.getStatus().isNot(Status::STOPPED)) {
		pong.step();
	}
	return 0;
}
