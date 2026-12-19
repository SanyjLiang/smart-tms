#ifndef _SYS_LOG_API_CLIENT_H_
#define _SYS_LOG_API_CLIENT_H_

#include "oatpp/web/client/ApiClient.hpp"
#include "oatpp/core/macro/codegen.hpp"

#include "SysLogOperateLogDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiClient)

/**
 * Declarative client of the Java syslog service.
 *
 * The request executor registered as "syslog" is a SysLogRequestExecutor which
 * prepends the service context path ("/syslog"), so the path here is exactly
 * the path documented by the Java team.
 */
class SysLogApiClient : public oatpp::web::client::ApiClient
{
	API_CLIENT_INIT(SysLogApiClient);

	API_CALL(API_M_POST, "/operate-log/add", addOperateLog,
		BODY_DTO(Object<SysLogOperateLogDTO>, body));
};

#include OATPP_CODEGEN_END(ApiClient)

#endif // !_SYS_LOG_API_CLIENT_H_
