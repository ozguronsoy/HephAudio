#include "gtest/gtest.h"
#include "AudioEffects/LinearFadeIn.h"
#include "AudioEffects/LinearFadeOut.h"
#include "TestUtils.h"

using namespace Heph;
using namespace HephAudio;

TEST(FadeTest, LinearFadeIn) {
	AudioBuffer buffer = TestUtils::GenerateConstant(1.0, 48000, 48000, HEPHAUDIO_CH_LAYOUT_STEREO);
	LinearFadeIn fadeIn(0.5);
	fadeIn.Process(buffer);

	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[0][0]), 0.0, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[12000][0]), 0.5, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[12000][1]), 0.5, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[24000][0]), 1.0, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[47999][0]), 1.0, 1e-6);

	EXPECT_THROW(fadeIn.SetDuration(-1), InvalidArgumentException);
	EXPECT_THROW(fadeIn.SetStartTime(-1), InvalidArgumentException);
}

TEST(FadeTest, LinearFadeOut) {
	AudioBuffer buffer = TestUtils::GenerateConstant(1.0, 48000, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
	LinearFadeOut fadeOut(0.5, 0.5);
	fadeOut.Process(buffer);

	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[0][0]), 1.0, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[24000][0]), 1.0, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[36000][0]), 0.5, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[47999][0]), 0.0, 1e-4);

	EXPECT_THROW(fadeOut.SetDuration(-1), InvalidArgumentException);
	EXPECT_THROW(fadeOut.SetStartTime(-1), InvalidArgumentException);
}

TEST(FadeTest, Realtime) {
	AudioBuffer expected = TestUtils::GenerateConstant(1.0, 48000, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
	LinearFadeIn(0.5).Process(expected);

	LinearFadeIn fadeIn(0.5);
	for (size_t i = 0; i < 48000; i += 480) {
		AudioBuffer part = TestUtils::GenerateConstant(1.0, 480, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
		fadeIn.Process(part);
		for (size_t j = 0; j < 480; ++j) {
			ASSERT_EQ(part[j][0], expected[i + j][0]);
		}
	}

	fadeIn.ResetInternalState();
	AudioBuffer part = TestUtils::GenerateConstant(1.0, 480, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
	fadeIn.Process(part);
	EXPECT_EQ(part[0][0], 0);
}
