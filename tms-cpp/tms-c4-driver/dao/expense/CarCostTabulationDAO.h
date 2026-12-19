#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/28 15:30:00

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
#ifndef _CAR_COST_TABULATION_DAO_H_
#define _CAR_COST_TABULATION_DAO_H_

#include "BaseDAO.h"
#include "domain/do/expense/CarCostTabulationDO.h"

/**
 * 自有车-费用汇总列表 DAO 数据访问对象
 */
class CarCostTabulationDAO : public BaseDAO
{
public:
	/**
	 * 根据模块类型与模块ID查询汇总记录
	 * @param moduleType 模块类型 (1-现金申请, 6-尿素支出)
	 * @param moduleId 模块记录ID
	 * @return 记录指针，未找到返回 nullptr
	 */
	PtrCarCostTabulationDO selectByModule(int moduleType, uint64_t moduleId);

	/**
	 * 同步更新汇总记录金额与状态
	 * @param moduleType 模块类型 (1-现金申请, 6-尿素支出)
	 * @param moduleId 模块记录ID
	 * @param amount 新金额
	 * @param vehicleId 车辆ID
	 * @param waybillId 运单ID
	 * @param oilCardId 油卡ID (可选)
	 * @param auditStatus 审核状态
	 * @param updateTime 更新时间
	 * @return 影响行数
	 */
	int updateSync(int moduleType, uint64_t moduleId, double amount, uint64_t vehicleId, uint64_t waybillId, uint64_t oilCardId, int auditStatus, const string& updateTime);
};

#endif // !_CAR_COST_TABULATION_DAO_H_
