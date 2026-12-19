/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/

#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 修改铅封号入参
class WaybillLeadSealDTO : public oatpp::DTO
{
	DTO_INIT(WaybillLeadSealDTO, oatpp::DTO);

	// 运单ID
	API_DTO_FIELD(oatpp::UInt64, waybillId, ZH_WORDS_GETTER("lead-seal.field.waybill-id"), true, nullptr);

	// 铅封号
	API_DTO_FIELD(oatpp::String, leadSealNumber, ZH_WORDS_GETTER("lead-seal.field.lead-seal-number"), true, nullptr);

	// 集装箱号
	API_DTO_FIELD(oatpp::String, previousLeadSealNumber, ZH_WORDS_GETTER("lead-seal.field.previous-number"), false, "");

public:
	/**
	 * Validate the request payload.
	 * @return empty string when valid, otherwise the error message
	 */
	std::string validate() const
	{
		if (!waybillId || *waybillId <= 0)
			return "waybillId must be a positive number";
		if (!leadSealNumber || leadSealNumber->empty())
			return "leadSealNumber must not be empty";
		if (leadSealNumber->size() > 50)
			return "leadSealNumber must not exceed 50 characters";
		if (previousLeadSealNumber && previousLeadSealNumber->size() > 50)
			return "previousLeadSealNumber must not exceed 50 characters";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)