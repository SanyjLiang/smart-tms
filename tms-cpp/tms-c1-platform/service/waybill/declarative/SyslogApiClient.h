#pragma once
#ifndef _SYSLOGAPICLIENT_H_
#define _SYSLOGAPICLIENT_H_

#include "oatpp/web/client/ApiClient.hpp"
#include "ApiHelper.h"
#include "domain/dto/syslog/DataTracerDTO.h"

/**
 * Declarative client of Java syslog service
 * POST /syslog/data/tracer/log/add  (verified by OpenAPI & curl)
 * NOTE: currently no Authorization required; add API_HANDLER_AUTN_HEADER if it changes.
 */
class SyslogApiClient : public oatpp::web::client::ApiClient
{
#include OATPP_CODEGEN_BEGIN(ApiClient)

	API_CLIENT_INIT(SyslogApiClient);

	// addOperateRecord(dto)
	API_CALL(API_M_POST, "syslog/data/tracer/log/add", addOperateRecord,
		BODY_DTO(oatpp::Object<DataTracerDTO>, dto));

#include OATPP_CODEGEN_END(ApiClient)
};

#endif // !_SYSLOGAPICLIENT_H_
