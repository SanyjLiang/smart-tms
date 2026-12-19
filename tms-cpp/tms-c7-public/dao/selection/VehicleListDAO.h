#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*/
#include "BaseDAO.h"
#include <cstdint>
#include <string>

struct VehicleSelectionRow
{
    int64_t vehicleId;
    std::string vehicleNumber;
};

class VehicleListDAO : public BaseDAO
{
public:
    uint64_t count(int64_t enterpriseId, const std::string& vehicleNumber);
    std::list<VehicleSelectionRow> selectAll(int64_t enterpriseId,
        const std::string& vehicleNumber, uint64_t offset, uint64_t pageSize);
};
