#ifndef HEPHCOMMON_STOPWATCH_H
#define HEPHCOMMON_STOPWATCH_H
#include "HephShared.h"
#include <chrono>

/** @file */

#define HEPH_SW_NANO (1e-9)
#define HEPH_SW_MICRO (1e-6)
#define HEPH_SW_MILLI (1e-3)

/**
 * Resets the thread local Stopwatch instance.
 *
 */
#define HEPH_SW_RESET Heph::Stopwatch::GetInstance().Reset()

/**
 * Gets the elapsed time since the last reset of the thread local Stopwatch instance in seconds.
 *
 *
 */
#define HEPH_SW_DT Heph::Stopwatch::GetInstance().DeltaTime()

/**
 * Gets the elapsed time since the last reset of the thread local Stopwatch instance in seconds.
 *
 */
#define HEPH_SW_DT_S HEPH_SW_DT

/**
 * Gets the elapsed time since the last reset of the thread local Stopwatch instance in
 * milliseconds.
 *
 */
#define HEPH_SW_DT_MS Heph::Stopwatch::GetInstance().DeltaTime(HEPH_SW_MILLI)

/**
 * Gets the elapsed time since the last reset of the thread local Stopwatch instance in
 * microseconds.
 *
 */
#define HEPH_SW_DT_US Heph::Stopwatch::GetInstance().DeltaTime(HEPH_SW_MICRO)

/**
 * Gets the elapsed time since the last reset of the thread local Stopwatch instance in nanoseconds.
 *
 */
#define HEPH_SW_DT_NS Heph::Stopwatch::GetInstance().DeltaTime(HEPH_SW_NANO)

namespace Heph {
/**
 * @brief Class for measuring time.
 *
 */
class HEPH_API Stopwatch final {
private:
	std::chrono::steady_clock::time_point tp;

public:
	/** @copydoc default_constructor */
	Stopwatch();

	/**
	 * Restarts the stopwatch.
	 *
	 */
	void Reset();

	/**
	 * Gets the elapsed time since the last reset in seconds.
	 *
	 */
	double DeltaTime() const;

	/**
	 * Gets the elapsed time since the last reset.
	 *
	 * @param prefix The metric prefix of the time unit.
	 */
	double DeltaTime(double prefix) const;

	/**
	 * @brief Gets the instance that's local to the current thread.
	 *
	 */
	static Stopwatch& GetInstance() noexcept;
};
}

#endif
