#ifndef HEPHCOMMON_EVENT_H
#define HEPHCOMMON_EVENT_H
#include "HephShared.h"
#include "EventArgs.h"
#include "EventResult.h"
#include "EventParams.h"
#include "UserEventArgs.h"
#include <vector>
#include <cinttypes>

/** @file */

namespace Heph {
/**
 * Method for handling events.
 *
 */
typedef void (*EventHandler)(const EventParams& eventParams);

/**
 * @brief Class for managing callback functions.
 *
 */
class HEPH_API Event final {
private:
	std::vector<EventHandler> eventHandlers;

public:
	/** @copydoc UserEventArgs */
	UserEventArgs userEventArgs;

public:
	/**
	 * Creates a new instance and initializes it with default values.
	 *
	 */
	Event();

	operator bool() const;

	/**
	 * Raises the event.
	 *
	 * @param pArgs Pointer to the event args or nullptr.
	 * @param pResult Pointer to the event result or nullptr.
	 */
	void operator()(EventArgs* pArgs, EventResult* pResult) const;

	Event& operator=(EventHandler handler);
	Event& operator+=(EventHandler handler);
	Event& operator-=(EventHandler handler);

	/**
	 * Gets the number of event handlers that are registered to the current instance.
	 *
	 */
	size_t EventHandlerCount() const;

	/**
	 * Checks whether the provided event handler is registered.
	 *
	 * @return True if the internal list contanis the provided event handler, otherwise false.
	 */
	bool EventHandlerExists(EventHandler handler) const;

	/**
	 * Gets the event handler at the provided index.
	 *
	 */
	EventHandler GetEventHandler(size_t index) const;

	/**
	 * Removes all the event handlers than adds the provided one.
	 *
	 */
	void SetEventHandler(EventHandler handler);

	/**
	 * Adds the provided event handler to the end of the list.
	 *
	 */
	void AddEventHandler(EventHandler handler);

	/**
	 * Inserts the provided event handler to the provided index.
	 *
	 */
	void InsertEventHandler(EventHandler handler, size_t index);

	/**
	 * Removes the provided event handler.
	 *
	 */
	void RemoveEventHandler(EventHandler handler);

	/**
	 * Removes the event handler at the provided index.
	 *
	 */
	void RemoveEventHandler(size_t index);

	/**
	 * Removes all event handlers.
	 *
	 */
	void ClearEventHandlers();

	/**
	 * Removes all event handlers and the user args.
	 *
	 */
	void ClearAll();

	/**
	 * Raises the event.
	 *
	 * @param pArgs Pointer to the event args or nullptr.
	 * @param pResult Pointer to the event result or nullptr.
	 */
	void Invoke(EventArgs* pArgs, EventResult* pResult) const;
};
}

#endif
