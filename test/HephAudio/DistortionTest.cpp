#include "gtest/gtest.h"
#include "AudioEffects/ArctanDistortion.h"
#include "AudioEffects/CubicDistortion.h"
#include "AudioEffects/HardClipDistortion.h"
#include "AudioEffects/Overdrive.h"
#include "TestUtils.h"
#include <cmath>

using namespace Heph;
using namespace HephAudio;

static AudioBuffer Distort(AudioEffect& effect, std::initializer_list<double> samples) {
	AudioBuffer buffer(samples.size(), HEPHAUDIO_CH_LAYOUT_MONO, 48000);
	size_t i = 0;
	for (double sample : samples) {
		buffer[i++][0] = HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(sample);
	}
	effect.Process(buffer);
	return buffer;
}

TEST(DistortionTest, ArctanDistortion) {
	ArctanDistortion distortion(1);
	EXPECT_EQ(distortion.GetFactor(), 1);

	const AudioBuffer buffer = Distort(distortion, { 0, 0.5, -0.5, 0.25 });
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[0][0]), 0.0, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[1][0]), 0.5, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[2][0]), -0.5, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[3][0]), atan(0.5) * 2 / HEPH_MATH_PI, 1e-6);

	EXPECT_THROW(distortion.SetFactor(-1), InvalidArgumentException);
}

TEST(DistortionTest, CubicDistortion) {
	CubicDistortion distortion(1);
	EXPECT_EQ(distortion.GetFactor(), 1);

	const AudioBuffer buffer = Distort(distortion, { 0, 0.25, -0.25 });
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[0][0]), 0.0, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[1][0]), 0.5 - 0.125 / 3, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[2][0]), -0.5 + 0.125 / 3, 1e-6);

	EXPECT_THROW(distortion.SetFactor(-1), InvalidArgumentException);
	EXPECT_THROW(distortion.SetFactor(11), InvalidArgumentException);
}

TEST(DistortionTest, HardClipDistortion) {
	HardClipDistortion distortion(GainToDecibel(0.5));
	EXPECT_NEAR(distortion.GetClippingLevel(), GainToDecibel(0.5), 1e-5);

	const AudioBuffer buffer = Distort(distortion, { 0.8, -0.8, 0.3, -0.3 });
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[0][0]), 0.5, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[1][0]), -0.5, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[2][0]), 0.3, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[3][0]), -0.3, 1e-6);

	EXPECT_THROW(distortion.SetClippingLevel(1), InvalidArgumentException);
}

TEST(DistortionTest, Overdrive) {
	Overdrive overdrive(1);
	EXPECT_EQ(overdrive.GetDrive(), 1);

	const AudioBuffer buffer = Distort(overdrive, { 0, 0.5, -0.5 });
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[0][0]), 0.0, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[1][0]), tanh(2 * sin(0.5)), 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[2][0]), -tanh(2 * sin(0.5)), 1e-6);

	EXPECT_THROW(overdrive.SetDrive(-1), InvalidArgumentException);
	EXPECT_THROW(overdrive.SetDrive(101), InvalidArgumentException);
}
