#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/30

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

#include <cstdint>

class PayloadDTO;
class VehicleAddDTO;

class VehicleAddService
{
public:
    // 新增车辆并返回新生成的车辆主键ID
    std::int64_t addVehicle(const VehicleAddDTO& dto, const PayloadDTO& payload, std::int64_t operatorId) const;
};
