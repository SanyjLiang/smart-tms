#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 11:18:56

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
#ifndef C8_COMMON_FLEET_MAPPER_H_
#define C8_COMMON_FLEET_MAPPER_H_

#include "Mapper.h"
#include "domain/do/data_selection/FleetDO.h"

class FleetMapper : public Mapper<PtrFleetDO>
{
public:
    PtrFleetDO mapper(ResultSet* resultSet) const override
    {
        auto row = std::make_shared<FleetDO>();
        row->setFleetId(resultSet->getUInt64("fleet_id"));
        row->setFleetName(resultSet->getString("fleet_name"));
        row->setCaptainName(resultSet->getString("captain_name"));
        return row;
    }
};

#endif // C8_COMMON_FLEET_MAPPER_H_
