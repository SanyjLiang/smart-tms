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
#ifndef _CAR_COST_UREA_PAY_DAO_H_
#define _CAR_COST_UREA_PAY_DAO_H_

#include "BaseDAO.h"
#include "domain/do/expense/CarCostUreaPayDO.h"

/**
 * 自有车-尿素支出 DAO 数据访问对象
 */
class CarCostUreaPayDAO : public BaseDAO
{
public:
	/**
	 * 根据主键ID查询尿素支出记录
	 * @param id 尿素支出主键ID
	 * @return 记录指针，若未找到返回 nullptr
	 */
	PtrCarCostUreaPayDO selectById(uint64_t id);
};

#endif // !_CAR_COST_UREA_PAY_DAO_H_
