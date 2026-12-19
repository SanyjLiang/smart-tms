/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/12/02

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
#include "TrailerRemoveService.h"
#include "dao/trailer/TrailerRemovalDAO.h"
#include "service/common/ScopedSqlTransaction.h"
#include "Message.h"
#include <algorithm>
#include <charconv>

ResultStatus TrailerRemoveService::removeTrailers(const std::vector<std::int64_t>& ids, const PayloadDTO& actor)
{
    constexpr int EMPLOYEE_USER_TYPE = 1;
    if (actor.getUserType() != EMPLOYEE_USER_TYPE || actor.getEnterpriseId() <= 0) return RS_FORBIDDEN;
    const auto text = actor.getId();
    const auto name = actor.getUsername();
    std::uint64_t operatorId = 0;
    const auto parsed = std::from_chars(text.data(), text.data() + text.size(), operatorId);
    if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size() || operatorId == 0 || name.empty())
        return RS_FORBIDDEN;
    if (ids.empty() || std::any_of(ids.begin(), ids.end(), [](auto id) { return id <= 0; }))
        return RS_PARAMS_INVALID;

    auto sortedIds = ids;
    std::sort(sortedIds.begin(), sortedIds.end());
    sortedIds.erase(std::unique(sortedIds.begin(), sortedIds.end()), sortedIds.end());
    const auto enterpriseId = static_cast<std::uint64_t>(actor.getEnterpriseId());

    TrailerRemovalDAO dao;
    ScopedSqlTransaction transaction(dao.getSqlSession());
    for (const auto id : sortedIds) {
        if (!dao.lockTrailer(enterpriseId, static_cast<std::uint64_t>(id)))
            return ResultStatus("Trailer not found", 9999);
    }
    for (const auto id : sortedIds) {
        if (dao.hasVehicleBinding(static_cast<std::uint64_t>(id)))
            return ResultStatus("Trailer is bound to a vehicle", 9999);
    }
    for (const auto id : sortedIds) {
        if (dao.markDeleted(enterpriseId, static_cast<std::uint64_t>(id), operatorId, name) != 1)
            throw std::runtime_error("Trailer deletion count mismatch");
    }
    transaction.commit();
    return RS_SUCCESS;
}
