#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
 @Date: 2026/11/25 16:38:39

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
#ifndef _ORDER_DO_H_
#define _ORDER_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Order data object, mapped to table t_order.
 */
class OrderDO : public BaseDO
{
	// Primary key, Order id
	MYSQL_SYNTHESIZE(int64_t, orderId, OrderId);
	// Order no
	MYSQL_SYNTHESIZE(string, orderNo, OrderNo);
	// Shipper id
	MYSQL_SYNTHESIZE(int64_t, shipperId, ShipperId);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Nft enterprise id
	MYSQL_SYNTHESIZE(int64_t, nftEnterpriseId, NftEnterpriseId);
	// Order type
	MYSQL_SYNTHESIZE(int, orderType, OrderType);
	// Split transport flag
	MYSQL_SYNTHESIZE(int, splitTransportFlag, SplitTransportFlag);
	// Schedule id
	MYSQL_SYNTHESIZE(int64_t, scheduleId, ScheduleId);
	// Area id
	MYSQL_SYNTHESIZE(string, areaId, AreaId);
	// Business type code
	MYSQL_SYNTHESIZE(int, businessTypeCode, BusinessTypeCode);
	// Container business type id
	MYSQL_SYNTHESIZE(int64_t, containerBusinessTypeId, ContainerBusinessTypeId);
	// Cabinet id
	MYSQL_SYNTHESIZE(int64_t, cabinetId, CabinetId);
	// Distance
	MYSQL_SYNTHESIZE(int64_t, distance, Distance);
	// Status
	MYSQL_SYNTHESIZE(int, status, Status);
	// Container location
	MYSQL_SYNTHESIZE(string, containerLocation, ContainerLocation);
	// Placing location
	MYSQL_SYNTHESIZE(string, placingLocation, PlacingLocation);
	// Unloading location
	MYSQL_SYNTHESIZE(string, unloadingLocation, UnloadingLocation);
	// Return container location
	MYSQL_SYNTHESIZE(string, returnContainerLocation, ReturnContainerLocation);
	// Transport route id
	MYSQL_SYNTHESIZE(int64_t, transportRouteId, TransportRouteId);
	// Single trip receive amount
	MYSQL_SYNTHESIZE(double, singleTripReceiveAmount, SingleTripReceiveAmount);
	// Single trip freight amount
	MYSQL_SYNTHESIZE(double, singleTripFreightAmount, SingleTripFreightAmount);
	// Schedule flag
	MYSQL_SYNTHESIZE(bool, scheduleFlag, ScheduleFlag);
	// Tax point
	MYSQL_SYNTHESIZE(int, taxPoint, TaxPoint);
	// Load time
	MYSQL_SYNTHESIZE(string, loadTime, LoadTime);
	// Unload time
	MYSQL_SYNTHESIZE(string, unloadTime, UnloadTime);
	// Latest packing time
	MYSQL_SYNTHESIZE(string, latestPackingTime, LatestPackingTime);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Shipper contact
	MYSQL_SYNTHESIZE(string, shipperContact, ShipperContact);
	// Shipper order number
	MYSQL_SYNTHESIZE(string, shipperOrderNumber, ShipperOrderNumber);
	// Manager id
	MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
	// Deleted flag
	MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
	// Create user id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Update user id
	MYSQL_SYNTHESIZE(int64_t, updateUserId, UpdateUserId);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	OrderDO() : BaseDO("t_order")
	{
		MYSQL_ADD_FIELD_PK("order_id", "ll", orderId);
		MYSQL_ADD_FIELD("order_no", "s", orderNo);
		MYSQL_ADD_FIELD("shipper_id", "ll", shipperId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ll", nftEnterpriseId, true);
		MYSQL_ADD_FIELD("order_type", "i", orderType);
		MYSQL_ADD_FIELD("split_transport_flag", "i", splitTransportFlag);
		MYSQL_ADD_FIELD("schedule_id", "ll", scheduleId);
		MYSQL_ADD_FIELD_NULLABLE("area_id", "s", areaId, true);
		MYSQL_ADD_FIELD("business_type_code", "i", businessTypeCode);
		MYSQL_ADD_FIELD_NULLABLE("container_business_type_id", "ll", containerBusinessTypeId, true);
		MYSQL_ADD_FIELD_NULLABLE("cabinet_id", "ll", cabinetId, true);
		MYSQL_ADD_FIELD_NULLABLE("distance", "ll", distance, true);
		MYSQL_ADD_FIELD("status", "i", status);
		MYSQL_ADD_FIELD_NULLABLE("container_location", "s", containerLocation, true);
		MYSQL_ADD_FIELD_NULLABLE("placing_location", "s", placingLocation, true);
		MYSQL_ADD_FIELD_NULLABLE("unloading_location", "s", unloadingLocation, true);
		MYSQL_ADD_FIELD_NULLABLE("return_container_location", "s", returnContainerLocation, true);
		MYSQL_ADD_FIELD_NULLABLE("transport_route_id", "ll", transportRouteId, true);
		MYSQL_ADD_FIELD("single_trip_receive_amount", "d", singleTripReceiveAmount);
		MYSQL_ADD_FIELD("single_trip_freight_amount", "d", singleTripFreightAmount);
		MYSQL_ADD_FIELD("schedule_flag", "b", scheduleFlag);
		MYSQL_ADD_FIELD("tax_point", "i", taxPoint);
		MYSQL_ADD_FIELD_NULLABLE("load_time", "dt", loadTime, true);
		MYSQL_ADD_FIELD_NULLABLE("unload_time", "dt", unloadTime, true);
		MYSQL_ADD_FIELD_NULLABLE("latest_packing_time", "dt", latestPackingTime, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("shipper_contact", "s", shipperContact, true);
		MYSQL_ADD_FIELD_NULLABLE("shipper_order_number", "s", shipperOrderNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("manager_id", "ll", managerId, true);
		MYSQL_ADD_FIELD("deleted_flag", "b", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
		MYSQL_ADD_FIELD_NULLABLE("update_user_id", "ll", updateUserId, true);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<OrderDO> PtrOrderDO;

#endif // !_ORDER_DO_H_
