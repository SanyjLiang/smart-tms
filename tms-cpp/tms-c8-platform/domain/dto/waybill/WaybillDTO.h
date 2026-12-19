#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhouyiyekaixin
 @Date: 2026/11/19 10:00:00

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
#ifndef _WAYBILL_DTO_
#define _WAYBILL_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Waybill row displayed by the data selection page.
 */
class WaybillDTO : public oatpp::DTO
{
    DTO_INIT(WaybillDTO, DTO);

    API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
    API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.field.waybillNumber"));
    API_DTO_FIELD_DEFAULT(Int32, waybillStatus, ZH_WORDS_GETTER("waybill.field.waybillStatus"));
    API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("waybill.field.auditStatus"));
    API_DTO_FIELD_DEFAULT(UInt64, orderId, ZH_WORDS_GETTER("waybill.field.orderId"));
    API_DTO_FIELD_DEFAULT(UInt64, shipperId, ZH_WORDS_GETTER("waybill.field.shipperId"));
    API_DTO_FIELD_DEFAULT(String, shipperName, ZH_WORDS_GETTER("waybill.field.shipperName"));
    API_DTO_FIELD_DEFAULT(UInt64, enterpriseId, ZH_WORDS_GETTER("waybill.field.enterpriseId"));
    API_DTO_FIELD_DEFAULT(Int32, orderType, ZH_WORDS_GETTER("waybill.field.orderType"));
    API_DTO_FIELD_DEFAULT(UInt64, driverId, ZH_WORDS_GETTER("waybill.field.driverId"));
    API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("waybill.field.driverName"));
    API_DTO_FIELD_DEFAULT(String, driverTelephone, ZH_WORDS_GETTER("waybill.field.driverTelephone"));
    API_DTO_FIELD_DEFAULT(UInt64, vehicleId, ZH_WORDS_GETTER("waybill.field.vehicleId"));
    API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("waybill.field.vehicleNumber"));
    API_DTO_FIELD_DEFAULT(UInt64, fleetId, ZH_WORDS_GETTER("waybill.field.fleetId"));
    API_DTO_FIELD_DEFAULT(String, fleetName, ZH_WORDS_GETTER("waybill.field.fleetName"));
    API_DTO_FIELD_DEFAULT(Float64, receiveAmount, ZH_WORDS_GETTER("waybill.field.receiveAmount"));
    API_DTO_FIELD_DEFAULT(Float64, payableAmount, ZH_WORDS_GETTER("waybill.field.payableAmount"));
    API_DTO_FIELD_DEFAULT(Float64, salaryAmount, ZH_WORDS_GETTER("waybill.field.salaryAmount"));
    API_DTO_FIELD_DEFAULT(Float64, carCostAmount, ZH_WORDS_GETTER("waybill.field.carCostAmount"));
    API_DTO_FIELD_DEFAULT(Float64, paidAmount, ZH_WORDS_GETTER("waybill.field.paidAmount"));
    API_DTO_FIELD_DEFAULT(Float64, profitAmount, ZH_WORDS_GETTER("waybill.field.profitAmount"));
    API_DTO_FIELD_DEFAULT(Int32, payStatus, ZH_WORDS_GETTER("waybill.field.payStatus"));
    API_DTO_FIELD_DEFAULT(Int32, settleType, ZH_WORDS_GETTER("waybill.field.settleType"));
    API_DTO_FIELD_DEFAULT(Int32, settleMode, ZH_WORDS_GETTER("waybill.field.settleMode"));
    API_DTO_FIELD_DEFAULT(String, routeName, ZH_WORDS_GETTER("waybill.field.routeName"));
    API_DTO_FIELD_DEFAULT(Int64, distance, ZH_WORDS_GETTER("waybill.field.distance"));
    API_DTO_FIELD_DEFAULT(String, loadTime, ZH_WORDS_GETTER("waybill.field.loadTime"));
    API_DTO_FIELD_DEFAULT(String, unloadTime, ZH_WORDS_GETTER("waybill.field.unloadTime"));
    API_DTO_FIELD_DEFAULT(String, completeTime, ZH_WORDS_GETTER("waybill.field.completeTime"));
    API_DTO_FIELD_DEFAULT(String, createUserName, ZH_WORDS_GETTER("waybill.field.createUserName"));
    API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("waybill.field.createTime"));
    API_DTO_FIELD_DEFAULT(String, updateTime, ZH_WORDS_GETTER("waybill.field.updateTime"));

public:
    WaybillDTO()
    {
        waybillId = 10001;
        waybillNumber = "YD202611190001";
        waybillStatus = 20;
        auditStatus = 1;
        orderId = 20001;
        shipperId = 30001;
        shipperName = "Sample shipper";
        enterpriseId = 1;
        orderType = 1;
        driverId = 40001;
        driverName = "Sample driver";
        driverTelephone = "13800000000";
        vehicleId = 50001;
        vehicleNumber = "A12345";
        fleetId = 60001;
        fleetName = "Sample fleet";
        receiveAmount = 12800.0;
        payableAmount = 9600.0;
        salaryAmount = 1800.0;
        carCostAmount = 3200.0;
        paidAmount = 2600.0;
        profitAmount = 3200.0;
        payStatus = 0;
        settleType = 10;
        settleMode = 10;
        routeName = "Shanghai to Hangzhou";
        distance = 180;
        loadTime = "2026-11-18 08:00:00";
        unloadTime = "2026-11-18 15:30:00";
        completeTime = "2026-11-18 16:00:00";
        createUserName = "sample_user";
        createTime = "2026-11-17 10:00:00";
        updateTime = "2026-11-18 16:00:00";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_DTO_
