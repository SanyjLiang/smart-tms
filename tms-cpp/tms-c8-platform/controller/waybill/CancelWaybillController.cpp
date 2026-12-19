/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/24 09:03:18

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
#include "CancelWaybillController.h"
#include "../../service/waybill/WaybillStatusService.h"
#include "service/systemlog/SystemLogService.h"
#include <exception>

CancelWaybillJsonVO::Wrapper CancelWaybillController::execCancelWaybill(
	const CancelWaybillDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = CancelWaybillJsonVO::createShared();
	std::string failReason;
	bool succeeded = false;

	// Parameter validation
	if (!dto)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "request body invalidate.";
		return jvo;
	}
	std::string errmsg = dto->validate();
	if (errmsg != "")
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		// Return the detailed reason so the client knows which field is wrong
		jvo->message = errmsg;
		return jvo;
	}

	try
	{
		auto vo = WaybillStatusService().cancelWaybill(dto->waybillId.getValue(0));
		jvo->success(vo);
		succeeded = true;
	}
	catch (const std::exception& e)
	{
		// The business rule is not satisfied, return the reason to the client
		jvo->init(nullptr, RS_FAIL);
		jvo->message = e.what();
		failReason = e.what();
	}
	// Report the operation to the system log service
	SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u53D6\u6D88\u8FD0\u5355",
		"/app/platform/waybill/cancel", "POST", std::string(), succeeded, failReason);
	if (succeeded)
	{
		SystemLogService().addDataTracerLog(payload, 6, dto->waybillId.getValue(0), 2, u8"\u53D6\u6D88\u8FD0\u5355");
	}
	return jvo;
}
