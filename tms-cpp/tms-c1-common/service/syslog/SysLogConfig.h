#ifndef _SYS_LOG_CONFIG_H_
#define _SYS_LOG_CONFIG_H_

#include "oatpp/core/Types.hpp"

/**
 * Java syslog service configuration.
 *
 * The whole module reads the service address from here. When the Java team
 * gives us the production address, only the four constants below have to be
 * changed - controllers and the ApiClient never hard-code the URL.
 */
namespace syslog
{
	constexpr const char* kHost = "106.15.76.149";
	constexpr v_uint16 kPort = 9004;
	constexpr const char* kContextPath = "/syslog";

	// Human readable base URL, for logs / documentation only.
	constexpr const char* kBaseUrl = "http://106.15.76.149:9004/syslog";

	// Path of the operation-log endpoint, relative to kContextPath.
	constexpr const char* kOperateLogPath = "/operate-log/add";
}

#endif // !_SYS_LOG_CONFIG_H_
