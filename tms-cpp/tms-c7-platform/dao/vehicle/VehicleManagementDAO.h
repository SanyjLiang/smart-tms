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
#include <optional>
#include <string>
#include <vector>

#include "domain/dto/trailer/TrailerDetailDTO.h"
#include "domain/query/trailer/TrailerQuery.h"

class ConnPool;
namespace sql { class Connection; }

class VehicleManagementDAO final
{
public:
    VehicleManagementDAO();
    ~VehicleManagementDAO();
    VehicleManagementDAO(const VehicleManagementDAO&) = delete;
    VehicleManagementDAO& operator=(const VehicleManagementDAO&) = delete;

    void begin();
    void commit();

    std::vector<int> selectVehicleStatuses(std::int64_t enterpriseId, const std::vector<std::int64_t>& ids);
    bool hasValidWaybill(const std::vector<std::int64_t>& ids);
    int markVehiclesDeleted(std::int64_t enterpriseId, const std::vector<std::int64_t>& ids,
                            std::int64_t operatorId, const std::string& operatorName);
    void removeDriverBindings(const std::vector<std::int64_t>& ids);
    int updateVehicleAudit(std::int64_t enterpriseId, const std::vector<std::int64_t>& ids, int status,
                           const std::string& remark, std::int64_t operatorId, const std::string& operatorName);

    TrailerPageDTO::Wrapper selectTrailerPage(std::int64_t enterpriseId, const TrailerQuery& query);
    TrailerDetailDTO::Wrapper selectTrailerDetail(std::int64_t enterpriseId, std::int64_t bracketId);
    std::optional<int> selectTrailerStatus(std::int64_t enterpriseId, std::int64_t bracketId);
    int updateTrailerAudit(std::int64_t enterpriseId, std::int64_t bracketId, int status,
                           const std::string& remark, std::int64_t operatorId, const std::string& operatorName);
private:
    ConnPool* pool;
    sql::Connection* connection;
    bool transactionOpen = false;
};
