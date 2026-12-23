#include "gtest/gtest.h"
#include "AudioEffects/Chorus.h"
#include "AudioEffects/Flanger.h"
#include "AudioEffects/Tremolo.h"
#include "AudioEffects/Vibrato.h"
#include "Oscillators/SineWaveOscillator.h"
#include "TestUtils.h"
#include <cmath>

using namespace Heph;
using namespace HephAudio;

TEST(ModulationTest, Tremolo) {
	{
		AudioBuffer buffer =
				TestUtils::GenerateConstant(1.0, 4800, 48000, HEPHAUDIO_CH_LAYOUT_STEREO);
		Tremolo tremolo(1.0, SineWaveOscillator(1.0, 10, 48000, 0));
		tremolo.Process(buffer);

		EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[0][0]), 0.5, 1e-6);
		EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[1200][0]), 1.0, 1e-6);
		EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[2400][1]), 0.5, 1e-6);
		EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[3600][1]), 0.0, 1e-6);
	}

	{
		AudioBuffer buffer =
				TestUtils::GenerateConstant(1.0, 4800, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
		Tremolo tremolo(0.5, SineWaveOscillator(1.0, 10, 48000, 0));
		EXPECT_EQ(tremolo.GetDepth(), 0.5);
		tremolo.Process(buffer);

		EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[1200][0]), 1.0, 1e-6);
		EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[3600][0]), 0.5, 1e-6);
	}

	{
		AudioBuffer expected =
				TestUtils::GenerateConstant(1.0, 4800, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
		Tremolo(1.0, SineWaveOscillator(1.0, 10, 48000, 0)).Process(expected);

		Tremolo tremolo(1.0, SineWaveOscillator(1.0, 10, 48000, 0));
		for (size_t i = 0; i < 4800; i += 480) {
			AudioBuffer part =
					TestUtils::GenerateConstant(1.0, 480, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
			tremolo.Process(part);
			for (size_t j = 0; j < 480; ++j) {
				ASSERT_EQ(part[j][0], expected[i + j][0]);
			}
		}
	}
}

TEST(ModulationTest, DelayEffects) {
	const AudioBuffer input =
			TestUtils::GenerateSine(937.5, 48000, 48000, HEPHAUDIO_CH_LAYOUT_STEREO, 0.5);
	const double inputRms = TestUtils::Rms(input, 0, 0, input.FrameCount());
	const SineWaveOscillator lfo(1.0, 2, 48000, 0);

	Vibrato vibrato(1.0, 0.5, lfo);
	Chorus chorus(0.5, 10, 5, 0.5, lfo);
	Flanger flanger(0.5, 1, 2, lfo);
	EXPECT_EQ(vibrato.GetExtent(), 0.5);
	EXPECT_EQ(chorus.GetExtent(), 0.5);
	EXPECT_EQ(flanger.GetConstantDelay(), 1);
	EXPECT_EQ(flanger.GetVariableDelay(), 2);
	EXPECT_THROW(flanger.SetConstantDelay(-1), InvalidArgumentException);
	EXPECT_THROW(flanger.SetVariableDelay(-1), InvalidArgumentException);

	for (AudioEffect* pEffect :
			std::initializer_list<AudioEffect*>{ &vibrato, &chorus, &flanger }) {
		SCOPED_TRACE(pEffect->Name());
		AudioBuffer buffer = input;
		pEffect->Process(buffer);

		ASSERT_EQ(buffer.FrameCount(), input.FrameCount());
		ASSERT_EQ(buffer.FormatInfo(), input.FormatInfo());
		for (size_t i = 0; i < buffer.FrameCount(); ++i) {
			ASSERT_TRUE(std::isfinite(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[i][0])));
			ASSERT_TRUE(std::isfinite(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[i][1])));
		}
		EXPECT_GT(TestUtils::Rms(buffer, 0, 0, buffer.FrameCount()), inputRms * 0.25);
		EXPECT_NE(buffer, input);
	}
}
