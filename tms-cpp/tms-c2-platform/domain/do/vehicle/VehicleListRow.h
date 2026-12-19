#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: wude
 @Date: 2026/12/02 20:00:00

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
#ifndef _VEHICLE_LIST_ROW_
#define _VEHICLE_LIST_ROW_

#include <cstdint>
#include <string>

// One row returned by the vehicle list query.
// It is not a table DO; it carries joined display fields.
struct VehicleListRow
{
    int64_t vehicleId = 0;
    std::string vehicleNumber;
    std::string vehicleType;
    int32_t businessMode = 0;
    int32_t ownerType = 0;
    int32_t auditStatus = 0;
    int32_t disabledFlag = 0;
    std::string bracketNo;
    std::string driverNames;
};

#endif // !_VEHICLE_LIST_ROW_
