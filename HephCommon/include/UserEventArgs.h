#ifndef HEPHCOMMON_USEREVENTARGS_H
#define HEPHCOMMON_USEREVENTARGS_H
#include "HephShared.h"
#include <string>
#include <unordered_map>

/** @file */

namespace Heph {
/**
 * @brief Class for passing custom data to the event handlers as key/value pairs.
 *
 * @important This class only stores the pointers to the arguments.
 * Thus you have to ensure that the arguments still exist when handling the events.
 *
 */
class HEPH_API UserEventArgs final {
private:
	std::unordered_map<std::string, void*> argsMap;

public:
	/**
	 * Gets the argument with the provided key.
	 *
	 * @return Pointer to the user argument if exists, otherwise nullptr.
	 */
	void* operator[](const std::string& key) const;

	/**
	 * Gets the number of arguments stored.
	 *
	 */
	size_t Size() const;

	/**
	 * Checks whether an argument exists with the provided key.
	 *
	 * @return True if the argument exists, otherwise false.
	 */
	bool Exists(const std::string& key) const;

	/**
	 * Adds a new argument with the provided key.
	 * If an argument with the key already exists, modifies it.
	 *
	 */
	void Add(const std::string& key, void* pUserArg);

	/**
	 * Removes the user argument that corresponds to the provided key.
	 *
	 */
	void Remove(const std::string& key);

	/**
	 * Removes all arguments.
	 *
	 */
	void Clear();
};
}

#endif
