#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/25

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
#include "../DoInclude.h"
#include <cstdint>

class OrderDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::uint64_t, orderId, OrderId);
    MYSQL_SYNTHESIZE(std::string, orderNo, OrderNo);
    MYSQL_SYNTHESIZE(std::uint64_t, shipperId, ShipperId);
    MYSQL_SYNTHESIZE(std::uint64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::uint64_t, nftEnterpriseId, NftEnterpriseId);
    MYSQL_SYNTHESIZE(std::int32_t, orderType, OrderType);
    MYSQL_SYNTHESIZE(std::int32_t, splitTransportFlag, SplitTransportFlag);
    MYSQL_SYNTHESIZE(std::uint64_t, scheduleId, ScheduleId);
    MYSQL_SYNTHESIZE(std::string, areaId, AreaId);
    MYSQL_SYNTHESIZE(std::int32_t, businessTypeCode, BusinessTypeCode);
    MYSQL_SYNTHESIZE(std::uint64_t, containerBusinessTypeId, ContainerBusinessTypeId);
    MYSQL_SYNTHESIZE(std::uint64_t, cabinetId, CabinetId);
    MYSQL_SYNTHESIZE(std::int64_t, distance, Distance);
    MYSQL_SYNTHESIZE(std::int32_t, status, Status);
    MYSQL_SYNTHESIZE(std::string, containerLocation, ContainerLocation);
    MYSQL_SYNTHESIZE(std::string, placingLocation, PlacingLocation);
    MYSQL_SYNTHESIZE(std::string, unloadingLocation, UnloadingLocation);
    MYSQL_SYNTHESIZE(std::string, returnContainerLocation, ReturnContainerLocation);
    MYSQL_SYNTHESIZE(std::uint64_t, transportRouteId, TransportRouteId);
    MYSQL_SYNTHESIZE(std::string, singleTripReceiveAmount, SingleTripReceiveAmount);
    MYSQL_SYNTHESIZE(std::string, singleTripFreightAmount, SingleTripFreightAmount);
    MYSQL_SYNTHESIZE(std::int32_t, scheduleFlag, ScheduleFlag);
    MYSQL_SYNTHESIZE(std::int32_t, taxPoint, TaxPoint);
    MYSQL_SYNTHESIZE(std::string, loadTime, LoadTime);
    MYSQL_SYNTHESIZE(std::string, unloadTime, UnloadTime);
    MYSQL_SYNTHESIZE(std::string, latestPackingTime, LatestPackingTime);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, shipperContact, ShipperContact);
    MYSQL_SYNTHESIZE(std::string, shipperOrderNumber, ShipperOrderNumber);
    MYSQL_SYNTHESIZE(std::uint64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::uint64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::uint64_t, updateUserId, UpdateUserId);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    OrderDO() : BaseDO("t_order")
    {
        MYSQL_ADD_FIELD_PK("order_id", "ull", orderId);
        MYSQL_ADD_FIELD_NULLABLE("order_no", "s", orderNo, false);
        MYSQL_ADD_FIELD_NULLABLE("shipper_id", "ull", shipperId, false);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ull", nftEnterpriseId, true);
        MYSQL_ADD_FIELD_NULLABLE("order_type", "i", orderType, false);
        MYSQL_ADD_FIELD_NULLABLE("split_transport_flag", "i", splitTransportFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("schedule_id", "ull", scheduleId, false);
        MYSQL_ADD_FIELD_NULLABLE("area_id", "s", areaId, true);
        MYSQL_ADD_FIELD_NULLABLE("business_type_code", "i", businessTypeCode, false);
        MYSQL_ADD_FIELD_NULLABLE("container_business_type_id", "ull", containerBusinessTypeId, true);
        MYSQL_ADD_FIELD_NULLABLE("cabinet_id", "ull", cabinetId, true);
        MYSQL_ADD_FIELD_NULLABLE("distance", "ll", distance, true);
        MYSQL_ADD_FIELD_NULLABLE("status", "i", status, false);
        MYSQL_ADD_FIELD_NULLABLE("container_location", "s", containerLocation, true);
        MYSQL_ADD_FIELD_NULLABLE("placing_location", "s", placingLocation, true);
        MYSQL_ADD_FIELD_NULLABLE("unloading_location", "s", unloadingLocation, true);
        MYSQL_ADD_FIELD_NULLABLE("return_container_location", "s", returnContainerLocation, true);
        MYSQL_ADD_FIELD_NULLABLE("transport_route_id", "ull", transportRouteId, true);
        MYSQL_ADD_FIELD_NULLABLE("single_trip_receive_amount", "s", singleTripReceiveAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("single_trip_freight_amount", "s", singleTripFreightAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("schedule_flag", "i", scheduleFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("tax_point", "i", taxPoint, false);
        MYSQL_ADD_FIELD_NULLABLE("load_time", "dt", loadTime, true);
        MYSQL_ADD_FIELD_NULLABLE("unload_time", "dt", unloadTime, true);
        MYSQL_ADD_FIELD_NULLABLE("latest_packing_time", "dt", latestPackingTime, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("shipper_contact", "s", shipperContact, true);
        MYSQL_ADD_FIELD_NULLABLE("shipper_order_number", "s", shipperOrderNumber, true);
        MYSQL_ADD_FIELD_NULLABLE("manager_id", "ull", managerId, true);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
        MYSQL_ADD_FIELD_NULLABLE("update_user_id", "ull", updateUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    OrderDO(OrderDO&&) = delete;
    OrderDO& operator=(OrderDO&&) = delete;
};

using PtrOrderDO = std::shared_ptr<OrderDO>;
