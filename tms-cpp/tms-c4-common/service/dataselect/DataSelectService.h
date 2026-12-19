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

#pragma once

#include <functional>
#include "dao/dataselect/DataSelectDAO.h"
#include "domain/vo/dataselect/DataSelectVO.h"

class PayloadDTO;

enum class DataSelectCardKind { Oil, Bank };

class DataSelectForbidden : public std::runtime_error {
public:
    DataSelectForbidden() : std::runtime_error("Card access denied") {}
};

class DataSelectService {
public:
    // 仅允许可信的服务端代码提供数据权限策略，不能从请求里接收策略。
    using AuthorizeCard = std::function<bool(const PayloadDTO&, std::int64_t, DataSelectCardKind)>;
    explicit DataSelectService(const DataSelectDAO& dao, AuthorizeCard authorizeCard = {});
    DataSelectService(DataSelectDAO&&, AuthorizeCard = {}) = delete;

    oatpp::List<CarCostCategoryDTO::Wrapper> listCategories(std::int32_t costType, std::int32_t payMode, const std::string& keywords) const;
    oatpp::List<DriverOilCardDTO::Wrapper> listOilCards(const PayloadDTO& caller, std::int64_t driverId, std::uint64_t enterpriseId) const;
    oatpp::List<DriverBankCardDTO::Wrapper> listBankCards(const PayloadDTO& caller, std::int64_t driverId) const;

private:
    void requireAccess(const PayloadDTO& caller, std::int64_t driverId, DataSelectCardKind kind) const;
    const DataSelectDAO& dao_;
    AuthorizeCard authorizeCard_;
};
