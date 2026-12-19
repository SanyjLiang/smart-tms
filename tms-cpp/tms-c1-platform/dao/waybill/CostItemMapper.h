#pragma once
#ifndef _COST_ITEM_MAPPER_
#define _COST_ITEM_MAPPER_

#include "Mapper.h"
#include "domain/do/common/CostItemDO.h"

class CostItemMapper : public Mapper<PtrCostItemDO>
{
public:
	PtrCostItemDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<CostItemDO>();
		data->setCostItemId(resultSet->getInt64("cost_item_id"));
		data->setName(resultSet->getString("name"));
		data->setSeq(resultSet->getInt("seq"));
		data->setType(resultSet->getInt("type"));
		data->setCategory(resultSet->getInt("category"));
		data->setDeletedFlag(resultSet->getInt("deleted_flag"));
		return data;
	}
};

#endif // !_COST_ITEM_MAPPER_
