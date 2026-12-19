#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Celine
 @Date: 2026/11/29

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
#ifndef _WAYBILLPATHDO_H_
#define _WAYBILLPATHDO_H_

#include "../DoInclude.h"

/**
 * 运单路径节点表 DO，对应数据库表 t_waybill_path
 * 一个运单的装货节点、卸货节点各占一行，用 type 区分
 * （type 的装/卸取值以数据字典为准，查询验证：SELECT DISTINCT type FROM t_waybill_path;）
 */
class WaybillPathDO : public BaseDO
{
	// 路径节点ID，主键 bigint
	MYSQL_SYNTHESIZE(int64_t, waybillPathId, WaybillPathId);
	// 关联运单编号，对应 t_waybill.waybill_number（varchar）
	MYSQL_SYNTHESIZE(string, waybillId, WaybillId);
	// 节点类型：区分装货节点/卸货节点
	MYSQL_SYNTHESIZE(int, type, Type);
	// 节点地址（装货地址或卸货地址，由 type 决定）
	MYSQL_SYNTHESIZE(string, address, Address);
public:
	WaybillPathDO() : BaseDO("t_waybill_path")
	{
		MYSQL_ADD_FIELD_PK("waybill_path_id", "ll", waybillPathId);
		MYSQL_ADD_FIELD("waybill_id", "s", waybillId);
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
	}
};

// 智能指针别名：dao/service 层传参统一用它
typedef std::shared_ptr<WaybillPathDO> PtrWaybillPathDO;

#endif // !_WAYBILLPATHDO_H_
