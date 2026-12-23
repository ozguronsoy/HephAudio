#include "gtest/gtest.h"
#include "AudioEffects/Echo.h"
#include "TestUtils.h"

using namespace Heph;
using namespace HephAudio;

TEST(EchoTest, Reflections) {
	AudioBuffer buffer(48000, HEPHAUDIO_CH_LAYOUT_MONO, 48000);
	buffer[0][0] = HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(1.0);

	Echo echo(2, 0.1, 0.5, 0, 1.0);
	echo.Process(buffer);

	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[0][0]), 0.5, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[4800][0]), 0.25, 1e-6);
	EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[9600][0]), 0.125, 1e-6);
	for (size_t i = 1; i < buffer.FrameCount(); ++i) {
		if (i != 4800 && i != 9600) {
			ASSERT_EQ(buffer[i][0], 0) << "at frame " << i;
		}
	}
}

TEST(EchoTest, Parameters) {
	Echo echo(3, 0.2, 0.4, 0.5, 1.5);
	EXPECT_EQ(echo.GetReflectionCount(), 3);
	EXPECT_EQ(echo.GetReflectionDelay(), 0.2);
	EXPECT_EQ(echo.GetDecayFactor(), 0.4);
	EXPECT_EQ(echo.GetEchoStart(), 0.5);
	EXPECT_EQ(echo.GetEchoDuration(), 1.5);

	EXPECT_THROW(echo.SetReflectionDelay(-1), InvalidArgumentException);
	EXPECT_THROW(echo.SetEchoStart(-1), InvalidArgumentException);
	EXPECT_THROW(echo.SetEchoDuration(-1), InvalidArgumentException);
}
