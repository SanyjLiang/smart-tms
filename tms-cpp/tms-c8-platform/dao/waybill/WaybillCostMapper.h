#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#ifndef _WAYBILL_COST_MAPPER_H_
#define _WAYBILL_COST_MAPPER_H_

#include "Mapper.h"
#include "domain/do/waybill/WaybillCostDO.h"

/**
 * Map one payable cost row into WaybillCostDO.
 */
class WaybillCostMapper : public Mapper<PtrWaybillCostDO>
{
public:
	PtrWaybillCostDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillCostDO>();
		data->setWaybillCostId(resultSet->getUInt64("waybill_cost_id"));
		data->setWaybillId(resultSet->getUInt64("waybill_id"));
		data->setCostItemId(resultSet->isNull("cost_item_id") ? 0 : resultSet->getUInt64("cost_item_id"));
		data->setCostItemType(resultSet->isNull("cost_item_type") ? 0 : resultSet->getInt("cost_item_type"));
		data->setCostItemCategory(resultSet->isNull("cost_item_category")
			? 0
			: resultSet->getInt("cost_item_category"));
		data->setCostItemName(resultSet->isNull("cost_item_name")
			? std::string()
			: std::string(resultSet->getString("cost_item_name")));
		data->setCostAmount(resultSet->isNull("cost_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("cost_amount")));
		data->setPaidCostAmount(resultSet->isNull("paid_cost_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("paid_cost_amount")));
		data->setRemark(resultSet->isNull("remark")
			? std::string()
			: std::string(resultSet->getString("remark")));
		data->setCreateTime(resultSet->isNull("create_time")
			? std::string()
			: std::string(resultSet->getString("create_time")));
		data->setUpdateTime(resultSet->isNull("update_time")
			? std::string()
			: std::string(resultSet->getString("update_time")));
		return data;
	}
};

#endif // !_WAYBILL_COST_MAPPER_H_
