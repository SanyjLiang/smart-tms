#pragma once

/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 11:11:20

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
#ifndef C8_COMMON_FLEET_DO_H_
#define C8_COMMON_FLEET_DO_H_

#include "../DoInclude.h"

class FleetDO : public BaseDO
{
    MYSQL_SYNTHESIZE(uint64_t, fleetId, FleetId);
    MYSQL_SYNTHESIZE(std::string, fleetName, FleetName);
    MYSQL_SYNTHESIZE(std::string, captainName, CaptainName);
public:
    FleetDO() : BaseDO("t_fleet")
    {
        MYSQL_ADD_FIELD_PK("fleet_id", "ull", fleetId);
        MYSQL_ADD_FIELD("fleet_name", "s", fleetName);
        MYSQL_ADD_FIELD("captain_name", "s", captainName);
    }
};

typedef std::shared_ptr<FleetDO> PtrFleetDO;

#endif // C8_COMMON_FLEET_DO_H_
