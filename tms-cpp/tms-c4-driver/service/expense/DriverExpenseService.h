#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/28 15:35:00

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
#ifndef _DRIVER_EXPENSE_SERVICE_H_
#define _DRIVER_EXPENSE_SERVICE_H_

#include "domain/dto/expense/DriverExpenseDTO.h"
#include <string>
#include <utility>

/**
 * 司机端费用业务逻辑服务类 (Service)
 */
class DriverExpenseService
{
public:
	/**
	 * 申请出车款
	 * @param dto 申请出车款入参DTO
	 * @param driverId 当前登录司机的用户ID
	 * @param driverName 当前登录司机的用户名
	 * @return 生成的出车款单据ID，失败返回0
	 */
	uint64_t applyAdvance(const ApplyAdvanceDTO::Wrapper& dto, uint64_t driverId, const std::string& driverName);

	/**
	 * 编辑出车款 (含状态机校验与汇总表同步)
	 * @param dto 编辑出车款入参DTO
	 * @param driverId 当前登录司机的用户ID
	 * @return pair<是否成功, 错误提示信息>
	 */
	std::pair<bool, std::string> modifyAdvance(const ModifyAdvanceDTO::Wrapper& dto, uint64_t driverId);

	/**
	 * 编辑尿素费用 (含状态机校验与汇总表同步)
	 * @param dto 编辑尿素费用入参DTO
	 * @param driverId 当前登录司机的用户ID
	 * @return pair<是否成功, 错误提示信息>
	 */
	std::pair<bool, std::string> modifyUreaExpense(const ModifyUreaExpenseDTO::Wrapper& dto, uint64_t driverId);
};

#endif // !_DRIVER_EXPENSE_SERVICE_H_
