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

#include "stdafx.h"
#include "VehicleManagementService.h"

#include <algorithm>

#include "dao/vehicle/VehicleManagementDAO.h"
#include "domain/dto/PayloadDTO.h"

namespace {
constexpr int PENDING_AUDIT = 1;
}

void VehicleManagementService::removeVehicles(const std::vector<std::int64_t>& ids, const PayloadDTO& payload)
{
    VehicleManagementDAO dao;
    dao.begin();
    const auto enterpriseId = payload.getEnterpriseId();
    if (dao.selectVehicleStatuses(enterpriseId, ids).size() != ids.size())
        throw VehicleManagementError(VehicleManagementFailure::VehicleNotFound);
    if (dao.hasValidWaybill(ids))
        throw VehicleManagementError(VehicleManagementFailure::ValidWaybillExists);
    const auto affected = dao.markVehiclesDeleted(enterpriseId, ids, std::stoll(payload.getId()), payload.getUsername());
    if (static_cast<std::size_t>(affected) != ids.size())
        throw VehicleManagementError(VehicleManagementFailure::VehicleChanged);
    dao.removeDriverBindings(ids);
    dao.commit();
}

void VehicleManagementService::auditVehicles(const std::vector<std::int64_t>& ids, int status,
                                             const std::string& remark, const PayloadDTO& payload)
{
    VehicleManagementDAO dao;
    dao.begin();
    const auto enterpriseId = payload.getEnterpriseId();
    const auto statuses = dao.selectVehicleStatuses(enterpriseId, ids);
    if (statuses.size() != ids.size())
        throw VehicleManagementError(VehicleManagementFailure::VehicleNotFound);
    if (std::any_of(statuses.begin(), statuses.end(), [](int current) { return current != PENDING_AUDIT; }))
        throw VehicleManagementError(VehicleManagementFailure::AuditStatusConflict);
    const auto affected = dao.updateVehicleAudit(enterpriseId, ids, status, remark, std::stoll(payload.getId()),
                                                payload.getUsername());
    if (static_cast<std::size_t>(affected) != ids.size())
        throw VehicleManagementError(VehicleManagementFailure::AuditStatusConflict);
    dao.commit();
}

TrailerPageDTO::Wrapper VehicleManagementService::queryTrailers(const TrailerQuery& query, std::int64_t enterpriseId)
{
    VehicleManagementDAO dao;
    dao.begin();
    auto page = dao.selectTrailerPage(enterpriseId, query);
    dao.commit();
    return page;
}

TrailerDetailDTO::Wrapper VehicleManagementService::queryTrailerDetail(std::int64_t bracketId, std::int64_t enterpriseId)
{
    VehicleManagementDAO dao;
    dao.begin();
    auto detail = dao.selectTrailerDetail(enterpriseId, bracketId);
    if (!detail)
        throw VehicleManagementError(VehicleManagementFailure::TrailerNotFound);
    dao.commit();
    return detail;
}

void VehicleManagementService::auditTrailer(std::int64_t bracketId, int status, const std::string& remark,
                                            const PayloadDTO& payload)
{
    VehicleManagementDAO dao;
    dao.begin();
    const auto enterpriseId = payload.getEnterpriseId();
    const auto current = dao.selectTrailerStatus(enterpriseId, bracketId);
    if (!current)
        throw VehicleManagementError(VehicleManagementFailure::TrailerNotFound);
    if (*current != PENDING_AUDIT ||
        dao.updateTrailerAudit(enterpriseId, bracketId, status, remark, std::stoll(payload.getId()),
                               payload.getUsername()) != 1)
        throw VehicleManagementError(VehicleManagementFailure::AuditStatusConflict);
    dao.commit();
}
