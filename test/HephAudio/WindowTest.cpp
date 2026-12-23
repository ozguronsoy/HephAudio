#include "gtest/gtest.h"
#include "Windows/BartlettHannWindow.h"
#include "Windows/BlackmanHarrisWindow.h"
#include "Windows/BlackmanNuttallWindow.h"
#include "Windows/BlackmanWindow.h"
#include "Windows/ExactBlackmanWindow.h"
#include "Windows/FlatTopWindow.h"
#include "Windows/GaussianWindow.h"
#include "Windows/HammingWindow.h"
#include "Windows/HannPoissonWindow.h"
#include "Windows/HannWindow.h"
#include "Windows/LanczosWindow.h"
#include "Windows/NuttallWindow.h"
#include "Windows/ParzenWindow.h"
#include "Windows/RectangularWindow.h"
#include "Windows/SineWindow.h"
#include "Windows/TriangularWindow.h"
#include "Windows/TukeyWindow.h"
#include "Windows/WelchWindow.h"
#include <memory>
#include <vector>

using namespace Heph;
using namespace HephAudio;

TEST(WindowTest, Common) {
	constexpr size_t SIZE = 513;
	std::vector<std::unique_ptr<Window>> windows;
	windows.push_back(std::make_unique<BartlettHannWindow>(SIZE));
	windows.push_back(std::make_unique<BlackmanHarrisWindow>(SIZE));
	windows.push_back(std::make_unique<BlackmanNuttallWindow>(SIZE));
	windows.push_back(std::make_unique<BlackmanWindow>(SIZE));
	windows.push_back(std::make_unique<ExactBlackmanWindow>(SIZE));
	windows.push_back(std::make_unique<FlatTopWindow>(SIZE));
	windows.push_back(std::make_unique<GaussianWindow>(SIZE, 0.4));
	windows.push_back(std::make_unique<HammingWindow>(SIZE));
	windows.push_back(std::make_unique<HannPoissonWindow>(SIZE, 2.0));
	windows.push_back(std::make_unique<HannWindow>(SIZE));
	windows.push_back(std::make_unique<NuttallWindow>(SIZE));
	windows.push_back(std::make_unique<ParzenWindow>(SIZE));
	windows.push_back(std::make_unique<RectangularWindow>(SIZE));
	windows.push_back(std::make_unique<SineWindow>(SIZE));
	windows.push_back(std::make_unique<TriangularWindow>(SIZE));
	windows.push_back(std::make_unique<TukeyWindow>(SIZE, 1.0));
	windows.push_back(std::make_unique<TukeyWindow>(SIZE, 0.5));
	windows.push_back(std::make_unique<WelchWindow>(SIZE));

	for (size_t w = 0; w < windows.size(); ++w) {
		SCOPED_TRACE("window " + std::to_string(w));
		const Window& wnd = *windows[w];

		ASSERT_EQ(wnd.GetSize(), SIZE);
		EXPECT_NEAR(wnd[SIZE / 2], 1.0, 1e-5);
		for (size_t n = 0; n < SIZE; ++n) {
			EXPECT_NEAR(wnd[n], wnd[SIZE - 1 - n], 1e-9);
			EXPECT_LE(wnd[n], 1.0 + 1e-5);
		}

		const DoubleBuffer buffer = wnd.GenerateBuffer();
		ASSERT_EQ(buffer.Size(), SIZE);
		for (size_t n = 0; n < SIZE; ++n) {
			EXPECT_EQ(buffer[n], wnd[n]);
		}
	}
}

TEST(WindowTest, Edges) {
	constexpr size_t SIZE = 513;
	EXPECT_NEAR(HannWindow(SIZE)[0], 0.0, 1e-12);
	EXPECT_NEAR(HammingWindow(SIZE)[0], 0.08, 1e-12);
	EXPECT_NEAR(BlackmanWindow(SIZE)[0], 0.0, 1e-12);
	EXPECT_NEAR(SineWindow(SIZE)[0], 0.0, 1e-12);
	EXPECT_NEAR(WelchWindow(SIZE)[0], 0.0, 1e-12);
	EXPECT_NEAR(BartlettHannWindow(SIZE)[0], 0.0, 1e-12);
	EXPECT_NEAR(TukeyWindow(SIZE, 1.0)[0], 0.0, 1e-12);
	EXPECT_EQ(RectangularWindow(SIZE)[0], 1.0);
	EXPECT_EQ(RectangularWindow(SIZE)[SIZE - 1], 1.0);
}

TEST(WindowTest, Lanczos) {
	constexpr size_t SIZE = 512;
	const LanczosWindow wnd(SIZE);
	EXPECT_NEAR(wnd[0], 0.0, 1e-12);
	for (size_t n = 0; n < SIZE; ++n) {
		EXPECT_NEAR(wnd[n], wnd[SIZE - 1 - n], 1e-9);
		EXPECT_LE(wnd[n], 1.0);
	}
	EXPECT_GT(wnd[SIZE / 2], 0.99);
}

TEST(WindowTest, SetSize) {
	HannWindow wnd(16);
	wnd.SetSize(9);
	EXPECT_EQ(wnd.GetSize(), 9);
	EXPECT_EQ(wnd.GenerateBuffer().Size(), 9);
	EXPECT_NEAR(wnd[4], 1.0, 1e-12);
	EXPECT_NEAR(wnd[8], 0.0, 1e-12);
}

TEST(WindowTest, Parameters) {
	{
		GaussianWindow wnd(513, 0.4);
		EXPECT_EQ(wnd.GetSigma(), 0.4);
		const double edge = wnd[0];
		wnd.SetSigma(0.2);
		EXPECT_EQ(wnd.GetSigma(), 0.2);
		EXPECT_LT(wnd[0], edge);
	}

	{
		const TukeyWindow tukey(513, 1.0);
		const HannWindow hann(513);
		EXPECT_EQ(tukey.GetAlpha(), 1.0);
		for (size_t n = 0; n < 513; ++n) {
			EXPECT_NEAR(tukey[n], hann[n], 1e-12);
		}
	}

	{
		const TukeyWindow tukey(513, 0.5);
		for (size_t n = 128; n <= 384; ++n) {
			EXPECT_EQ(tukey[n], 1.0);
		}
		EXPECT_LT(tukey[127], 1.0);
		EXPECT_LT(tukey[385], 1.0);
		EXPECT_EQ(tukey[127], tukey[385]);
	}

	{
		const TukeyWindow tukey(513, 0.0);
		for (size_t n = 0; n < 513; ++n) {
			EXPECT_EQ(tukey[n], 1.0);
		}
	}

	{
		const GaussianWindow gaussian(513);
		const TukeyWindow tukey(513);
		EXPECT_EQ(gaussian.GetSigma(), 0.4);
		EXPECT_EQ(tukey.GetAlpha(), 0.5);
		EXPECT_GT(gaussian[0], 0.0);
		EXPECT_EQ(gaussian[256], 1.0);
		EXPECT_EQ(tukey[256], 1.0);
	}
}
