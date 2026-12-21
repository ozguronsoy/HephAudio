#ifndef HEPHCOMMON_EXCEPTIONS_NOTFOUNDEXCEPTION_H
#define HEPHCOMMON_EXCEPTIONS_NOTFOUNDEXCEPTION_H
#include "HephShared.h"
#include "Exception.h"

/** @file */

namespace Heph {
/**
 * @brief raised when a search fails.
 *
 */
class HEPH_API NotFoundException : public Exception {
public:
	/** @copydoc default_constructor */
	NotFoundException();

	/** @copydoc Exception(const std::string&,const std::string&) */
	NotFoundException(const std::string& method, const std::string& message);

	virtual std::string GetName() const override;

protected:
	virtual void AddToExceptions() const override;
};
}

#endif
