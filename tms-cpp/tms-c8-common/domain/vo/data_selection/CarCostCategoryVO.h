#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 13:55:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _CAR_COST_CATEGORY_VO_
#define _CAR_COST_CATEGORY_VO_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/data_selection/CarCostCategoryDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * JSON response containing in-transit cost categories.
 */
class CarCostCategoryListJsonVO : public JsonVO<oatpp::List<CarCostCategoryDTO::Wrapper>>
{
	DTO_INIT(CarCostCategoryListJsonVO, JsonVO<oatpp::List<CarCostCategoryDTO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAR_COST_CATEGORY_VO_
