#pragma once

#ifndef _ORDER_DO_
#define _ORDER_DO_

#include "DoInclude.h"
#include <cstdint>

class OrderDO : public BaseDO {
    MYSQL_SYNTHESIZE(uint64_t, orderId, OrderId);
    MYSQL_SYNTHESIZE(std::string, orderNo, OrderNo);
    MYSQL_SYNTHESIZE(uint64_t, shipperId, ShipperId);
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(uint64_t, nftEnterpriseId, NftEnterpriseId);
    MYSQL_SYNTHESIZE(int32_t, orderType, OrderType);
    MYSQL_SYNTHESIZE(int32_t, splitTransportFlag, SplitTransportFlag);
    MYSQL_SYNTHESIZE(uint64_t, scheduleId, ScheduleId);
    MYSQL_SYNTHESIZE(std::string, areaId, AreaId);
    MYSQL_SYNTHESIZE(int32_t, businessTypeCode, BusinessTypeCode);
    MYSQL_SYNTHESIZE(uint64_t, containerBusinessTypeId, ContainerBusinessTypeId);
    MYSQL_SYNTHESIZE(uint64_t, cabinetId, CabinetId);
    MYSQL_SYNTHESIZE(int64_t, distance, Distance);
    MYSQL_SYNTHESIZE(int32_t, status, Status);
    MYSQL_SYNTHESIZE(std::string, containerLocation, ContainerLocation);
    MYSQL_SYNTHESIZE(std::string, placingLocation, PlacingLocation);
    MYSQL_SYNTHESIZE(std::string, unloadingLocation, UnloadingLocation);
    MYSQL_SYNTHESIZE(std::string, returnContainerLocation, ReturnContainerLocation);
    MYSQL_SYNTHESIZE(uint64_t, transportRouteId, TransportRouteId);
    MYSQL_SYNTHESIZE(double, singleTripReceiveAmount, SingleTripReceiveAmount);
    MYSQL_SYNTHESIZE(double, singleTripFreightAmount, SingleTripFreightAmount);
    MYSQL_SYNTHESIZE(int32_t, scheduleFlag, ScheduleFlag);
    MYSQL_SYNTHESIZE(int32_t, taxPoint, TaxPoint);
    MYSQL_SYNTHESIZE(std::string, loadTime, LoadTime);
    MYSQL_SYNTHESIZE(std::string, unloadTime, UnloadTime);
    MYSQL_SYNTHESIZE(std::string, latestPackingTime, LatestPackingTime);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, shipperContact, ShipperContact);
    MYSQL_SYNTHESIZE(std::string, shipperOrderNumber, ShipperOrderNumber);
    MYSQL_SYNTHESIZE(uint64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(uint64_t, updateUserId, UpdateUserId);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    OrderDO() : BaseDO("t_order") {
        MYSQL_ADD_FIELD_PK("order_id", "ull", orderId);
        MYSQL_ADD_FIELD("order_no", "s", orderNo);
        MYSQL_ADD_FIELD("shipper_id", "ull", shipperId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ull", nftEnterpriseId, true);
        MYSQL_ADD_FIELD("order_type", "i", orderType);
        MYSQL_ADD_FIELD("split_transport_flag", "i", splitTransportFlag);
        MYSQL_ADD_FIELD("schedule_id", "ull", scheduleId);
        MYSQL_ADD_FIELD_NULLABLE("area_id", "s", areaId, true);
        MYSQL_ADD_FIELD("business_type_code", "i", businessTypeCode);
        MYSQL_ADD_FIELD_NULLABLE("container_business_type_id", "ull", containerBusinessTypeId, true);
        MYSQL_ADD_FIELD_NULLABLE("cabinet_id", "ull", cabinetId, true);
        MYSQL_ADD_FIELD_NULLABLE("distance", "ll", distance, true);
        MYSQL_ADD_FIELD("status", "i", status);
        MYSQL_ADD_FIELD_NULLABLE("container_location", "s", containerLocation, true);
        MYSQL_ADD_FIELD_NULLABLE("placing_location", "s", placingLocation, true);
        MYSQL_ADD_FIELD_NULLABLE("unloading_location", "s", unloadingLocation, true);
        MYSQL_ADD_FIELD_NULLABLE("return_container_location", "s", returnContainerLocation, true);
        MYSQL_ADD_FIELD_NULLABLE("transport_route_id", "ull", transportRouteId, true);
        MYSQL_ADD_FIELD("single_trip_receive_amount", "d", singleTripReceiveAmount);
        MYSQL_ADD_FIELD("single_trip_freight_amount", "d", singleTripFreightAmount);
        MYSQL_ADD_FIELD("schedule_flag", "i", scheduleFlag);
        MYSQL_ADD_FIELD("tax_point", "i", taxPoint);
        MYSQL_ADD_FIELD_NULLABLE("load_time", "dt", loadTime, true);
        MYSQL_ADD_FIELD_NULLABLE("unload_time", "dt", unloadTime, true);
        MYSQL_ADD_FIELD_NULLABLE("latest_packing_time", "dt", latestPackingTime, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("shipper_contact", "s", shipperContact, true);
        MYSQL_ADD_FIELD_NULLABLE("shipper_order_number", "s", shipperOrderNumber, true);
        MYSQL_ADD_FIELD_NULLABLE("manager_id", "ull", managerId, true);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
        MYSQL_ADD_FIELD_NULLABLE("update_user_id", "ull", updateUserId, true);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<OrderDO> PtrOrderDO;

#endif // !_ORDER_DO_
