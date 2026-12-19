#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/21 21:50:00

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

#include "../DoInclude.h"

/**
 * Order data object, maps to table t_order.
 */
class OrderDO : public BaseDO
{
	// Order ID
	MYSQL_SYNTHESIZE(uint64_t, orderId, OrderId);
	// Order number, displayed on the order card
	MYSQL_SYNTHESIZE(string, orderNo, OrderNo);
	// Shipper ID
	MYSQL_SYNTHESIZE(uint64_t, shipperId, ShipperId);
	// Enterprise ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Order type
	MYSQL_SYNTHESIZE(int, orderType, OrderType);
	// Dispatcher employee ID, source of the dispatcher name
	MYSQL_SYNTHESIZE(uint64_t, scheduleId, ScheduleId);
	// Transport type code, filtered by the transportTypes query field
	MYSQL_SYNTHESIZE(int, businessTypeCode, BusinessTypeCode);
	// Business type ID, references t_material_business_type
	MYSQL_SYNTHESIZE(uint64_t, containerBusinessTypeId, ContainerBusinessTypeId);
	// Cabinet type ID, references t_material_cabinet
	MYSQL_SYNTHESIZE(uint64_t, cabinetId, CabinetId);
	// Transport distance
	MYSQL_SYNTHESIZE(string, distance, Distance);
	// Order status code, filtered by the statuses query field
	MYSQL_SYNTHESIZE(int, status, Status);
	// Container pickup location
	MYSQL_SYNTHESIZE(string, containerLocation, ContainerLocation);
	// Loading location
	MYSQL_SYNTHESIZE(string, placingLocation, PlacingLocation);
	// Unloading location
	MYSQL_SYNTHESIZE(string, unloadingLocation, UnloadingLocation);
	// Container return location
	MYSQL_SYNTHESIZE(string, returnContainerLocation, ReturnContainerLocation);
	// Loading time
	MYSQL_SYNTHESIZE(string, loadTime, LoadTime);
	// Unloading time
	MYSQL_SYNTHESIZE(string, unloadTime, UnloadTime);
	// Latest packing time
	MYSQL_SYNTHESIZE(string, latestPackingTime, LatestPackingTime);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Manager employee ID
	MYSQL_SYNTHESIZE(uint64_t, managerId, ManagerId);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Creator user ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time, filtered by the createdDate query field
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	MYSQL_SYNTHESIZE(string, areaId, AreaId);
	MYSQL_SYNTHESIZE(int, taxPoint, TaxPoint);
	MYSQL_SYNTHESIZE(string, singleTripReceiveAmount, SingleTripReceiveAmount);
	MYSQL_SYNTHESIZE(string, singleTripFreightAmount, SingleTripFreightAmount);
	MYSQL_SYNTHESIZE(int, scheduleFlag, ScheduleFlag);
	MYSQL_SYNTHESIZE(int, splitTransportFlag, SplitTransportFlag);
	MYSQL_SYNTHESIZE(uint64_t, nftEnterpriseId, NftEnterpriseId);
	MYSQL_SYNTHESIZE(string, shipperContact, ShipperContact);
	MYSQL_SYNTHESIZE(string, shipperOrderNumber, ShipperOrderNumber);
	MYSQL_SYNTHESIZE(uint64_t, updateUserId, UpdateUserId);

public:
	OrderDO() : BaseDO("t_order")
	{
		MYSQL_ADD_FIELD_PK("order_id", "ull", orderId);
		MYSQL_ADD_FIELD("order_no", "s", orderNo);
		MYSQL_ADD_FIELD("shipper_id", "ull", shipperId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("order_type", "i", orderType);
		MYSQL_ADD_FIELD("schedule_id", "ull", scheduleId);
		MYSQL_ADD_FIELD("business_type_code", "i", businessTypeCode);
		MYSQL_ADD_FIELD_NULLABLE("container_business_type_id", "ull", containerBusinessTypeId, true);
		MYSQL_ADD_FIELD_NULLABLE("cabinet_id", "ull", cabinetId, true);
		MYSQL_ADD_FIELD_NULLABLE("distance", "s", distance, true);
		MYSQL_ADD_FIELD("status", "i", status);
		MYSQL_ADD_FIELD_NULLABLE("container_location", "s", containerLocation, true);
		MYSQL_ADD_FIELD_NULLABLE("placing_location", "s", placingLocation, true);
		MYSQL_ADD_FIELD_NULLABLE("unloading_location", "s", unloadingLocation, true);
		MYSQL_ADD_FIELD_NULLABLE("return_container_location", "s", returnContainerLocation, true);
		MYSQL_ADD_FIELD_NULLABLE("load_time", "s", loadTime, true);
		MYSQL_ADD_FIELD_NULLABLE("unload_time", "s", unloadTime, true);
		MYSQL_ADD_FIELD_NULLABLE("latest_packing_time", "s", latestPackingTime, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("manager_id", "ull", managerId, true);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
		MYSQL_ADD_FIELD_NULLABLE("area_id", "s", areaId, true);
		MYSQL_ADD_FIELD("tax_point", "i", taxPoint);
		MYSQL_ADD_FIELD("single_trip_receive_amount", "s", singleTripReceiveAmount);
		MYSQL_ADD_FIELD("single_trip_freight_amount", "s", singleTripFreightAmount);
		MYSQL_ADD_FIELD("schedule_flag", "i", scheduleFlag);
		MYSQL_ADD_FIELD("split_transport_flag", "i", splitTransportFlag);
		MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ull", nftEnterpriseId, true);
		MYSQL_ADD_FIELD_NULLABLE("shipper_contact", "s", shipperContact, true);
		MYSQL_ADD_FIELD_NULLABLE("shipper_order_number", "s", shipperOrderNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("update_user_id", "ull", updateUserId, true);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<OrderDO> PtrOrderDO;

#endif // !_ORDER_DO_H_
