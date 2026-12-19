#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of POST /syslog/operate-log/add
 * (Java operationId: addOperatorLog).
 * Field names, JSON keys, data types and required flags follow
 * SYSLOG_OpenAPI.json exactly.
 */
class OperatorLogAddDTO : public oatpp::DTO
{
	DTO_INIT(OperatorLogAddDTO, DTO)

	// Operator user ID (required, int64)
	DTO_FIELD(oatpp::Int64, operateUserId);
	DTO_FIELD_INFO(operateUserId)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.operate_user_id");
		info->required = true;
	}

	// Operator user name (required, max length 50)
	DTO_FIELD(oatpp::String, operateUserName);
	DTO_FIELD_INFO(operateUserName)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.operate_user_name");
		info->required = true;
	}

	// Enterprise ID (required, int64)
	DTO_FIELD(oatpp::Int64, enterpriseId);
	DTO_FIELD_INFO(enterpriseId)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.enterprise_id");
		info->required = true;
	}

	// Operation module (required, max length 50)
	DTO_FIELD(oatpp::String, module);
	DTO_FIELD_INFO(module)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.module");
		info->required = true;
	}

	// Operation content (optional, max length 500)
	DTO_FIELD(oatpp::String, content);
	DTO_FIELD_INFO(content)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.content");
	}

	// Request path (required, max length 100)
	DTO_FIELD(oatpp::String, url);
	DTO_FIELD_INFO(url)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.url");
		info->required = true;
	}

	// Request method (optional, max length 200)
	DTO_FIELD(oatpp::String, method);
	DTO_FIELD_INFO(method)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.method");
	}

	// Request parameters (optional)
	DTO_FIELD(oatpp::String, param);
	DTO_FIELD_INFO(param)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.param");
	}

	// Request result: 0 failed, 1 succeeded (required, int32)
	DTO_FIELD(oatpp::Int32, successFlag);
	DTO_FIELD_INFO(successFlag)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.success_flag");
		info->required = true;
	}

	// Failure reason (optional)
	DTO_FIELD(oatpp::String, failReason);
	DTO_FIELD_INFO(failReason)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.fail_reason");
	}

	// Request IP address (optional, max length 100)
	DTO_FIELD(oatpp::String, ip);
	DTO_FIELD_INFO(ip)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.ip");
	}

	// Browser User-Agent (optional, max length 1000)
	DTO_FIELD(oatpp::String, userAgent);
	DTO_FIELD_INFO(userAgent)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.operate_log_add.user_agent");
	}
};

#include OATPP_CODEGEN_END(DTO)
