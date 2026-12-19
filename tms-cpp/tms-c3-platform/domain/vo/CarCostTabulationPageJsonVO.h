#pragma once
/*
 Copyright Zero One Star. All rights reserved.

Response VO: car-cost paging.
JsonVO + PageDTO keep the {code,message,data} envelope consistent.
*/
#ifndef _CAR_COST_TABULATION_PAGE_JSON_VO_
#define _CAR_COST_TABULATION_PAGE_JSON_VO_

#include "../../domain/GlobalInclude.h"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"
#include "domain/dto/CarCostTabulationDTO.h"

using namespace oatpp;

using CarCostTabulationPageDTO = PageDTO<Object<CarCostTabulationDTO>>;
using CarCostTabulationPagePtr = Object<CarCostTabulationPageDTO>;

#include OATPP_CODEGEN_BEGIN(DTO)

class CarCostTabulationPageJsonVO
	: public JsonVO<CarCostTabulationPagePtr>
{
	DTO_INIT(CarCostTabulationPageJsonVO, JsonVO<CarCostTabulationPagePtr>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAR_COST_TABULATION_PAGE_JSON_VO_
