#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/19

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
#include "BaseDAO.h"
#include "UreaPayRepository.h"

class UreaPayDAO : public BaseDAO, public UreaPayRepository
{
public:
    UreaPayDAO();
    ~UreaPayDAO() override;
    UreaPayDAO(const UreaPayDAO&) = delete;
    UreaPayDAO& operator=(const UreaPayDAO&) = delete;

    void beginTransaction() override;
    void commitTransaction() override;
    void rollbackTransaction() noexcept override;
    std::optional<UreaDriverInfo> selectDriver(int64_t driverId) override;
    bool selectVehicle(int64_t vehicleId, int64_t enterpriseId) override;
    std::optional<UreaCategoryInfo> selectCategory(int64_t categoryId) override;
    std::optional<UreaWaybillInfo> selectWaybill(int64_t waybillId, int64_t enterpriseId) override;
    bool selectConfirmed(int64_t waybillId, int64_t enterpriseId) override;
    std::optional<UreaOilCardInfo> selectOilCard(int64_t oilCardId, int64_t enterpriseId, const std::string& amount) override;
    bool selectConflictingOilCard(int64_t waybillId, int64_t enterpriseId, int fuelType, int64_t oilCardId) override;
    void insertUreaPay(const CarCostUreaPayDO& expense, const std::string& amount) override;
    void insertTabulation(int64_t tabulationId, const CarCostUreaPayDO& expense, const std::string& amount) override;

private:
    bool transactionActive = false;
    sql::Connection* connection();
    std::unique_ptr<sql::PreparedStatement> prepare(const std::string& sql);
};
