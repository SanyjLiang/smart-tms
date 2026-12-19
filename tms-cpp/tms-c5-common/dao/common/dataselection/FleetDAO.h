/*
 Copyright Zero One Star. All rights reserved.

 @Author: Tanglong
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
#ifndef _FLEET_DAO_H_
#define _FLEET_DAO_H_
#include <cstdint>
#include "BaseDAO.h"
#include <list>
#include "domain/query/common/dataselection/FleetNameQuery.h"
#include "domain/do/common/dataselection/FleetDO.h"

class FleetDAO : public BaseDAO
{
public:
    PtrFleetDO queryById(int64_t fleetId, int64_t enterpriseId);
    uint64_t countPage(const FleetNameQuery::Wrapper& query, int64_t enterpriseId);
    std::list<PtrFleetDO> selectPage(const FleetNameQuery::Wrapper& query, int64_t enterpriseId);
};

#endif // !_FLEET_DAO_H_
