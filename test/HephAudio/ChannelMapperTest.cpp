#include "gtest/gtest.h"
#include "AudioEffects/ChannelMapper.h"
#include "TestUtils.h"

using namespace Heph;
using namespace HephAudio;

TEST(ChannelMapperTest, StereoToMono) {
	AudioBuffer buffer(16, HEPHAUDIO_CH_LAYOUT_STEREO, 48000);
	for (size_t i = 0; i < buffer.FrameCount(); ++i) {
		buffer[i][0] = HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.5);
		buffer[i][1] = HEPH_AUDIO_SAMPLE_FROM_IEEE_FLT(0.25);
	}

	ChannelMapper mapper(HEPHAUDIO_CH_LAYOUT_MONO);
	EXPECT_EQ(mapper.GetTargetLayout(), HEPHAUDIO_CH_LAYOUT_MONO);
	mapper.Process(buffer);

	ASSERT_EQ(buffer.FormatInfo().channelLayout, HEPHAUDIO_CH_LAYOUT_MONO);
	ASSERT_EQ(buffer.FrameCount(), 16);
	EXPECT_EQ(buffer.FormatInfo().sampleRate, 48000);
	for (size_t i = 0; i < buffer.FrameCount(); ++i) {
		EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[i][0]), 0.375, 1e-6);
	}
}

TEST(ChannelMapperTest, MonoToStereo) {
	AudioBuffer buffer = TestUtils::GenerateSine(1000, 48, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
	const AudioBuffer mono = buffer;

	ChannelMapper mapper(HEPHAUDIO_CH_LAYOUT_STEREO);
	mapper.Process(buffer);

	ASSERT_EQ(buffer.FormatInfo().channelLayout, HEPHAUDIO_CH_LAYOUT_STEREO);
	ASSERT_EQ(buffer.FrameCount(), 48);
	for (size_t i = 0; i < buffer.FrameCount(); ++i) {
		EXPECT_EQ(buffer[i][0], mono[i][0]);
		EXPECT_EQ(buffer[i][1], mono[i][0]);
	}
}

TEST(ChannelMapperTest, SameLayout) {
	AudioBuffer buffer = TestUtils::GenerateSine(1000, 48, 48000, HEPHAUDIO_CH_LAYOUT_STEREO);
	const AudioBuffer expected = buffer;

	ChannelMapper mapper(HEPHAUDIO_CH_LAYOUT_STEREO);
	mapper.Process(buffer);
	EXPECT_EQ(buffer, expected);

	mapper.SetTargetLayout(HEPHAUDIO_CH_LAYOUT_5_POINT_1);
	EXPECT_EQ(mapper.GetTargetLayout(), HEPHAUDIO_CH_LAYOUT_5_POINT_1);
	mapper.Process(buffer);
	EXPECT_EQ(buffer.FormatInfo().channelLayout, HEPHAUDIO_CH_LAYOUT_5_POINT_1);
}
