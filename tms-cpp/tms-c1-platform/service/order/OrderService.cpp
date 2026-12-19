/*
 Copyright Zero One Star. All rights reserved.

 @Author: white1
 @Date: 2026/11/28 19:20:00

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
#include "SimpleDateTimeFormat.h"

#include <cstdint>
#include <string>

namespace {
    // Convert a decimal text to int64, an invalid text becomes 0
    int64_t toInt64(const std::string& s);
    // The snowflake id of the common library exceeds the signed range under MSVC,
    // so only the low 63 bits are kept to fit into a signed bigint primary key
    int64_t nextId();
}

namespace {
//将payload的ID转换为数字
	int64_t toUserId(const PayloadDTO& payload) {
		try {
			return std::stoll(payload.getId());
		} catch (const std::exception&) {
			return 0;
		}
	}


}
// 修改订单
bool OrderService::modifyOrder(const OrderModifyDTO::Wrapper& dto, const PayloadDTO& payload, std::string& orderNo)
{
	if (!dto || !dto->orderId || dto->orderId.getValue(0) <= 0) {
		return false;
	}
	const int64_t orderId = dto->orderId.getValue(0);

	OrderDAO dao;
	const auto data = dao.selectById(orderId, payload.getEnterpriseId());
	if (!data) {
		return false;
	}
	orderNo = data->getOrderNo();

	// The whole order body is written, the goods and the paths are replaced
	OrderDO updateData;
	updateData.setOrderId(orderId);
	ZO_STAR_DOMAIN_DTO_TO_DO(updateData, dto,
		ShipperId, shipperId, ScheduleId, scheduleId, BusinessTypeCode, businessTypeCode,
		ContainerBusinessTypeId, containerBusinessTypeId, CabinetId, cabinetId,
		LoadTime, loadTime, UnloadTime, unloadTime, LatestPackingTime, latestPackingTime,
		ShipperContact, shipperContact, ShipperOrderNumber, shipperOrderNumber,
		AreaId, areaId, Distance, distance, TaxPoint, taxPoint,
		SingleTripReceiveAmount, singleTripReceiveAmount,
		SingleTripFreightAmount, singleTripFreightAmount, Remark, remark);
	updateData.setUpdateUserId(toUserId(payload));
	updateData.setUpdateTime(SimpleDateTimeFormat::format());

	// The update time of the request is an optimistic lock, a concurrent
	// modification of the order is rejected instead of being overwritten
	const std::string expectedUpdateTime = dto->updateTime ? dto->updateTime.getValue("") : std::string();
	if (dao.updateByIdAndEnterpriseAndUpdateTime(updateData, orderId,
		payload.getEnterpriseId(), expectedUpdateTime) != 1) {
		return false;
	}

	const std::string orderIdText = std::to_string(orderId);
	const std::string now = SimpleDateTimeFormat::format();

	// Replace the goods of the order
	dao.deleteGoodsByOrderId(orderIdText);
	std::list<OrderGoodsDO> goodsList;
	if (dto->goods)
	{
		for (auto& g : *dto->goods.get())
		{
			if (!g) continue;
			auto& one = goodsList.emplace_back();
			ZO_STAR_DOMAIN_DTO_TO_DO(one, g,
				GoodsName, goodsName, GoodsType, goodsType,
				GoodsUnit, goodsUnit, GoodsQuantity, goodsQuantity, Remark, remark);
			one.setOrderGoodsId(nextId());
			one.setOrderId(orderIdText);
			one.setCreateTime(now);
			one.setUpdateTime(now);
		}
	}
	if (!goodsList.empty() && dao.insertBatch(goodsList) <= 0) {
		return false;
	}

	// Replace the paths of the order, the area codes are looked up by name
	dao.deletePathsByOrderId(orderIdText);
	std::list<OrderPathDO> pathsList;
	if (dto->paths)
	{
		for (auto& p : *dto->paths.get())
		{
			if (!p) continue;
			std::string provinceName = p->provinceName ? p->provinceName.getValue("") : "";
			std::string cityName = p->cityName ? p->cityName.getValue("") : "";
			std::string districtName = p->districtName ? p->districtName.getValue("") : "";

			uint32_t provinceCode = dao.selectAreaCodeByName(provinceName, 1, 0);
			if (provinceCode == 0) throw std::runtime_error("province not found: " + provinceName);
			uint32_t cityCode = dao.selectAreaCodeByName(cityName, 2, provinceCode);
			if (cityCode == 0) throw std::runtime_error("city not found: " + cityName);
			uint32_t districtCode = districtName.empty() ? 0 : dao.selectAreaCodeByName(districtName, 3, cityCode);

			auto& one = pathsList.emplace_back();
			ZO_STAR_DOMAIN_DTO_TO_DO(one, p,
				Type, type, ProvinceName, provinceName, CityName, cityName,
				DistrictName, districtName, Address, address,
				ContactName, contactName, ContactPhone, contactPhone);
			one.setOrderPathId(nextId());
			one.setOrderId(orderIdText);
			one.setProvince(std::to_string(provinceCode));
			one.setCity(std::to_string(cityCode));
			if (districtCode > 0) one.setDistrict(std::to_string(districtCode));
			one.setCreateTime(now);
			one.setUpdateTime(now);
		}
	}
	if (!pathsList.empty() && dao.insertBatch(pathsList) <= 0) {
		return false;
	}

	return true;
}

// 分配司机
bool OrderService::assignDriver(const OrderAssignDriverDTO::Wrapper& dto, const PayloadDTO& payload, OrderAssignDriverVO::Wrapper& result)
{
	if (!dto || !dto->orderId || !dto->driverId || !dto->vehicleId) {
		return false;
	}
	const int64_t orderId = dto->orderId.getValue(0);
	const int64_t driverId = dto->driverId.getValue(0);
	const int64_t vehicleId = dto->vehicleId.getValue(0);

	OrderDAO dao;
	const auto order = dao.selectById(orderId, payload.getEnterpriseId());
	if (!order) {
		return false;
	}
	if (order->getLoadTime().empty()) {
		// The loading time of the order is required to create the waybill
		return false;
	}

	// The waybill of the order is created when it does not exist yet
	int64_t waybillId = 0;
	std::string waybillNumber;
	const auto waybill = dao.selectWaybillByOrderId(orderId, payload.getEnterpriseId());
	if (waybill) {
		waybillId = waybill->waybillId;
		waybillNumber = waybill->waybillNumber;
		if (dao.updateWaybillAssignment(waybillId, driverId, vehicleId) != 1) {
			return false;
		}
	}
	else {
		waybillId = nextId();
		if (waybillId <= 0) {
			return false;
		}
		waybillNumber = "WB-" + std::to_string(waybillId);
		if (dao.insertWaybill(*order, waybillId, waybillNumber, driverId, vehicleId,
			toUserId(payload), payload.getUsername()) != 1) {
			return false;
		}
		// Copy the goods and the paths of the order to the waybill
		const std::string orderIdText = std::to_string(orderId);
		for (auto& one : dao.selectGoods(orderIdText)) {
			if (dao.insertWaybillGoods(nextId(), waybillId, orderId, *one) != 1) {
				return false;
			}
		}
		for (auto& one : dao.selectPaths(orderIdText)) {
			if (dao.insertWaybillPath(nextId(), waybillId, *one) != 1) {
				return false;
			}
		}
	}

	// Mark the order as assigned
	OrderDO updateData;
	updateData.setOrderId(orderId);
	updateData.setScheduleFlag(1);
	updateData.setUpdateUserId(toUserId(payload));
	updateData.setUpdateTime(SimpleDateTimeFormat::format());
	if (dao.updateByIdAndEnterprise(updateData, orderId, payload.getEnterpriseId()) != 1) {
		return false;
	}

	result = OrderAssignDriverVO::createShared();
	result->orderId = orderId;
	result->scheduleFlag = 1;
	result->waybillId = waybillId;
	result->waybillNumber = waybillNumber;
	result->driverId = driverId;
	result->driverName = dao.selectDriverName(driverId);
	result->vehicleId = vehicleId;
	result->vehicleNumber = dao.selectVehicleNumber(vehicleId);
	return true;
}

namespace {
    // 状态码 -> 中文名称（字典表暂无 order_status，先在这里映射）
    std::string orderTypeNameOf(int32_t orderType)
{
    switch (orderType)
    {
    case 1: return "普通订单";
    case 2: return "集装箱订单";
    default: return "其他";
    }
}
std::string statusNameOf(int32_t status)
    {
        switch (status)
        {
        case 50: return u8"运输中";
        case 60: return u8"已完成";
        case 70: return u8"已取消";
        default: return "";
        }
    }

    // 状态码 -> 可用操作（原型：运输中可复制/编辑/分配，其余仅复制）
    oatpp::List<oatpp::String> buildActions(int32_t status)
    {
        auto actions = oatpp::List<oatpp::String>::createShared();
        actions->push_back(u8"复制");
        if (status == 50)
        {
            actions->push_back(u8"编辑");
            actions->push_back(u8"分配");
        }
        return actions;
    }

    // 字符串数字转 int64，非法返回 0
    int64_t toInt64(const std::string& s)
    {
        if (s.empty()) return 0;
        for (char ch : s)
        {
            if (ch < '0' || ch > '9') return 0;
        }
        return std::stoll(s);
    }

    // 公共库的 SnowFlake 在 MSVC 下会生成超过 2^63 的值（已报组长），
    // 这里只保留低 63 位，保证能放进有符号 bigint 主键
    int64_t nextId()
    {
        int64_t id = static_cast<int64_t>(SnowFlake::getInstance()->nextId() & 0x7FFFFFFFFFFFFFFFULL);
        return id > 0 ? id : 0;
    }
}

OrderPageDTO::Wrapper OrderService::listAll(const OrderQuery::Wrapper& query)
{
    auto pages = OrderPageDTO::createShared();
    pages->pageIndex = query->pageIndex;
    pages->pageSize = query->pageSize;

    if (!query->getPayload()) return pages;
    int64_t enterpriseId = query->getPayload()->getEnterpriseId();
    if (enterpriseId <= 0) return pages;

    OrderDAO dao;
    uint64_t total = dao.count(query, enterpriseId);
    if (total <= 0) return pages;

    pages->total = total;
    pages->calcPages();

    for (auto& row : dao.selectWithPage(query, enterpriseId))
    {
        auto dto = OrderListDTO::createShared();
        dto->orderId = row->orderId;
        dto->orderNo = row->orderNo;
        dto->status = row->status;
        dto->statusName = statusNameOf(row->status);
        dto->shipperShortName = row->shipperShortName;
        dto->dispatcherName = row->dispatcherName;
        dto->loadTime = row->loadTime;
        dto->unloadTime = row->unloadTime;
        pages->addData(dto);
    }
    return pages;
}

OrderDetailDTO::Wrapper OrderService::getById(int64_t orderId, const PayloadDTO& payload)
{
    if (orderId <= 0) return nullptr;
    int64_t enterpriseId = payload.getEnterpriseId();
    if (enterpriseId <= 0) return nullptr;

    OrderDAO dao;
    auto res = dao.selectById(orderId, enterpriseId);
    if (!res) return nullptr;

    auto dto = OrderDetailDTO::createShared();
    ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, res,
        orderId, OrderId, orderNo, OrderNo, status, Status, scheduleFlag, ScheduleFlag,
        shipperId, ShipperId, scheduleId, ScheduleId, businessTypeCode, BusinessTypeCode,
        containerBusinessTypeId, ContainerBusinessTypeId, cabinetId, CabinetId,
        loadTime, LoadTime, unloadTime, UnloadTime, latestPackingTime, LatestPackingTime,
        shipperContact, ShipperContact, shipperOrderNumber, ShipperOrderNumber,
        areaId, AreaId, distance, Distance, taxPoint, TaxPoint,
        singleTripReceiveAmount, SingleTripReceiveAmount,
        singleTripFreightAmount, SingleTripFreightAmount, remark, Remark,
        createUserName, CreateUserName, createTime, CreateTime);
    dto->statusName = statusNameOf(res->getStatus());
    dto->shipperName = dao.selectShipperName(res->getShipperId());
    dto->scheduleName = dao.selectEmployeeName(res->getScheduleId());
    dto->enterpriseName = dao.selectEnterpriseName(res->getEnterpriseId());
    dto->companyName = dto->enterpriseName;
    if (auto p = res->getCreateUserNamePtr()) dto->creatorName = *p;
    if (auto p = res->getUpdateTimePtr()) dto->updateTime = *p;
    if (auto p = res->getOrderTypePtr())
    {
        dto->orderType = *p;
        dto->orderTypeName = orderTypeNameOf(*p);
    }
    dto->costs = oatpp::List<OrderCostDTO::Wrapper>::createShared();
    dto->assignments = oatpp::List<OrderAssignmentDTO::Wrapper>::createShared();


    auto goods = oatpp::List<OrderGoodsDTO::Wrapper>::createShared();
    for (auto& one : dao.selectGoods(std::to_string(orderId)))
    {
        auto g = OrderGoodsDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(g, one,
            goodsName, GoodsName, goodsType, GoodsType, goodsUnit, GoodsUnit,
            goodsQuantity, GoodsQuantity, remark, Remark);
        goods->push_back(g);
    }
    dto->goods = goods;

    auto paths = oatpp::List<OrderPathDTO::Wrapper>::createShared();
    for (auto& one : dao.selectPaths(std::to_string(orderId)))
    {
        auto p = OrderPathDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(p, one,
            type, Type, provinceName, ProvinceName, cityName, CityName,
            districtName, DistrictName, address, Address,
            contactName, ContactName, contactPhone, ContactPhone);
        paths->push_back(p);
    }
    dto->paths = paths;

    return dto;
}

OrderIdentityDTO::Wrapper OrderService::saveData(const OrderAddDTO::Wrapper& dto)
{
    if (!dto || !dto->getPayload()) return nullptr;
    int64_t enterpriseId = dto->getPayload()->getEnterpriseId();
    if (enterpriseId <= 0) return nullptr;

    OrderDO data;
    data.setOrderType(0);
    data.setSplitTransportFlag(0);
    data.setScheduleFlag(0);
    data.setDeletedFlag(0);
    data.setTaxPoint(0);
    data.setSingleTripReceiveAmount(0.0);
    data.setSingleTripFreightAmount(0.0);

    ZO_STAR_DOMAIN_DTO_TO_DO(data, dto,
        ShipperId, shipperId, ScheduleId, scheduleId, BusinessTypeCode, businessTypeCode,
        ContainerBusinessTypeId, containerBusinessTypeId, CabinetId, cabinetId,
        LoadTime, loadTime, UnloadTime, unloadTime, LatestPackingTime, latestPackingTime,
        ShipperContact, shipperContact, ShipperOrderNumber, shipperOrderNumber,
        AreaId, areaId, Distance, distance, TaxPoint, taxPoint,
        SingleTripReceiveAmount, singleTripReceiveAmount,
        SingleTripFreightAmount, singleTripFreightAmount, Remark, remark);

    int64_t newId = nextId();
    if (newId <= 0) return nullptr;
    std::string now = SimpleDateTimeFormat::format();
    std::string today = SimpleDateTimeFormat::format("%Y%m%d");

    OrderDAO dao;
    std::string noPrefix = "TDD" + today;
    uint32_t seq = dao.selectMaxOrderSeq(noPrefix) + 1;
    char seqBuf[8] = { 0 };
    snprintf(seqBuf, sizeof(seqBuf), "%04u", seq);

    data.setOrderId(newId);
    data.setOrderNo(noPrefix + seqBuf);
    data.setEnterpriseId(enterpriseId);
    // 新增订单初始状态：运输中（50）
    data.setStatus(50);
    data.setCreateUserId(toInt64(dto->getPayload()->getId()));
    data.setCreateUserName(dto->getPayload()->getUsername());
    data.setCreateTime(now);
    data.setUpdateTime(now);

    if (dao.insert(data) != 1) return nullptr;

    // 子表：货物明细
    std::list<OrderGoodsDO> goodsList;
    if (dto->goods)
    {
        for (auto& g : *dto->goods.get())
        {
            if (!g) continue;
            auto& one = goodsList.emplace_back();
            ZO_STAR_DOMAIN_DTO_TO_DO(one, g,
                GoodsName, goodsName, GoodsType, goodsType,
                GoodsUnit, goodsUnit, GoodsQuantity, goodsQuantity, Remark, remark);
            one.setOrderGoodsId(nextId());
            one.setOrderId(std::to_string(newId));
            one.setCreateTime(now);
            one.setUpdateTime(now);
        }
    }
    if (!goodsList.empty() && dao.insertBatch(goodsList) <= 0) return nullptr;

    // 子表：线路明细，省市区编码按名称到 t_area 反查
    std::list<OrderPathDO> pathsList;
    if (dto->paths)
    {
        for (auto& p : *dto->paths.get())
        {
            if (!p) continue;
            std::string provinceName = p->provinceName ? p->provinceName.getValue("") : "";
            std::string cityName = p->cityName ? p->cityName.getValue("") : "";
            std::string districtName = p->districtName ? p->districtName.getValue("") : "";

            uint32_t provinceCode = dao.selectAreaCodeByName(provinceName, 1, 0);
            if (provinceCode == 0) throw std::runtime_error("province not found: " + provinceName);
            uint32_t cityCode = dao.selectAreaCodeByName(cityName, 2, provinceCode);
            if (cityCode == 0) throw std::runtime_error("city not found: " + cityName);
            uint32_t districtCode = districtName.empty() ? 0 : dao.selectAreaCodeByName(districtName, 3, cityCode);

            auto& one = pathsList.emplace_back();
            ZO_STAR_DOMAIN_DTO_TO_DO(one, p,
                Type, type, ProvinceName, provinceName, CityName, cityName,
                DistrictName, districtName, Address, address,
                ContactName, contactName, ContactPhone, contactPhone);
            one.setOrderPathId(nextId());
            one.setOrderId(std::to_string(newId));
            one.setProvince(std::to_string(provinceCode));
            one.setCity(std::to_string(cityCode));
            if (districtCode > 0) one.setDistrict(std::to_string(districtCode));
            one.setCreateTime(now);
            one.setUpdateTime(now);
        }
    }
    if (!pathsList.empty() && dao.insertBatch(pathsList) <= 0) return nullptr;

    auto identity = OrderIdentityDTO::createShared();
    identity->orderId = newId;
    identity->orderNo = data.getOrderNo();
    return identity;
}
