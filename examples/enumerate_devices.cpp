// Lists the audio devices, and plays a sine wave on the default output device.
#include <Audio.h>
#include <iostream>

using namespace Heph;
using namespace HephAudio;

void PrintDevice(const EventParams& params) {
	const AudioDevice& device = ((AudioDeviceEventArgs*)params.pArgs)->audioDevice;
	std::cout << "Device changed: " << device.name << std::endl;
}

int main() {
	Exception::OnException = HEPH_EXCEPTION_DEFAULT_HANDLER;

	Audio audio;

	for (const AudioDevice& device : audio.GetAudioDevices(AudioDeviceType::All)) {
		std::cout << ((device.type == AudioDeviceType::Render) ? "output: " : "input:  ")
				  << device.name << (device.isDefault ? " (default)" : "") << std::endl;
	}

	// Raised when a device is connected or disconnected.
	audio.OnAudioDeviceAdded = &PrintDevice;
	audio.OnAudioDeviceRemoved = &PrintDevice;

	// Pass a device to use it instead of the default one.
	AudioDevice device = audio.GetDefaultAudioDevice(AudioDeviceType::Render);
	audio.InitializeRender(&device, HEPHAUDIO_CH_LAYOUT_STEREO, 48000);
	std::cout << "Rendering with " << audio.GetRenderDevice().name << std::endl;

	std::cout << "Connect or disconnect a device, press enter to exit." << std::endl;
	std::cin.get();

	return 0;
}
