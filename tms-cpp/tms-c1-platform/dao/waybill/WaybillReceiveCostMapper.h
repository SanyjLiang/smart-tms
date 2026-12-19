#pragma once
#ifndef _WAYBILL_RECEIVE_COST_MAPPER_
#define _WAYBILL_RECEIVE_COST_MAPPER_

#include "Mapper.h"
#include "domain/do/waybill/WaybillReceiveCostDO.h"

class WaybillReceiveCostMapper : public Mapper<PtrWaybillReceiveCostDO>
{
public:
	PtrWaybillReceiveCostDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillReceiveCostDO>();
		data->setWaybillReceiveCostId(resultSet->getInt64("waybill_receive_cost_id"));
		data->setWaybillId(resultSet->getInt64("waybill_id"));
		data->setCostItemId(resultSet->getInt64("cost_item_id"));
		data->setCostItemType(resultSet->getInt("cost_item_type"));
		data->setCostItemCategory(resultSet->getInt("cost_item_category"));
		data->setCostItemName(resultSet->getString("cost_item_name"));
		data->setCostAmount(resultSet->getDouble("cost_amount"));
		if (resultSet->isNull("remark")) data->setRemark("");
		else data->setRemark(resultSet->getString("remark"));
		data->setCreateTime(resultSet->getString("create_time"));
		data->setUpdateTime(resultSet->getString("update_time"));
		return data;
	}
};

#endif // !_WAYBILL_RECEIVE_COST_MAPPER_
