#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/21 21:50:00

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
#ifndef _GOODS_DO_H_
#define _GOODS_DO_H_

#include "../DoInclude.h"

/**
 * Goods data object, maps to table t_material_goods.
 * Supplies the options of the goods name lookup interface.
 */
class GoodsDO : public BaseDO
{
	// Goods ID
	MYSQL_SYNTHESIZE(uint64_t, goodsId, GoodsId);
	// Enterprise ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Goods name
	MYSQL_SYNTHESIZE(string, goodsName, GoodsName);
	// Goods type text, filled back into the order form
	MYSQL_SYNTHESIZE(string, goodsType, GoodsType);
	// Sort number
	MYSQL_SYNTHESIZE(int, sort, Sort);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Creator user ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
	GoodsDO() : BaseDO("t_material_goods")
	{
		MYSQL_ADD_FIELD_PK("goods_id", "ull", goodsId);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, true);
		MYSQL_ADD_FIELD("goods_name", "s", goodsName);
		MYSQL_ADD_FIELD("goods_type", "s", goodsType);
		MYSQL_ADD_FIELD("sort", "i", sort);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<GoodsDO> PtrGoodsDO;

#endif // !_GOODS_DO_H_
