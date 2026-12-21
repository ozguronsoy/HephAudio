// Shows how to handle the errors.
#include <Audio.h>
#include <Exceptions/ExceptionEventArgs.h>
#include <iostream>

using namespace Heph;
using namespace HephAudio;

// Called for every error, even the ones that are not thrown.
void LogException(const EventParams& params) {
	const Exception& ex = ((ExceptionEventArgs*)params.pArgs)->exception;
	std::cout << "[" << ex.GetName() << "] " << ex.GetMethod() << ": " << ex.what() << std::endl;
}

int main() {
	Exception::OnException = &LogException; // Or HEPH_EXCEPTION_DEFAULT_HANDLER.

	Audio audio;

	try {
		audio.Play("missing_file.wav");
	} catch (const Exception& ex) {
		std::cout << "Caught " << ex.GetName() << std::endl;
	}

	// The last errors are also stored.
	std::cout << "Errors so far: " << Exception::GetExceptions().size() << std::endl;

	return 0;
}
