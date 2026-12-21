// Plays a generated 440 Hz sine wave.
#include <Audio.h>
#include <Oscillators/SineWaveOscillator.h>
#include <iostream>

using namespace Heph;
using namespace HephAudio;

int main() {
	Exception::OnException = HEPH_EXCEPTION_DEFAULT_HANDLER;

	Audio audio;
	audio.InitializeRender();

	// An audio object with 1 second of audio in the device's format.
	const AudioFormatInfo& format = audio.GetRenderFormat();
	AudioObject* pObject = audio.CreateAudioObject(
			"sine wave", format.sampleRate, format.channelLayout, format.sampleRate);

	SineWaveOscillator oscillator(0.5, 440.0, format.sampleRate, 0.0);
	for (size_t i = 0; i < pObject->buffer.FrameCount(); ++i) {
		for (size_t j = 0; j < format.channelLayout.count; ++j) {
			pObject->buffer[i][j] = HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT((float)oscillator[i]);
		}
	}

	pObject->playCount = HEPHAUDIO_INFINITE_LOOP;
	pObject->Resume();

	std::cout << "Playing a 440 Hz sine wave, press enter to exit." << std::endl;
	std::cin.get();

	return 0;
}
