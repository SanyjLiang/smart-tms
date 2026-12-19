/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#include "WayBillController.h"
#include "service/waybill/WaybillDetailService.h"
#include <stdexcept>

LoadUnloadRecordListJsonVO::Wrapper LmzWaybillController::execGetLoadingUnloadingList(
	const LoadUnloadRecordListQuery::Wrapper& query)
{
	auto result = LoadUnloadRecordListJsonVO::createShared();
	try
	{
		WaybillDetailService service;
		result->success(service.queryRecordList(query));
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

WaybillDetailJsonVO::Wrapper LmzWaybillController::execGetWaybillDetail(
	const WaybillDetailQuery::Wrapper& query)
{
	auto result = WaybillDetailJsonVO::createShared();
	try
	{
		WaybillDetailService service;
		result->success(service.queryDetail(query));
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
