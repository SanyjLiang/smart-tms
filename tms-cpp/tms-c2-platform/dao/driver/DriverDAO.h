#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: wude
 @Date: 2026/11/29 19:00:00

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
#ifndef _DRIVER_DAO_
#define _DRIVER_DAO_

#include "BaseDAO.h"
#include "../../domain/do/driver/DriverDO.h"

class DriverDAO : public BaseDAO
{
public:
    // Query one driver that has not been soft deleted.
    PtrDriverDO selectById(int64_t driverId, int64_t enterpriseId, bool lock = false);
    void removeRelations(int64_t driverId);
    // Count other active drivers in the same enterprise using this phone.
    uint64_t countByPhone(int64_t enterpriseId , const std::string& telephone ,int64_t excludeDriverId);
    // Count active waybills that block driver deletion.
    uint64_t countActiveWaybills(int64_t driverId , int64_t enterpriseId);
};

#endif // !_DRIVER_DAO_
