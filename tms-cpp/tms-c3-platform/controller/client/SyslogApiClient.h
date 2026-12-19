#pragma once

#include <memory>

#include "oatpp/core/Types.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/web/client/ApiClient.hpp"

#include "domain/dto/syslog/OperatorLogAddDTO.h"
#include "domain/dto/syslog/DataTracerDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiClient)

/**
 * Declarative client for the Java syslog service.
 * Server URL: http://<host>:<port>/syslog
 * The scheme, host and port are owned by the "syslog" HttpRequestExecutor
 * component, therefore every API path below keeps the /syslog prefix.
 * All requests use HTTP Bearer token authentication.
 */
class SyslogApiClient : public oatpp::web::client::ApiClient
{
	API_CLIENT_INIT(SyslogApiClient)

public:
	/**
	 * Add an operation log.
	 * POST /syslog/operate-log/add
	 * Java operationId: addOperatorLog
	 * @param token - Bearer token value (without the "Bearer " prefix)
	 * @param body - OperatorLogAddDTO request body
	 */
	API_CALL("POST",
		"syslog/operate-log/add",
		addOperatorLog,
		AUTHORIZATION(oatpp::String, token, "Bearer"),
		BODY_DTO(oatpp::Object<OperatorLogAddDTO>, body));

	/**
	 * Add a business document operation record.                                                                                                      
	 * POST /syslog/data/tracer/log/add
	 * Java operationId: saveOperateRecord
	 * @param token - Bearer token value (without the "Bearer " prefix)
	 * @param body - DataTracerDTO request body
	 */
	API_CALL("POST",
		"syslog/data/tracer/log/add",
		saveOperateRecord,
		AUTHORIZATION(oatpp::String, token, "Bearer"),
		BODY_DTO(oatpp::Object<DataTracerDTO>, body));
};

#include OATPP_CODEGEN_END(ApiClient)
