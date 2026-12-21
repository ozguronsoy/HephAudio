#ifndef HEPHCOMMON_EVENTPARAMS_H
#define HEPHCOMMON_EVENTPARAMS_H
#include "HephShared.h"
#include "EventArgs.h"
#include "EventResult.h"
#include "UserEventArgs.h"

/** @file */

namespace Heph {
/**
 * @brief Stores the information required to handle an event.
 *
 */
struct HEPH_API EventParams final {
	/**
	 * Pointer to the arguments, can be null.
	 *
	 */
	EventArgs* pArgs;

	/**
	 * Pointer to the result, can be null.
	 *
	 */
	EventResult* pResult;

	/**
	 * Contains the extra arguments passed by the user.
	 *
	 */
	const UserEventArgs& userEventArgs;

	/**
	 * @copydoc constructor
	 *
	 * @param userEventArgs @copydetails userEventArgs
	 */
	EventParams(const UserEventArgs& userEventArgs)
			: pArgs(nullptr), pResult(nullptr), userEventArgs(userEventArgs) {}
};
}

#endif
