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
#include "domain/do/zhuxing/EtcPayDO.h"
#include <optional>

// 只查询本业务需要的列，避免加载司机、车辆和运单的完整信息。
struct EtcDriverInfo
{
    int64_t driverId;
    int64_t enterpriseId;
    std::string driverName;
    int status;
    bool deletedFlag;
};

struct EtcCategoryInfo
{
    int64_t categoryId;
    int costType;
    std::string categoryName;
    int payMode;
    bool deletedFlag;
};

struct EtcWaybillInfo
{
    int64_t driverId;
    int64_t vehicleId;
    int waybillStatus;
};

struct EtcTabulationInfo
{
    int64_t tabulationId;
    int auditStatus;
};

// 业务层通过该接口访问数据库，测试时可替换为内存实现。
class EtcPayRepository
{
public:
    virtual ~EtcPayRepository() = default;
    virtual void beginTransaction() = 0;
    virtual void commitTransaction() = 0;
    virtual void rollbackTransaction() noexcept = 0;
    virtual std::optional<EtcDriverInfo> selectDriver(int64_t driverId) = 0;
    virtual bool selectVehicle(int64_t vehicleId, int64_t enterpriseId) = 0;
    virtual std::optional<EtcCategoryInfo> selectCategory(int64_t categoryId) = 0;
    virtual std::optional<EtcWaybillInfo> selectWaybill(int64_t waybillId, int64_t enterpriseId) = 0;
    virtual bool selectConfirmed(int64_t waybillId, int64_t enterpriseId) = 0;
    virtual PtrEtcPayDO selectEtcPay(int64_t etcPayId, int64_t enterpriseId, int64_t driverId) = 0;
    virtual std::optional<EtcTabulationInfo> selectTabulation(const EtcPayDO& expense) = 0;
    virtual void insertEtcPay(const EtcPayDO& expense, const std::string& amount) = 0;
    virtual void insertTabulation(int64_t tabulationId, const EtcPayDO& expense, const std::string& amount) = 0;
    virtual void updateEtcPay(const EtcPayDO& expense, const std::string& amount) = 0;
    virtual void updateTabulation(int64_t tabulationId, const EtcPayDO& expense, const std::string& amount) = 0;
};
