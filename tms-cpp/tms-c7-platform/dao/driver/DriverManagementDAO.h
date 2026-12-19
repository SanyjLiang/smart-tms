/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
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
#pragma once
#include "domain/dto/driver/DriverDTO.h"
#include "domain/query/driver/DriverQuery.h"

enum class AddDriverResult { Created, DuplicatePhone, InvalidVehicle, InvalidManager, InvalidBank, InvalidEnterprise };

class DriverManagementDAO {
public:
    DriverPageDTO::Wrapper selectPage(const DriverQuery::Wrapper& query, int64_t enterpriseId);
    DriverDetailDTO::Wrapper selectById(int64_t driverId, int64_t enterpriseId);
    AddDriverResult insertDriver(const DriverAddDTO::Wrapper& driver, const PayloadDTO& actor, int64_t userId,
                                 int64_t* createdDriverId = nullptr);
};
