#pragma once

#include <string>
#include "Mapper.h"
#include "domain/do/CarCostCategoryDO.h"

// Result set mapper for t_car_cost_category.
class CarCostCategoryMapper : public Mapper<PtrCarCostCategoryDO>
{
public:
	PtrCarCostCategoryDO mapper(ResultSet* resultSet) const override
	{
		auto categoryDO = std::make_shared<CarCostCategoryDO>();
		categoryDO->setCategoryId(resultSet->getUInt64("category_id"));
		categoryDO->setCostType(resultSet->getInt("cost_type"));
		categoryDO->setCategoryName(GetText(resultSet, "category_name"));
		categoryDO->setPayMode(resultSet->getInt("pay_mode"));
		categoryDO->setSort(resultSet->getInt("sort"));
		categoryDO->setDeletedFlag(resultSet->getInt("deleted_flag"));
		return categoryDO;
	}
private:
	// Read a nullable text column and normalize NULL to an empty string.
	static std::string GetText(ResultSet* resultSet, const char* columnLabel)
	{
		if (resultSet->isNull(columnLabel))
			return "";
		return resultSet->getString(columnLabel);
	}
};
