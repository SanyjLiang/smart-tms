#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Andy
 @Date: 2026/11/25 23:55:00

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
#ifndef _CAR_COST_TABULATION_SERVICE_H_
#define _CAR_COST_TABULATION_SERVICE_H_

#include "domain/query/CarCostTabulationQuery.h"
#include "domain/query/CarCostTabulationDetailQuery.h"
#include "domain/dto/CarCostTabulationAuditDTO.h"
#include "domain/vo/CarCostTabulationPageJsonVO.h"
#include "domain/vo/CarCostTabulationDetailJsonVO.h"

/*
 * Business logic of the car-cost list and detail endpoints.
 * Paging values are expected to be normalized by the controller.
 */
class CarCostTabulationService
{
public:
    // Loads one page and converts every DO row into its DTO shape
    CarCostTabulationPagePtr queryPage(const CarCostTabulationQuery::Wrapper& query);
    // Loads one detail row by the module key, returns an empty DTO when not found
    CarCostTabulationDetailDTO::Wrapper queryDetail(const CarCostTabulationDetailQuery::Wrapper& query);
    // Audits one cost row; 1 = success, 0 = missing/already audited, -1 = db error
    int audit(const CarCostTabulationAuditDTO::Wrapper& dto);
};

#endif // !_CAR_COST_TABULATION_SERVICE_H_
