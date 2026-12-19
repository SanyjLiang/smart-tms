/*
 Copyright Zero One Star. All rights reserved.

 @Author: Andy
 @Date: 2026/11/25 23:55:00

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
#include "CarCostTabulationService.h"
#include "dao/expense/CarCostTabulationDAO.h"

CarCostTabulationPagePtr CarCostTabulationService::queryPage(const CarCostTabulationQuery::Wrapper& query)
{
    auto page = CarCostTabulationPageDTO::createShared();
    page->rows = List<Object<CarCostTabulationDTO>>::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;

    CarCostTabulationDAO dao;
    const uint64_t total = dao.count(query);
    page->total = static_cast<int64_t>(total);
    page->calcPages();
    if (total == 0)
    {
        // empty result: keep rows as an empty array instead of null
        return page;
    }

    const std::list<CarCostTabulationListDO> result = dao.selectWithPage(query);
    for (const auto& item : result)
    {
        auto dto = CarCostTabulationDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO(dto, item,
            tabulationId, TabulationId,
            waybillId, WaybillId,
            waybillNumber, WaybillNumber,
            moduleId, ModuleId,
            moduleType, ModuleType,
            amount, Amount,
            auditStatus, AuditStatus,
            auditRemark, AuditRemark,
            driverId, DriverId,
            driverName, DriverName,
            vehicleId, VehicleId,
            vehicleNumber, VehicleNumber,
            categoryId, CategoryId,
            categoryName, CategoryName,
            costType, CostType,
            oilCardId, OilCardId,
            oilCardNo, OilCardNo,
            oilConsumption, OilConsumption,
            containerNumber, ContainerNumber,
            remark, Remark,
            attachment, Attachment,
            createTime, CreateTime);
        // bizType is the standard alias of moduleType for the front end
        dto->bizType = dto->moduleType;
        page->addData(dto);
    }
    return page;
}

CarCostTabulationDetailDTO::Wrapper CarCostTabulationService::queryDetail(const CarCostTabulationDetailQuery::Wrapper& query)
{
    auto dto = CarCostTabulationDetailDTO::createShared();

    CarCostTabulationDAO dao;
    const std::list<CarCostTabulationDetailDO> result =
        dao.selectDetail(query->moduleId.getValue(0), query->moduleType.getValue(0));
    if (result.empty())
    {
        // not found: keep a blank DTO (all defaults are zero/empty) instead of null
        return dto;
    }

    const auto& item = result.front();
    ZO_STAR_DOMAIN_DO_TO_DTO(dto, item,
        tabulationId, TabulationId,
        moduleId, ModuleId,
        moduleType, ModuleType,
        waybillId, WaybillId,
        waybillNumber, WaybillNumber,
        orderNo, OrderNo,
        routeName, RouteName,
        containerNumber, ContainerNumber,
        loadTime, LoadTime,
        businessDate, BusinessDate,
        driverId, DriverId,
        driverName, DriverName,
        vehicleId, VehicleId,
        vehicleNumber, VehicleNumber,
        shortName, ShortName,
        categoryId, CategoryId,
        categoryName, CategoryName,
        costType, CostType,
        payMode, PayMode,
        oilCardId, OilCardId,
        oilCardNo, OilCardNo,
        fuelType, FuelType,
        oilConsumption, OilConsumption,
        amount, Amount,
        auditStatus, AuditStatus,
        auditRemark, AuditRemark,
        remark, Remark,
        attachment, Attachment,
        createTime, CreateTime);
    return dto;
}

int CarCostTabulationService::audit(const CarCostTabulationAuditDTO::Wrapper& dto)
{
    CarCostTabulationDAO dao;
    return dao.audit(dto->tabulationId.getValue(0),
                     dto->auditStatus.getValue(0),
                     dto->auditRemark.getValue(""));
}
