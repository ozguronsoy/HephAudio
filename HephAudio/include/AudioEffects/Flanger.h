#ifndef HEPHAUDIO_AUDIOEFFECTS_FLANGER_H
#define HEPHAUDIO_AUDIOEFFECTS_FLANGER_H
#include "HephAudioShared.h"
#include "ModulationEffect.h"

/** @file */

namespace HephAudio {
/**
 * @brief Delays the audio data and mixes the result with the input signal.
 * The amount of delay applied changes periodically.
 */
class HEPH_API Flanger : public ModulationEffect {
public:
	using ModulationEffect::Process;

protected:
	/**
	 * Constant delay in milliseconds.
	 */
	double constantDelay;

	/**
	 * Maximum value of the variable delay in milliseconds.
	 */
	double variableDelay;

	/**
	 * Past samples required for real-time processing.
	 */
	AudioBuffer pastSamples;

public:
	/** @copydoc default_constructor */
	Flanger();

	/**
	 * @copydoc ModulationEffect(double, const Oscillator&)
	 *
	 * @param constantDelay @copydetails constantDelay
	 * @param variableDelay @copydetails variableDelay
	 *
	 */
	Flanger(double depth, double constantDelay, double variableDelay, const Oscillator& lfo);

	/** @copydoc destructor */
	virtual ~Flanger() = default;

	virtual std::string Name() const override;
	virtual void ResetInternalState() override;
	virtual void Process(AudioBuffer& buffer, size_t startIndex, size_t frameCount) override;

	/**
	 * Gets the constant delay in milliseconds.
	 *
	 */
	virtual double GetConstantDelay() const;

	/**
	 * Sets the constant delay in milliseconds.
	 *
	 * @param constantDelay @copydetails constantDelay
	 */
	virtual void SetConstantDelay(double constantDelay);

	/**
	 * Gets the variable delay in milliseconds.
	 *
	 */
	virtual double GetVariableDelay() const;

	/**
	 * Sets the variable delay in milliseconds.
	 *
	 * @param variableDelay @copydetails variableDelay
	 */
	virtual void SetVariableDelay(double variableDelay);

protected:
	virtual void ProcessST(const AudioBuffer& inputBuffer, AudioBuffer& outputBuffer,
			size_t startIndex, size_t frameCount) override;

	/**
	 * Calculates the number of past samples required.
	 *
	 * @param inputBuffer Contains the dry data.
	 *
	 */
	virtual size_t CalculatePastSamplesSize(const AudioBuffer& inputBuffer) const;
};
}

#endif
