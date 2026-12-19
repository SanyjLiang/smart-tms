/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/19 22:42:00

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
#include "stdafx.h"
#include "DriverExpenseController.h"
#include "service/expense/DriverExpenseService.h"

Uint64JsonVO::Wrapper DriverExpenseController::execApplyAdvance(const ApplyAdvanceDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = Uint64JsonVO::createShared();
	if (!dto) {
		jvo->init(uint64_t{0}, ResultStatus(ZH_WORDS_GETTER("driver-expense.msg.param-empty"), RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	/* 1. 入参合法性校验 */
	std::string errMsg = dto->validate();
	if (!errMsg.empty()) {
		jvo->init(uint64_t{0}, ResultStatus(errMsg, RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	/* 2. 从 Token 负载中提取当前登录司机的 UserID 与用户名 */
	uint64_t driverId = 0ULL;
	try {
		driverId = std::stoull(payload.getId());
	} catch (...) {
		driverId = 0ULL;
	}
	std::string driverName = payload.getUsername();

	/* 3. 调用 Service 执行持久化与汇总表同步 */
	DriverExpenseService service;
	uint64_t generatedId = service.applyAdvance(dto, driverId, driverName);
	if (generatedId == 0ULL) {
		jvo->init(uint64_t{0}, ResultStatus(ZH_WORDS_GETTER("driver-expense.msg.apply-failed"), RS_FAIL.getCode()));
		return jvo;
	}

	jvo->success(generatedId);
	return jvo;
}

StringJsonVO::Wrapper DriverExpenseController::execModifyAdvance(const ModifyAdvanceDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = StringJsonVO::createShared();
	if (!dto) {
		jvo->init("", ResultStatus(ZH_WORDS_GETTER("driver-expense.msg.param-empty"), RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	/* 1. 入参校验 */
	std::string errMsg = dto->validate();
	if (!errMsg.empty()) {
		jvo->init("", ResultStatus(errMsg, RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	/* 2. 从 Token 负载中提取当前登录司机的 UserID */
	uint64_t driverId = 0ULL;
	try {
		driverId = std::stoull(payload.getId());
	} catch (...) {
		driverId = 0ULL;
	}

	/* 3. 调用 Service 执行业务校验与更新 */
	DriverExpenseService service;
	auto result = service.modifyAdvance(dto, driverId);
	if (!result.first) {
		jvo->init("", ResultStatus(result.second, RS_FAIL.getCode()));
		return jvo;
	}

	jvo->success("OK");
	return jvo;
}

StringJsonVO::Wrapper DriverExpenseController::execModifyUreaExpense(const ModifyUreaExpenseDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = StringJsonVO::createShared();
	if (!dto) {
		jvo->init("", ResultStatus(ZH_WORDS_GETTER("driver-expense.msg.param-empty"), RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	/* 1. 入参校验 */
	std::string errMsg = dto->validate();
	if (!errMsg.empty()) {
		jvo->init("", ResultStatus(errMsg, RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	/* 2. 从 Token 负载中提取当前登录司机的 UserID */
	uint64_t driverId = 0ULL;
	try {
		driverId = std::stoull(payload.getId());
	} catch (...) {
		driverId = 0ULL;
	}

	/* 3. 调用 Service 执行业务校验与更新 */
	DriverExpenseService service;
	auto result = service.modifyUreaExpense(dto, driverId);
	if (!result.first) {
		jvo->init("", ResultStatus(result.second, RS_FAIL.getCode()));
		return jvo;
	}

	jvo->success("OK");
	return jvo;
}
