#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of POST /syslog/data/tracer/log/add
 * (Java operationId: saveOperateRecord).
 * Field names, JSON keys, data types and required flags follow
 * SYSLOG_OpenAPI.json exactly.
 */
class DataTracerDTO : public oatpp::DTO
{
	DTO_INIT(DataTracerDTO, DTO)

		// Business document ID (required, int64)
		DTO_FIELD(oatpp::Int64, businessId);
	DTO_FIELD_INFO(businessId)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.business_id");
		info->required = true;
	}

	// Business document type (required, int32)
	DTO_FIELD(oatpp::Int32, businessType);
	DTO_FIELD_INFO(businessType)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.business_type");
		info->required = true;
	}

	// Business document type description (required)
	DTO_FIELD(oatpp::String, businessTypeDesc);
	DTO_FIELD_INFO(businessTypeDesc)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.business_type_desc");
		info->required = true;
	}

	// Operation type: 1 save, 2 update, 3 delete, 4 audit (required, int32)
	DTO_FIELD(oatpp::Int32, operateType);
	DTO_FIELD_INFO(operateType)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.operate_type");
		info->required = true;
	}

	// Operation type description (required)
	DTO_FIELD(oatpp::String, operateTypeDesc);
	DTO_FIELD_INFO(operateTypeDesc)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.operate_type_desc");
		info->required = true;
	}

	// Operation content (optional)
	DTO_FIELD(oatpp::String, operateContent);
	DTO_FIELD_INFO(operateContent)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.operate_content");
	}

	// Change diff text (optional)
	DTO_FIELD(oatpp::String, diff);
	DTO_FIELD_INFO(diff)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.diff");
	}

	// Operator ID (optional, int64)
	DTO_FIELD(oatpp::Int64, operatorId);
	DTO_FIELD_INFO(operatorId)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.operator_id");
	}

	// Operator name (optional)
	DTO_FIELD(oatpp::String, operatorName);
	DTO_FIELD_INFO(operatorName)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.operator_name");
	}

	// Operator type: 1 employee, 2 driver, 3 shipper, 4 system (optional, int32)
	DTO_FIELD(oatpp::Int32, operatorType);
	DTO_FIELD_INFO(operatorType)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.operator_type");
	}

	// Operator type description (optional)
	DTO_FIELD(oatpp::String, operatorTypeDesc);
	DTO_FIELD_INFO(operatorTypeDesc)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.operator_type_desc");
	}

	// Extra information as a JSON string (optional)
	DTO_FIELD(oatpp::String, extraData);
	DTO_FIELD_INFO(extraData)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.extra_data");
	}

	// Operation IP (optional)
	DTO_FIELD(oatpp::String, ip);
	DTO_FIELD_INFO(ip)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.ip");
	}

	// Browser User-Agent (optional)
	DTO_FIELD(oatpp::String, userAgent);
	DTO_FIELD_INFO(userAgent)
	{
		info->description = ZH_WORDS_GETTER("syslog.field.data_tracer.user_agent");
	}
};

#include OATPP_CODEGEN_END(DTO)
