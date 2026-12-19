#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/19 22:40:00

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
#ifndef _DRIVER_EXPENSE_CONTROLLER_H_
#define _DRIVER_EXPENSE_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/expense/DriverExpenseDTO.h"
#include "domain/vo/expense/DriverExpenseVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("driver-expense.tags.expense")

/**
 * DriverExpenseController: 司机端费用模块控制器
 * 参考 skills (api-interface-generator) 与 arch-demo / SampleController 规范
 */
class DriverExpenseController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DriverExpenseController);

public:
	/* 1. 申请出车款接口 */
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("driver-expense.advance.apply-summary"), applyAdvance, Uint64JsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/driver/expense/advance", applyAdvance, BODY_DTO(ApplyAdvanceDTO::Wrapper, dto), execApplyAdvance(dto, authObject->getPayload()));

	/* 2. 编辑出车款接口 */
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("driver-expense.advance.modify-summary"), modifyAdvance, StringJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_PUT, "/driver/expense/advance", modifyAdvance, BODY_DTO(ModifyAdvanceDTO::Wrapper, dto), execModifyAdvance(dto, authObject->getPayload()));

	/* 3. 编辑尿素费用接口 */
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("driver-expense.urea.modify-summary"), modifyUreaExpense, StringJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_PUT, "/driver/expense/urea", modifyUreaExpense, BODY_DTO(ModifyUreaExpenseDTO::Wrapper, dto), execModifyUreaExpense(dto, authObject->getPayload()));

private:
	/* 业务处理方法声明 */
	Uint64JsonVO::Wrapper execApplyAdvance(const ApplyAdvanceDTO::Wrapper& dto, const PayloadDTO& payload);
	StringJsonVO::Wrapper execModifyAdvance(const ModifyAdvanceDTO::Wrapper& dto, const PayloadDTO& payload);
	StringJsonVO::Wrapper execModifyUreaExpense(const ModifyUreaExpenseDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_DRIVER_EXPENSE_CONTROLLER_H_
