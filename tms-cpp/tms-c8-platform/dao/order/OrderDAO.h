#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: rei
 @Date: 2026/11/24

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

#include "SqlSession.h"
#include "domain/do/order/OrderCostDO.h"
#include "domain/do/order/OrderDO.h"
#include "domain/do/order/OrderGoodsDO.h"
#include "domain/do/order/OrderPathDO.h"

#include <optional>
#include <vector>

struct OrderRecord
{
    PtrOrderDO order;
    std::string shipperName;
    std::string scheduleName;
    std::optional<std::string> companyName;
    std::string creatorName;
    std::string createTime;
};

struct OrderWaybillRow
{
    uint64_t waybillId;
    std::string waybillNumber;
    uint64_t driverId;
    std::optional<std::string> driverName;
    uint64_t vehicleId;
    std::optional<std::string> vehicleNumber;
};

class OrderDAO
{
public:
    OrderDAO();
    ~OrderDAO();
    OrderDAO(const OrderDAO&) = delete;
    OrderDAO& operator=(const OrderDAO&) = delete;

    void beginTransaction();
    void commit();

    std::optional<std::string> queryAuthorizedEmployee(uint64_t employeeId, uint64_t enterpriseId,
        const std::string& permission);
    bool hasDispatcher(uint64_t employeeId, uint64_t enterpriseId);
    bool hasShipper(uint64_t shipperId, uint64_t enterpriseId);
    bool hasBusinessType(uint64_t businessTypeId, uint64_t enterpriseId);
    bool hasCabinet(uint64_t cabinetId, uint64_t enterpriseId);
    std::optional<std::string> queryAreaName(int64_t areaCode, std::optional<int64_t> parentCode,
        std::optional<int32_t> depth = std::nullopt);

    OrderRecord queryOrder(uint64_t orderId, uint64_t enterpriseId, bool lock = false);
    std::vector<OrderGoodsDO> queryGoods(const std::string& orderId);
    std::vector<OrderPathDO> queryPaths(const std::string& orderId);
    std::vector<OrderCostDO> queryCosts(uint64_t orderId);
    std::vector<OrderWaybillRow> queryAssignments(uint64_t orderId, uint64_t enterpriseId);
    std::vector<uint64_t> queryReferencedGoods(uint64_t orderId, uint64_t enterpriseId);
    std::optional<OrderWaybillRow> queryAssignablePair(uint64_t driverId, uint64_t vehicleId,
        uint64_t enterpriseId);

    void insertOrder(const OrderDO& order);
    void updateOrder(const OrderDO& order);
    void insertGoods(const OrderGoodsDO& goods);
    void updateGoods(const OrderGoodsDO& goods);
    void removeGoods(uint64_t goodsId, const std::string& orderId);
    void replacePaths(const std::string& orderId, const std::vector<OrderPathDO>& paths);
    void insertWaybill(const OrderDO& order, uint64_t orderId, const OrderWaybillRow& waybill,
        uint64_t employeeId, const std::string& employeeName);
    void insertWaybillGoods(uint64_t id, uint64_t waybillId, uint64_t orderId,
        const OrderGoodsDO& goods);
    void insertWaybillPath(uint64_t id, uint64_t waybillId, const OrderPathDO& path);
    void insertWaybillFreightFees(uint64_t waybillId, uint64_t payableId, uint64_t receivableId,
        const OrderDO& order);
    void markAssigned(uint64_t orderId, uint64_t enterpriseId, uint64_t employeeId);

private:
    void resetConnection(bool rollback) noexcept;

    SqlSession session;
    sql::Connection& connection;
    bool inTransaction = false;
};
