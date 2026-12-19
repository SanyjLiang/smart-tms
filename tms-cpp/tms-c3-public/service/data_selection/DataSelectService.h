#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/28 04:30:00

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
#ifndef _DATA_SELECT_SERVICE_
#define _DATA_SELECT_SERVICE_

#include <cstdint>
#include "domain/dto/data_selection/DictOptionDTO.h"
#include "domain/dto/data_selection/AreaNameDTO.h"
#include "domain/dto/data_selection/EmployeeNameDTO.h"

/**
 * Business service of the common data selection interfaces.
 */
class DataSelectService
{
public:
    // List the options of one dictionary key, keyword filters the item name
    oatpp::List<DictOptionDTO::Wrapper> listDictOptions(const std::string& dictKeyCode, const std::string& keyword);
    // List the direct children of one area with the child count of each row
    oatpp::List<AreaNameDTO::Wrapper> listAreaChildren(int parentCode, const std::string& areaName);
    // List the selectable employees of one enterprise
    oatpp::List<EmployeeNameDTO::Wrapper> listEmployeeNames(const std::string& actualName, int64_t departmentId, int64_t enterpriseId);
};

#endif // !_DATA_SELECT_SERVICE_
