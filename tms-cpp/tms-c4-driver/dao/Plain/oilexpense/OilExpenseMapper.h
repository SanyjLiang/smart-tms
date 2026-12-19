#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _OIL_EXPENSE_MAPPER_
#define _OIL_EXPENSE_MAPPER_

#include "Mapper.h"
#include "domain/do/Plain/CarCostOilPayDO.h"
#include <string>
#include <utility>

/**
 * Maps one oil expense row into a CarCostOilPayDO smart pointer.
 * The template argument of Mapper must equal the returned type, and the DO of this
 * project is not copyable, so the mapped object is a PtrCarCostOilPayDO.
 */
class OilExpenseMapper : public Mapper<PtrCarCostOilPayDO>
{
public:
	PtrCarCostOilPayDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<CarCostOilPayDO>();
		data->setOilPayId(resultSet->getUInt64("oil_pay_id"));
		data->setEnterpriseId(resultSet->getUInt64("enterprise_id"));
		if (!resultSet->isNull("waybill_id"))
			data->setWaybillId(resultSet->getUInt64("waybill_id"));
		data->setDriverId(resultSet->getUInt64("driver_id"));
		data->setVehicleId(resultSet->getUInt64("vehicle_id"));
		if (!resultSet->isNull("oil_card_id"))
			data->setOilCardId(resultSet->getUInt64("oil_card_id"));
		data->setFuelType(resultSet->getUInt64("fuel_type"));
		data->setCategoryId(resultSet->getUInt64("category_id"));
		data->setCostType(resultSet->getInt("cost_type"));
		data->setCategoryName(resultSet->getString("category_name"));
		data->setPayMode(resultSet->getInt("pay_mode"));
		data->setAmount(resultSet->getDouble("amount"));
		if (!resultSet->isNull("oil_consumption"))
			data->setOilConsumption(resultSet->getDouble("oil_consumption"));
		if (!resultSet->isNull("attachment"))
			data->setAttachment(resultSet->getString("attachment"));
		if (!resultSet->isNull("remark"))
			data->setRemark(resultSet->getString("remark"));
		data->setAuditStatus(resultSet->getInt("audit_status"));
		if (!resultSet->isNull("audit_remark"))
			data->setAuditRemark(resultSet->getString("audit_remark"));
		data->setCreateUserId(resultSet->getUInt64("create_user_id"));
		data->setCreateUserName(resultSet->getString("create_user_name"));
		data->setCreateUserType(resultSet->getInt("create_user_type"));
		data->setCreateUserTypeDesc(resultSet->getString("create_user_type_desc"));
		data->setCreateTime(resultSet->getString("create_time"));
		data->setUpdateTime(resultSet->getString("update_time"));
		return data;
	}
};

/**
 * Maps one cost category row into a (category id, category name) pair.
 */
class OilCategoryMapper : public Mapper<std::pair<uint64_t, std::string>>
{
public:
	std::pair<uint64_t, std::string> mapper(ResultSet* resultSet) const override
	{
		return std::make_pair(resultSet->getUInt64("category_id"), resultSet->getString("category_name"));
	}
};

#endif // !_OIL_EXPENSE_MAPPER_
