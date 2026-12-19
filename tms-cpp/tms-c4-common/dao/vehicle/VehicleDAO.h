#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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

#include "BaseDAO.h"
#include <cstdint>
#include <list>
#include <memory>
#include <string>
#include "domain/do/vehicle/VehicleDO.h"
#include "domain/query/VehicleQuery.h"

struct VehicleNameRow
{
    std::shared_ptr<VehicleDO> vehicle;
    std::string bracketNo;
    std::string driverName;
};

class VehicleDAO : public BaseDAO
{
public:
    struct Page
    {
        std::uint64_t total = 0;
        std::list<VehicleNameRow> rows;
    };

    Page selectWithPage(const VehicleQuery::Wrapper& query, std::int64_t userId);

private:
    static std::string queryConditionBuilder(const VehicleQuery::Wrapper& query,
        std::int64_t userId, SqlParams& filters);
};
