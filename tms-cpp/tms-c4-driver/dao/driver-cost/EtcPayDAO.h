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
#include "EtcPayRepository.h"

class EtcPayDAO : public BaseDAO, public EtcPayRepository
{
public:
    EtcPayDAO();
    ~EtcPayDAO() override;
    EtcPayDAO(const EtcPayDAO&) = delete;
    EtcPayDAO& operator=(const EtcPayDAO&) = delete;

    void beginTransaction() override;
    void commitTransaction() override;
    void rollbackTransaction() noexcept override;
    std::optional<EtcDriverInfo> selectDriver(int64_t driverId) override;
    bool selectVehicle(int64_t vehicleId, int64_t enterpriseId) override;
    std::optional<EtcCategoryInfo> selectCategory(int64_t categoryId) override;
    std::optional<EtcWaybillInfo> selectWaybill(int64_t waybillId, int64_t enterpriseId) override;
    bool selectConfirmed(int64_t waybillId, int64_t enterpriseId) override;
    PtrEtcPayDO selectEtcPay(int64_t etcPayId, int64_t enterpriseId, int64_t driverId) override;
    std::optional<EtcTabulationInfo> selectTabulation(const EtcPayDO& expense) override;
    void insertEtcPay(const EtcPayDO& expense, const std::string& amount) override;
    void insertTabulation(int64_t tabulationId, const EtcPayDO& expense, const std::string& amount) override;
    void updateEtcPay(const EtcPayDO& expense, const std::string& amount) override;
    void updateTabulation(int64_t tabulationId, const EtcPayDO& expense, const std::string& amount) override;

private:
    bool transactionActive = false;
    sql::Connection* connection();
    std::unique_ptr<sql::PreparedStatement> prepare(const std::string& sql);
};
