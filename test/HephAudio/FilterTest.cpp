#include "gtest/gtest.h"
#include "AudioEffects/BandCutFilter.h"
#include "AudioEffects/BandPassFilter.h"
#include "AudioEffects/Equalizer.h"
#include "AudioEffects/HighPassFilter.h"
#include "AudioEffects/LowPassFilter.h"
#include "Windows/HannWindow.h"
#include "TestUtils.h"

using namespace Heph;
using namespace HephAudio;

static constexpr double LOW_FREQUENCY = 187.5;
static constexpr double MID_FREQUENCY = 2343.75;
static constexpr double HIGH_FREQUENCY = 9375.0;

static constexpr size_t HOP_SIZE = 512;
static constexpr size_t WINDOW_SIZE = 2048;

static double FilteredRms(Equalizer& equalizer, double frequency) {
	AudioBuffer buffer = TestUtils::GenerateSine(frequency, 32768, 48000, HEPHAUDIO_CH_LAYOUT_MONO);
	equalizer.ResetInternalState();
	equalizer.Process(buffer);
	return TestUtils::Rms(buffer, 0, 8192, 16384);
}

TEST(FilterTest, Equalizer) {
	Equalizer reference(HOP_SIZE, HannWindow(WINDOW_SIZE));
	const double referenceRms = FilteredRms(reference, MID_FREQUENCY);
	ASSERT_GT(referenceRms, 0.1);

	Equalizer equalizer(
			HOP_SIZE, HannWindow(WINDOW_SIZE), { Equalizer::FrequencyRange(2000, 3000, 0.5) });
	EXPECT_NEAR(FilteredRms(equalizer, MID_FREQUENCY), referenceRms * 0.5, referenceRms * 0.01);
	EXPECT_NEAR(FilteredRms(equalizer, LOW_FREQUENCY), referenceRms, referenceRms * 0.01);

	equalizer.ModifyFrequencyRange(0, Equalizer::FrequencyRange(2000, 3000, 0));
	EXPECT_LT(FilteredRms(equalizer, MID_FREQUENCY), referenceRms * 0.01);

	equalizer.AddFrequencyRange(100, 300, 2.0);
	ASSERT_EQ(equalizer.GetFrequencyRanges().size(), 2);
	EXPECT_NEAR(FilteredRms(equalizer, LOW_FREQUENCY), referenceRms * 2.0, referenceRms * 0.02);

	equalizer.RemoveFrequencyRange(0);
	ASSERT_EQ(equalizer.GetFrequencyRanges().size(), 1);
	EXPECT_NEAR(FilteredRms(equalizer, MID_FREQUENCY), referenceRms, referenceRms * 0.01);

	EXPECT_THROW(equalizer.ModifyFrequencyRange(1, Equalizer::FrequencyRange(0, 1, 0)),
			InvalidArgumentException);
	EXPECT_THROW(equalizer.RemoveFrequencyRange(1), InvalidArgumentException);
	EXPECT_THROW(equalizer.AddFrequencyRange(-1, 100, 0), InvalidArgumentException);
}

TEST(FilterTest, LowPassFilter) {
	Equalizer reference(HOP_SIZE, HannWindow(WINDOW_SIZE));
	const double referenceRms = FilteredRms(reference, LOW_FREQUENCY);

	LowPassFilter lpf(1000, HOP_SIZE, HannWindow(WINDOW_SIZE));
	EXPECT_EQ(lpf.GetCutoffFreq(), 1000);
	EXPECT_NEAR(FilteredRms(lpf, LOW_FREQUENCY), referenceRms, referenceRms * 0.01);
	EXPECT_LT(FilteredRms(lpf, MID_FREQUENCY), referenceRms * 0.01);
	EXPECT_LT(FilteredRms(lpf, HIGH_FREQUENCY), referenceRms * 0.01);

	lpf.SetCutoffFreq(5000);
	EXPECT_EQ(lpf.GetCutoffFreq(), 5000);
	EXPECT_NEAR(FilteredRms(lpf, MID_FREQUENCY), referenceRms, referenceRms * 0.01);
	EXPECT_LT(FilteredRms(lpf, HIGH_FREQUENCY), referenceRms * 0.01);
}

TEST(FilterTest, HighPassFilter) {
	Equalizer reference(HOP_SIZE, HannWindow(WINDOW_SIZE));
	const double referenceRms = FilteredRms(reference, HIGH_FREQUENCY);

	HighPassFilter hpf(1000, HOP_SIZE, HannWindow(WINDOW_SIZE));
	EXPECT_EQ(hpf.GetCutoffFreq(), 1000);
	EXPECT_LT(FilteredRms(hpf, LOW_FREQUENCY), referenceRms * 0.01);
	EXPECT_NEAR(FilteredRms(hpf, MID_FREQUENCY), referenceRms, referenceRms * 0.01);
	EXPECT_NEAR(FilteredRms(hpf, HIGH_FREQUENCY), referenceRms, referenceRms * 0.01);

	hpf.SetCutoffFreq(5000);
	EXPECT_EQ(hpf.GetCutoffFreq(), 5000);
	EXPECT_LT(FilteredRms(hpf, MID_FREQUENCY), referenceRms * 0.01);
	EXPECT_NEAR(FilteredRms(hpf, HIGH_FREQUENCY), referenceRms, referenceRms * 0.01);
}

TEST(FilterTest, BandPassFilter) {
	Equalizer reference(HOP_SIZE, HannWindow(WINDOW_SIZE));
	const double referenceRms = FilteredRms(reference, MID_FREQUENCY);

	BandPassFilter bpf(1000, 5000, HOP_SIZE, HannWindow(WINDOW_SIZE));
	EXPECT_EQ(bpf.GetF1(), 1000);
	EXPECT_EQ(bpf.GetF2(), 5000);
	EXPECT_LT(FilteredRms(bpf, LOW_FREQUENCY), referenceRms * 0.01);
	EXPECT_NEAR(FilteredRms(bpf, MID_FREQUENCY), referenceRms, referenceRms * 0.01);
	EXPECT_LT(FilteredRms(bpf, HIGH_FREQUENCY), referenceRms * 0.01);

	bpf.SetF1(100);
	EXPECT_EQ(bpf.GetF1(), 100);
	EXPECT_EQ(bpf.GetF2(), 5000);
	EXPECT_NEAR(FilteredRms(bpf, LOW_FREQUENCY), referenceRms, referenceRms * 0.01);

	bpf.SetF2(12000);
	EXPECT_EQ(bpf.GetF1(), 100);
	EXPECT_EQ(bpf.GetF2(), 12000);
	EXPECT_NEAR(FilteredRms(bpf, HIGH_FREQUENCY), referenceRms, referenceRms * 0.01);

	BandPassFilter swapped(5000, 1000, HOP_SIZE, HannWindow(WINDOW_SIZE));
	EXPECT_EQ(swapped.GetF1(), 1000);
	EXPECT_EQ(swapped.GetF2(), 5000);
}

TEST(FilterTest, BandCutFilter) {
	Equalizer reference(HOP_SIZE, HannWindow(WINDOW_SIZE));
	const double referenceRms = FilteredRms(reference, MID_FREQUENCY);

	BandCutFilter bcf(1000, 5000, HOP_SIZE, HannWindow(WINDOW_SIZE));
	EXPECT_EQ(bcf.GetF1(), 1000);
	EXPECT_EQ(bcf.GetF2(), 5000);
	EXPECT_NEAR(FilteredRms(bcf, LOW_FREQUENCY), referenceRms, referenceRms * 0.01);
	EXPECT_LT(FilteredRms(bcf, MID_FREQUENCY), referenceRms * 0.01);
	EXPECT_NEAR(FilteredRms(bcf, HIGH_FREQUENCY), referenceRms, referenceRms * 0.01);

	bcf.SetF1(3000);
	bcf.SetF2(12000);
	EXPECT_EQ(bcf.GetF1(), 3000);
	EXPECT_EQ(bcf.GetF2(), 12000);
	EXPECT_NEAR(FilteredRms(bcf, MID_FREQUENCY), referenceRms, referenceRms * 0.01);
	EXPECT_LT(FilteredRms(bcf, HIGH_FREQUENCY), referenceRms * 0.01);
}
