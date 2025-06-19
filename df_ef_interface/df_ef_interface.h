#ifndef DF_EF_INTERFACE_H
#define DF_EF_INTERFACE_H

#include <boost/property_tree/ptree_fwd.hpp>
#include <cstdint>
#include <future>
#include <memory>
#include <exception>
#include <string>

#include "ers/ers.h"

namespace daq
{

/*! \brief Client interface between Event Filter and Event Builder (Dataflow) for Phase-II
 *
 *  This abstract interface represents a service (such as the Event Builder) that provides full events to be
 *  analysed by the High-Level Trigger and is informed of the final trigger decision. It is meant
 *  to be implemented in a shared library.
 *
 *  An EventHandler, handling a communication channel with the service is created using the createEventHandler() function. The
 *  returned \ref EventHandler pointer is used to obtain new full events to process and to inform the service
 *  of the trigger decision.
 */
namespace df_ef_interface
{

class EventHandler;

/*! \brief Creates a new df_ef_interface \ref EventHandler with the given configuration.
 *
 *  \param[in] configuration Configuration tree for the EventHandler. The content of the tree
 *			is specific to the df_ef_interface implementation used.
 */
extern "C" std::unique_ptr<EventHandler> createEventHandler(const boost::property_tree::ptree& configuration);

/*! \brief Represents a df_ef_interface EventHandler.
 *
 *  It enables the interaction with a service that provides event data to be analysed (via the asynchronous
 *  getNext() method) and is informed of the final trigger decision (via the accept() or reject() methods).
 */

class EventHandler
{

public:

	/*! \brief Opens the session
	 */
	virtual void open() = 0;

	/*! \brief Closes the session
	 */
	virtual void close() = 0;

	/*! \brief Returns a future for a pointer to the next full event data to be processed.
	 *
	 *  Requests a new full event asynchronously
	 *
	 */
	virtual std::future<std::unique_ptr<uint32_t[]>> getNext() = 0;

	/*! \brief Asynchronously marks the event as accepted by the High-Level Trigger.
	 *  Returns a future to check for completion.
	 *
	 *  \param[in] l0id L0ID of the event to accept
	 *  \param[in] hltr Points to serialized read::FullEventFragment, it should contain High Level
	 *      trigger information, streamTags, pscErrors and HLT fragments
	 *
	 */
	virtual std::future<void> accept(uint64_t l0id, std::unique_ptr<uint32_t[]> hltr) = 0;

	/*! \brief Asynchronously marks the event as rejected by the High-Level Trigger.
	 *  Returns a future to check for completion.
	 *
	 *  \param[in] l0id L0ID of the event to reject
	 *
	 */
	virtual std::future<void> reject(uint64_t l0id) = 0;

	virtual ~EventHandler()
	{
	}

};

} // namespace df_ef_interface

/// Base abstract issue
ERS_DECLARE_ISSUE(df_ef_interface, Issue, ERS_EMPTY, ERS_EMPTY)

// This issue can be produced through pending futures after encountering a problem
// or when using an EventHandler instance that encountered previous issues.
ERS_DECLARE_ISSUE_BASE(df_ef_interface, EventHandlerInvalid, df_ef_interface::Issue,
	"EventHandler is not valid : " << reason, ERS_EMPTY, ((std::string) reason))

ERS_DECLARE_ISSUE_BASE(df_ef_interface, CommunicationError, df_ef_interface::Issue,
	"Communication error : " << reason, ERS_EMPTY, ((std::string) reason))

ERS_DECLARE_ISSUE_BASE(df_ef_interface, BadConfiguration, df_ef_interface::Issue,
	"Invalid configuration : " << reason, ERS_EMPTY, ((std::string) reason))

ERS_DECLARE_ISSUE_BASE(df_ef_interface, NoMoreEvents, df_ef_interface::Issue,
	"No more events : " << reason, ERS_EMPTY, ((std::string) reason))

} // namespace daq

#endif // DF_EF_INTERFACE_H
