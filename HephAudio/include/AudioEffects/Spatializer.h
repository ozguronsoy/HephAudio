#ifndef HEPHAUDIO_AUDIOEFFECTS_SPATIALIZER_H
#define HEPHAUDIO_AUDIOEFFECTS_SPATIALIZER_H
#include "HephAudioShared.h"
#include "FrequencyDomainEffect.h"
#include "Buffers/ComplexBuffer.h"
#include <filesystem>
#include <mysofa.h>
#include <array>

/** @file */

/**
 * The minimum value the azimuth can have in degrees.
 *
 */
#define HEPHAUDIO_SPATIALIZER_AZIMUTH_MIN (0)

/**
 * The maximum value the azimuth can have in degrees.
 *
 */
#define HEPHAUDIO_SPATIALIZER_AZIMUTH_MAX (360)

/**
 * The minimum value the elevation can have in degrees.
 *
 */
#define HEPHAUDIO_SPATIALIZER_ELEVATION_MIN (-90)

/**
 * The maximum value the elevation can have in degrees.
 *
 */
#define HEPHAUDIO_SPATIALIZER_ELEVATION_MAX (90)

namespace HephAudio {
/**
 * @brief Applies 3D audio spatialization using SOFA files.
 *
 */
class HEPH_API Spatializer : public FrequencyDomainEffect {
public:
	using FrequencyDomainEffect::Process;

protected:
	/**
	 * In degrees.
	 *
	 */
	float azimuth;

	/**
	 * In degrees.
	 *
	 */
	float elevation;

	/**
	 * Path of the SOFA file.
	 *
	 */
	std::filesystem::path filePath;

	/**
	 * Stores the contents of the SOFA file.
	 *
	 */
	MYSOFA_EASY* pEasy;

	/**
	 * Size of the HRTF filters.
	 *
	 */
	size_t hrtfSize;

	/**
	 * Sampling rate of the HRTF filters.
	 *
	 */
	uint32_t hrtfSampleRate;

	/**
	 * Indicates whether there has been any change and the transfer functions needs updating.
	 *
	 */
	bool updateTransferFunctions;

	/**
	 * An array of transfer functions where the first element is the left channel, and the second
	 * element is the right channel.
	 *
	 */
	std::array<Heph::ComplexBuffer, 2> transferFunctions;

public:
	/** @copydoc default_constructor */
	Spatializer();

	/** @copydoc FrequencyDomainEffect(size_t, const Window&) */
	Spatializer(size_t hopSize, const Window& wnd);

	/**
	 * @copydoc constructor
	 *
	 * @param azimuth @copydetails azimuth
	 * @param elevation @copydetails elevation
	 * @param hopSize @copydetails hopSize
	 * @param wnd @copydetails wnd
	 *
	 */
	Spatializer(float azimuth, float elevation, size_t hopSize, const Window& wnd);

	/**
	 * @copydoc constructor
	 *
	 * @param filePath @copydetails filePath
	 * @param sampleRate @copydetails hrtfSampleRate
	 * @param azimuth @copydetails azimuth
	 * @param elevation @copydetails elevation
	 * @param hopSize @copydetails hopSize
	 * @param wnd @copydetails wnd
	 *
	 */
	Spatializer(const std::filesystem::path& filePath, uint32_t sampleRate, float azimuth,
			float elevation, size_t hopSize, const Window& wnd);

	/** @copydoc destructor */
	virtual ~Spatializer();

	virtual std::string Name() const override;
	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) override;
	virtual void SetWindow(const Window& wnd) override;

	/**
	 * Reads the SOFA file.
	 *
	 * @param filePath @copydetails filePath
	 *
	 */
	virtual void OpenSofaFile(const std::filesystem::path& filePath);

	/**
	 * Closes the SOFA file and releases the resources.
	 *
	 */
	virtual void CloseSofaFile();

	/**
	 * Gets the azimuth angle in degrees.
	 *
	 */
	virtual float GetAzimuth() const;

	/**
	 * Sets the azimuth angle.
	 *
	 * @param azimuth @copydetails azimuth
	 *
	 */
	virtual void SetAzimuth(float azimuth);

	/**
	 * Gets the elevation angle in degrees.
	 *
	 */
	virtual float GetElevation() const;

	/**
	 * Sets the elevation angle.
	 *
	 * @param elevation @copydetails elevation
	 *
	 */
	virtual void SetElevation(float elevation);

	/**
	 * Gets the sampling rate of the HRTF filters.
	 *
	 */
	virtual uint32_t GetSampleRate() const;

	/**
	 * Sets the sampling rate of the HRTF filters.
	 *
	 * @param sampleRate @copydetails hrtfSampleRate
	 *
	 */
	virtual void SetSampleRate(uint32_t sampleRate);

	/**
	 * Gets the size of the HRTF filters.
	 *
	 */
	virtual size_t GetHrtfSize() const;

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;

	/**
	 * Opens the default SOFA file.
	 *
	 */
	virtual void OpenDefaultFile();

	/**
	 * @brief Gets the error message that corresponds to the provided code.
	 *
	 * @param errorCode The error code returned by the libmysofa library.
	 *
	 */
	virtual std::string GetErrorString(int errorCode) const;
};
}

#endif
