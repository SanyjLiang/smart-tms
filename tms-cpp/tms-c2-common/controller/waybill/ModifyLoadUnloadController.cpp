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
#include "ModifyLoadUnloadController.h"

#include "service/waybill/LoadUnloadService.h"
#include <stdexcept>

LoadUnloadEditJsonVO::Wrapper ModifyLoadUnloadController::execModifyLoadUnload(
	const ModifyLoadUnloadDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto result = LoadUnloadEditJsonVO::createShared();
	if (!dto)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = "request body invalidate.";
		return result;
	}
	try
	{
		LoadUnloadService service;
		result->success(service.modifyRecord(dto, payload));
	}
	catch (const std::invalid_argument& e)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = e.what();
	}
	catch (const std::runtime_error& e)
	{
		result->init(nullptr, RS_FAIL);
		result->message = e.what();
	}
	catch (const std::exception& e)
	{
		result->init(nullptr, RS_SERVER_ERROR);
		result->message = e.what();
	}
	return result;
}
