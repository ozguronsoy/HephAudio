#include "gtest/gtest.h"
#include "Oscillators/SawToothWaveOscillator.h"
#include "Oscillators/SineWaveOscillator.h"
#include "Oscillators/SquareWaveOscillator.h"
#include "Oscillators/TriangleWaveOscillator.h"
#include "HephMath.h"
#include <cmath>

using namespace Heph;
using namespace HephAudio;

TEST(OscillatorTest, Sine) {
	const SineWaveOscillator osc(0.5, 1000, 48000, 0);
	EXPECT_NEAR(osc[0], 0.0, 1e-12);
	EXPECT_NEAR(osc[12], 0.5, 1e-12);
	EXPECT_NEAR(osc[24], 0.0, 1e-12);
	EXPECT_NEAR(osc[36], -0.5, 1e-12);
	EXPECT_NEAR(osc[48], 0.0, 1e-12);

	const SineWaveOscillator shifted(0.5, 1000, 48000, HEPH_MATH_PI / 2);
	EXPECT_NEAR(shifted[0], 0.5, 1e-12);
	EXPECT_NEAR(shifted[12], 0.0, 1e-12);
}

TEST(OscillatorTest, Square) {
	const SquareWaveOscillator osc(0.5, 1000, 48000, 0);
	for (size_t n = 1; n < 24; ++n) {
		EXPECT_EQ(osc[n], 0.5);
	}
	for (size_t n = 25; n < 48; ++n) {
		EXPECT_EQ(osc[n], -0.5);
	}
}

TEST(OscillatorTest, Triangle) {
	const TriangleWaveOscillator osc(0.5, 1000, 48000, 0);
	EXPECT_NEAR(osc[0], 0.0, 1e-12);
	EXPECT_NEAR(osc[6], 0.25, 1e-12);
	EXPECT_NEAR(osc[12], 0.5, 1e-12);
	EXPECT_NEAR(osc[18], 0.25, 1e-12);
	EXPECT_NEAR(osc[24], 0.0, 1e-12);
	EXPECT_NEAR(osc[36], -0.5, 1e-12);
}

TEST(OscillatorTest, SawTooth) {
	const SawToothWaveOscillator osc(0.5, 1000, 48000, 0);
	EXPECT_NEAR(osc[0], 0.0, 1e-12);
	EXPECT_NEAR(osc[12], 0.25, 1e-12);
	EXPECT_NEAR(osc[36], -0.25, 1e-12);
	EXPECT_NEAR(osc[48], 0.0, 1e-12);
	for (size_t n = 0; n < 23; ++n) {
		EXPECT_LT(osc[n], osc[n + 1]);
	}

	const SawToothWaveOscillator shifted(0.5, 1000, 48000, HEPH_MATH_PI / 2);
	EXPECT_NEAR(shifted[0], 0.25, 1e-12);
	for (size_t n = 0; n < 36; ++n) {
		EXPECT_NEAR(shifted[n], osc[n + 12], 1e-12);
	}
}

TEST(OscillatorTest, GenerateBuffer) {
	const SineWaveOscillator osc(1.0, 1000, 48000, 0);

	{
		const DoubleBuffer buffer = osc.GenerateBuffer();
		ASSERT_EQ(buffer.Size(), 48);
		for (size_t n = 0; n < buffer.Size(); ++n) {
			EXPECT_EQ(buffer[n], osc[n]);
		}
	}

	{
		const DoubleBuffer buffer = osc.GenerateBuffer(100);
		ASSERT_EQ(buffer.Size(), 100);
		EXPECT_EQ(buffer[99], osc[99]);
	}

	{
		const DoubleBuffer buffer = osc.GenerateBuffer(10, 5);
		ASSERT_EQ(buffer.Size(), 5);
		for (size_t n = 0; n < buffer.Size(); ++n) {
			EXPECT_EQ(buffer[n], osc[n + 10]);
		}
	}
}
