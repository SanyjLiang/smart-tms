/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 22:20:00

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
#include "ModifyLeadSealController.h"

#include "service/waybill/WaybillLeadSealService.h"
#include "service/systemlog/SystemLogService.h"
#include <stdexcept>

ModifyLeadSealJsonVO::Wrapper ModifyLeadSealController::execModifyLeadSeal(
	const ModifyLeadSealDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto result = ModifyLeadSealJsonVO::createShared();
	std::string failReason;
	bool succeeded = false;
	if (!dto)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = "request body invalidate.";
		return result;
	}
	try
	{
		WaybillLeadSealService service;
		result->success(service.modifyLeadSeal(dto, payload));
		succeeded = true;
	}
	catch (const std::invalid_argument& e)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = e.what();
		failReason = e.what();
	}
	catch (const std::runtime_error& e)
	{
		result->init(nullptr, RS_FAIL);
		result->message = e.what();
		failReason = e.what();
	}
	catch (const std::exception& e)
	{
		result->init(nullptr, RS_SERVER_ERROR);
		result->message = e.what();
		failReason = e.what();
	}
	// Report the operation to the system log service
	SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u4FEE\u6539\u94C5\u5C01\u53F7",
		"/app/common/waybill/modify-lead-seal", "POST", std::string(), succeeded, failReason);
	if (succeeded)
	{
		SystemLogService().addDataTracerLog(payload, 6, dto->waybillId.getValue(0), 2, u8"\u4FEE\u6539\u94C5\u5C01\u53F7");
	}
	return result;
}
