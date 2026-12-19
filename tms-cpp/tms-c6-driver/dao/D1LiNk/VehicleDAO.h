/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
 @Date: 2026/11/28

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
#pragma once

#include "ResultStatus.h"
#include "SqlSession.h"
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

struct VehicleColumn
{
    const char* name;
    SqlParam value;
};

struct VehicleWrite
{
    std::string plate;
    std::optional<uint64_t> bracketId;
    std::optional<std::string> vehicleType;
    std::vector<VehicleColumn> columns;
};

class D1VehicleDAO
{
public:
    ResultStatus insert(const VehicleWrite& vehicle, uint64_t enterpriseId, uint64_t driverId);
    ResultStatus update(const VehicleWrite& vehicle, uint64_t enterpriseId, uint64_t driverId, uint64_t vehicleId);
};
