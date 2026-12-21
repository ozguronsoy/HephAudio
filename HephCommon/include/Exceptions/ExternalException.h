#ifndef HEPHCOMMON_EXCEPTIONS_EXTERNALEXCEPTION_H
#define HEPHCOMMON_EXCEPTIONS_EXTERNALEXCEPTION_H
#include "HephShared.h"
#include "Exception.h"

/** @file */

namespace Heph {
/**
 * @brief Raised when an operation from an external library/API fails.
 *
 */
class HEPH_API ExternalException : public Exception {
protected:
	/**
	 * Name of the external source that caused the exception.
	 *
	 */
	std::string externalSource;

	/**
	 * Description of the exception provided by the external source.
	 *
	 */
	std::string externalMessage;

public:
	/** @copydoc default_constructor */
	ExternalException();

	/**
	 * @copydoc Exception(const std::string&,const std::string&)
	 *
	 * @param externalSource @copydetails externalSource
	 * @param externalMessage @copydetails externalMessage
	 */
	ExternalException(const std::string& method, const std::string& message,
			const std::string& externalSource, const std::string& externalMessage);

	virtual std::string GetName() const override;

	/**
	 * Gets the external source.
	 *
	 */
	virtual const std::string& GetExternalSource() const;

	/**
	 * Gets the external message.
	 *
	 */
	virtual const std::string& GetExternalMessage() const;

protected:
	virtual void AddToExceptions() const override;
};
}

#endif
