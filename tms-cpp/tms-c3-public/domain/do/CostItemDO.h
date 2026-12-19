#pragma once

#include "DoInclude.h"
#include <cstdint>

class CostItemDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, costItemId, CostItemId);
	MYSQL_SYNTHESIZE(string, name, Name);
	MYSQL_SYNTHESIZE(int, seq, Seq);
	MYSQL_SYNTHESIZE(int, type, Type);
	MYSQL_SYNTHESIZE(int, category, Category);
	MYSQL_SYNTHESIZE(string, remark, Remark);
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);

public:
	CostItemDO() : BaseDO("t_cost_item")
	{
		MYSQL_ADD_FIELD_PK("cost_item_id", "ull", costItemId);
		MYSQL_ADD_FIELD("name", "s", name);
		MYSQL_ADD_FIELD("seq", "i", seq);
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD("category", "i", category);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
	}
};

typedef std::shared_ptr<CostItemDO> PtrCostItemDO;
