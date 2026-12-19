#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 23:01:38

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
#ifndef C8_COMMON_DATA_SELECTION_SERVICE_H_
#define C8_COMMON_DATA_SELECTION_SERVICE_H_

#include <cstdint>

#include "domain/dto/data_selection/TrailerNameDTO.h"
#include "domain/query/data_selection/TrailerNameQuery.h"
#include "domain/dto/data_selection/FleetNameDTO.h"
#include "domain/query/data_selection/FleetNameQuery.h"
#include "domain/dto/data_selection/DictValueDTO.h"
#include "domain/query/data_selection/DictNameQuery.h"
#include "domain/dto/data_selection/CarCostCategoryDTO.h"
#include "domain/query/data_selection/CarCostCategoryQuery.h"

class DataSelectionService
{
public:
    TrailerNamePageDTO::Wrapper listTrailerNames(
        const TrailerNameQuery::Wrapper& query,
        int64_t enterpriseId);

    FleetNamePageDTO::Wrapper listFleetNames(
        const FleetNameQuery::Wrapper& query,
        int64_t enterpriseId);

    // List the dictionary values of one dictionary key code
    oatpp::List<DictValueDTO::Wrapper> listDictNames(
        const DictNameQuery::Wrapper& query);

    // List the in-transit cost categories
    oatpp::List<CarCostCategoryDTO::Wrapper> listCarCostCategories(
        const CarCostCategoryQuery::Wrapper& query);
};

#endif // C8_COMMON_DATA_SELECTION_SERVICE_H_
