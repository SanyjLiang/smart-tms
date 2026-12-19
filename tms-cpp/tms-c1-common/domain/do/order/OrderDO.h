#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c1
 @Date: 2026/11/24 17:50:00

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
#include <cstdint>

class OrderDO : public BaseDO {
    // Primary key, order id
    MYSQL_SYNTHESIZE(int64_t, orderId, OrderId);
    // Order number
    MYSQL_SYNTHESIZE(std::string, orderNo, OrderNo);
    // Shipper id, references t_shipper.shipper_id
    MYSQL_SYNTHESIZE(int64_t, shipperId, ShipperId);
    // Enterprise id of the order owner
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // Enterprise id of the network freight platform
    MYSQL_SYNTHESIZE(int64_t, nftEnterpriseId, NftEnterpriseId);
    // Order type
    MYSQL_SYNTHESIZE(int32_t, orderType, OrderType);
    // Split transport flag, 0 no / 1 yes
    MYSQL_SYNTHESIZE(int32_t, splitTransportFlag, SplitTransportFlag);
    // Scheduler id, references t_employee.employee_id
    MYSQL_SYNTHESIZE(int64_t, scheduleId, ScheduleId);
    // Area id of the order
    MYSQL_SYNTHESIZE(std::string, areaId, AreaId);
    // Transport type
    MYSQL_SYNTHESIZE(int32_t, businessTypeCode, BusinessTypeCode);
    // Container business type id
    MYSQL_SYNTHESIZE(int64_t, containerBusinessTypeId, ContainerBusinessTypeId);
    // Container type id
    MYSQL_SYNTHESIZE(int64_t, cabinetId, CabinetId);
    // Transport distance
    MYSQL_SYNTHESIZE(int64_t, distance, Distance);
    // Order status
    MYSQL_SYNTHESIZE(int32_t, status, Status);
    // Container pickup location
    MYSQL_SYNTHESIZE(std::string, containerLocation, ContainerLocation);
    // Loading location
    MYSQL_SYNTHESIZE(std::string, placingLocation, PlacingLocation);
    // Unloading location
    MYSQL_SYNTHESIZE(std::string, unloadingLocation, UnloadingLocation);
    // Container return location
    MYSQL_SYNTHESIZE(std::string, returnContainerLocation, ReturnContainerLocation);
    // Transport route id
    MYSQL_SYNTHESIZE(int64_t, transportRouteId, TransportRouteId);
    // Single trip receivable amount
    MYSQL_SYNTHESIZE(double, singleTripReceiveAmount, SingleTripReceiveAmount);
    // Single trip payable amount
    MYSQL_SYNTHESIZE(double, singleTripFreightAmount, SingleTripFreightAmount);
    // Schedule flag, 0 not assigned / 1 assigned
    MYSQL_SYNTHESIZE(int32_t, scheduleFlag, ScheduleFlag);
    // Tax point
    MYSQL_SYNTHESIZE(int32_t, taxPoint, TaxPoint);
    // Loading time, format yyyy-MM-dd HH:mm:ss
    MYSQL_SYNTHESIZE(std::string, loadTime, LoadTime);
    // Unloading time, format yyyy-MM-dd HH:mm:ss
    MYSQL_SYNTHESIZE(std::string, unloadTime, UnloadTime);
    // Latest packing time, format yyyy-MM-dd HH:mm:ss
    MYSQL_SYNTHESIZE(std::string, latestPackingTime, LatestPackingTime);
    // Remark, max 200 characters
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    // Shipper contact person
    MYSQL_SYNTHESIZE(std::string, shipperContact, ShipperContact);
    // Shipper order number
    MYSQL_SYNTHESIZE(std::string, shipperOrderNumber, ShipperOrderNumber);
    // Business owner id
    MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
    // Delete flag, 0 not deleted / 1 deleted
    MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
    // Creator id
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    // Creator name
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    // Updater id
    MYSQL_SYNTHESIZE(int64_t, updateUserId, UpdateUserId);
    // Update time, format yyyy-MM-dd HH:mm:ss
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    // Create time, format yyyy-MM-dd HH:mm:ss
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    OrderDO() : BaseDO("t_order") {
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
