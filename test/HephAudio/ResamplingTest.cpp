#include "gtest/gtest.h"
#include "AudioEffects/PitchShifter.h"
#include "AudioEffects/Resampler.h"
#include "AudioEffects/TimeStretcher.h"
#include "Windows/HannWindow.h"
#include "TestUtils.h"

using namespace Heph;
using namespace HephAudio;

static constexpr double FREQUENCY = 937.5;

TEST(ResamplingTest, Resampler) {
	{
		AudioBuffer buffer =
				TestUtils::GenerateSine(FREQUENCY, 48000, 48000, HEPHAUDIO_CH_LAYOUT_STEREO);
		Resampler resampler(24000);
		EXPECT_EQ(resampler.GetOutputSampleRate(), 24000);
		resampler.Process(buffer);

		ASSERT_EQ(buffer.FrameCount(), 24000);
		EXPECT_EQ(buffer.FormatInfo().sampleRate, 24000);
		EXPECT_EQ(buffer.FormatInfo().channelLayout, HEPHAUDIO_CH_LAYOUT_STEREO);
		EXPECT_NEAR(TestUtils::DominantFrequency(buffer, 0, 4096, 8192), FREQUENCY, 3);
		EXPECT_NEAR(TestUtils::DominantFrequency(buffer, 1, 4096, 8192), FREQUENCY, 3);
	}

	{
		AudioBuffer buffer =
				TestUtils::GenerateSine(FREQUENCY, 48000, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
		Resampler resampler(96000);
		resampler.Process(buffer);

		ASSERT_EQ(buffer.FrameCount(), 96000);
		EXPECT_EQ(buffer.FormatInfo().sampleRate, 96000);
		EXPECT_NEAR(TestUtils::DominantFrequency(buffer, 0, 16384, 16384), FREQUENCY, 6);
	}

	Resampler resampler;
	EXPECT_THROW(resampler.SetOutputSampleRate(0), InvalidArgumentException);
}

TEST(ResamplingTest, TimeStretcher) {
	for (const double speed : { 0.5, 2.0 }) {
		SCOPED_TRACE("speed " + std::to_string(speed));
		AudioBuffer buffer =
				TestUtils::GenerateSine(FREQUENCY, 96000, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
		TimeStretcher stretcher(speed);
		EXPECT_EQ(stretcher.GetSpeed(), speed);
		stretcher.Process(buffer);

		ASSERT_EQ(buffer.FrameCount(), (size_t)(96000 / speed));
		EXPECT_EQ(buffer.FormatInfo().sampleRate, 48000);
		EXPECT_NEAR(TestUtils::DominantFrequency(buffer, 0, buffer.FrameCount() / 2 - 4096, 8192),
				FREQUENCY, 12);
	}
}

TEST(ResamplingTest, PitchShifter) {
	AudioBuffer buffer = TestUtils::GenerateSine(FREQUENCY, 48000, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
	PitchShifter shifter(12, 512, HannWindow(2048));
	EXPECT_NEAR(shifter.GetToneChange(), 12, 1e-9);
	shifter.Process(buffer);

	ASSERT_EQ(buffer.FrameCount(), 48000);
	EXPECT_NEAR(TestUtils::DominantFrequency(buffer, 0, 16384, 16384), FREQUENCY * 2, 12);

	shifter.SetToneChange(-12);
	EXPECT_NEAR(shifter.GetToneChange(), -12, 1e-9);
}
