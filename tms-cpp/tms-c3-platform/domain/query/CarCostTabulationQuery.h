#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 Query object of the car-cost paging endpoint.
 Declares pageIndex / pageSize directly instead of inheriting PageQuery,
 because API_HANDLER_QUERY_PARAM fails to map inherited fields reliably.
*/
#ifndef _CAR_COST_TABULATION_QUERY_
#define _CAR_COST_TABULATION_QUERY_

#include "../../domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarCostTabulationQuery : public oatpp::DTO
{
	DTO_INIT(CarCostTabulationQuery, DTO);

	API_DTO_FIELD_DEFAULT(UInt64, pageIndex, ZH_WORDS_GETTER("cost.fields.pageIndex"));
	API_DTO_FIELD_DEFAULT(UInt64, pageSize, ZH_WORDS_GETTER("cost.fields.pageSize"));
	API_DTO_FIELD_DEFAULT(String, keywords, ZH_WORDS_GETTER("cost.fields.keywords"));
	API_DTO_FIELD_DEFAULT(Int32, moduleType, ZH_WORDS_GETTER("cost.fields.moduleType"));
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("cost.fields.auditStatus"));
	API_DTO_FIELD_DEFAULT(Int64, driverId, ZH_WORDS_GETTER("cost.fields.driverId"));
	// cost type tab and vehicle picker requested by the front end
	API_DTO_FIELD_DEFAULT(Int32, costType, ZH_WORDS_GETTER("cost.fields.costType"));
	API_DTO_FIELD_DEFAULT(Int64, vehicleId, ZH_WORDS_GETTER("cost.fields.vehicleId"));
	// standard name of moduleType; when supplied it overrides moduleType
	API_DTO_FIELD_DEFAULT(Int32, bizType, ZH_WORDS_GETTER("cost.fields.bizType"));

public:
	CarCostTabulationQuery()
	{
		pageIndex = 1;
		pageSize = 10;
		keywords = "";
		moduleType = 1;
		auditStatus = 1;
		driverId = v_int64(0);
		costType = 0;
		vehicleId = v_int64(0);
		bizType = 0;
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAR_COST_TABULATION_QUERY_
