#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: George_wang
 @Date: 2026/11/27 00:50:00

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

#ifndef _ORDERDO_H_
#define _ORDERDO_H_
#include "../DoInclude.h"

/**
 * Order table (t_order)
 */
class OrderDO : public BaseDO
{
	// order id
	MYSQL_SYNTHESIZE(std::int64_t, orderId, OrderId);
	// order no
	MYSQL_SYNTHESIZE(std::string, orderNo, OrderNo);
	// shipper id
	MYSQL_SYNTHESIZE(std::int64_t, shipperId, ShipperId);
	// enterprise id
	MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
	// nft enterprise id
	MYSQL_SYNTHESIZE(std::int64_t, nftEnterpriseId, NftEnterpriseId);
	// order type
	MYSQL_SYNTHESIZE(int, orderType, OrderType);
	// split transport flag
	MYSQL_SYNTHESIZE(int, splitTransportFlag, SplitTransportFlag);
	// schedule id
	MYSQL_SYNTHESIZE(std::int64_t, scheduleId, ScheduleId);
	// area id
	MYSQL_SYNTHESIZE(std::string, areaId, AreaId);
	// business type code
	MYSQL_SYNTHESIZE(int, businessTypeCode, BusinessTypeCode);
	// container business type id
	MYSQL_SYNTHESIZE(std::int64_t, containerBusinessTypeId, ContainerBusinessTypeId);
	// cabinet id
	MYSQL_SYNTHESIZE(std::int64_t, cabinetId, CabinetId);
	// distance
	MYSQL_SYNTHESIZE(std::int64_t, distance, Distance);
	// status
	MYSQL_SYNTHESIZE(int, status, Status);
	// container location
	MYSQL_SYNTHESIZE(std::string, containerLocation, ContainerLocation);
	// placing location
	MYSQL_SYNTHESIZE(std::string, placingLocation, PlacingLocation);
	// unloading location
	MYSQL_SYNTHESIZE(std::string, unloadingLocation, UnloadingLocation);
	// return container location
	MYSQL_SYNTHESIZE(std::string, returnContainerLocation, ReturnContainerLocation);
	// transport route id
	MYSQL_SYNTHESIZE(std::int64_t, transportRouteId, TransportRouteId);
	// single trip receive amount (DECIMAL(20,4), mapped as double to match team convention)
	MYSQL_SYNTHESIZE(double, singleTripReceiveAmount, SingleTripReceiveAmount);
	// single trip freight amount (DECIMAL(20,4), mapped as double to match team convention)
	MYSQL_SYNTHESIZE(double, singleTripFreightAmount, SingleTripFreightAmount);
	// schedule flag
	MYSQL_SYNTHESIZE(int, scheduleFlag, ScheduleFlag);
	// tax point
	MYSQL_SYNTHESIZE(int, taxPoint, TaxPoint);
	// load time
	MYSQL_SYNTHESIZE(std::string, loadTime, LoadTime);
	// unload time
	MYSQL_SYNTHESIZE(std::string, unloadTime, UnloadTime);
	// latest packing time
	MYSQL_SYNTHESIZE(std::string, latestPackingTime, LatestPackingTime);
	// remark
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// shipper contact
	MYSQL_SYNTHESIZE(std::string, shipperContact, ShipperContact);
	// shipper order number
	MYSQL_SYNTHESIZE(std::string, shipperOrderNumber, ShipperOrderNumber);
	// manager id
	MYSQL_SYNTHESIZE(std::int64_t, managerId, ManagerId);
	// deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// create user id
	MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
	// create user name
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	// update user id
	MYSQL_SYNTHESIZE(std::int64_t, updateUserId, UpdateUserId);
	// update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// create time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	OrderDO() : BaseDO("t_order")
	{
		MYSQL_ADD_FIELD_PK("order_id", "ll", orderId);
		MYSQL_ADD_FIELD("order_no", "s", orderNo);
		MYSQL_ADD_FIELD("shipper_id", "ll", shipperId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("nft_enterprise_id", "ll", nftEnterpriseId);
		MYSQL_ADD_FIELD("order_type", "i", orderType);
		MYSQL_ADD_FIELD("split_transport_flag", "i", splitTransportFlag);
		MYSQL_ADD_FIELD("schedule_id", "ll", scheduleId);
		MYSQL_ADD_FIELD("area_id", "s", areaId);
		MYSQL_ADD_FIELD("business_type_code", "i", businessTypeCode);
		MYSQL_ADD_FIELD("container_business_type_id", "ll", containerBusinessTypeId);
		MYSQL_ADD_FIELD("cabinet_id", "ll", cabinetId);
		MYSQL_ADD_FIELD("distance", "ll", distance);
		MYSQL_ADD_FIELD("status", "i", status);
		MYSQL_ADD_FIELD("container_location", "s", containerLocation);
		MYSQL_ADD_FIELD("placing_location", "s", placingLocation);
		MYSQL_ADD_FIELD("unloading_location", "s", unloadingLocation);
		MYSQL_ADD_FIELD("return_container_location", "s", returnContainerLocation);
		MYSQL_ADD_FIELD("transport_route_id", "ll", transportRouteId);
		MYSQL_ADD_FIELD("single_trip_receive_amount", "d", singleTripReceiveAmount);
		MYSQL_ADD_FIELD("single_trip_freight_amount", "d", singleTripFreightAmount);
		MYSQL_ADD_FIELD("schedule_flag", "i", scheduleFlag);
		MYSQL_ADD_FIELD("tax_point", "i", taxPoint);
		MYSQL_ADD_FIELD("load_time", "dt", loadTime);
		MYSQL_ADD_FIELD("unload_time", "dt", unloadTime);
		MYSQL_ADD_FIELD("latest_packing_time", "dt", latestPackingTime);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("shipper_contact", "s", shipperContact);
		MYSQL_ADD_FIELD("shipper_order_number", "s", shipperOrderNumber);
		MYSQL_ADD_FIELD("manager_id", "ll", managerId);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("update_user_id", "ll", updateUserId);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<OrderDO> PtrOrderDO;

#endif // !_ORDERDO_H_
