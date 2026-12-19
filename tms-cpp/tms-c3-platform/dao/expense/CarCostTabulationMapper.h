#pragma once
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
#ifndef _CAR_COST_TABULATION_MAPPER_H_
#define _CAR_COST_TABULATION_MAPPER_H_

#include "Mapper.h"
#include "domain/do/CarCostTabulationListDO.h"

/*
 * Maps one joined result row to CarCostTabulationListDO.
 * Column aliases are produced by CarCostTabulationDAO::selectWithPage.
 * SQL NULL values are read as zero / empty string by the connector,
 * which matches the blank display expected by the front end.
 */
class CarCostTabulationMapper : public Mapper<CarCostTabulationListDO>
{
public:
    CarCostTabulationListDO mapper(ResultSet* resultSet) const override
    {
        CarCostTabulationListDO data;
        data.setTabulationId(resultSet->getInt64("tabulation_id"));
        data.setWaybillId(resultSet->getInt64("waybill_id"));
        data.setWaybillNumber(resultSet->getString("waybill_number"));
        data.setModuleId(resultSet->getInt64("module_id"));
        data.setModuleType(resultSet->getInt("module_type"));
        data.setAmount(resultSet->getDouble("amount"));
        data.setAuditStatus(resultSet->getInt("audit_status"));
        data.setAuditRemark(resultSet->getString("audit_remark"));
        data.setDriverId(resultSet->getInt64("driver_id"));
        data.setDriverName(resultSet->getString("driver_name"));
        data.setVehicleId(resultSet->getInt64("vehicle_id"));
        data.setVehicleNumber(resultSet->getString("vehicle_number"));
        data.setCategoryId(resultSet->getInt64("category_id"));
        data.setCategoryName(resultSet->getString("category_name"));
        data.setCostType(resultSet->getInt("cost_type"));
        data.setOilCardId(resultSet->getInt64("oil_card_id"));
        data.setOilCardNo(resultSet->getString("oil_card_no"));
        data.setOilConsumption(resultSet->getDouble("oil_consumption"));
        data.setContainerNumber(resultSet->getString("container_number"));
        data.setRemark(resultSet->getString("remark"));
        data.setAttachment(resultSet->getString("attachment"));
        data.setCreateTime(resultSet->getString("create_time"));
        return data;
    }
};

#endif // !_CAR_COST_TABULATION_MAPPER_H_
