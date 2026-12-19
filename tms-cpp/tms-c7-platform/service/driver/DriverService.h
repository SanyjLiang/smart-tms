/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/12/01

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
#include "domain/dto/PayloadDTO.h"
#include <string>

class DriverService
{
public:
    DriverPageDTO::Wrapper listAll(const DriverQuery::Wrapper& query, const PayloadDTO& actor);
    DriverDetailDTO::Wrapper getById(int64_t driverId, const PayloadDTO& actor);
    int64_t addDriver(const DriverAddDTO::Wrapper& dto, const PayloadDTO& actor);

    // Return an empty string on success; otherwise a user-facing error message.
    std::string modifyDriver(const DriverDTO::Wrapper& dto ,
        const PayloadDTO& payload);

    std::string auditDriver(const DriverAuditDTO::Wrapper& dto ,
        const PayloadDTO& payload);

    std::string removeDriver(int64_t driverId ,
        const PayloadDTO& payload);

private:
    static oatpp::String validateAddDriver(const DriverAddDTO::Wrapper& dto);
};
