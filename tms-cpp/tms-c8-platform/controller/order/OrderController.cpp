/*
 Copyright Zero One Star. All rights reserved.

 @Author: KLK-code
 @Date: 2026/11/20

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
#include "OrderController.h"
#include "mysql/jdbc.h"
#include "service/order/OrderService.h"
#include "service/systemlog/SystemLogService.h"

namespace
{
    constexpr uint64_t EXAMPLE_DRIVER_ID = 40001;
    constexpr uint64_t EXAMPLE_VEHICLE_ID = 50001;
    constexpr uint64_t EXAMPLE_ORDER_GOODS_ID = 70001;
    constexpr const char* EXAMPLE_UPDATE_TIME = "2026-11-20 09:30:00";
    constexpr v_int32 LOAD_PATH_TYPE = 20;
    constexpr v_int32 UNLOAD_PATH_TYPE = 30;

    oatpp::String formatOrderNo(uint64_t orderId)
    {
        return oatpp::String("ORD-" + std::to_string(orderId));
    }

    void fillOrderExample(OrderAddDTO& order)
    {
        order.shipperId = 20001;
        order.scheduleId = 30001;
        order.businessTypeCode = 10;
        order.containerBusinessTypeId = 1001;
        order.cabinetId = 1101;
        order.areaId = "310115";
        order.distance = 85;
        order.loadTime = "2026-11-21 08:00:00";
        order.unloadTime = "2026-11-21 12:00:00";
        order.latestPackingTime = "2026-11-21 09:00:00";
        order.shipperContact = "Customer Contact";
        order.shipperOrderNumber = "CUSTOMER-20261120-01";
        order.taxPoint = 4;
        order.singleTripReceiveAmount = 1200.00;
        order.singleTripFreightAmount = 850.00;
        order.remark = "Keep dry during transport.";

        auto goods = OrderGoodsDTO::createShared();
        goods->goodsName = "Cartons";
        goods->goodsType = "GENERAL";
        goods->goodsUnit = 1;
        goods->goodsQuantity = 20;
        goods->remark = "Handle with care.";
        order.goods = {goods};

        auto loadPath = OrderPathDTO::createShared();
        loadPath->type = LOAD_PATH_TYPE;
        loadPath->province = "310000";
        loadPath->provinceName = "Shanghai";
        loadPath->city = "310100";
        loadPath->cityName = "Shanghai";
        loadPath->district = "310115";
        loadPath->districtName = "Pudong";
        loadPath->address = "Example Warehouse, Gate 1";
        loadPath->contactName = "Warehouse Contact";
        loadPath->contactPhone = "13800000000";

        auto unloadPath = OrderPathDTO::createShared();
        unloadPath->type = UNLOAD_PATH_TYPE;
        unloadPath->province = "320000";
        unloadPath->provinceName = "Jiangsu";
        unloadPath->city = "320500";
        unloadPath->cityName = "Suzhou";
        unloadPath->district = "320505";
        unloadPath->districtName = "Huqiu";
        unloadPath->address = "Example Distribution Center, Gate 2";
        unloadPath->contactName = "Receiving Contact";
        unloadPath->contactPhone = "13900000000";
        order.paths = {loadPath, unloadPath};
    }

    void fillAssignmentExample(OrderAssignmentVO& assignment, uint64_t driverId,
        uint64_t vehicleId)
    {
        assignment.waybillId = 60001;
        assignment.waybillNumber = "WB-60001";
        assignment.driverId = driverId;
        assignment.driverName = "Demo Driver";
        assignment.vehicleId = vehicleId;
        assignment.vehicleNumber = u8"\u6CAA" "A00001";
    }

    template<class Response, class Operation>
    typename Response::Wrapper runOrderOperation(Operation operation, std::string* failReason = nullptr)
    {
        auto response = Response::createShared();
#ifdef _RELEASE_DOC_
        (void)operation;
        response->init(nullptr, RS_API_UN_IMPL);
        if (failReason) { *failReason = "api is not implemented"; }
#else
        try {
            response->success(operation());
        } catch (const ResultStatus& status) {
            response->init(nullptr, status);
            if (failReason) { *failReason = "business rule is not satisfied"; }
        } catch (const sql::SQLException& error) {
            OATPP_LOGE("OrderController", "Database error %d (%s)", error.getErrorCode(), error.getSQLStateCStr());
            response->init(nullptr, RS_SERVER_ERROR);
            if (failReason) { *failReason = error.what(); }
        } catch (const std::exception& error) {
            OATPP_LOGE("OrderController", "Order operation failed");
            response->init(nullptr, RS_SERVER_ERROR);
            if (failReason) { *failReason = error.what(); }
        }
#endif
        return response;
    }
}

OrderDetailQuery::Wrapper OrderController::buildDetailQuery(const UInt64& orderId)
{
    auto query = OrderDetailQuery::createShared();
    query->orderId = orderId;
    return query;
}

OrderAddDTO::Wrapper OrderController::createAddExample()
{
    auto dto = OrderAddDTO::createShared();
    fillOrderExample(*dto.get());
    return dto;
}

OrderModifyDTO::Wrapper OrderController::createModifyExample()
{
    auto dto = OrderModifyDTO::createShared();
    fillOrderExample(*dto.get());
    dto->orderId = EXAMPLE_ORDER_ID;
    dto->updateTime = EXAMPLE_UPDATE_TIME;
    dto->goods->front()->orderGoodsId = EXAMPLE_ORDER_GOODS_ID;
    return dto;
}

OrderAssignDriverDTO::Wrapper OrderController::createAssignDriverExample()
{
    auto dto = OrderAssignDriverDTO::createShared();
    dto->orderId = EXAMPLE_ORDER_ID;
    dto->driverId = EXAMPLE_DRIVER_ID;
    dto->vehicleId = EXAMPLE_VEHICLE_ID;
    return dto;
}

OrderDetailJsonVO::Wrapper OrderController::createOrderDetailExample(uint64_t orderId)
{
    auto detail = OrderDetailVO::createShared();
    fillOrderExample(*detail.get());
    detail->orderId = orderId;
    detail->orderNo = formatOrderNo(orderId);
    detail->status = 10;
    detail->statusName = ZH_WORDS_GETTER("order.example.statusName");
    detail->orderType = 1;
    detail->orderTypeName = ZH_WORDS_GETTER("order.type-values.1");
    detail->companyName = "Demo Company";
    detail->scheduleFlag = 1;
    detail->shipperName = "Demo Shipper";
    detail->scheduleName = "Demo Dispatcher";
    detail->creatorName = "Demo Dispatcher";
    detail->createTime = "2026-11-20 09:30:00";
    detail->updateTime = EXAMPLE_UPDATE_TIME;
    detail->goods->front()->orderGoodsId = EXAMPLE_ORDER_GOODS_ID;
    detail->goods->front()->goodsRemainQuantity = 20;

    auto cost = OrderCostVO::createShared();
    cost->orderCostId = 80001;
    cost->costItemId = 81001;
    cost->costItemType = 1;
    cost->category = 1;
    cost->costItemName = "Loading fee";
    cost->costAmount = 100.00;
    detail->costs = {cost};

    auto assignment = OrderAssignmentVO::createShared();
    fillAssignmentExample(*assignment.get(), EXAMPLE_DRIVER_ID, EXAMPLE_VEHICLE_ID);
    detail->assignments = {assignment};

    auto result = OrderDetailJsonVO::createShared();
    result->success(detail);
    return result;
}

OrderIdentityJsonVO::Wrapper OrderController::createOrderIdentityExample(uint64_t orderId)
{
    auto order = OrderIdentityVO::createShared();
    order->orderId = orderId;
    order->orderNo = formatOrderNo(orderId);
    auto result = OrderIdentityJsonVO::createShared();
    result->success(order);
    return result;
}

OrderAssignDriverJsonVO::Wrapper OrderController::createOrderAssignDriverExample(
    const OrderAssignDriverDTO::Wrapper& dto)
{
    auto assignment = OrderAssignDriverVO::createShared();
    fillAssignmentExample(*assignment.get(), dto->driverId, dto->vehicleId);
    assignment->orderId = dto->orderId;
    assignment->scheduleFlag = 1;
    auto result = OrderAssignDriverJsonVO::createShared();
    result->success(assignment);
    return result;
}

OrderDetailJsonVO::Wrapper OrderController::execQueryOneOrder(const OrderDetailQuery::Wrapper& query,
    const PayloadDTO& payload)
{
    return runOrderOperation<OrderDetailJsonVO>([&] {
        return OrderService().queryOrderDetail(query, payload);
    });
}

OrderIdentityJsonVO::Wrapper OrderController::execAddOrder(const OrderAddDTO::Wrapper& dto,
    const PayloadDTO& payload)
{
    std::string failReason;
    bool succeeded = false;
    auto response = runOrderOperation<OrderIdentityJsonVO>([&] {
        auto vo = OrderService().addOrder(dto, payload);
        succeeded = true;
        return vo;
    }, &failReason);
    // Report the operation to the system log service
    SystemLogService().addOperateLog(payload, u8"\u8BA2\u5355", u8"\u65B0\u589E\u8BA2\u5355",
        "/app/platform/order/add-order", "POST", std::string(), succeeded, failReason);
    if (succeeded && response->data)
    {
        SystemLogService().addDataTracerLog(payload, 7, response->data->orderId.getValue(0), 1, u8"\u65B0\u589E\u8BA2\u5355");
    }
    return response;
}

OrderIdentityJsonVO::Wrapper OrderController::execModifyOrder(const OrderModifyDTO::Wrapper& dto,
    const PayloadDTO& payload)
{
    std::string failReason;
    bool succeeded = false;
    auto response = runOrderOperation<OrderIdentityJsonVO>([&] {
        auto vo = OrderService().modifyOrder(dto, payload);
        succeeded = true;
        return vo;
    }, &failReason);
    // Report the operation to the system log service
    SystemLogService().addOperateLog(payload, u8"\u8BA2\u5355", u8"\u4FEE\u6539\u8BA2\u5355",
        "/app/platform/order/modify-order", "POST", std::string(), succeeded, failReason);
    if (succeeded && dto && dto->orderId)
    {
        SystemLogService().addDataTracerLog(payload, 7, dto->orderId.getValue(0), 2, u8"\u4FEE\u6539\u8BA2\u5355");
    }
    return response;
}

OrderAssignDriverJsonVO::Wrapper OrderController::execAssignDriver(const OrderAssignDriverDTO::Wrapper& dto,
    const PayloadDTO& payload)
{
    std::string failReason;
    bool succeeded = false;
    auto response = runOrderOperation<OrderAssignDriverJsonVO>([&] {
        auto vo = OrderService().assignDriver(dto, payload);
        succeeded = true;
        return vo;
    }, &failReason);
    // Report the operation to the system log service
    SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u6D3E\u8F66\u6307\u6D3E\u53F8\u673A",
        "/app/platform/order/assign-driver", "POST", std::string(), succeeded, failReason);
    if (succeeded && response->data)
    {
        SystemLogService().addDataTracerLog(payload, 6, response->data->waybillId.getValue(0), 1, u8"\u6D3E\u8F66\u6307\u6D3E\u53F8\u673A");
    }
    return response;
}
