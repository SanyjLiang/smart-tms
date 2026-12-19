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
#ifndef _WAYBILLDO_H_
#define _WAYBILLDO_H_

#include "../DoInclude.h"

/**
 * 运单表 DO，对应数据库表 t_waybill
 * 本文件由 Celine 维护，合并了两个功能的字段需求：
 *   - Celine（修改装/卸货）：waybill_number / load_time / unload_time / waybill_status
 *   - DuckGraham（修改铅封号）：lead_seal_number —— 勿删，删了别人的功能会编译失败
 */
class WaybillDO : public BaseDO
{
	// 运单ID，主键 bigint
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	// 运单编号（唯一）
	MYSQL_SYNTHESIZE(string, waybillNumber, WaybillNumber);
	// 装货时间
	MYSQL_SYNTHESIZE(string, loadTime, LoadTime);
	// 卸货时间（可空：待接单运单无卸货时间）
	MYSQL_SYNTHESIZE(string, unloadTime, UnloadTime);
	// 运单状态：10待接单 20运输中 30运输完成 50作废
	MYSQL_SYNTHESIZE(int, waybillStatus, WaybillStatus);
	// 铅封号（DuckGraham 的修改铅封号功能使用）
	MYSQL_SYNTHESIZE(string, leadSealNumber, LeadSealNumber);
public:
	WaybillDO() : BaseDO("t_waybill")
	{
		MYSQL_ADD_FIELD_PK("waybill_id", "ll", waybillId);
		MYSQL_ADD_FIELD("waybill_number", "s", waybillNumber);
		MYSQL_ADD_FIELD("load_time", "dt", loadTime);
		MYSQL_ADD_FIELD_NULLABLE("unload_time", "dt", unloadTime, true);
		MYSQL_ADD_FIELD("waybill_status", "i", waybillStatus);
		MYSQL_ADD_FIELD_NULLABLE("lead_seal_number", "s", leadSealNumber, true);
	}
};

// 智能指针别名：dao/service 层传参统一用它
typedef std::shared_ptr<WaybillDO> PtrWaybillDO;

#endif // !_WAYBILLDO_H_
