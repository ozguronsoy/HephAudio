#ifndef HEPHCOMMON_EVENTRESULT_H
#define HEPHCOMMON_EVENTRESULT_H
#include "HephShared.h"

/** @file */

namespace Heph {
/**
 * @brief Base class for storing the results of an \link Heph::Event event \endlink.
 *
 */
struct HEPH_API EventResult {
	/**
	 * Indicates the event is handled and no further handlers will be invoked.<br>
	 * set by the user.
	 */
	bool isHandled;

	/** @copydoc default_constructor */
	EventResult();

	/** @copydoc destructor */
	virtual ~EventResult() = default;
};
}

#endif
