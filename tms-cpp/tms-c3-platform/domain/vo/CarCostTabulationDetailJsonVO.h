#pragma once
/*
 Copyright Zero One Star. All rights reserved.

Response VO: car-cost detail.
*/
#ifndef _CAR_COST_TABULATION_DETAIL_JSON_VO_
#define _CAR_COST_TABULATION_DETAIL_JSON_VO_

#include "../../domain/GlobalInclude.h"
#include "domain/vo/JsonVO.h"
#include "domain/dto/CarCostTabulationDetailDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarCostTabulationDetailJsonVO
	: public JsonVO<CarCostTabulationDetailDTO::Wrapper>
{
	DTO_INIT(CarCostTabulationDetailJsonVO, JsonVO<CarCostTabulationDetailDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAR_COST_TABULATION_DETAIL_JSON_VO_
