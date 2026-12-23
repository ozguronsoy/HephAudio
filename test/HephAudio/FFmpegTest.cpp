#include "gtest/gtest.h"
#include "FFmpeg/FFmpegAudioDecoder.h"
#include "FFmpeg/FFmpegAudioEncoder.h"
#include "Exceptions/NotFoundException.h"
#include "TestUtils.h"
#include <filesystem>
#include <string>

using namespace Heph;
using namespace HephAudio;

struct CodecCase {
	std::string fileName;
	AudioFormatInfo formatInfo;
	bool lossless;
};

TEST(FFmpegTest, EncodeDecode) {
	const AudioBuffer input =
			TestUtils::GenerateSine(937.5, 48000, 48000, HEPHAUDIO_CH_LAYOUT_STEREO, 0.5);
	const double inputRms = TestUtils::Rms(input, 0, 0, input.FrameCount());

	const CodecCase cases[] = {
		{ "hephaudio_test.wav",
			AudioFormatInfo(HEPHAUDIO_FORMAT_TAG_PCM, 16, HEPHAUDIO_CH_LAYOUT_STEREO, 48000),
			true },
		{ "hephaudio_test.flac",
			AudioFormatInfo(HEPHAUDIO_FORMAT_TAG_FLAC, 16, HEPHAUDIO_CH_LAYOUT_STEREO, 48000),
			true },
		{ "hephaudio_test.mp3",
			AudioFormatInfo(
					HEPHAUDIO_FORMAT_TAG_MP3, 16, HEPHAUDIO_CH_LAYOUT_STEREO, 48000, 192000),
			false },
		{ "hephaudio_test.m4a",
			AudioFormatInfo(
					HEPHAUDIO_FORMAT_TAG_AAC, 16, HEPHAUDIO_CH_LAYOUT_STEREO, 48000, 192000),
			false },
	};

	for (const CodecCase& c : cases) {
		SCOPED_TRACE(c.fileName);
		const std::filesystem::path path = std::filesystem::temp_directory_path() / c.fileName;

		{
			FFmpegAudioEncoder encoder(path, c.formatInfo, true);
			ASSERT_TRUE(encoder.IsFileOpen());
			encoder.Encode(input);
		}

		AudioBuffer decoded;
		{
			FFmpegAudioDecoder decoder(path);
			ASSERT_TRUE(decoder.IsFileOpen());
			EXPECT_EQ(decoder.GetOutputFormatInfo().sampleRate, 48000);
			EXPECT_EQ(decoder.GetOutputFormatInfo().channelLayout, HEPHAUDIO_CH_LAYOUT_STEREO);
			decoded = decoder.Decode();
		}
		std::filesystem::remove(path);

		EXPECT_EQ(decoded.FormatInfo().sampleRate, 48000);
		ASSERT_EQ(decoded.FormatInfo().channelLayout, HEPHAUDIO_CH_LAYOUT_STEREO);

		if (c.lossless) {
			ASSERT_GE(decoded.FrameCount(), input.FrameCount());
			for (size_t i = 0; i < input.FrameCount(); ++i) {
				for (size_t j = 0; j < 2; ++j) {
					ASSERT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(decoded[i][j]),
							HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(input[i][j]), 1e-4)
							<< "at frame " << i;
				}
			}
		} else {
			ASSERT_NEAR((double)decoded.FrameCount(), (double)input.FrameCount(), 4096);
			EXPECT_NEAR(TestUtils::Rms(decoded, 0, 8192, 16384), inputRms, inputRms * 0.1);
			EXPECT_NEAR(TestUtils::DominantFrequency(decoded, 0, 8192, 16384), 937.5, 6);
			EXPECT_NEAR(TestUtils::DominantFrequency(decoded, 1, 8192, 16384), 937.5, 6);
		}
	}
}

TEST(FFmpegTest, Errors) {
	EXPECT_THROW(FFmpegAudioDecoder decoder("missing.wav"), NotFoundException);
}
