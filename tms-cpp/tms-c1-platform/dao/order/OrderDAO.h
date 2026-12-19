#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: white1
 @Date: 2026/11/27 22:00:00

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
#ifndef _ORDERDAO_H_
#define _ORDERDAO_H_

#include "BaseDAO.h"
#include <cstdint>
#include <list>
#include <string>
#include "domain/do/order/OrderDO.h"
#include "domain/do/order/OrderGoodsDO.h"
#include "domain/do/order/OrderPathDO.h"
#include "domain/query/order/OrderQuery.h"
#include "OrderMapper.h"

/**
 * One waybill row of an order, used by the assign driver operation.
 */
struct OrderWaybillRow
{
    int64_t waybillId{};
    std::string waybillNumber;
    int64_t driverId{};
    int64_t vehicleId{};
};

typedef std::shared_ptr<OrderWaybillRow> PtrOrderWaybillRow;

class OrderDAO : public BaseDAO {
private:
    std::string sanitizeIds(const std::string& raw);
    std::string queryConditionBuilder(const OrderQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params);
public:
    // 获取订单详情+修改订单+分配司机
    PtrOrderDO selectById(int64_t orderId, int64_t enterpriseId);
    // Update one order by primary key, limited to the given enterprise
    int updateByIdAndEnterprise(const OrderDO& data, int64_t orderId, int64_t enterpriseId);
    // Update one order by primary key, limited to the given enterprise and the expected update time
    int updateByIdAndEnterpriseAndUpdateTime(const OrderDO& data, int64_t orderId, int64_t enterpriseId, const std::string& expectedUpdateTime);
    // Delete the goods of an order
    int deleteGoodsByOrderId(const std::string& orderId);
    // Delete the paths of an order
    int deletePathsByOrderId(const std::string& orderId);
    // Select the waybill assigned to an order
    PtrOrderWaybillRow selectWaybillByOrderId(int64_t orderId, int64_t enterpriseId);
    // Update the driver and the vehicle of a waybill
    int updateWaybillAssignment(int64_t waybillId, int64_t driverId, int64_t vehicleId);
    // Insert a waybill created by the assignment of a driver
    int insertWaybill(const OrderDO& order, int64_t waybillId, const std::string& waybillNumber,
        int64_t driverId, int64_t vehicleId, int64_t createUserId, const std::string& createUserName);
    // Insert one goods item of a waybill
    int insertWaybillGoods(int64_t waybillGoodsId, int64_t waybillId, int64_t orderId, const OrderGoodsDO& goods);
    // Insert one path item of a waybill
    int insertWaybillPath(int64_t waybillPathId, int64_t waybillId, const OrderPathDO& path);
    // Select the name of a driver
    std::string selectDriverName(int64_t driverId);
    // Select the number of a vehicle
    std::string selectVehicleNumber(int64_t vehicleId);

    uint64_t count(const OrderQuery::Wrapper& query, int64_t enterpriseId);
    std::list<PtrOrderListRow> selectWithPage(const OrderQuery::Wrapper& query, int64_t enterpriseId);
    std::string selectShipperName(int64_t shipperId);
    std::string selectEmployeeName(int64_t employeeId);
    std::string selectEnterpriseName(int64_t enterpriseId);
    std::list<PtrOrderGoodsDO> selectGoods(std::string orderId);
    std::list<PtrOrderPathDO> selectPaths(std::string orderId);
    uint32_t selectMaxOrderSeq(const std::string& prefix);
    uint32_t selectAreaCodeByName(const std::string& name, int depth, uint32_t parentCode = 0);
};

#endif // !_ORDERDAO_H_