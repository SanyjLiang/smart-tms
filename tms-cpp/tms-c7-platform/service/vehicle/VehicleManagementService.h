#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: ATMLuck
 @Date: 2026/11/26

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
#include <exception>
#include <string>
#include <vector>

#include "domain/dto/trailer/TrailerDetailDTO.h"
#include "domain/query/trailer/TrailerQuery.h"

class PayloadDTO;

enum class VehicleManagementFailure
{
    VehicleNotFound,
    TrailerNotFound,
    ValidWaybillExists,
    AuditStatusConflict,
    VehicleChanged
};

class VehicleManagementError final : public std::exception
{
public:
    explicit VehicleManagementError(VehicleManagementFailure reason) : reason(reason) {}
    VehicleManagementFailure getReason() const { return reason; }
    const char* what() const noexcept override { return "Vehicle management request failed"; }
private:
    VehicleManagementFailure reason;
};

class VehicleManagementService final
{
public:
    void removeVehicles(const std::vector<std::int64_t>& ids, const PayloadDTO& payload);
    void auditVehicles(const std::vector<std::int64_t>& ids, int status, const std::string& remark,
                       const PayloadDTO& payload);
    TrailerPageDTO::Wrapper queryTrailers(const TrailerQuery& query, std::int64_t enterpriseId);
    TrailerDetailDTO::Wrapper queryTrailerDetail(std::int64_t bracketId, std::int64_t enterpriseId);
    void auditTrailer(std::int64_t bracketId, int status, const std::string& remark, const PayloadDTO& payload);
};
