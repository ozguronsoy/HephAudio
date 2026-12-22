#include "AudioEffects/Spatializer.h"
#include "Exceptions/InvalidArgumentException.h"
#include "Exceptions/InvalidOperationException.h"
#include "Exceptions/NotFoundException.h"
#include "Exceptions/ExternalException.h"
#include "Fourier.h"

using namespace Heph;

// Generated from dependencies/libmysofa/default.sofa.
extern "C" {
extern const unsigned char hephaudioDefaultSofa[];
extern const size_t hephaudioDefaultSofaSize;
}

namespace HephAudio {
Spatializer::Spatializer()
		: FrequencyDomainEffect(),
		  azimuth(0),
		  elevation(0),
		  pEasy(nullptr),
		  hrtfSize(0),
		  hrtfSampleRate(48000),
		  updateTransferFunctions(true) {
	this->OpenSofaFile({});
}

Spatializer::Spatializer(size_t hopSize, const Window& wnd) : Spatializer(0, 0, hopSize, wnd) {}

Spatializer::Spatializer(float azimuth, float elevation, size_t hopSize, const Window& wnd)
		: FrequencyDomainEffect(hopSize, wnd),
		  azimuth(azimuth),
		  elevation(elevation),
		  pEasy(nullptr),
		  hrtfSize(0),
		  hrtfSampleRate(48000),
		  updateTransferFunctions(true) {
	this->OpenSofaFile({});
}

Spatializer::Spatializer(const std::filesystem::path& filePath, uint32_t sampleRate, float azimuth,
		float elevation, size_t hopSize, const Window& wnd)
		: FrequencyDomainEffect(hopSize, wnd),
		  azimuth(azimuth),
		  elevation(elevation),
		  pEasy(nullptr),
		  hrtfSize(0),
		  hrtfSampleRate(sampleRate),
		  updateTransferFunctions(true) {
	this->OpenSofaFile(filePath);
}

Spatializer::~Spatializer() {
	this->CloseSofaFile();
}

std::string Spatializer::Name() const {
	return "Spatializer";
}

void Spatializer::Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) {
	if (buffer.FormatInfo().channelLayout != HEPHAUDIO_CH_LAYOUT_STEREO) {
		HEPH_RAISE_AND_THROW_EXCEPTION(
				this, InvalidArgumentException(HEPH_FUNC, "the audio buffer must be stereo."));
	}

	if (this->pEasy == nullptr) {
		HEPH_RAISE_AND_THROW_EXCEPTION(this,
				InvalidOperationException(HEPH_FUNC, "no SOFA file is open, open one first."));
	}

	if (this->updateTransferFunctions) {
		const size_t wndSize = this->GetWindowSize();
		this->transferFunctions[0].Resize(wndSize);
		this->transferFunctions[1].Resize(wndSize);
		this->transferFunctions[0].Reset();
		this->transferFunctions[1].Reset();

		float cartesian[3] = { -this->azimuth, this->elevation, this->pEasy->lookup->radius_min };
		mysofa_s2c(cartesian);

		std::vector<float> leftIR(this->hrtfSize);
		std::vector<float> rightIR(this->hrtfSize);
		float delayLeft, delayRight;
		mysofa_getfilter_float(this->pEasy, cartesian[0], cartesian[1], cartesian[2], &leftIR[0],
				&rightIR[0], &delayLeft, &delayRight);

		const size_t irSize = std::min(this->hrtfSize, wndSize);
		for (size_t i = 0; i < irSize; ++i) {
			this->transferFunctions[0][i] = leftIR[i];
			this->transferFunctions[1][i] = rightIR[i];
		}

		Fourier::FFT(this->transferFunctions[0], wndSize);
		Fourier::FFT(this->transferFunctions[1], wndSize);

		this->updateTransferFunctions = false;
	}

	FrequencyDomainEffect::Process(buffer, startIndex, frameCount);
}

void Spatializer::SetWindow(const Window& wnd) {
	FrequencyDomainEffect::SetWindow(wnd);
	this->updateTransferFunctions = true;
}

void Spatializer::OpenSofaFile(const std::filesystem::path& filePath) {
	if (this->pEasy != nullptr) {
		if (filePath != this->filePath) {
			HEPH_RAISE_AND_THROW_EXCEPTION(this,
					InvalidOperationException(HEPH_FUNC,
							"another SOFA file is open, close it first to change files."));
		}
		return;
	}

	if (!filePath.empty() && !std::filesystem::exists(filePath)) {
		HEPH_RAISE_AND_THROW_EXCEPTION(this, NotFoundException(HEPH_FUNC, "file not found."));
	}

	this->filePath = filePath;

	int filter_length = 0;
	int errorCode = 0;

	if (filePath.empty()) {
		this->pEasy =
				mysofa_open_data((const char*)hephaudioDefaultSofa, (long)hephaudioDefaultSofaSize,
						(float)this->hrtfSampleRate, &filter_length, &errorCode);
	} else {
		this->pEasy = mysofa_open(
				filePath.string().c_str(), (float)this->hrtfSampleRate, &filter_length, &errorCode);
	}
	if (this->pEasy == nullptr || errorCode != MYSOFA_OK) {
		HEPH_RAISE_AND_THROW_EXCEPTION(this,
				ExternalException(HEPH_FUNC, "An error occurred while opening the sofa file.",
						"libmysofa", this->GetErrorString(errorCode)));
	}
	this->hrtfSize = filter_length;
	this->updateTransferFunctions = true;
}

void Spatializer::CloseSofaFile() {
	if (this->pEasy != nullptr) {
		mysofa_close(this->pEasy);
		this->pEasy = nullptr;
		this->hrtfSize = 0;
		this->updateTransferFunctions = true;
	}
}

float Spatializer::GetAzimuth() const {
	return this->azimuth;
}

void Spatializer::SetAzimuth(float azimuth) {
	if (this->azimuth != azimuth) {
		this->azimuth = azimuth;
		this->updateTransferFunctions = true;
	}
}

float Spatializer::GetElevation() const {
	return this->elevation;
}

void Spatializer::SetElevation(float elevation) {
	if (this->elevation != elevation) {
		this->elevation = elevation;
		this->updateTransferFunctions = true;
	}
}

uint32_t Spatializer::GetSampleRate() const {
	return this->hrtfSampleRate;
}

void Spatializer::SetSampleRate(uint32_t sampleRate) {
	if (this->hrtfSampleRate != sampleRate) {
		this->hrtfSampleRate = sampleRate;

		if (this->pEasy != nullptr) {
			this->CloseSofaFile();
			this->OpenSofaFile(this->filePath);
			this->updateTransferFunctions = true;
		}
	}
}

size_t Spatializer::GetHrtfSize() const {
	return this->hrtfSize;
}

void Spatializer::ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
		size_t startIndex, size_t frameCount) {
	int64_t firstWindowStartIndex;
	if (this->currentIndex < this->pastSamples.FrameCount()) {
		firstWindowStartIndex = ((int64_t)startIndex) - ((int64_t)this->currentIndex);
	} else {
		firstWindowStartIndex = ((int64_t)startIndex) - ((int64_t)this->pastSamples.FrameCount());
		firstWindowStartIndex =
				firstWindowStartIndex - (firstWindowStartIndex % this->hopSize) + this->hopSize;
	}

	const int64_t endIndex = startIndex + frameCount;
	const AudioFormatInfo& formatInfo = inputBuffer.FormatInfo();
	const size_t fftSize = this->wnd.Size();
	const double overflowFactor = 1.0 / this->CalculateMaxNumberOfOverlaps();

	for (int64_t i = firstWindowStartIndex; i < endIndex; i += this->hopSize) {
		for (size_t j = 0; j < formatInfo.channelLayout.count; ++j) {
			ComplexBuffer channel(fftSize);
			for (int64_t k = 0, l = i;
					(k < (int64_t)fftSize) && (l < (int64_t)inputBuffer.FrameCount()); ++k, ++l) {
				if (l < 0) {
					if ((-l) <= (int64_t)this->pastSamples.FrameCount()) {
						channel[k].real(this->pastSamples[this->pastSamples.FrameCount() + l][j] *
								this->wnd[k]);
					}
				} else {
					channel[k].real(inputBuffer[l][j] * this->wnd[k]);
				}
			}

			Fourier::FFT(channel);
			channel *= this->transferFunctions[j];
			Fourier::IFFT(channel, false);

			for (int64_t k = 0, l = i;
					(k < (int64_t)fftSize) && (l < (int64_t)outputBuffer.FrameCount()); ++k, ++l) {
				if (l >= (int64_t)startIndex) {
					outputBuffer[l][j] +=
							channel[k].real() * overflowFactor * this->wnd[k] / fftSize;
				}
			}
		}
	}
}

std::string Spatializer::GetErrorString(int errorCode) const {
	switch (errorCode) {
	case MYSOFA_OK:
		return "No error";
	case MYSOFA_INTERNAL_ERROR:
		return "Internal error";
	case MYSOFA_UNSUPPORTED_FORMAT:
		return "Unsupported format.";
	case MYSOFA_NO_MEMORY:
		return "Insufficient memory.";
	case MYSOFA_READ_ERROR:
		return "Read error.";
	case MYSOFA_INVALID_ATTRIBUTES:
		return "Invalid attributes.";
	case MYSOFA_INVALID_DIMENSIONS:
		return "Invalid dimensions.";
	case MYSOFA_INVALID_DIMENSION_LIST:
		return "Invalid dimension list.";
	case MYSOFA_INVALID_COORDINATE_TYPE:
		return "Invalid coordinate type.";
	case MYSOFA_ONLY_EMITTER_WITH_ECI_SUPPORTED:
		return "Only emitter with ECI supported.";
	case MYSOFA_ONLY_DELAYS_WITH_IR_OR_MR_SUPPORTED:
		return "Only delays with IR or MR are supported.";
	case MYSOFA_ONLY_THE_SAME_SAMPLING_RATE_SUPPORTED:
		return "Only the same sampling rate supported.";
	case MYSOFA_RECEIVERS_WITH_RCI_SUPPORTED:
		return "Receivers with RCI supported.";
	case MYSOFA_RECEIVERS_WITH_CARTESIAN_SUPPORTED:
		return "Receivers with cartesian supported.";
	case MYSOFA_INVALID_RECEIVER_POSITIONS:
		return "Invalid reciever positions.";
	case MYSOFA_ONLY_SOURCES_WITH_MC_SUPPORTED:
		return "Only sources with MC supported.";
	default:
		return "Unknown error.";
	}
}
}
