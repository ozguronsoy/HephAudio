#ifndef HEPHCOMMON_CONSOLELOGGER_H
#define HEPHCOMMON_CONSOLELOGGER_H
#include "HephShared.h"
#include <string>

/** @file */

#define HEPH_CL_INFO "36"
#define HEPH_CL_WARNING "33"
#define HEPH_CL_ERROR "31"
#define HEPH_CL_SUCCESS "32"
#define HEPH_CL_DEBUG "35"

namespace Heph {
/**
 * @brief Class for printing formatted messages to the console.
 * @note This is a static class and cannot be instantiated.
 */
class HEPH_API ConsoleLogger final {
private:
#if defined(HEPH_CL_DISABLE_COLORED_OUTPUT)
	static inline bool coloredOutput = false;
#else
	static inline bool coloredOutput = true;
#endif

public:
	ConsoleLogger() = delete;
	ConsoleLogger(const ConsoleLogger&) = delete;
	ConsoleLogger& operator=(const ConsoleLogger&) = delete;

public:
	/**
	 * Prints the provided message to the console.
	 *
	 * @param message Message that will be printed.
	 * @param logLevel One of the <b>HEPH_CL_*</b> macros.
	 *
	 */
	static void Log(const std::string& message, const char* logLevel);

	/**
	 * Prints the provided message to the console.
	 *
	 * @param message Message that will be printed.
	 * @param logLevel One of the <b>HEPH_CL_*</b> macros.
	 * @param libName Name of the library that's printing. The default value is "HephLibs".
	 *
	 */
	static void Log(const std::string& message, const char* logLevel, const std::string& libName);

	/**
	 * Prints the provided message to the console as INFO.
	 *
	 * @param message Message that will be printed.
	 *
	 */
	static void LogInfo(const std::string& message);

	/**
	 * Prints the provided message to the console as INFO.
	 *
	 * @param message Message that will be printed.
	 * @param libName Name of the library that's printing. The default value is "HephLibs".
	 *
	 */
	static void LogInfo(const std::string& message, const std::string& libName);

	/**
	 * Prints the provided message to the console as WARNING.
	 *
	 * @param message Message that will be printed.
	 *
	 */
	static void LogWarning(const std::string& message);

	/**
	 * Prints the provided message to the console as WARNING.
	 *
	 * @param message Message that will be printed.
	 * @param libName Name of the library that's printing. The default value is "HephLibs".
	 *
	 */
	static void LogWarning(const std::string& message, const std::string& libName);

	/**
	 * Prints the provided message to the console as ERROR.
	 *
	 * @param message Message that will be printed.
	 *
	 */
	static void LogError(const std::string& message);

	/**
	 * Prints the provided message to the console as ERROR.
	 *
	 * @param message Message that will be printed.
	 * @param libName Name of the library that's printing. The default value is "HephLibs".
	 *
	 */
	static void LogError(const std::string& message, const std::string& libName);

	/**
	 * Prints the provided message to the console as SUCCESS.
	 *
	 * @param message Message that will be printed.
	 *
	 */
	static void LogSuccess(const std::string& message);

	/**
	 * Prints the provided message to the console as SUCCESS.
	 *
	 * @param message Message that will be printed.
	 * @param libName Name of the library that's printing. The default value is "HephLibs".
	 *
	 */
	static void LogSuccess(const std::string& message, const std::string& libName);

	/**
	 * Prints the provided message to the console as DEBUG.
	 *
	 * @param message Message that will be printed.
	 *
	 */
	static void LogDebug(const std::string& message);

	/**
	 * Prints the provided message to the console as DEBUG.
	 *
	 * @param message Message that will be printed.
	 * @param libName Name of the library that's printing. The default value is "HephLibs".
	 *
	 */
	static void LogDebug(const std::string& message, const std::string& libName);

	/**
	 * Enables the use of ASCII color codes.
	 *
	 */
	static void EnableColoredOutput();

	/**
	 * Disables the use of ASCII color codes.
	 *
	 */
	static void DisableColoredOutput();

private:
	static std::string CurrentTimeToString();
	static std::string GetLogLevelName(const char* logLevel);
};
}

#endif
