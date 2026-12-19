#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/28 15:30:00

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
#include "domain/do/expense/CarCostTabulationDO.h"

/**
 * 自有车费用汇总列表结果集映射器
 */
class CarCostTabulationMapper : public Mapper<PtrCarCostTabulationDO>
{
public:
	PtrCarCostTabulationDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<CarCostTabulationDO>();
		data->setTabulationId(resultSet->getUInt64("tabulation_id"));
		data->setEnterpriseId(resultSet->getUInt64("enterprise_id"));
		data->setWaybillId(resultSet->isNull("waybill_id") ? 0ULL : resultSet->getUInt64("waybill_id"));
		data->setModuleId(resultSet->getUInt64("module_id"));
		data->setModuleType(resultSet->getInt("module_type"));
		data->setAmount(resultSet->getDouble("amount"));
		data->setAuditStatus(resultSet->getInt("audit_status"));
		data->setAuditRemark(resultSet->isNull("audit_remark") ? "" : resultSet->getString("audit_remark"));
		data->setDriverId(resultSet->getUInt64("driver_id"));
		data->setVehicleId(resultSet->getUInt64("vehicle_id"));
		data->setCategoryId(resultSet->isNull("category_id") ? 0ULL : resultSet->getUInt64("category_id"));
		data->setOilCardId(resultSet->isNull("oil_card_id") ? 0ULL : resultSet->getUInt64("oil_card_id"));
		data->setCreateUserType(resultSet->getInt("create_user_type"));
		data->setCreateUserTypeDesc(resultSet->getString("create_user_type_desc"));
		data->setCreateTime(resultSet->getString("create_time"));
		data->setUpdateTime(resultSet->getString("update_time"));
		return data;
	}
};

#endif // !_CAR_COST_TABULATION_MAPPER_H_
