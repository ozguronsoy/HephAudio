#include "gtest/gtest.h"
#include "AudioEffects/Normalizer.h"
#include "AudioEffects/RmsNormalizer.h"
#include "TestUtils.h"

using namespace Heph;
using namespace HephAudio;

TEST(NormalizerTest, Normalizer) {
	{
		AudioBuffer buffer =
				TestUtils::GenerateSine(440, 4800, 48000, HEPHAUDIO_CH_LAYOUT_STEREO, 0.25);
		Normalizer normalizer(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.9), 0);
		normalizer.Process(buffer);
		EXPECT_NEAR(TestUtils::Peak(buffer, 0, 0, buffer.FrameCount()), 0.9, 1e-5);
		EXPECT_NEAR(TestUtils::Peak(buffer, 1, 0, buffer.FrameCount()), 0.9, 1e-5);
	}

	{
		AudioBuffer buffer =
				TestUtils::GenerateSine(440, 4800, 48000, HEPHAUDIO_CH_LAYOUT_STEREO, 0.25);
		for (size_t i = 0; i < buffer.FrameCount(); ++i) {
			buffer[i][1] *= 2;
		}
		Normalizer normalizer(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.9), 0);
		normalizer.Process(buffer);
		EXPECT_NEAR(TestUtils::Peak(buffer, 0, 0, buffer.FrameCount()), 0.9, 1e-5);
		EXPECT_NEAR(TestUtils::Peak(buffer, 1, 0, buffer.FrameCount()), 0.9, 1e-5);
	}

	{
		AudioBuffer buffer =
				TestUtils::GenerateSine(440, 48000, 48000, HEPHAUDIO_CH_LAYOUT_MONO, 0.25);
		Normalizer normalizer(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.9));
		normalizer.Process(buffer);
		EXPECT_LT(TestUtils::Peak(buffer, 0, 0, 100), 0.9);
		EXPECT_NEAR(TestUtils::Peak(buffer, 0, 24000, 24000), 0.9, 1e-3);
	}

	{
		AudioBuffer buffer(4800, HEPHAUDIO_CH_LAYOUT_MONO, 48000);
		Normalizer normalizer(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.9), 0);
		normalizer.Process(buffer);
		EXPECT_EQ(TestUtils::Peak(buffer, 0, 0, buffer.FrameCount()), 0);
	}

	Normalizer normalizer;
	EXPECT_THROW(normalizer.SetSmoothingFactor(1), InvalidArgumentException);
	EXPECT_THROW(normalizer.SetSmoothingFactor(-0.1), InvalidArgumentException);
	normalizer.SetSmoothingFactor(0.5);
	EXPECT_EQ(normalizer.GetSmoothingFactor(), 0.5);
	normalizer.SetPeakAmplitude(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.5));
	EXPECT_EQ(normalizer.GetPeakAmplitude(), HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.5));
}

TEST(NormalizerTest, RmsNormalizer) {
	{
		AudioBuffer buffer =
				TestUtils::GenerateSine(440, 4800, 48000, HEPHAUDIO_CH_LAYOUT_MONO, 0.25);
		RmsNormalizer normalizer(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.3), 0);
		normalizer.Process(buffer);
		EXPECT_NEAR(TestUtils::Rms(buffer, 0, 0, buffer.FrameCount()), 0.3, 1e-4);
	}

	{
		AudioBuffer buffer =
				TestUtils::GenerateSine(440, 4800, 48000, HEPHAUDIO_CH_LAYOUT_STEREO, 0.25);
		for (size_t i = 0; i < buffer.FrameCount(); ++i) {
			buffer[i][1] *= 2;
		}
		RmsNormalizer normalizer(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.3), 0);
		normalizer.Process(buffer);
		EXPECT_NEAR(TestUtils::Rms(buffer, 0, 0, buffer.FrameCount()), 0.3, 1e-4);
		EXPECT_NEAR(TestUtils::Rms(buffer, 1, 0, buffer.FrameCount()), 0.3, 1e-4);
	}

	{
		AudioBuffer buffer(4800, HEPHAUDIO_CH_LAYOUT_MONO, 48000);
		RmsNormalizer normalizer(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.3), 0);
		normalizer.Process(buffer);
		EXPECT_EQ(TestUtils::Peak(buffer, 0, 0, buffer.FrameCount()), 0);
	}

	RmsNormalizer normalizer;
	EXPECT_THROW(normalizer.SetSmoothingFactor(1), InvalidArgumentException);
	EXPECT_THROW(normalizer.SetTargetRms(-1), InvalidArgumentException);
	normalizer.SetTargetRms(0.2);
	EXPECT_EQ(normalizer.GetTargetRms(), 0.2);
}

TEST(NormalizerTest, RmsNormalizerRealtime) {
	RmsNormalizer normalizer(HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.3));
	for (size_t i = 0; i < 20; ++i) {
		AudioBuffer part =
				TestUtils::GenerateSine(1000, 480, 48000, HEPHAUDIO_CH_LAYOUT_MONO, 0.25);
		normalizer.Process(part);
		if (i == 0) {
			EXPECT_LT(TestUtils::Rms(part, 0, 0, 480), 0.29);
		} else {
			EXPECT_NEAR(TestUtils::Rms(part, 0, 0, 480), 0.3, 1e-3);
		}
	}

	normalizer.ResetInternalState();
	AudioBuffer part = TestUtils::GenerateSine(1000, 480, 48000, HEPHAUDIO_CH_LAYOUT_MONO, 0.25);
	normalizer.Process(part);
	EXPECT_LT(TestUtils::Rms(part, 0, 0, 480), 0.29);
}
