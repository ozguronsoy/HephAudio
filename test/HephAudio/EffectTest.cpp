#include "gtest/gtest.h"
#include "AudioEffects/ArctanDistortion.h"
#include "AudioEffects/BandCutFilter.h"
#include "AudioEffects/BandPassFilter.h"
#include "AudioEffects/ChannelMapper.h"
#include "AudioEffects/Chorus.h"
#include "AudioEffects/CubicDistortion.h"
#include "AudioEffects/Echo.h"
#include "AudioEffects/Equalizer.h"
#include "AudioEffects/Flanger.h"
#include "AudioEffects/HardClipDistortion.h"
#include "AudioEffects/HighPassFilter.h"
#include "AudioEffects/LinearFadeIn.h"
#include "AudioEffects/LinearFadeOut.h"
#include "AudioEffects/LinearPanning.h"
#include "AudioEffects/LowPassFilter.h"
#include "AudioEffects/Normalizer.h"
#include "AudioEffects/Overdrive.h"
#include "AudioEffects/PitchShifter.h"
#include "AudioEffects/SineLawPanning.h"
#include "AudioEffects/Spatializer.h"
#include "AudioEffects/SquareLawPanning.h"
#include "AudioEffects/Tremolo.h"
#include "AudioEffects/Vibrato.h"
#include "Oscillators/SineWaveOscillator.h"
#include "Windows/HannWindow.h"
#include "TestUtils.h"
#include <cmath>
#include <memory>
#include <vector>

using namespace Heph;
using namespace HephAudio;

static constexpr size_t FRAME_COUNT = 48000;
static constexpr size_t RENDER_FRAME_COUNT = 480;
static constexpr size_t TAIL_FRAME_COUNT = 2048;

static AudioBuffer GenerateInput() {
	AudioBuffer input =
			TestUtils::GenerateSine(187.5, FRAME_COUNT, 48000, HEPHAUDIO_CH_LAYOUT_STEREO, 0.25);
	for (const double frequency : { 2343.75, 9375.0 }) {
		const AudioBuffer sine = TestUtils::GenerateSine(
				frequency, FRAME_COUNT, 48000, HEPHAUDIO_CH_LAYOUT_STEREO, 0.25);
		for (size_t i = 0; i < FRAME_COUNT; ++i) {
			for (size_t j = 0; j < 2; ++j) {
				input[i][j] += sine[i][j];
			}
		}
	}
	return input;
}

static std::vector<std::unique_ptr<AudioEffect>> CreateEffects() {
	const SineWaveOscillator lfo(1.0, 2, 48000, 0);
	std::vector<std::unique_ptr<AudioEffect>> effects;
	effects.push_back(std::make_unique<ArctanDistortion>(1));
	effects.push_back(std::make_unique<CubicDistortion>(1));
	effects.push_back(std::make_unique<HardClipDistortion>(-6.0));
	effects.push_back(std::make_unique<Overdrive>(1));
	effects.push_back(std::make_unique<ChannelMapper>(HEPHAUDIO_CH_LAYOUT_MONO));
	effects.push_back(std::make_unique<Tremolo>(1.0, lfo));
	effects.push_back(std::make_unique<Vibrato>(1.0, 0.5, lfo));
	effects.push_back(std::make_unique<Chorus>(0.5, 10, 5, 0.5, lfo));
	effects.push_back(std::make_unique<Flanger>(0.5, 1, 2, lfo));
	effects.push_back(std::make_unique<Echo>(2, 0.1, 0.5, 0, 0.2));
	effects.push_back(std::make_unique<LinearFadeIn>(0.5));
	effects.push_back(std::make_unique<LinearFadeOut>(0.5, 0.25));
	effects.push_back(std::make_unique<LinearPanning>(0.5));
	effects.push_back(std::make_unique<SineLawPanning>(0.5));
	effects.push_back(std::make_unique<SquareLawPanning>(0.5));
	effects.push_back(std::make_unique<Equalizer>(512, HannWindow(2048),
			std::initializer_list<Equalizer::FrequencyRange>{
				Equalizer::FrequencyRange(2000, 3000, 0.5) }));
	effects.push_back(std::make_unique<LowPassFilter>(1000, 512, HannWindow(2048)));
	effects.push_back(std::make_unique<HighPassFilter>(1000, 512, HannWindow(2048)));
	effects.push_back(std::make_unique<BandPassFilter>(1000, 5000, 512, HannWindow(2048)));
	effects.push_back(std::make_unique<BandCutFilter>(1000, 5000, 512, HannWindow(2048)));
	effects.push_back(std::make_unique<PitchShifter>(12, 512, HannWindow(2048)));
	effects.push_back(std::make_unique<Spatializer>(90.0f, 0.0f, 512, HannWindow(2048)));
	effects.push_back(std::make_unique<Normalizer>(
			(heph_audio_sample_t)HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.9)));
	return effects;
}

static double MaxDifference(
		const AudioBuffer& expected, const AudioBuffer& actual, size_t frameCount) {
	double difference = 0;
	for (size_t i = 0; i < frameCount; ++i) {
		for (size_t j = 0; j < expected.FormatInfo().channelLayout.count; ++j) {
			difference = HEPH_MATH_MAX(difference,
					fabs(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(expected[i][j]) -
							HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(actual[i][j])));
		}
	}
	return difference;
}

TEST(EffectTest, Realtime) {
	const AudioBuffer input = GenerateInput();
	for (const std::unique_ptr<AudioEffect>& effect : CreateEffects()) {
		SCOPED_TRACE(effect->Name());
		ASSERT_TRUE(effect->HasRTSupport());

		AudioBuffer expected = input;
		effect->ResetInternalState();
		effect->Process(expected);

		const size_t requiredFrameCount =
				effect->CalculateRequiredFrameCount(RENDER_FRAME_COUNT, input.FormatInfo());
		ASSERT_EQ(effect->CalculateAdvanceSize(RENDER_FRAME_COUNT, input.FormatInfo()),
				RENDER_FRAME_COUNT);

		AudioBuffer actual;
		effect->ResetInternalState();
		for (size_t i = 0; i < FRAME_COUNT; i += RENDER_FRAME_COUNT) {
			AudioBuffer part = input.SubBuffer(i, requiredFrameCount);
			effect->Process(part, 0, RENDER_FRAME_COUNT);
			part = part.SubBuffer(0, RENDER_FRAME_COUNT);
			if (i == 0) {
				actual = std::move(part);
			} else {
				actual.Append(part);
			}
		}

		ASSERT_EQ(actual.FrameCount(), expected.FrameCount());
		ASSERT_EQ(actual.FormatInfo(), expected.FormatInfo());
		EXPECT_LE(MaxDifference(expected, actual, FRAME_COUNT - TAIL_FRAME_COUNT), 1e-6);
	}
}

TEST(EffectTest, Multithreading) {
	const AudioBuffer input = GenerateInput();
	for (const std::unique_ptr<AudioEffect>& effect : CreateEffects()) {
		SCOPED_TRACE(effect->Name());
		ASSERT_TRUE(effect->HasMTSupport());

		AudioBuffer expected = input;
		effect->ResetInternalState();
		effect->Process(expected);

		effect->SetThreadCount(4);
		EXPECT_EQ(effect->GetThreadCount(), 4);
		AudioBuffer actual = input;
		effect->ResetInternalState();
		effect->Process(actual);

		ASSERT_EQ(actual.FrameCount(), expected.FrameCount());
		ASSERT_EQ(actual.FormatInfo(), expected.FormatInfo());
		EXPECT_LE(MaxDifference(expected, actual, FRAME_COUNT), 1e-6);
	}
}
