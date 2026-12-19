#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/26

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
#ifndef _DATA_SELECTION_SERVICE_ZONE_H_
#define _DATA_SELECTION_SERVICE_ZONE_H_
#include "domain/query/dataSelection/DictionaryValueQuery.h"
#include "domain/query/dataSelection/AreaChildrenQuery.h"
#include "domain/query/dataSelection/ShipperNameQuery.h"
#include "domain/dto/dataSelection/DictionaryValueDTO.h"
#include "domain/dto/dataSelection/AreaNameDTO.h"
#include "domain/dto/dataSelection/ShipperNameDTO.h"
#include "domain/dto/PayloadDTO.h"

class DataSelectionService_Zone {
public:
    oatpp::List<DictionaryValueDTO::Wrapper> listDictionary(const DictionaryValueQuery::Wrapper& query);
    oatpp::List<AreaNameDTO::Wrapper> listAreaChildren(const AreaChildrenQuery::Wrapper& query);
    ShipperNamePageDTO::Wrapper listShippers(const ShipperNameQuery::Wrapper& query, const PayloadDTO& payload);
};
#endif
