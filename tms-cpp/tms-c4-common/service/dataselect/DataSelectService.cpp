/*
 Copyright Zero One Star. All rights reserved.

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
#include "DataSelectService.h"

#include <utility>

DataSelectService::DataSelectService(const DataSelectDAO& dao, AuthorizeCard authorizeCard)
    : dao_(dao), authorizeCard_(std::move(authorizeCard)) {}

void DataSelectService::requireAccess(const PayloadDTO& caller, std::int64_t driverId, DataSelectCardKind kind) const
{
    // 权限不足时直接抛出，保证尚未执行查卡 DAO。
    if (!authorizeCard_ || !authorizeCard_(caller, driverId, kind)) throw DataSelectForbidden();
}

oatpp::List<CarCostCategoryDTO::Wrapper> DataSelectService::listCategories(std::int32_t costType, std::int32_t payMode, const std::string& keywords) const
{
    auto result = oatpp::List<CarCostCategoryDTO::Wrapper>::createShared();
    for (const auto& row : dao_.listCategories(costType, payMode, keywords)) {
        auto dto = CarCostCategoryDTO::createShared();
        dto->categoryId = row.id;
        dto->categoryName = row.name;
        dto->costType = row.costType;
        dto->payMode = row.payMode;
        dto->sort = row.sort;
        result->push_back(dto);
    }
    return result;
}

oatpp::List<DriverOilCardDTO::Wrapper> DataSelectService::listOilCards(const PayloadDTO& caller, std::int64_t driverId, std::uint64_t enterpriseId) const
{
    requireAccess(caller, driverId, DataSelectCardKind::Oil);
    auto result = oatpp::List<DriverOilCardDTO::Wrapper>::createShared();
    for (const auto& row : dao_.listOilCards(driverId, enterpriseId)) {
        auto dto = DriverOilCardDTO::createShared();
        dto->oilCardId = row.id;
        dto->oilCardNo = row.cardNo;
        result->push_back(dto);
    }
    return result;
}

oatpp::List<DriverBankCardDTO::Wrapper> DataSelectService::listBankCards(const PayloadDTO& caller, std::int64_t driverId) const
{
    requireAccess(caller, driverId, DataSelectCardKind::Bank);
    auto result = oatpp::List<DriverBankCardDTO::Wrapper>::createShared();
    for (const auto& row : dao_.listBankCards(driverId)) {
        auto dto = DriverBankCardDTO::createShared();
        dto->bankId = row.id;

        dto->bankName = row.bankName;

        result->push_back(dto);
    }
    return result;
}
