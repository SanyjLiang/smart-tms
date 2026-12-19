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
#ifndef _CAR_COST_UREA_PAY_MAPPER_H_
#define _CAR_COST_UREA_PAY_MAPPER_H_

#include "Mapper.h"
#include "domain/do/expense/CarCostUreaPayDO.h"

/**
 * 尿素支出结果集映射器
 */
class CarCostUreaPayMapper : public Mapper<PtrCarCostUreaPayDO>
{
public:
	PtrCarCostUreaPayDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<CarCostUreaPayDO>();
		data->setUreaPayId(resultSet->getUInt64("urea_pay_id"));
		data->setEnterpriseId(resultSet->getUInt64("enterprise_id"));
		data->setWaybillId(resultSet->isNull("waybill_id") ? 0ULL : resultSet->getUInt64("waybill_id"));
		data->setDriverId(resultSet->getUInt64("driver_id"));
		data->setVehicleId(resultSet->getUInt64("vehicle_id"));
		data->setOilCardId(resultSet->isNull("oil_card_id") ? 0ULL : resultSet->getUInt64("oil_card_id"));
		data->setCategoryId(resultSet->getUInt64("category_id"));
		data->setCostType(resultSet->getInt("cost_type"));
		data->setCategoryName(resultSet->getString("category_name"));
		data->setPayMode(resultSet->getInt("pay_mode"));
		data->setAmount(resultSet->getDouble("amount"));
		data->setAttachment(resultSet->isNull("attachment") ? "" : resultSet->getString("attachment"));
		data->setRemark(resultSet->isNull("remark") ? "" : resultSet->getString("remark"));
		data->setAuditStatus(resultSet->getInt("audit_status"));
		data->setAuditRemark(resultSet->isNull("audit_remark") ? "" : resultSet->getString("audit_remark"));
		data->setCreateUserId(resultSet->getUInt64("create_user_id"));
		data->setCreateUserName(resultSet->getString("create_user_name"));
		data->setCreateUserType(resultSet->getInt("create_user_type"));
		data->setCreateUserTypeDesc(resultSet->getString("create_user_type_desc"));
		data->setCreateTime(resultSet->getString("create_time"));
		data->setUpdateTime(resultSet->getString("update_time"));
		return data;
	}
};

#endif // !_CAR_COST_UREA_PAY_MAPPER_H_
