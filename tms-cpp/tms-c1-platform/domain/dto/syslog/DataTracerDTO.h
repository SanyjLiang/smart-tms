#pragma once
#ifndef _DATA_TRACER_DTO_
#define _DATA_TRACER_DTO_

#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 单据操作日志 DTO, aligned with Java side DataTracerDTO
 */
class DataTracerDTO : public oatpp::DTO
{
	DTO_INIT(DataTracerDTO, DTO);

	// required
	API_DTO_FIELD_REQUIRE(Int64, businessId, ZH_WORDS_GETTER("syslog.field.businessId"), true);
	API_DTO_FIELD_REQUIRE(Int32, businessType, ZH_WORDS_GETTER("syslog.field.businessType"), true);
	API_DTO_FIELD_REQUIRE(String, businessTypeDesc, ZH_WORDS_GETTER("syslog.field.businessTypeDesc"), true);
	API_DTO_FIELD_REQUIRE(Int32, operateType, ZH_WORDS_GETTER("syslog.field.operateType"), true);
	API_DTO_FIELD_REQUIRE(String, operateTypeDesc, ZH_WORDS_GETTER("syslog.field.operateTypeDesc"), true);

	// optional
	API_DTO_FIELD_DEFAULT(String, operateContent, ZH_WORDS_GETTER("syslog.field.operateContent"));
	API_DTO_FIELD_DEFAULT(String, diff, ZH_WORDS_GETTER("syslog.field.diff"));
	API_DTO_FIELD_DEFAULT(Int64, operatorId, ZH_WORDS_GETTER("syslog.field.operatorId"));
	API_DTO_FIELD_DEFAULT(String, operatorName, ZH_WORDS_GETTER("syslog.field.operatorName"));
	API_DTO_FIELD_DEFAULT(Int32, operatorType, ZH_WORDS_GETTER("syslog.field.operatorType"));
	API_DTO_FIELD_DEFAULT(String, operatorTypeDesc, ZH_WORDS_GETTER("syslog.field.operatorTypeDesc"));
	API_DTO_FIELD_DEFAULT(String, extraData, ZH_WORDS_GETTER("syslog.field.extraData"));
	API_DTO_FIELD_DEFAULT(String, ip, ZH_WORDS_GETTER("syslog.field.ip"));
	API_DTO_FIELD_DEFAULT(String, userAgent, ZH_WORDS_GETTER("syslog.field.userAgent"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DATA_TRACER_DTO_
