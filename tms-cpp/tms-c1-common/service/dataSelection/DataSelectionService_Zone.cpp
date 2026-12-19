/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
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
#include "DataSelectionService_Zone.h"
#include "dao/dataSelection/DataSelectionDAO_Zone.h"
#include "domain/query/dataSelection/DataSelectionValidation.h"
#include <cstdlib>

oatpp::List<DictionaryValueDTO::Wrapper> DataSelectionService_Zone::listDictionary(
    const DictionaryValueQuery::Wrapper& query)
{
    auto result = oatpp::List<DictionaryValueDTO::Wrapper>::createShared();
    for (const auto& row : DataSelectionDAO_Zone().selectDictionary(query->dictKeyCode.getValue(""), query->keyword.getValue(""))) {
        auto dto = DictionaryValueDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, row, valueCode, ValueCode, valueName, ValueName);
        dto->dictValueId = static_cast<uint64_t>(row->getDictValueId());
        dto->sort = row->getSort();
        result->push_back(dto);
    }
    return result;
}

oatpp::List<AreaNameDTO::Wrapper> DataSelectionService_Zone::listAreaChildren(
    const AreaChildrenQuery::Wrapper& query)
{
    const auto parent = static_cast<uint32_t>(DataSelectionValidation::number(
        query->parentCode.getValue(""), UINT32_MAX, true));
    DataSelectionDAO_Zone dao;
    if (parent != 0 && !dao.areaExists(parent)) throw std::invalid_argument("Unknown parentCode");
    auto result = oatpp::List<AreaNameDTO::Wrapper>::createShared();
    for (const auto& selection : dao.selectAreaChildren(parent, query->areaName.getValue(""))) {
        const auto& row = selection.area;
        auto dto = AreaNameDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, row, areaName, AreaName);
        dto->areaCode = std::to_string(row->getAreaCode());
        dto->subCount = selection.subCount;
        result->push_back(dto);
    }
    return result;
}

ShipperNamePageDTO::Wrapper DataSelectionService_Zone::listShippers(
    const ShipperNameQuery::Wrapper& query, const PayloadDTO& payload)
{
    // No default is safe until the team confirms t_shipper's approval enum.
    const char* configured = std::getenv("TMS_SHIPPER_APPROVED_AUDIT_STATUS");
    if (!configured || !*configured) throw std::runtime_error("Shipper approval status is not configured");
    int32_t approvedStatus;
    try {
        approvedStatus = static_cast<int32_t>(DataSelectionValidation::number(configured, INT32_MAX, true));
    } catch (const std::invalid_argument&) {
        throw std::runtime_error("Shipper approval configuration is invalid");
    }
    if (payload.getEnterpriseId() <= 0) throw std::invalid_argument("Enterprise identity is missing");
    const uint64_t pageIndex = query->pageIndex.getValue(0);
    const uint64_t pageSize = query->pageSize.getValue(0);
    if (pageIndex == 0 || pageSize == 0 || pageSize > 100 || (pageIndex - 1) > UINT64_MAX / pageSize) {
        throw std::invalid_argument("Pagination is out of range");
    }
    auto result = ShipperNamePageDTO::createShared();
    result->pageIndex = pageIndex;
    result->pageSize = pageSize;
    DataSelectionDAO_Zone dao;
    const auto total = dao.countShippers(query, payload.getEnterpriseId(), approvedStatus);
    if (total > INT64_MAX) throw std::overflow_error("Shipper count is out of range");
    result->total = static_cast<int64_t>(total);
    result->calcPages();
    const uint64_t offset = (pageIndex - 1) * pageSize;
    if (offset >= total) return result;
    for (const auto& row : dao.selectShippers(query, payload.getEnterpriseId(), approvedStatus, offset)) {
        auto dto = ShipperNameDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, row, consignor, Consignor);
        dto->shipperId = static_cast<uint64_t>(row->getShipperId());
        result->addData(dto);
    }
    return result;
}
