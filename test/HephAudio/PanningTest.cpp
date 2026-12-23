#include "gtest/gtest.h"
#include "AudioEffects/LinearPanning.h"
#include "AudioEffects/SineLawPanning.h"
#include "AudioEffects/SquareLawPanning.h"
#include "TestUtils.h"
#include <cmath>

using namespace Heph;
using namespace HephAudio;

static void ExpectGains(PanningEffect& panning, double left, double right) {
	AudioBuffer buffer = TestUtils::GenerateConstant(1.0, 16, 48000, HEPHAUDIO_CH_LAYOUT_STEREO);
	panning.Process(buffer);
	for (size_t i = 0; i < buffer.FrameCount(); ++i) {
		EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[i][0]), left, 1e-6);
		EXPECT_NEAR(HEPH_AUDIO_SAMPLE_TO_IEEE_FLT(buffer[i][1]), right, 1e-6);
	}
}

TEST(PanningTest, LinearPanning) {
	LinearPanning panning(-1);
	ExpectGains(panning, 1, 0);
	panning.SetFactor(0);
	ExpectGains(panning, 0.5, 0.5);
	panning.SetFactor(1);
	ExpectGains(panning, 0, 1);
	panning.SetFactor(0.5);
	EXPECT_NEAR(panning.GetFactor(), 0.5, 1e-12);
	ExpectGains(panning, 0.25, 0.75);
}

TEST(PanningTest, SineLawPanning) {
	SineLawPanning panning(-1);
	ExpectGains(panning, 1, 0);
	panning.SetFactor(0);
	ExpectGains(panning, sqrt(0.5), sqrt(0.5));
	panning.SetFactor(1);
	ExpectGains(panning, 0, 1);
	panning.SetFactor(0.5);
	EXPECT_NEAR(panning.GetFactor(), 0.5, 1e-12);
	ExpectGains(panning, sin(HEPH_MATH_PI / 8), sin(3 * HEPH_MATH_PI / 8));
}

TEST(PanningTest, SquareLawPanning) {
	SquareLawPanning panning(-1);
	ExpectGains(panning, 1, 0);
	panning.SetFactor(0);
	ExpectGains(panning, sqrt(0.5), sqrt(0.5));
	panning.SetFactor(1);
	ExpectGains(panning, 0, 1);
	panning.SetFactor(0.5);
	EXPECT_NEAR(panning.GetFactor(), 0.5, 1e-12);
	ExpectGains(panning, sqrt(0.25), sqrt(0.75));
}

TEST(PanningTest, Errors) {
	LinearPanning panning(0);
	AudioBuffer mono = TestUtils::GenerateConstant(1.0, 16, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
	EXPECT_THROW(panning.Process(mono), InvalidArgumentException);
}
