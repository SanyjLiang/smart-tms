#pragma once

#include "DoInclude.h"
#include <cstdint>

class CarCostCategoryDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
	MYSQL_SYNTHESIZE(int, costType, CostType);
	MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
	MYSQL_SYNTHESIZE(int, payMode, PayMode);
	MYSQL_SYNTHESIZE(int, sort, Sort);
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	CarCostCategoryDO() : BaseDO("t_car_cost_category")
	{
		MYSQL_ADD_FIELD_PK("category_id", "ull", categoryId);
		MYSQL_ADD_FIELD("cost_type", "i", costType);
		MYSQL_ADD_FIELD("category_name", "s", categoryName);
		MYSQL_ADD_FIELD("pay_mode", "i", payMode);
		MYSQL_ADD_FIELD("sort", "i", sort);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<CarCostCategoryDO> PtrCarCostCategoryDO;

