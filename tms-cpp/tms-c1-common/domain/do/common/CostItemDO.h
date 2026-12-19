#pragma once
#ifndef _COST_ITEM_DO_
#define _COST_ITEM_DO_
#include "../DoInclude.h"
#include <cstdint>

/**
 * 费用项字典（表t_cost_item）
*/
class CostItemDO : public BaseDO
{
	//表t_cost_item主键
	MYSQL_SYNTHESIZE(int64_t, costItemId, CostItemId);
	//项目名称
	MYSQL_SYNTHESIZE(string, name, Name);
	//排序
	MYSQL_SYNTHESIZE(int, seq, Seq);
	//类型 1-应付 50-应收
	MYSQL_SYNTHESIZE(int, type, Type);
	//分类 1-运费 10-异常费用 15-油卡 100-其他
	MYSQL_SYNTHESIZE(int, category, Category);
	//备注
	MYSQL_SYNTHESIZE(string, remark, Remark);
	//删除状态
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	//创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	//更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	//创建人id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	//创建人姓名
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
public:
	CostItemDO() : BaseDO("t_cost_item")
	{
		MYSQL_ADD_FIELD_PK("cost_item_id", "ll", costItemId);
		MYSQL_ADD_FIELD("name", "s", name);
		MYSQL_ADD_FIELD("seq", "i", seq);
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD("category", "i", category);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
	}
};

typedef std::shared_ptr<CostItemDO> PtrCostItemDO;
#endif // !_COST_ITEM_DO_

