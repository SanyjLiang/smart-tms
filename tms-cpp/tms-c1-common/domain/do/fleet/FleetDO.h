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
#include "../DoInclude.h"

class FleetDO : public BaseDO {
    MYSQL_SYNTHESIZE(uint64_t, fleetId, FleetId);
    MYSQL_SYNTHESIZE(string, fleetName, FleetName);
    MYSQL_SYNTHESIZE(string, shorthandCode, ShorthandCode);
    MYSQL_SYNTHESIZE(string, captainName, CaptainName);
    MYSQL_SYNTHESIZE(string, captainPhone, CaptainPhone);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
    FleetDO() : BaseDO("t_fleet") {
        MYSQL_ADD_FIELD_PK("fleet_id", "ull", fleetId);
        MYSQL_ADD_FIELD("fleet_name", "s", fleetName);
        MYSQL_ADD_FIELD("shorthand_code", "s", shorthandCode);
        MYSQL_ADD_FIELD("captain_name", "s", captainName);
        MYSQL_ADD_FIELD("captain_phone", "s", captainPhone);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
    }
};

typedef std::shared_ptr<FleetDO> PtrFleetDO;
