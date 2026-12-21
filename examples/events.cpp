// Shows how events call their handlers.
#include <Event.h>
#include <iostream>
#include <string>

using namespace Heph;

void Greet(const EventParams& params) {
	const std::string* pName = (const std::string*)params.userEventArgs["name"];
	std::cout << "Hello, " << *pName << "!" << std::endl;
}

void Stop(const EventParams& params) {
	std::cout << "Stopping, the next handler won't be called." << std::endl;
	params.pResult->isHandled = true;
}

void NeverCalled(const EventParams& params) {
	std::cout << "This is never printed." << std::endl;
}

int main() {
	const std::string name = "HephAudio";

	Event event;
	event = &Greet; // Replaces the handlers.
	event += &Stop; // Adds a handler, called in the order they are added.
	event += &NeverCalled;

	// Your own data, as pointers that must exist while the event is raised.
	event.userEventArgs.Add("name", (void*)&name);

	// Raise the event, the args and the result can be nullptr.
	EventArgs args;
	EventResult result;
	event(&args, &result);

	return 0;
}
