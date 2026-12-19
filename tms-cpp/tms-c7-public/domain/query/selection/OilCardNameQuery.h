#pragma once

#ifndef _OIL_CARD_NAME_QUERY_
#define _OIL_CARD_NAME_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)


class OilCardNameQuery : public oatpp::DTO
{
	DTO_INIT(OilCardNameQuery, DTO);

	// 持卡司机 ID（必填）
	DTO_FIELD(UInt64, driverId);
	DTO_FIELD_INFO(driverId) {
		info->description = ZH_WORDS_GETTER("namelist.field.driver_id");
		info->required = true;
	}

	// 所属企业 ID（可选）
	DTO_FIELD(UInt64, enterpriseId);
	DTO_FIELD_INFO(enterpriseId) {
		info->description = ZH_WORDS_GETTER("namelist.field.enterprise_id");
		info->required = false;
	}

public:
	std::string validate()
	{
		if (!driverId || driverId.getValue(0) == 0)
			return "driverId is required and must be positive.";
		if (enterpriseId && enterpriseId.getValue(0) == 0)
			return "enterpriseId must be positive.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif
