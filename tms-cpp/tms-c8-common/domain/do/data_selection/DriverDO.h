/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 23:40:29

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
#ifndef _DRIVER_DO_H_
#define _DRIVER_DO_H_

#include "stdafx.h"
#include "BaseDO.h"

using namespace std;

class DriverDO : public BaseDO
{
public:
    MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
    MYSQL_SYNTHESIZE(string, driverName, DriverName);
    MYSQL_SYNTHESIZE(string, telephone, Telephone);
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);

    DriverDO() : BaseDO("t_driver")
    {
        MYSQL_ADD_FIELD("driver_id", "ull", driverId);
        MYSQL_ADD_FIELD("driver_name", "s", driverName);
        MYSQL_ADD_FIELD("telephone", "s", telephone);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
    }
};

typedef std::shared_ptr<DriverDO> PtrDriverDO;

#endif
