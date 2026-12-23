#include "gtest/gtest.h"
#include "AudioEffects/Spatializer.h"
#include "Exceptions/InvalidOperationException.h"
#include "Exceptions/NotFoundException.h"
#include "Windows/HannWindow.h"
#include "TestUtils.h"

using namespace Heph;
using namespace HephAudio;

TEST(SpatializerTest, DefaultFile) {
	Spatializer spatializer;
	const size_t hrtfSize = spatializer.GetHrtfSize();
	EXPECT_GT(hrtfSize, 0);
	EXPECT_EQ(spatializer.GetSampleRate(), 48000);

	spatializer.SetSampleRate(24000);
	EXPECT_EQ(spatializer.GetSampleRate(), 24000);
	EXPECT_GT(spatializer.GetHrtfSize(), 0);
	EXPECT_LT(spatializer.GetHrtfSize(), hrtfSize);
}

TEST(SpatializerTest, Errors) {
	Spatializer spatializer;
	AudioBuffer mono = TestUtils::GenerateSine(937.5, 4800, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
	EXPECT_THROW(spatializer.Process(mono), InvalidArgumentException);

	EXPECT_THROW(spatializer.OpenSofaFile("missing.sofa"), InvalidOperationException);
	spatializer.CloseSofaFile();
	EXPECT_EQ(spatializer.GetHrtfSize(), 0);
	EXPECT_THROW(spatializer.OpenSofaFile("missing.sofa"), NotFoundException);

	AudioBuffer stereo = TestUtils::GenerateSine(937.5, 4800, 48000, HEPHAUDIO_CH_LAYOUT_STEREO);
	EXPECT_THROW(spatializer.Process(stereo), InvalidOperationException);

	spatializer.OpenSofaFile({});
	EXPECT_GT(spatializer.GetHrtfSize(), 0);
	EXPECT_NO_THROW(spatializer.Process(stereo));
}

TEST(SpatializerTest, Direction) {
	Spatializer spatializer(90, 0, 512, HannWindow(2048));
	ASSERT_LT(spatializer.GetHrtfSize(), 2048);
	EXPECT_EQ(spatializer.GetAzimuth(), 90);
	EXPECT_EQ(spatializer.GetElevation(), 0);

	AudioBuffer right = TestUtils::GenerateSine(4687.5, 48000, 48000, HEPHAUDIO_CH_LAYOUT_STEREO);
	spatializer.Process(right);
	EXPECT_GT(TestUtils::Rms(right, 1, 8192, 32768), TestUtils::Rms(right, 0, 8192, 32768) * 2);

	spatializer.ResetInternalState();
	spatializer.SetAzimuth(270);
	EXPECT_EQ(spatializer.GetAzimuth(), 270);
	AudioBuffer left = TestUtils::GenerateSine(4687.5, 48000, 48000, HEPHAUDIO_CH_LAYOUT_STEREO);
	spatializer.Process(left);
	EXPECT_GT(TestUtils::Rms(left, 0, 8192, 32768), TestUtils::Rms(left, 1, 8192, 32768) * 2);

	for (size_t i = 0; i < left.FrameCount(); ++i) {
		ASSERT_TRUE(std::isfinite(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(left[i][0])));
		ASSERT_TRUE(std::isfinite(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(left[i][1])));
	}
}
