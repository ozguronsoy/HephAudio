#ifndef HEPHCOMMON_EXCEPTIONS_EXCEPTION_H
#define HEPHCOMMON_EXCEPTIONS_EXCEPTION_H
#include "HephShared.h"
#include "Event.h"
#include <exception>
#include <string>
#include <vector>
#include <memory>

/** @file */

/**
 * Default handler for the \link Exception::OnException OnException \endlink event.
 *
 */
#define HEPH_EXCEPTION_DEFAULT_HANDLER &Heph::Exception::DefaultHandler

/**
 * Raises the \a ex but does not throw it.
 *
 */
#define HEPH_RAISE_EXCEPTION(pSender, ex) (ex).Raise((const void*)(pSender))

/**
 * Raises and throws the \a ex.
 *
 */
#define HEPH_RAISE_AND_THROW_EXCEPTION(pSender, ex) \
	{ \
		(ex).Raise((const void*)(pSender)); \
		throw(ex); \
	}

namespace Heph {
/**
 * @brief Stores exception information.
 * Base class for exceptions.
 *
 */
class HEPH_API Exception : public std::exception {
public:
	/**
	 * Raised when an exception occurs.
	 *
	 */
	static inline Event OnException = Event();

protected:
	/**
	 * Name of the method where the exception occurred.
	 *
	 */
	std::string method;

	/**
	 * Description of the exception.
	 *
	 */
	std::string message;

public:
	/** @copydoc default_constructor */
	Exception();

	/**
	 * @copydoc constructor
	 *
	 * @param method @copydetails method
	 * @param message @copydetails message
	 */
	Exception(const std::string& method, const std::string& message);

	/** @copydoc destructor */
	virtual ~Exception() = default;

	virtual const char* what() const noexcept override;

	/**
	 * Gets the human readable name of the exception.
	 *
	 */
	virtual std::string GetName() const;

	/**
	 * Gets the method.
	 *
	 */
	virtual const std::string& GetMethod() const;

	/**
	 * Gets the message.
	 *
	 */
	virtual const std::string& GetMessage() const;

	/**
	 * Raises the \link Heph::Exception::OnException OnException \endlink event.
	 *
	 * @param pSender Pointer to the object instance that caused the exception.
	 */
	virtual void Raise(const void* pSender) const;

protected:
	/**
	 * Adds the exception to the thread local exceptions vector.
	 *
	 */
	virtual void AddToExceptions() const;

public:
	/**
	 * Gets the last exception, or nullptr if no exception raised.
	 *
	 */
	static std::shared_ptr<Exception> GetLastException() noexcept;

	/**
	 * Gets the exceptions that occurred in the current thread.
	 *
	 */
	static std::vector<std::shared_ptr<Exception>>& GetExceptions() noexcept;

	/**
	 * The default handler for the \link Heph::Exception::OnException OnException \endlink event.
	 *
	 *
	 */
	static void DefaultHandler(const EventParams& params);
};
}

#endif
