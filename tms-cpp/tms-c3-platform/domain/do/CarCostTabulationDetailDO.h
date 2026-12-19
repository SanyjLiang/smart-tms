#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Andy
 @Date: 2026/11/27 11:35:00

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
#ifndef _CAR_COST_TABULATION_DETAIL_DO_H_
#define _CAR_COST_TABULATION_DETAIL_DO_H_

#include "DoInclude.h"

#include <cstdint>
/*
 * Read model of the car-cost detail query.
 * Extends the list row with order / route / load-time / pay-mode / fuel-type
 * columns joined from t_order, t_waybill, t_vehicle and t_oil_card.
 * SELECT only: no field is registered through MYSQL_ADD_FIELD, so this class
 * must never be passed to BaseDAO insert/update/delete methods.
 */
class CarCostTabulationDetailDO : public BaseDO {
    // Primary key of t_car_cost_tabulation
    MYSQL_SYNTHESIZE(uint64_t, tabulationId, TabulationId);
    // Primary key of the module detail table
    MYSQL_SYNTHESIZE(uint64_t, moduleId, ModuleId);
    // Module type, 1..6
    MYSQL_SYNTHESIZE(int, moduleType, ModuleType);
    // Waybill id
    MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
    // Waybill number, joined from t_waybill
    MYSQL_SYNTHESIZE(std::string, waybillNumber, WaybillNumber);
    // Order number, joined from t_order through the waybill
    MYSQL_SYNTHESIZE(std::string, orderNo, OrderNo);
    // Route name, joined from t_waybill
    MYSQL_SYNTHESIZE(std::string, routeName, RouteName);
    // Container number, joined from t_waybill
    MYSQL_SYNTHESIZE(std::string, containerNumber, ContainerNumber);
    // Load time, joined from t_waybill
    MYSQL_SYNTHESIZE(std::string, loadTime, LoadTime);
    // Business date, joined from t_waybill
    MYSQL_SYNTHESIZE(std::string, businessDate, BusinessDate);
    // Driver id
    MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
    // Driver name, joined from t_driver
    MYSQL_SYNTHESIZE(std::string, driverName, DriverName);
    // Vehicle id
    MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
    // Vehicle plate number, joined from t_vehicle
    MYSQL_SYNTHESIZE(std::string, vehicleNumber, VehicleNumber);
    // Vehicle short name, joined from t_vehicle
    MYSQL_SYNTHESIZE(std::string, shortName, ShortName);
    // Cost category id
    MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
    // Cost category name, joined from t_car_cost_category
    MYSQL_SYNTHESIZE(std::string, categoryName, CategoryName);
    // Cost type, joined from t_car_cost_category
    MYSQL_SYNTHESIZE(int, costType, CostType);
    // Pay mode, joined from t_car_cost_category
    MYSQL_SYNTHESIZE(int, payMode, PayMode);
    // Oil card id, nullable
    MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
    // Oil card number, joined from t_oil_card
    MYSQL_SYNTHESIZE(std::string, oilCardNo, OilCardNo);
    // Fuel type, joined from t_oil_card
    MYSQL_SYNTHESIZE(int, fuelType, FuelType);
    // Oil consumption, only module type 4 owns this column
    MYSQL_SYNTHESIZE(double, oilConsumption, OilConsumption);
    // Cost amount
    MYSQL_SYNTHESIZE(double, amount, Amount);
    // Audit status, 1 pending, 2 approved, 3 rejected
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    // Audit remark
    MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
    // Detail remark, joined from the module detail table
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    // Detail attachment, joined from the module detail table
    MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
    // Create time of the tabulation row
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    CarCostTabulationDetailDO() : BaseDO("t_car_cost_tabulation") {}
};

typedef std::shared_ptr<CarCostTabulationDetailDO> PtrCarCostTabulationDetailDO;

#endif // !_CAR_COST_TABULATION_DETAIL_DO_H_
