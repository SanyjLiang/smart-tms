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
#include "stdafx.h"
#include "OrderService.h"
#include "dao/order/OrderDAO.h"
#include "id/SnowFlake.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cctype>
#include <iomanip>
#include <locale>
#include <sstream>
#include <unordered_set>

namespace
{
    constexpr int32_t WAITING_ORDER = 10;
    constexpr int32_t ORDINARY_ORDER = 1;
    constexpr int32_t PICKUP_PATH = 10;
    constexpr int32_t LOAD_PATH = 20;
    constexpr int32_t UNLOAD_PATH = 30;
    constexpr int32_t RETURN_PATH = 40;
    constexpr int32_t EMPLOYEE_USER = 1;
    constexpr double MAX_GOODS_QUANTITY = 99999999.999;

    struct OrderOperator
    {
        uint64_t employeeId;
        uint64_t enterpriseId;
        std::string name;
    };

    [[noreturn]] void reject(const std::string& key, int code)
    {
        throw ResultStatus(ZH_WORDS_GETTER(key), code);
    }

    [[noreturn]] void invalid(const std::string& key = "order.validation.invalid")
    {
        reject(key, 9995);
    }

    uint64_t parseId(const std::string& value)
    {
        uint64_t id = 0;
        const auto result = std::from_chars(value.data(), value.data() + value.size(), id);
        if (result.ec != std::errc{} || result.ptr != value.data() + value.size() || id == 0) {
            return 0;
        }
        return id;
    }

    uint64_t requireId(const oatpp::String& value)
    {
        const auto id = parseId(value.getValue(""));
        if (!id) {
            invalid();
        }
        return id;
    }

    std::string optionalId(const oatpp::String& value)
    {
        return value ? std::to_string(requireId(value)) : std::string{};
    }

    uint64_t requireId(const oatpp::UInt64& value)
    {
        const auto id = value.getValue(0);
        if (!id) {
            invalid();
        }
        return id;
    }

    uint64_t nextId()
    {
        return SnowFlake::getInstance()->nextId();
    }

    std::optional<std::string> checkedText(const oatpp::String& value,
        size_t maxCharacters, bool required = false)
    {
        if (!value) {
            if (required) {
                invalid();
            }
            return std::nullopt;
        }
        const auto characters = std::count_if(value->begin(), value->end(),
            [](unsigned char ch) { return (ch & 0xc0) != 0x80; });
        const bool blank = std::all_of(value->begin(), value->end(),
            [](unsigned char ch) { return std::isspace(ch) != 0; });
        if (static_cast<size_t>(characters) > maxCharacters || (required && blank)) {
            invalid();
        }
        return *value;
    }

    bool validDateTime(const std::string& value)
    {
        constexpr char pattern[] = "0000-00-00 00:00:00";
        if (value.size() != sizeof(pattern) - 1) {
            return false;
        }
        for (size_t i = 0; i < value.size(); ++i) {
            if (pattern[i] == '0' ? (value[i] < '0' || value[i] > '9') : value[i] != pattern[i]) {
                return false;
            }
        }
        const int year = std::stoi(value.substr(0, 4));
        const int month = std::stoi(value.substr(5, 2));
        const int day = std::stoi(value.substr(8, 2));
        constexpr int daysByMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (year < 1000 || month < 1 || month > 12 || day < 1) {
            return false;
        }
        const bool leapYear = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
        return day <= daysByMonth[month - 1] + (month == 2 && leapYear)
            && std::stoi(value.substr(11, 2)) < 24
            && std::stoi(value.substr(14, 2)) < 60 && std::stoi(value.substr(17, 2)) < 60;
    }

    std::string checkedTime(const oatpp::String& value, bool required = false)
    {
        if (!value) {
            if (required) {
                invalid("order.validation.invalid-time");
            }
            return {};
        }
        if (!validDateTime(*value)) {
            invalid("order.validation.invalid-time");
        }
        return *value;
    }

    std::string checkedAmount(const oatpp::Float64& value)
    {
        const double amount = value.getValue(0);
        if (!std::isfinite(amount) || amount < 0 || amount >= 1e16) {
            invalid("order.validation.invalid-amount");
        }

        std::ostringstream result;
        result.imbue(std::locale::classic());
        result << std::fixed << std::setprecision(4) << amount;
        return result.str();
    }

    OrderOperator authorize(OrderDAO& dao, const PayloadDTO& payload, const std::string& permission)
    {
        const uint64_t employeeId = parseId(payload.getId());
        if (!employeeId || payload.getEnterpriseId() <= 0 || payload.getUserType() != EMPLOYEE_USER) {
            reject("order.validation.forbidden", 403);
        }
        const auto enterpriseId = static_cast<uint64_t>(payload.getEnterpriseId());
        auto name = dao.queryAuthorizedEmployee(employeeId, enterpriseId, permission);
        if (!name) {
            reject("order.validation.forbidden", 403);
        }
        return {employeeId, enterpriseId, *name};
    }

    OrderRecord requireOrder(OrderDAO& dao, uint64_t orderId, uint64_t enterpriseId, bool lock = false)
    {
        auto record = dao.queryOrder(orderId, enterpriseId, lock);
        if (!record.order) {
            reject("order.validation.not-found", 404);
        }
        return record;
    }

    void validateGoodsInput(const OrderAddDTO& dto, bool editing)
    {
        if (!dto.goods || dto.goods->empty() || !dto.paths || dto.paths->empty()) {
            invalid();
        }
        std::unordered_set<uint64_t> ids;
        for (const auto& input : *dto.goods) {
            if (!input) {
                invalid();
            }
            if (input->orderGoodsId && (!editing || !ids.insert(requireId(input->orderGoodsId)).second)) {
                invalid("order.validation.invalid-goods");
            }
            checkedText(input->goodsName, 100, true);
            checkedText(input->goodsType, 100, true);
            checkedText(input->remark, 1000);
            const auto unit = input->goodsUnit.getValue(-1);
            const auto quantity = input->goodsQuantity.getValue(0);
            if (unit < 0 || unit > 127 || !std::isfinite(quantity)
                || quantity < 0.001 || quantity > MAX_GOODS_QUANTITY) {
                invalid("order.validation.invalid-goods");
            }
        }
    }

    std::string resolveArea(OrderDAO& dao, int64_t area, std::optional<int64_t> parent,
        std::optional<int32_t> depth = std::nullopt)
    {
        auto name = dao.queryAreaName(area, parent, depth);
        if (!name) {
            invalid("order.validation.invalid-area");
        }
        return *name;
    }

    std::vector<OrderPathDO> convertPaths(OrderDAO& dao, const OrderAddDTO& dto, const std::string& orderId)
    {
        std::vector<OrderPathDO> paths;
        bool hasLoadPath = false;
        bool hasUnloadPath = false;
        for (const auto& input : *dto.paths) {
            if (!input) {
                invalid();
            }
            const auto type = input->type.getValue(0);
            if (type != PICKUP_PATH && type != LOAD_PATH && type != UNLOAD_PATH && type != RETURN_PATH) {
                invalid("order.validation.invalid-path");
            }
            hasLoadPath |= type == LOAD_PATH;
            hasUnloadPath |= type == UNLOAD_PATH;
            const auto province = requireId(input->province);
            const auto city = requireId(input->city);
            const auto provinceName = resolveArea(dao, province, std::nullopt, 1);
            const auto cityName = resolveArea(dao, city, province, 2);
            const auto address = checkedText(input->address, 255, true);
            const auto contactName = checkedText(input->contactName, 100);
            const auto contactPhone = checkedText(input->contactPhone, 100);
            OrderPathDO path{nextId(), orderId, type, std::to_string(province), provinceName,
                std::to_string(city), cityName, std::nullopt, std::nullopt, address, contactName,
                contactPhone, std::nullopt, std::nullopt};
            if (input->district) {
                const auto district = requireId(input->district);
                path.district = std::to_string(district);
                path.districtName = resolveArea(dao, district, city, 3);
            }
            paths.push_back(std::move(path));
        }
        if (!hasLoadPath || !hasUnloadPath) {
            invalid("order.validation.invalid-path");
        }
        return paths;
    }

    void applyOrderFields(OrderDAO& dao, OrderDO& order, const OrderAddDTO& dto,
        const OrderOperator& actor, const std::vector<OrderPathDO>& paths)
    {
        const auto shipperId = requireId(dto.shipperId);
        const auto scheduleId = requireId(dto.scheduleId);
        const auto businessType = dto.businessTypeCode.getValue(-1);
        const auto distance = dto.distance.getValue(0);
        const auto taxPoint = dto.taxPoint.getValue(0);
        if (businessType < 0 || distance < 0 || taxPoint < 0 || taxPoint > 100) {
            invalid();
        }
        if (!dao.hasShipper(shipperId, actor.enterpriseId) || !dao.hasDispatcher(scheduleId, actor.enterpriseId)) {
            invalid("order.validation.invalid-reference");
        }
        if ((dto.containerBusinessTypeId && !dao.hasBusinessType(requireId(dto.containerBusinessTypeId),
                actor.enterpriseId)) || (dto.cabinetId && !dao.hasCabinet(requireId(dto.cabinetId),
                actor.enterpriseId))) {
            invalid("order.validation.invalid-reference");
        }
        const auto area = optionalId(dto.areaId);
        if (!area.empty()) {
            resolveArea(dao, parseId(area), std::nullopt);
        }
        const auto loadTime = checkedTime(dto.loadTime);
        const auto unloadTime = checkedTime(dto.unloadTime);
        if (!loadTime.empty() && !unloadTime.empty() && unloadTime < loadTime) {
            invalid("order.validation.invalid-time");
        }

        order.setShipperId(shipperId);
        order.setScheduleId(scheduleId);
        order.setBusinessTypeCode(businessType);
        order.setContainerBusinessTypeId(dto.containerBusinessTypeId ? dto.containerBusinessTypeId.getValue(0) : 0);
        order.setCabinetId(dto.cabinetId ? dto.cabinetId.getValue(0) : 0);
        order.setAreaId(area);
        order.setDistance(dto.distance ? std::to_string(distance) : std::string{});
        order.setTaxPoint(taxPoint);
        order.setLoadTime(loadTime);
        order.setUnloadTime(unloadTime);
        order.setLatestPackingTime(checkedTime(dto.latestPackingTime));
        order.setShipperContact(checkedText(dto.shipperContact, 100).value_or(""));
        order.setShipperOrderNumber(checkedText(dto.shipperOrderNumber, 100).value_or(""));
        order.setRemark(checkedText(dto.remark, 200).value_or(""));
        order.setSingleTripReceiveAmount(checkedAmount(dto.singleTripReceiveAmount));
        order.setSingleTripFreightAmount(checkedAmount(dto.singleTripFreightAmount));

        const auto addressOf = [&paths](int32_t type) {
            const auto path = std::find_if(paths.begin(), paths.end(),
                [type](const OrderPathDO& item) { return item.type == type; });
            return path == paths.end() ? std::string{} : path->address.value_or("");
        };
        order.setContainerLocation(addressOf(PICKUP_PATH));
        order.setPlacingLocation(addressOf(LOAD_PATH));
        order.setUnloadingLocation(addressOf(UNLOAD_PATH));
        order.setReturnContainerLocation(addressOf(RETURN_PATH));
    }

    OrderGoodsDO convertGoods(const OrderGoodsDTO& input, const std::string& orderId, uint64_t goodsId)
    {
        return {goodsId, orderId, *input.goodsName, *input.goodsType, *input.goodsQuantity,
            *input.goodsUnit, checkedText(input.remark, 1000)};
    }

    bool sameGoods(const OrderGoodsDO& left, const OrderGoodsDO& right)
    {
        return left.goodsName == right.goodsName && left.goodsType == right.goodsType
            && left.goodsUnit == right.goodsUnit && left.goodsQuantity == right.goodsQuantity
            && left.remark == right.remark;
    }

    void syncGoods(OrderDAO& dao, const OrderAddDTO& dto, const OrderDO& order, uint64_t enterpriseId)
    {
        const auto orderId = std::to_string(order.getOrderId());
        const auto oldGoods = dao.queryGoods(orderId);
        const auto referencedIds = dao.queryReferencedGoods(order.getOrderId(), enterpriseId);
        const std::unordered_set<uint64_t> referenced(referencedIds.begin(), referencedIds.end());
        std::unordered_set<uint64_t> retainedIds;
        for (const auto& input : *dto.goods) {
            if (!input->orderGoodsId) {
                dao.insertGoods(convertGoods(*input.get(), orderId, nextId()));
                continue;
            }
            const auto id = requireId(input->orderGoodsId);
            const auto existing = std::find_if(oldGoods.begin(), oldGoods.end(),
                [id](const OrderGoodsDO& row) { return row.orderGoodsId == id; });
            if (existing == oldGoods.end()) {
                invalid("order.validation.invalid-goods");
            }
            auto updated = convertGoods(*input.get(), orderId, id);
            if (!sameGoods(*existing, updated)) {
                if (referenced.count(id)) {
                    reject("order.validation.referenced-goods", 409);
                }
                dao.updateGoods(updated);
            }
            retainedIds.insert(id);
        }
        for (const auto& existing : oldGoods) {
            if (!retainedIds.count(existing.orderGoodsId)) {
                if (referenced.count(existing.orderGoodsId)) {
                    reject("order.validation.referenced-goods", 409);
                }
                dao.removeGoods(existing.orderGoodsId, orderId);
            }
        }
    }

    void retainCoordinates(std::vector<OrderPathDO>& paths, const std::vector<OrderPathDO>& existing)
    {
        for (auto& path : paths) {
            const auto match = std::find_if(existing.begin(), existing.end(),
                [&path](const OrderPathDO& oldPath) {
                    return path.type == oldPath.type && path.province == oldPath.province
                        && path.city == oldPath.city && path.district == oldPath.district
                        && path.address == oldPath.address;
                });
            if (match != existing.end()) {
                path.longitude = match->longitude;
                path.latitude = match->latitude;
            }
        }
    }

    oatpp::String optionalText(const std::string& text)
    {
        return text.empty() ? oatpp::String(nullptr) : oatpp::String(text);
    }

    oatpp::String optionalText(const std::optional<std::string>& text)
    {
        return text ? oatpp::String(*text) : oatpp::String(nullptr);
    }

    OrderIdentityVO::Wrapper identity(const OrderDO& order)
    {
        auto result = OrderIdentityVO::createShared();
        result->orderId = order.getOrderId();
        result->orderNo = order.getOrderNo();
        return result;
    }

    void fillAssignment(OrderAssignmentVO& result, const OrderWaybillRow& row)
    {
        result.waybillId = row.waybillId;
        result.waybillNumber = row.waybillNumber;
        result.driverId = row.driverId;
        result.driverName = optionalText(row.driverName);
        result.vehicleId = row.vehicleId;
        result.vehicleNumber = optionalText(row.vehicleNumber);
    }

    OrderAssignDriverVO::Wrapper assignmentResult(const OrderDO& order, const OrderWaybillRow& row)
    {
        auto result = OrderAssignDriverVO::createShared();
        fillAssignment(*result.get(), row);
        result->orderId = order.getOrderId();
        result->scheduleFlag = 1;
        return result;
    }

    void fillOrderDetail(OrderDetailVO& result, const OrderRecord& record)
    {
        const auto& order = *record.order;
        result.orderId = order.getOrderId();
        result.orderNo = order.getOrderNo();
        result.status = order.getStatus();
        if (order.getStatus() == WAITING_ORDER || order.getStatus() == 30
            || order.getStatus() == 50 || order.getStatus() == 90) {
            result.statusName = ZH_WORDS_GETTER("order.status-values." + std::to_string(order.getStatus()));
        }
        result.scheduleFlag = order.getScheduleFlag();
        result.orderType = order.getOrderType();
        if (order.getOrderType() == ORDINARY_ORDER) {
            result.orderTypeName = ZH_WORDS_GETTER("order.type-values." + std::to_string(order.getOrderType()));
        }
        result.companyName = optionalText(record.companyName);
        result.shipperName = optionalText(record.shipperName);
        result.scheduleName = optionalText(record.scheduleName);
        result.creatorName = optionalText(record.creatorName);
        result.createTime = optionalText(record.createTime);
        result.updateTime = order.getUpdateTime();
        result.shipperId = order.getShipperId();
        result.scheduleId = order.getScheduleId();
        result.businessTypeCode = order.getBusinessTypeCode();
        // The optional business type and cabinet are null when they are not selected
        if (order.getContainerBusinessTypeId() > 0) {
            result.containerBusinessTypeId = order.getContainerBusinessTypeId();
        }
        if (order.getCabinetId() > 0) {
            result.cabinetId = order.getCabinetId();
        }
        result.areaId = optionalText(order.getAreaId());
        if (!order.getDistance().empty()) {
            result.distance = std::stoll(order.getDistance());
        }
        result.loadTime = optionalText(order.getLoadTime());
        result.unloadTime = optionalText(order.getUnloadTime());
        result.latestPackingTime = optionalText(order.getLatestPackingTime());
        result.shipperContact = optionalText(order.getShipperContact());
        result.shipperOrderNumber = optionalText(order.getShipperOrderNumber());
        result.taxPoint = order.getTaxPoint();
        result.singleTripReceiveAmount = std::stod(order.getSingleTripReceiveAmount());
        result.singleTripFreightAmount = std::stod(order.getSingleTripFreightAmount());
        result.remark = optionalText(order.getRemark());
    }
}

OrderDetailVO::Wrapper OrderService::queryOrderDetail(const OrderDetailQuery::Wrapper& query,
    const PayloadDTO& payload)
{
    const auto orderId = requireId(query->orderId);
    OrderDAO dao;
    const auto actor = authorize(dao, payload, "order:detail");
    dao.beginTransaction();
    const auto record = requireOrder(dao, orderId, actor.enterpriseId);
    // The goods and path tables store the order id as text
    const auto orderIdText = std::to_string(record.order->getOrderId());

    auto result = OrderDetailVO::createShared();
    fillOrderDetail(*result.get(), record);
    result->goods = {};
    for (const auto& row : dao.queryGoods(orderIdText)) {
        auto item = OrderGoodsDTO::createShared();
        item->orderGoodsId = row.orderGoodsId;
        item->goodsName = row.goodsName;
        item->goodsType = row.goodsType;
        item->goodsQuantity = row.goodsQuantity;
        item->goodsRemainQuantity = row.goodsRemainQuantity;
        item->goodsUnit = row.goodsUnit;
        item->remark = optionalText(row.remark);
        result->goods->push_back(item);
    }
    result->paths = {};
    for (const auto& row : dao.queryPaths(orderIdText)) {
        auto item = OrderPathDTO::createShared();
        item->type = row.type;
        item->province = row.province;
        item->provinceName = row.provinceName;
        item->city = row.city;
        item->cityName = row.cityName;
        item->district = optionalText(row.district);
        item->districtName = optionalText(row.districtName);
        item->address = optionalText(row.address);
        item->contactName = optionalText(row.contactName);
        item->contactPhone = optionalText(row.contactPhone);
        result->paths->push_back(item);
    }
    result->costs = {};
    for (const auto& row : dao.queryCosts(orderId)) {
        auto item = OrderCostVO::createShared();
        item->orderCostId = row.orderCostId;
        item->costItemId = row.costItemId;
        item->costItemType = row.costItemType;
        item->category = row.category;
        item->costItemName = row.costItemName;
        item->costAmount = row.costAmount;
        result->costs->push_back(item);
    }
    result->assignments = {};
    for (const auto& row : dao.queryAssignments(orderId, actor.enterpriseId)) {
        auto item = OrderAssignmentVO::createShared();
        fillAssignment(*item.get(), row);
        result->assignments->push_back(item);
    }
    dao.commit();
    return result;
}

OrderIdentityVO::Wrapper OrderService::addOrder(const OrderAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
    validateGoodsInput(*dto.get(), false);
    OrderDAO dao;
    const auto actor = authorize(dao, payload, "order:add");
    OrderDO order;
    const auto orderId = nextId();
    order.setOrderId(orderId);
    order.setOrderNo("ORD-" + std::to_string(orderId));
    order.setEnterpriseId(actor.enterpriseId);
    order.setOrderType(ORDINARY_ORDER);
    order.setStatus(WAITING_ORDER);
    order.setCreateUserId(actor.employeeId);
    order.setCreateUserName(actor.name);

    dao.beginTransaction();
    const auto orderIdText = std::to_string(orderId);
    const auto paths = convertPaths(dao, *dto.get(), orderIdText);
    applyOrderFields(dao, order, *dto.get(), actor, paths);
    dao.insertOrder(order);
    for (const auto& goods : *dto->goods) {
        dao.insertGoods(convertGoods(*goods.get(), orderIdText, nextId()));
    }
    dao.replacePaths(orderIdText, paths);
    auto result = identity(order);
    dao.commit();
    return result;
}

OrderIdentityVO::Wrapper OrderService::modifyOrder(const OrderModifyDTO::Wrapper& dto,
    const PayloadDTO& payload)
{
    const auto orderId = requireId(dto->orderId);
    const auto version = checkedTime(dto->updateTime, true);
    validateGoodsInput(*dto.get(), true);
    OrderDAO dao;
    const auto actor = authorize(dao, payload, "order:edit");
    dao.beginTransaction();
    const auto record = requireOrder(dao, orderId, actor.enterpriseId, true);
    auto& order = *record.order;
    if (order.getUpdateTime() != version) {
        reject("order.validation.stale", 409);
    }
    if (order.getStatus() != WAITING_ORDER || order.getScheduleFlag() != 0
        || !dao.queryAssignments(orderId, actor.enterpriseId).empty()) {
        reject("order.validation.not-editable", 409);
    }

    // The goods and path tables store the order id as text
    const auto orderIdText = std::to_string(order.getOrderId());
    auto paths = convertPaths(dao, *dto.get(), orderIdText);
    retainCoordinates(paths, dao.queryPaths(orderIdText));
    applyOrderFields(dao, order, *dto.get(), actor, paths);
    order.setUpdateUserId(actor.employeeId);
    dao.updateOrder(order);
    syncGoods(dao, *dto.get(), order, actor.enterpriseId);
    dao.replacePaths(orderIdText, paths);
    auto result = identity(order);
    dao.commit();
    return result;
}

OrderAssignDriverVO::Wrapper OrderService::assignDriver(const OrderAssignDriverDTO::Wrapper& dto,
    const PayloadDTO& payload)
{
    const auto orderId = requireId(dto->orderId);
    const auto driverId = requireId(dto->driverId);
    const auto vehicleId = requireId(dto->vehicleId);
    OrderDAO dao;
    const auto actor = authorize(dao, payload, "order:scheduleDriver");
    dao.beginTransaction();
    const auto record = requireOrder(dao, orderId, actor.enterpriseId, true);
    const auto& order = *record.order;
    if (order.getSplitTransportFlag() != 0) {
        reject("order.validation.not-assignable", 409);
    }

    const auto assignments = dao.queryAssignments(orderId, actor.enterpriseId);
    if (!assignments.empty()) {
        const auto& assigned = assignments.front();
        if (assignments.size() != 1 || assigned.driverId != driverId || assigned.vehicleId != vehicleId) {
            reject("order.validation.already-assigned", 409);
        }
        auto result = assignmentResult(order, assigned);
        dao.commit();
        return result;
    }
    if (order.getStatus() != WAITING_ORDER) {
        reject("order.validation.not-assignable", 409);
    }
    if (order.getLoadTime().empty()) {
        invalid("order.validation.required-load-time");
    }

    auto assignment = dao.queryAssignablePair(driverId, vehicleId, actor.enterpriseId);
    if (!assignment) {
        invalid("order.validation.invalid-assignment");
    }
    // The goods and path tables store the order id as text
    const auto orderIdText = std::to_string(order.getOrderId());
    const auto goods = dao.queryGoods(orderIdText);
    const auto paths = dao.queryPaths(orderIdText);
    const auto hasPath = [&paths](int32_t type) {
        return std::any_of(paths.begin(), paths.end(),
            [type](const OrderPathDO& path) { return path.type == type; });
    };
    if (goods.empty() || !hasPath(LOAD_PATH) || !hasPath(UNLOAD_PATH)) {
        invalid("order.validation.incomplete");
    }

    assignment->waybillId = nextId();
    assignment->waybillNumber = "WB-" + std::to_string(assignment->waybillId);
    dao.insertWaybill(order, orderId, *assignment, actor.employeeId, actor.name);
    for (const auto& item : goods) {
        dao.insertWaybillGoods(nextId(), assignment->waybillId, orderId, item);
    }
    for (const auto& path : paths) {
        dao.insertWaybillPath(nextId(), assignment->waybillId, path);
    }
    dao.insertWaybillFreightFees(assignment->waybillId, nextId(), nextId(), order);
    dao.markAssigned(orderId, actor.enterpriseId, actor.employeeId);
    auto result = assignmentResult(order, *assignment);
    dao.commit();
    return result;
}
