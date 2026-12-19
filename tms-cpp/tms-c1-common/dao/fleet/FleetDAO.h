#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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
#include "../../domain/query/fleet/FleetQuery.h"
#include "../../domain/do/fleet/FleetDO.h"

class FleetDAO : public BaseDAO {
private:
    std::string queryConditionBuilder(const FleetQuery::Wrapper& query,
        const std::string& enterpriseId, SqlParams& params);
public:
    uint64_t count(const FleetQuery::Wrapper& query, const std::string& enterpriseId);
    std::list<FleetDO> selectWithPage(const FleetQuery::Wrapper& query,
        const std::string& enterpriseId, uint64_t offset, uint64_t limit);
};
