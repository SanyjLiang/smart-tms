#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 Query object of the car-cost detail endpoint (moduleId + moduleType).
 Labels live in zh-dict.yaml to keep this source ASCII-only.
*/
#ifndef _CAR_COST_TABULATION_DETAIL_QUERY_
#define _CAR_COST_TABULATION_DETAIL_QUERY_

#include "../../domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarCostTabulationDetailQuery : public oatpp::DTO
{
	DTO_INIT(CarCostTabulationDetailQuery, DTO);

	API_DTO_FIELD_DEFAULT(Int64, moduleId, ZH_WORDS_GETTER("cost.fields.moduleId"));
	API_DTO_FIELD_DEFAULT(Int32, moduleType, ZH_WORDS_GETTER("cost.fields.moduleType"));

public:
	// Zero values only: the controller validates the required module key,
	// so a missing parameter can never fall back to a sample id.
	CarCostTabulationDetailQuery()
	{
		moduleId = v_int64(0);
		moduleType = 0;
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAR_COST_TABULATION_DETAIL_QUERY_
